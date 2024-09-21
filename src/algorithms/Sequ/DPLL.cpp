#include "DPLL.h"

/**
 * Initializes the SAT solver with a CNF (Conjunctive Normal Form) formula from an input stream.
 * @param in Input stream containing the CNF formula in DIMACS format. The stream is expected
 *           to contain a header line with the keyword "cnf" followed by the number of literals
 *           and clauses, and then the clauses themselves.
 */
void SATSolverDPLL::initialize(std::istream &in) {
    while (!in.eof()) {
        std::string s;
        in >> s;
        if (s == "cnf")
            break;
    }

    in >> numl;
    in >> numc;

    _formula = std::vector<std::vector<short>>(numc);
    short num;
    for(int c = 0; c < numc; c++){
        _formula[c] = std::vector<short>();
        for(int l = 0; l < numl; l++){
            in >> num;
            if(num==0)
                break;
            _formula[c].push_back(num);
        }
    }
    _assignment = std::vector<short>(numl, 0);
}

/**
 * starts the DPLL procedure
 * @return if its true or false
 */
bool SATSolverDPLL::solve(){
    return (bool) DPLL_Procedure(_formula, _assignment);
}

/**
 * Solver using the DPLL algorithm
 * @param formula vector, assignment vector of variables
 * @return if its true or false
 */
int SATSolverDPLL::DPLL_Procedure(std::vector<std::vector<short>> formula, std::vector<short> assignment){

    Assignment_Check(formula, assignment);

    Unit_Propagation(formula, assignment);

    Pure_Lit_Elim(formula, assignment);

    //stopping condition
    if(formula.empty())
        return 1;
    for(unsigned long c = 0; c < formula.size(); c++){
        if(formula[c].empty())
            return 0;
    }

    //DPLL procedure
    //check which variable has to be assigned next
    int pos = 0;
    for(unsigned long i = 0; i < assignment.size(); i++){
        if(assignment[i])
            pos++;
        if(!assignment[i])
            break;
    }

    //set next variable to true and start next recursion-step
    assignment[pos] = 1;
    if(DPLL_Procedure(formula, assignment))
        return 1;

    //set next variable to false and start next recursion-step
    assignment[pos] = -1;
    return DPLL_Procedure(formula, assignment);
}

/**
 * eliminates clauses, which are true, and literals, which are false, with current assignment of variables
 * @param formula vector, assignment vector of variables
 */
void SATSolverDPLL::Assignment_Check(std::vector<std::vector<short>>& formula, std::vector<short> assignment){

    for(unsigned long l = 0; l < assignment.size(); l++){
        for(unsigned long c = 0; assignment[l] && c < formula.size(); c++){
            if((assignment[l] > 0 && Contains(formula[c], l + 1)) || (assignment[l] < 0 && Contains(formula[c], (l + 1) * -1))){
                formula.erase(formula.begin() + c);
                c--;
            }
            else if(assignment[l] > 0 && Contains(formula[c], (l + 1) * -1)){
                for(unsigned long i = 0; i < formula[c].size(); i++){
                    if(formula[c][i] == (short) (l + 1) * -1){
                        formula[c].erase(formula[c].begin() + i);
                        i--;
                    }
                }
            }
            else if(assignment[l] < 0 && Contains(formula[c], l + 1)){
                for(unsigned long i = 0; i < formula[c].size(); i++){
                    if(formula[c][i] == (short) l + 1){
                        formula[c].erase(formula[c].begin() + i);
                        i--;
                    }
                }
            }
        }
    }
    return;
}



/**
 * checks for unit clauses and eliminates occurences of unit clause
 * @param formula vector, assignment vector of variables
 */
void SATSolverDPLL::Unit_Propagation(std::vector<std::vector<short>>& formula, std::vector<short>& assignment){

    short lit;
    for(unsigned long c = 0; c < formula.size(); c++){
        //chedk for unit clause
        lit = 0;
        if(formula[c].size() == 1){
            lit = formula[c][0];
        }
        if(lit > 0)
            assignment[lit - 1] = 1;
        if(lit < 0)
            assignment[lit * -1 - 1] = -1;
        //if unit clause is found, set it to true/false
        if(lit){
            for(unsigned long k = 0; k < formula.size(); k++){
                if(Contains(formula[k], lit)){
                    formula.erase(formula.begin() + k);
                    c = -1;
                    k--;
                }
                else if(Contains(formula[k], lit * -1)){
                    for(unsigned long l = 0; l < formula[k].size(); l++){
                        if(formula[k][l] == lit * -1){
                            formula[k].erase(formula[k].begin() + l);
                            l--;
                        }
                    }
                }
            }
        }
    }
    return;
}



/**
 * eliminates clauses not in proper CNF
 * @param formula vector, assignment vector of variables
 */
void SATSolverDPLL::Pure_Lit_Elim(std::vector<std::vector<short>>& formula, std::vector<short>& assignment){

    short pos_check, neg_check, lit;
    for(unsigned long l = 0; l < assignment.size(); l++){
        if(!assignment[l]){
            pos_check = 0;
            neg_check = 0;
            lit = 0;
            for(unsigned long c = 0; c < formula.size(); c++){
                if(Contains(formula[c], l + 1))
                    pos_check = 1;
                if(Contains(formula[c], (l + 1) * -1))
                    neg_check = 1;
                if(pos_check && neg_check)
                    break;
            }
            if(pos_check && !neg_check){
                assignment[l] = 1;
                lit = l + 1;
            }
            if(!pos_check && neg_check){
                assignment[l] = -1;
                lit = (l + 1) * -1;
            }
            if(lit){
                for(unsigned long k = 0; k < formula.size(); k++){
                    if(Contains(formula[k], lit)){
                        formula.erase(formula.begin() + k);
                        k--;
                        l = -1;
                    }
                }
            }
        }
    }
    return;
}



/**
 * checks, if vector contains integer
 * @param vec vector, i integer
 * @return true, if i is in v, else false
 */
int SATSolverDPLL::Contains(std::vector<short> vec, short i){
    for(unsigned long j = 0; j < vec.size(); j++){
        if(vec[j] == i)
            return 1;
    }
    return 0;
}
