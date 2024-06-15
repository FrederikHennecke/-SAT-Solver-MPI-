//
// Created by Frederik on 19.05.2024.
//

#include "DPLL.h"

void SATSolverDPLL::initialize(std::istream &in) {
    while (!in.eof()) {
        std::string s;
        in >> s;
        if (s == "cnf")
            break;
    }


    formula = std::vector<std::vector<int>>(numc);
    int num;
    for(int c = 0; c < numc; c++){
        formula[c] = std::vector<int>(numl, 0);
        for(int l = 0; l < numl; l++){
            in >> num;
            formula[c][l] = num;
            if(num==0)
                break;
        }
    }
    formula[formula.size()-1].push_back(0);
    res_list = std::vector<int>(numc, 0);
    assignment = std::vector<int>(numl, 0);

}

bool SATSolverDPLL::solve() {
    return DPLL_Procedure();
}


/*
 *SAT-solver using the Davis-Putnam-Logemann-Loveland-algorithm (DPLL)
 *sequential
 *formula is pointer to formula-array
 *res_list is the list of results for each clause (1 = clause is true, -1 = clause is false, 0 = undetermined
 *assignment is the assignment of true and false of literals (1 = true, -1 = false, 0 = undetermined)
 *numc is number of clauses and numl is number of literals (dimensions of array)
 *return 1 if satisfiable, 0 if not
 */
int SATSolverDPLL::DPLL_Procedure(){

    Unit_Propagation();

    Pure_Lit_Elim();

    //stopping condition
    //check if all clauses are satisfied
    if(Sat_Check())
        return 1;
    //check if a clause is not satisfiable with current assignment
    if(Contains(res_list, -1))
        return 0;

    //DPLL procedure
    //check which variable has to be assigned next
    int pos = 0;
    for(int i = 0; i < assignment.size(); i++){
        if(assignment[i])
            pos++;
    }
    //set variable to true
    assignment[pos] = 1;
    for(int c = 0; c < res_list.size(); c++){
        if(!res_list[c])
            res_list[c] = Clause_Check(formula[c]);
    }

    if(DPLL_Procedure())
        return 1;
    //set variable to false and reset back variables to undetermined
    for(int i = pos + 1; i < assignment.size(); i++)
        assignment[i] = 0;
    assignment[pos] = -1;
    for(int c = 0; c < res_list.size(); c++){
        res_list[c] = Clause_Check(formula[c]);
    }

    return DPLL_Procedure();
}



/*
 checks if all results of satisfiability tests of all clauses are true
 res_list is array of results of satisfiability tests of each clause
 numc is number if clauses
 returns 1 if all clauses are true, else 0
 */
int SATSolverDPLL::Sat_Check(){
    for(int i = 0; i < res_list.size(); i++){
        if(res_list[i] != 1)
            return 0;
    }
    return 1;
}



/*
 *checks, if array (formula or clause) of length len contains int i
 *returns 1 if array contains i, else 0
 */
int SATSolverDPLL::Contains(std::vector<int>& array, int i){
    for(int j = 0; j < array.size(); j++){
        if(array[j] == i){
            return 1;
        }

    }
    return 0;
}



/*
 *checks, if clause is satisfiable or not
 *clause is pointer to clause-array, assignment is the assignment of the literals, numl is number of literals of formula
 *returns 1 if clause is satisfied, -1 if clause is false, 0 is not conclusive yet
 */
int SATSolverDPLL::Clause_Check(std::vector<int>& clause){
    //check, if clause is true
    for(int i = 0; i < numl; i++){
        if((assignment[i] == 1 && Contains(clause, i + 1)) || (assignment[i] == -1 && Contains(clause, (i + 1) * -1)))
            return 1;
    }
    //check, if clause is false
    int count = 0, len = 0;
    for(int i = 0; clause[i] != 0; i++)
        len++;

    for(int i = 0; i < clause.size(); i++){
        if((assignment[i] == 1 && Contains(clause, (i + 1) * -1)) || (assignment[i] == -1 && Contains(clause, (i + 1))))
            count++;
    }
    if(count == len)
        return -1;

    return 0;
}



/*
 *checks for unit-clauses, if found, sets variable to true/false and propagates
 *formula is pointer to formula-arrray
 *res_list is pointer to array, which is used to track satisfiability of each clause
 *assignment is pointer to array of current assignment of variables
 *numc is number of clauses
 *numl is number of literals
 */
void SATSolverDPLL::Unit_Propagation(){

    for(int c = 0, lit, clause_len, pos; c < numc; c++){
        if(!res_list[c]){
            //check for unit clause
            clause_len = 0;
            for(int l = 0; l < formula[c].size() && formula[c][l] != 0; l++){
                pos = formula[c][l];
                if(pos > 0)
                    pos--;
                if(pos < 0){
                    pos *= -1;
                    pos--;
                }
                if(assignment[pos] == 0){
                    clause_len++;
                    lit = formula[c][l];
                }

            }
            //if unit clause is found, set it to true/false
            if(clause_len == 1){
                if(lit > 0)
                    assignment[pos] = 1;
                if(lit < 0)
                    assignment[pos] = -1;
                //check, if new assignment sets clauses to true/false
                for(int i = 0; i < formula.size(); i++){
                    if(res_list[i])
                        res_list[i] = Clause_Check(formula[i]);
                }
            }
        }
    }
}



/*
 *checks for pure literals, sets it to true/false and propagates
 *formula is pointer to formula-arrray
 *res_list is pointer to array, which is used to track satisfiability of each clause
 *assignment is pointer to array of current assignment of variables
 *numc is number of clauses
 *numl is number of literals
 */
void SATSolverDPLL::Pure_Lit_Elim(){

    for(int l = 1, pos_check, neg_check; l <= numl; l++){
        //check for pure literal
        if(!assignment[l - 1]){
            pos_check = 0;
            neg_check = 0;
            for(int c = 0; c < formula.size(); c++){
                if(!res_list[c] && Contains(formula[c], l))
                    pos_check = 1;
                if(!res_list[c] && Contains(formula[c], l * -1))
                    neg_check = 1;
                if(pos_check && neg_check)
                    break;
            }
            //set it to true, if pure literal is positive or to false, if it is negative
            if(pos_check && !neg_check)
                assignment[l - 1] = 1;

            if(!pos_check && neg_check)
                assignment[l - 1] = -1;

            //check, which clauses become true with new assignment
            if(assignment[l - 1]){
                for(int c = 0; c < formula.size(); c++){
                    if(!res_list[c])
                        res_list[c] = Clause_Check(formula[c]);
                }
            }
        }
    }
}