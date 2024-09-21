//
// Created by Frederik on 09.06.2024.
//

#include "DP.h"

void SATSolverDP::initialize(std::istream &in) {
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
}




/*
 *SAT-solver using the Davis-Putnam-algorithm
 *sequential
 *formula is vector of vectors containing the clauses of formula
 *numl is number of variables of formula
 *return 1 if satisfiable, 0 if not
 */
int SATSolverDP::DP_Procedure(){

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
    int lit = formula[0][0];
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



/*
 *checks for unit-clauses, if found, sets variable to true/false and propagates
 *formula is vector of vectors containing the clauses of formula
 */
void SATSolverDP::Unit_Propagation(){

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



/*eliminates each clause not in CNF
 *formula is vector of vectors containing the clauses of formula
 */
void SATSolverDP::Eliminate_Not_CNF(){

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



/*
 *checks for pure literals and remove all clauses containing it
 *formula is vector of vectors containing the clauses of formula
 *numl is number of variables of formula
 */
void SATSolverDP::Pure_Lit_Elim(){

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



/*
 *checks, if vector (clause) contains i
 *returns 1 if vector contains i, else 0
 */
int SATSolverDP::Contains(std::vector<int>& v, int i){
    for(unsigned long j = 0; j < v.size(); j++){
        if(v[j] == i)
            return 1;
    }
    return 0;
}


bool SATSolverDP::solve() {
    return DP_Procedure();
}

