#include "pCDCL.h"

/**
 * Initializes the SAT solver with a CNF (Conjunctive Normal Form) formula from an input stream.
 * @param in Input stream containing the CNF formula in DIMACS format. The stream is expected
 *           to contain a header line with the keyword "cnf" followed by the number of literals
 *           and clauses, and then the clauses themselves.
 */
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
    MPI_Irecv(&received_message, 1, MPI_INT, MPI_ANY_SOURCE, 0, MPI_COMM_WORLD, &request);
}

/**
 * Solver
 * @return if its true or false
 */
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

/**
 * Main procedure for the CDCL (Conflict-Driven Clause Learning) SAT solver.
 * @return 0 if the problem is solved (SAT), -1 if a conflict results in UNSAT.
 */
int SATSolverCDCLP::Procedure(){
    if(Unit_Propagation()==-1){
        return -1;
    }

    VSIDS_initialize();
    create_watchList();

    assign(VSIDS_partition());
    start_assignments = assignment;

    int Learned_count = 0, Decide_count = 0, Imp_count = 0;
    while(!all_vars_assigned()) {
        MPI_Test(&request, &message_received, MPI_STATUS_IGNORE);
        if (message_received) {
            return received_message;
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

/**
 * Performs Boolean Constraint Propagation (BCP) for a given literal.
 * @param literal The literal to propagate.
 * @return 0 if propagation is successful, -1 if a conflict (empty clause) occurs.
 */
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

/**
 * Performs unit propagation on the current formula.
 * @return 1 if unit propagation is completed without conflicts, 0 if the formula is fully satisfied (SAT), -1 if a conflict occurs (UNSAT).
 */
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

/**
 * Initializes the VSIDS (Variable State Independent Decaying Sum) heuristic.
 */
void SATSolverCDCLP::VSIDS_initialize() {
    for(int x=-numl;x<=numl;x++)
        counter[x] = 0.;

    for(auto & i : formula){
        for(int j : i){
            counter[j]++;
        }
    }
}

/**
 * Updates the VSIDS counters after a conflict.
 * @param conflictClause The clause that caused the conflict.
 */
void SATSolverCDCLP::VSIDS_conflict(const std::vector<int>& conflictClause) {
    for(int literal: conflictClause){
        counter[literal]++;
    }
}

/**
 * Applies decay to the VSIDS counters.
 */
void SATSolverCDCLP::VSIDS_decay() {
    for(int x=-numl; x<=numl;x++){
        counter[x] = counter[x] * 0.95;
    }
}

/**
 * Selects the next variable to assign using the VSIDS heuristic.
 * @return The literal with the highest VSIDS score that hasn't been assigned yet.
 */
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

/**
 * Assigns a variable and records the decision level.
 * @param variable The variable to be assigned.
 */
void SATSolverCDCLP::assign(int variable){
    decision.push_back(assignment.size());
    assignment.push_back(variable);
}

/**
 * Checks if all variables have been assigned.
 * @return True if all variables are assigned, otherwise false.
 */
bool SATSolverCDCLP::all_vars_assigned(){
    return assignment.size() >= numl;
}

/**
 * Analyzes a conflict and generates a learned clause.
 * @return A vector of literals representing the learned clause.
 */
std::vector<int> SATSolverCDCLP::Analyze_Conflict(){
    std::vector<int> learn = std::vector<int>();
    for(auto x: decision){
            learn.push_back(-assignment[x]);
    }
    return learn;
}

/**
 * Creates a watch list for the clauses in the formula.
 */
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

/**
 * Generates the next value in the Luby sequence.
 * @return The next value in the Luby sequence.
 */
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

/**
 * Checks if a given number is a power of two.
 * @param n The integer to check.
 * @return True if n is a power of two, otherwise false.
 */
bool SATSolverCDCLP::isPowerOfTwo(int n){
    return (n && !(n & (n - 1)));
}

/**
 * Resets the Luby sequence and its parameters.
 */
void SATSolverCDCLP::reset_luby(){
    lubySequence = std::vector<long>();
    luby_mult = 1;
    luby_minu = 0;
}

/**
 * Manages the restart strategy for the CDCL solver.
 */
void SATSolverCDCLP::Restart() {
    conflict_before_restart +=1;
    if(conflict_before_restart >= conflict_limit){
        conflict_before_restart = 0;
        conflict_limit = luby_base * generateLuby();

        assignment = start_assignments;
        decision = std::vector<int>();
    }
}

/**
 * Propagates assignments using the two-watched literal scheme.
 * @param variable The variable whose assignment is to be propagated.
 * @return A vector representing the conflicting clause if a conflict is found; otherwise, an empty vector.
 */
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
            auto tmp1 = check_status(affected_claus, A, B);
            status = tmp1[0];
            A = tmp1[1];
            B = tmp1[2];
            unit = tmp1[3];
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

/**
 * Checks the status of a clause and its literals.
 * @param clause The clause to be evaluated.
 * @param A The first literal to check.
 * @param B The second literal to check.
 * @return An array containing the status (int) and the relevant literals.
 *         - Index 0: status code (1: satisfied, 2: unit clause, 3: conflict, 4: unresolved)
 *         - Index 1: first literal (A or unit)
 *         - Index 2: second literal (B or unit)
 *         - Index 3: unit literal (if applicable)
 */
std::array<int, 4> SATSolverCDCLP::check_status(const std::vector<int>& clause, int A, int B) {
    int unit = 0;
    if (std::find(assignment.begin(), assignment.end(), A) != assignment.end() ||
        std::find(assignment.begin(), assignment.end(), B) != assignment.end()) {
        return std::array<int,4> {1, A, B, unit};
    }
    auto sym = std::vector<int>();
    for (int literal: clause) {
        if (std::find(assignment.begin(), assignment.end(), -literal) == assignment.end())
            sym.push_back(literal);
        if (std::find(assignment.begin(), assignment.end(), literal) != assignment.end()){
            if (std::find(assignment.begin(), assignment.end(), -A) == assignment.end())
                return std::array<int,4>{1, A, literal, unit};
            return std::array<int,4>{1, literal, B, unit};
        }
    }
    if (sym.size() == 1)
        return std::array<int,4>{2, A, B, sym[0]};
    if (sym.empty())
        return std::array<int,4>{3, A, B, unit};
    return std::array<int,4>{4, sym[0], sym[1], unit};
}

/**
 * Performs backjumping in the CDCL algorithm.
 * @param Imp_count Reference to the implication count, which is updated during backjumping.
 * @return A pair containing:
 *         - The first element: 0 on success, -1 if no decision exists.
 *         - The second element: The negated literal to be considered for reassignment.
 */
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

/**
 * Adds a learned clause to the SAT solver.
 * @param Learned_c A reference to the vector containing the learned clause.
 * @return
 *         - -1 if the learned clause is empty.
 *         - 1 if the learned clause is a unit clause and has been assigned.
 *         - 0 if the learned clause has been successfully added to the formula.
 */
int SATSolverCDCLP::add_learned_clause_to(std::vector<int> &Learned_c) {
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

