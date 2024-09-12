//
// Created by Frederik on 09.06.2024.
//

#include "pDP.h"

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
    MPI_Irecv(&stopSignal, 1, MPI_INT, MPI_ANY_SOURCE, 0, MPI_COMM_WORLD, &request);
}




/*
 *SAT-solver using the Davis-Putnam-algorithm
 *sequential
 *formula is vector of vectors containing the clauses of formula
 *numl is number of variables of formula
 *return 1 if satisfiable, 0 if not
 */
int SATSolverDPP::DP_Procedure(){

    MPI_Test(&request, &flag, MPI_STATUS_IGNORE);
    if (flag) {
        return flag;
    }

    Unit_Propagation();

    Eliminate_Not_CNF();

    Pure_Lit_Elim();

    //stopping conditions
    if(formula.empty())
        return 1;
    for(unsigned long c = 0; c < formula.size(); c++){
        if(formula.at(c).empty())
            return 0;
    }

    //DP-Procedure

    int choosen_clause = std::min((int)formula.size()-1, world_rank);
    int lit = formula.at(choosen_clause).at(0);

    unsigned long original_size = formula.size();
    //add new clauses
    for(unsigned long c = 0; c < original_size; c++){
        if(Contains(formula.at(c), lit)){
            for(unsigned long k = 0; k < original_size; k++){
                if(Contains(formula.at(k), lit * -1)){
                    std::vector<int> v;
                    for(unsigned long l = 0; l < formula.at(c).size(); l++){
                        if(formula.at(c).at(l) != lit && formula.at(c).at(l) != lit * -1)
                            v.push_back(formula.at(c).at(l));
                    }
                    for(unsigned long l = 0; l < formula.at(k).size(); l++){
                        if(formula.at(k).at(l) != lit && formula.at(k).at(l) != lit * -1 && !Contains(v, formula.at(k).at(l)))
                            v.push_back(formula.at(k).at(l));
                    }
                    formula.push_back(v);
                }
            }
        }
    }
    //delete old clauses
    for(unsigned long c = 0; c < original_size; c++){
        if(Contains(formula.at(c), lit) || Contains(formula.at(c), lit * -1)){
            formula.erase(formula.begin() + c);
            original_size--;
            c--;
        }
    }

    return DP_Procedure();
}



/*
 *checks for unit-clauses, if found, sets variable to true/false and propagates
 *formula is vector of vectors containing the clauses of formula
 */
void SATSolverDPP::Unit_Propagation(){

    int lit;
    for(unsigned long c = 0; c < formula.size(); c++){
        lit = 0;
        if(formula.at(c).size() == 1){
            lit = formula.at(c).at(0);
        }
        for(unsigned long k = 0; k < formula.size() && lit; k++){
            if(Contains(formula.at(k), lit)){
                formula.erase(formula.begin() + k);
                c--;
                k--;
            }
            else if(Contains(formula.at(k), lit * -1)){
                for(unsigned long l = 0; l < formula.at(k).size(); l++){
                    if(formula.at(k).at(l) == lit * -1){
                        formula.at(k).erase(formula.at(k).begin() + l);
                        break;
                    }
                }
            }
        }
    }
}



/*eliminates each clause not in CNF
 *formula is vector of vectors containing the clauses of formula
 */
void SATSolverDPP::Eliminate_Not_CNF(){

    for(unsigned long c = 0, control; c < formula.size(); c++){
        control = 0;
        for(unsigned long l = 0; !control && l < formula.at(c).size(); l++){
            for(unsigned long i = l + 1; i < formula.at(c).size(); i++){
                if(formula.at(c).at(l) == formula.at(c).at(i) * -1){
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



/*
 *checks for pure literals and remove all clauses containing it
 *formula is vector of vectors containing the clauses of formula
 *numl is number of variables of formula
 */
void SATSolverDPP::Pure_Lit_Elim(){

    for(int l = 0, pos_check, neg_check; l < numl; l++){
        pos_check = 0;
        neg_check = 0;
        for(unsigned long c = 0; c < formula.size(); c++){
            if(Contains(formula.at(c), l + 1))
                pos_check = 1;
            if(Contains(formula.at(c), (l + 1) * -1))
                neg_check = 1;
            if(neg_check && pos_check)
                break;
        }
        if((pos_check && !neg_check) || (!pos_check && neg_check)){
            for(unsigned long c = 0; c < formula.size(); c++){
                if(Contains(formula.at(c), l + 1) || Contains(formula.at(c), (l + 1) * -1)){
                    formula.erase(formula.begin() + c);
                    c--;
                }
            }
        }
    }
}



/*
 *checks, if vector (clause) contains i
 *returns 1 if vector contains i, else 0
 */
int SATSolverDPP::Contains(std::vector<int>& v, int i){
    for(unsigned long j = 0; j < v.size(); j++){
        if(v.at(j) == i)
            return 1;
    }
    return 0;
}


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

