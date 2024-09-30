#include "pDP.h"

/**
 * Initializes the SAT solver with a CNF (Conjunctive Normal Form) formula from an input stream.
 * @param in Input stream containing the CNF formula in DIMACS format. The stream is expected
 *           to contain a header line with the keyword "cnf" followed by the number of literals
 *           and clauses, and then the clauses themselves.
 */
void SATSolverDPP::initialize(std::istream &in) {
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
    int num;
    for(int c = 0; c < numc; c++){
        formula[c] = std::vector<int>();
        for(int l = 0; l < numl; l++){
            in >> num;
            if(num==0)
                break;
            formula[c].push_back(num);
        }
    }
    formula[formula.size()-1].push_back(0);
    res_list = std::vector<int>(numc, 0);
    assignment = std::vector<int>(numl, 0);

    // Nonblocking receive
    MPI_Irecv(&received_message, 1, MPI_INT, MPI_ANY_SOURCE, 0, MPI_COMM_WORLD, &request);
}

/**
 * Solver using the DP algorithm
 * @return if its true or false
 */
int SATSolverDPP::DP_Procedure(){

    MPI_Test(&request, &message_received, MPI_STATUS_IGNORE);
    if (message_received) {
        return received_message;
    }

    Unit_Propagation();

    Eliminate_Not_CNF();

    Pure_Lit_Elim();

    //stopping conditions
    if(formula.empty())
        return 1;
    for(unsigned long c = 0; c < formula.size(); c++){
        if(formula[c].empty())
            return 0;
    }

    //DP-Procedure

    int choosen_clause = std::min((int)formula.size()-1, world_rank);
    int lit = formula[choosen_clause][0];

    unsigned long original_size = formula.size();
    //add new clauses
    for(unsigned long c = 0; c < original_size; c++){
        if(Contains(formula[c], lit)){
            for(unsigned long k = 0; k < original_size; k++){
                if(Contains(formula[k], lit * -1)){
                    std::vector<int> v;
                    for(unsigned long l = 0; l < formula[c].size(); l++){
                        if(formula[c][l] != lit && formula[c][l] != lit * -1)
                            v.push_back(formula[c][l]);
                    }
                    for(unsigned long l = 0; l < formula[k].size(); l++){
                        if(formula[k][l] != lit && formula[k][l] != lit * -1 && !Contains(v, formula[k][l]))
                            v.push_back(formula[k][l]);
                    }
                    formula.push_back(v);
                }
            }
        }
    }
    //delete old clauses
    for(unsigned long c = 0; c < original_size; c++){
        if(Contains(formula[c], lit) || Contains(formula[c], lit * -1)){
            formula.erase(formula.begin() + c);
            original_size--;
            c--;
        }
    }

    return DP_Procedure();
}

/**
 * checks for unit clauses and eliminates occurences of unit clause
 */
void SATSolverDPP::Unit_Propagation(){

    int lit;
    for(unsigned long c = 0; c < formula.size(); c++){
        lit = 0;
        if(formula[c].size() == 1){
            lit = formula[c][0];
        }
        for(unsigned long k = 0; k < formula.size() && lit; k++){
            if(Contains(formula[k], lit)){
                formula.erase(formula.begin() + k);
                c--;
                k--;
            }
            else if(Contains(formula[k], lit * -1)){
                for(unsigned long l = 0; l < formula[k].size(); l++){
                    if(formula[k][l] == lit * -1){
                        formula[k].erase(formula[k].begin() + l);
                        break;
                    }
                }
            }
        }
    }
}

/**
 * eliminates clauses not in proper CNF
 */
void SATSolverDPP::Eliminate_Not_CNF(){

    for(unsigned long c = 0, control; c < formula.size(); c++){
        control = 0;
        for(unsigned long l = 0; !control && l < formula[c].size(); l++){
            for(unsigned long i = l + 1; i < formula[c].size(); i++){
                if(formula[c][l] == formula[c][i] * -1){
                    formula.erase(formula.begin() + c);
                    control = 1;
                    c--;
                    break;
                }
            }
        }
    }
    return;
}

/**
 * eliminates pure literals
 */
void SATSolverDPP::Pure_Lit_Elim(){

    for(int l = 0, pos_check, neg_check; l < numl; l++){
        pos_check = 0;
        neg_check = 0;
        for(unsigned long c = 0; c < formula.size(); c++){
            if(Contains(formula[c], l + 1))
                pos_check = 1;
            if(Contains(formula[c], (l + 1) * -1))
                neg_check = 1;
            if(neg_check && pos_check)
                break;
        }
        if((pos_check && !neg_check) || (!pos_check && neg_check)){
            for(unsigned long c = 0; c < formula.size(); c++){
                if(Contains(formula[c], l + 1) || Contains(formula[c], (l + 1) * -1)){
                    formula.erase(formula.begin() + c);
                    c--;
                }
            }
        }
    }
}

/**
 * checks, if vector contains integer
 * @param v vector, i integer
 * @return true, if i is in v, else false
 */
int SATSolverDPP::Contains(std::vector<int>& v, int i){
    for(unsigned long j = 0; j < v.size(); j++){
        if(v[j] == i)
            return 1;
    }
    return 0;
}

/**
 * starts the DPLL procedure and syncronizes solutions
 * @return if its true or false
 */
bool SATSolverDPP::solve() {
    int tmp = DP_Procedure();
    for(int i = 0; i < world_size && tmp; i++) {
        if(i != world_rank) {
            // Sending stop signal to all the other processes
            MPI_Isend(&tmp, 1, MPI_INT, i, 0, MPI_COMM_WORLD, &recv_request);
        }
    }
    MPI_Barrier(MPI_COMM_WORLD);
	// synchronize solutions
    int global_sum = 0;
    MPI_Reduce(&tmp, &global_sum, 1, MPI_INT, MPI_SUM, 0, MPI_COMM_WORLD);

    return (bool) global_sum;
}

