#include "pCDCL.h"

void SATSolverCDCLP::initialize(std::istream &in) {
    MPI_Comm_size(MPI_COMM_WORLD, &world_size);
    MPI_Comm_rank(MPI_COMM_WORLD, &world_rank);
    while (!in.eof()) {
        std::string s;
        in >> s;
        if (s == "cnf")
            break;
    }

    in >> numl;
    in >> numc;
    formula = std::vector<std::vector<int>>(numc);
    short num;
    for(int c = 0; c<numc; c++){
        formula[c] = std::vector<int>();
        for(int l = 0; true; l++){
            in >> num;
            if(num==0)
                break;
            formula[c].push_back(num);
        }
    }

    conflict_int = 0;
    decision = std::vector<int>();
    counter = std::map<int, double>();
    assignment = std::vector<int>();
    literal_watch = std::map<int, std::vector<int>>();
    clauses_literal_watched = std::vector<std::vector<int>>();

    reset_luby();
    conflict_limit = luby_base * generateLuby();

    // Nonblocking receive
    MPI_Irecv(&stopSignal, 1, MPI_INT, MPI_ANY_SOURCE, 0, MPI_COMM_WORLD, &request);
}

bool SATSolverCDCLP::solve(){
    int tmp = Procedure();
    for(int i = 0; i < world_size; i++) {
        if(i != world_rank) {
            // Sending stop signal to all the other processes
            MPI_Isend(&tmp, 1, MPI_INT, i, 0, MPI_COMM_WORLD, &recv_request);
        }
    }
    // synchronize solutions
    MPI_Barrier(MPI_COMM_WORLD);
    int global_sum = 0;
    MPI_Reduce(&tmp, &global_sum, 1, MPI_INT, MPI_SUM, 0, MPI_COMM_WORLD);

    return (global_sum > 0);
}

int SATSolverCDCLP::Procedure(){
    if(Unit_Propagation()==-1){
        return -1;
    }


    VSIDS_init();
    create_watchList();

    assign(VSIDS_partition());
    back = assignment;

    int Learned_count = 0, Decide_count = 0, Imp_count = 0;
    while(!all_vars_assigned()) {
        MPI_Test(&request, &flag, MPI_STATUS_IGNORE);
        if (flag) {
            return stopSignal;
        }

        int variable = VSIDS_decide();
        Decide_count += 1;
        if(Decide_count != 1)
            assign(variable);
        auto conflict = two_watch_propogate(variable);

        while(conflict_int != -1) {
            VSIDS_conflict(conflict);
            VSIDS_decay();
            std::vector<int> Learned_c = Analyze_Conflict();
            add_learned_clause_to(Learned_c);
            Learned_count += 1;
            int jump_status, var;
            std::tie(jump_status, var) = Backjump(Imp_count);

            if (jump_status == -1)
                return -1;
            assignment.push_back(var);

            Restart();
            conflict = two_watch_propogate(var);
        }
    }
    return 1;
}



int SATSolverCDCLP::bcp(int literal){
    for(auto i = formula.size(); i--;){
        if(std::find(formula[i].begin(), formula[i].end(), literal) != formula[i].end())
            formula.erase(formula.begin() + i);
        if(std::find(formula[i].begin(), formula[i].end(), -literal) != formula[i].end()) {
            formula[i].erase(std::remove(formula[i].begin(), formula[i].end(), -literal), formula[i].end());
            if(formula[i].empty())
                return -1;
        }
    }
    return 0;
}

int SATSolverCDCLP::Unit_Propagation(){
    int flag = 1;
    int de = 0;
    while(flag != 0) {
        flag = 0;
        for(std::vector<int> x: formula) {
            if(x.size() == 1) {
                int unit = x[0];
                de = bcp(unit);
                assignment.push_back(unit);
                flag = 1;
            }
            if(de == -1)
                return -1;
            if(formula.empty())
                return 0;
        }
    }
    return 1;
}


void SATSolverCDCLP::VSIDS_init() {
    for(int x=-numl;x<=numl;x++)
        counter[x] = 0.;

    for(auto & i : formula){
        for(int j : i){
            counter[j]++;
        }
    }
}

void SATSolverCDCLP::VSIDS_conflict(const std::vector<int>& conflictClause) {
    for(int literal: conflictClause){
        counter[literal]++;
    }
}

void SATSolverCDCLP::VSIDS_decay() {
    for(int x=-numl; x<=numl;x++){
        counter[x] = counter[x] * 0.95;
    }
}

int SATSolverCDCLP::VSIDS_decide() {
    double max = 0;
    int var = 0;
    for(int x=-numl; x<=numl;x++){
        if(counter[x] >= max &&
        std::find(assignment.begin(), assignment.end(), -x) == assignment.end()
        && std::find(assignment.begin(), assignment.end(), x) == assignment.end()){
            max = counter[x];
            var = x;
        }
    }
    return var;
}

int SATSolverCDCLP::VSIDS_partition() {
    std::vector<int> validIndices;

    for (int i=-numl; i<=numl;i++) {
        if (std::find(assignment.begin(), assignment.end(), -i) == assignment.end()
            && std::find(assignment.begin(), assignment.end(), i) == assignment.end()) {
            validIndices.push_back(i);
        }
    }

    std::sort(validIndices.begin(), validIndices.end(), [&](int a, int b) {
        return counter[a] > counter[b];
    });

    return validIndices[(std::min(world_rank, (int)validIndices.size()))- 1]; // nth largest means 1-based index
}

void SATSolverCDCLP::assign(int variable){
    decision.push_back(assignment.size());
    assignment.push_back(variable);
}

bool SATSolverCDCLP::all_vars_assigned(){
    return assignment.size() >= numl;
}

std::vector<int> SATSolverCDCLP::Analyze_Conflict(){
    std::vector<int> learn = std::vector<int>();
    for(auto x: decision){
            learn.push_back(-assignment[x]);
    }
    return learn;
}

void SATSolverCDCLP::create_watchList(){
    int A, B;
    for(int i = -numl; i<=numl;i++){
        literal_watch[i] = std::vector<int>();
    }
    for(int i = 0; i<formula.size();i++) {
        std::vector<int> newc = std::vector<int>();
        int first = 0;
        for(int j = 0; j<formula[i].size();j++){
            if(std::find(assignment.begin(), assignment.end(), formula[i][j]) == assignment.end() && first == 0){
                A = formula[i][j];
                first = 1;
                continue;
            }
            if(std::find(assignment.begin(), assignment.end(), formula[i][j]) == assignment.end() && first == 1){
                B = formula[i][j];
                break;
            }
        }
        newc.push_back(A);
        newc.push_back(B);
        clauses_literal_watched.push_back(newc);
        literal_watch[A].push_back(i);
        literal_watch[B].push_back(i);
    }
}

int SATSolverCDCLP::generateLuby(){
    int tofill = lubySequence.size()+1;
    if(isPowerOfTwo(tofill+1)){
        lubySequence.push_back(luby_mult);
        luby_mult *= 2;
        luby_minu = tofill;
    }
    else {
        lubySequence.push_back(lubySequence[tofill - luby_minu - 1]);
    }
    return lubySequence[tofill-1];
}

bool SATSolverCDCLP::isPowerOfTwo(int n){
    return (n && !(n & (n - 1)));
}

void SATSolverCDCLP::reset_luby(){
    lubySequence = std::vector<long>();
    luby_mult = 1;
    luby_minu = 0;
}

void SATSolverCDCLP::Restart() {
    conflict_before_restart +=1;
    if(conflict_before_restart >= conflict_limit){
        conflict_before_restart = 0;
        conflict_limit = luby_base * generateLuby();

        assignment = back;
        decision = std::vector<int>();
    }
}


std::vector<int> SATSolverCDCLP::two_watch_propogate(int variable) {
    conflict_int = 0;
    std::vector<int> prop_list = std::vector<int>(1, variable);
    while(!prop_list.empty()) {
        variable = prop_list.back();
        prop_list.pop_back();
        for(auto riter = literal_watch[-variable].rbegin(); riter != literal_watch[-variable].rend(); ++riter){
            auto affected_claus_num = *riter;
            if(affected_claus_num>=formula.size())
                return {};
            std::vector<int> affected_claus = formula[affected_claus_num];
            int A = clauses_literal_watched[affected_claus_num][0];
            int B = clauses_literal_watched[affected_claus_num][1];
            int A_prev = A;
            int B_prev = B;
            int status, unit;
            auto tmp1 = check_status(affected_claus, A, B);;
            std::tie(status, A) = std::get<0>(tmp1);
            std::tie(B, unit) = std::get<1>(tmp1);
            if(status == 2) {
                prop_list.push_back(unit);
                assignment.push_back(unit);
            }
            else if(status == 3)
                return affected_claus;
            literal_watch[A_prev].erase(std::remove(literal_watch[A_prev].begin(), literal_watch[A_prev].end(), affected_claus_num), literal_watch[A_prev].end());
            literal_watch[B_prev].erase(std::remove(literal_watch[B_prev].begin(), literal_watch[B_prev].end(), affected_claus_num), literal_watch[B_prev].end());
            clauses_literal_watched[affected_claus_num][0] = A;
            clauses_literal_watched[affected_claus_num][1] = B;
            literal_watch[A].push_back(affected_claus_num);
            literal_watch[B].push_back(affected_claus_num);
        }
    }
    conflict_int = -1;
    return {};
}

std::tuple<std::tuple<int, int>, std::tuple<int, int>> SATSolverCDCLP::check_status(const std::vector<int>& clause,int A,int B) {
    int unit = 0;
    if (std::find(assignment.begin(), assignment.end(), A) != assignment.end() ||
        std::find(assignment.begin(), assignment.end(), B) != assignment.end()) {
        return {{1, A}, {B, unit}};
    }
    auto sym = std::vector<int>();
    for (int literal: clause) {
        if (std::find(assignment.begin(), assignment.end(), -literal) == assignment.end())
            sym.push_back(literal);
        if (std::find(assignment.begin(), assignment.end(), literal) != assignment.end()){
            if (std::find(assignment.begin(), assignment.end(), -A) == assignment.end())
                return {{1, A}, {literal, unit}};
            return {{1, literal}, {B, unit}};
        }
    }
    if (sym.size() == 1)
        return {{2, A}, {B, sym[0]}};
    if (sym.empty())
        return {{3, A}, {B, unit}};
    return {{4, sym[0]}, {sym[1], unit}};
}

std::pair<int,int> SATSolverCDCLP::Backjump(int& Imp_count) {
    Imp_count = Imp_count + assignment.size() - decision.size();
    if(decision.empty())
        return {-1, -1};
    int dec_level = decision.back();
    decision.pop_back();
    int literal = assignment[dec_level];
    assignment.erase(assignment.begin()+dec_level, assignment.end());
    return {0, -literal};
}

int SATSolverCDCLP::add_learned_clause_to(std::vector<int> Learned_c) {
    if(Learned_c.empty())
        return -1;
    if(Learned_c.size() == 1) {
        assignment.push_back(Learned_c[0]);
        return 1;
    }
    formula.push_back(Learned_c);
    int i = formula.size() - 1;
    std::vector<int> newc = std::vector<int>(2);
    newc.push_back(Learned_c[0]);
    newc.push_back(Learned_c[1]);
    clauses_literal_watched.push_back(newc);
    literal_watch[Learned_c[0]].push_back(i);
    literal_watch[Learned_c[1]].push_back(i);
    return 0;
}

