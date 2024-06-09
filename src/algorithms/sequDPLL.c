#include<string.h>

int Sat_Check(int *res_list, int numc);
int Contains(int *array, int len, int i);
int Clause_Check(int *clause, int numl, int *assignment);
int DPLL_Procedure(int *formula, int *res_list, int *assignment, int numc, int numl);
void Unit_Propagation(int *formula, int *res_list, int *assignment, int numc, int numl);
void Pure_Lit_Elim(int *formula, int *res_list, int *assignment, int numc, int numl);



/*
 *Author: Pascal Brockmann
 *Date: 22.05.2024
 *initiator-function for a SAT-solver using the Davis-Putnam-Logemann-Loveland-algorithm (DPLL)
 *creates support arrays and initiates the DPLL-procedure 
 *formula is pointer to formula-array
 *numc is number of clauses, numl is number of literals (dimensions of array)
 *return 1 if satisfiable, 0 if not
 */
int SequDPLL(int *formula, int numc, int numl){
	//create support arrays
	int res_list[numc];
	int assignment[numl];
	memset(res_list, 0, numc * sizeof(int));
	memset(assignment, 0, numl * sizeof(int));
	
	//start DPLL-algorithm
	return DPLL_Procedure(formula, res_list, assignment, numc, numl);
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
int DPLL_Procedure(int *formula, int *res_list, int *assignment, int numc, int numl){
		
	Unit_Propagation(formula, res_list, assignment, numc, numl);
	
	Pure_Lit_Elim(formula, res_list, assignment, numc, numl);	
	
	//stopping condition
	//check if all clauses are satisfied
	if(Sat_Check(res_list ,numc))
		return 1;
	//check if a clause is not satisfiable with current assignment
	if(Contains(res_list, numc, -1))
		return 0;
	
	//DPLL procedure
	//check which variable has to be assigned next
	int pos = 0;
	for(int i = 0; i < numl; i++){
		if(*(assignment + i))
			pos++;
	}
	//set variable to true
	*(assignment + pos) = 1;
	for(int c = 0; c < numc; c++){
		if(!*(res_list + c))
			*(res_list + c) = Clause_Check((formula + c * numl), numl, assignment);
	}	
	
	if(DPLL_Procedure(formula, res_list, assignment, numc, numl))
		return 1;
	
	//set variable to false and reset back variables to undetermined
	for(int i = pos + 1; i < numl; i++)
		*(assignment + i) = 0;
	*(assignment + pos) = -1;
	for(int c = 0; c < numc; c++){
		*(res_list + c) = Clause_Check((formula + c * numl), numl, assignment);
	}
	
	return DPLL_Procedure(formula, res_list, assignment, numc, numl);
}



/*
 checks if all results of satisfiability tests of all clauses are true
 res_list is array of results of satisfiability tests of each clause
 numc is number if clauses
 returns 1 if all clauses are true, else 0
 */
int Sat_Check(int *res_list, int numc){
	for(int i = 0; i < numc; i++){
		if(*(res_list + i) != 1)
			return 0;
	}
	return 1;
}



/*
 *checks, if array (formula or clause) of length len contains int i
 *returns 1 if array contains i, else 0
 */
int Contains(int *array, int len, int i){
	for(int j = 0; j < len; j++){
		if(*(array + j) == i)
			return 1;
	}
	return 0;
}



/*
 *checks, if clause is satisfiable or not
 *clause is pointer to clause-array, assignment is the assignment of the literals, numl is number of literals of formula
 *returns 1 if clause is satisfied, -1 if clause is false, 0 is not conclusive yet
 */
int Clause_Check(int *clause, int numl, int *assignment){
	//check, if clause is true
	for(int i = 0; i < numl; i++){
		if((*(assignment + i) == 1 && Contains(clause, numl, i + 1)) || (*(assignment + i) == -1 && Contains(clause, numl, (i + 1) * -1)))
			return 1;		
	}
	
	//check, if clause is false
	int count = 0, len = 0;
	for(int i = 0; *(clause + i) != 0; i++)
		len++;
		
	for(int i = 0; i < numl; i++){
		if((*(assignment + i) == 1 && Contains(clause, numl, (i + 1) * -1)) || (*(assignment + i) == -1 && Contains(clause, numl, (i + 1))))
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
void Unit_Propagation(int *formula, int *res_list, int *assignment, int numc, int numl){

	for(int c = 0, lit, clause_len, pos; c < numc; c++){
		if(*(res_list) == 0){ 
			//check for unit clause
			clause_len = 0;
			for(int l = 0; l < numl && *(formula + c * numl + l) != 0; l++){
				pos = *(formula + c * numl + l);
				if(pos > 0)
					pos--;
				if(pos < 0){
					pos *= -1;
					pos--;
				}
				if(*(assignment + pos) == 0){
					clause_len++;
					lit = *(formula + c * numl + l);
				}
			
			}
			//if unit clause is found, set it to true/false
			if(clause_len == 1){
				if(lit > 0)
					*(assignment + pos) = 1;
				if(lit < 0)
					*(assignment + pos) = -1;
				//check, if new assignment sets clauses to true/false
				for(int i = 0; i < numc; i++){
					if(!*(res_list + i))
						*(res_list + i) = Clause_Check((formula + i * numl), numl, assignment);
				}
			}
		}
	}
	return;
}



/*
 *checks for pure literals, sets it to true/false and propagates
 *formula is pointer to formula-arrray
 *res_list is pointer to array, which is used to track satisfiability of each clause
 *assignment is pointer to array of current assignment of variables
 *numc is number of clauses
 *numl is number of literals
 */
void Pure_Lit_Elim(int *formula, int *res_list, int *assignment, int numc, int numl){
	
	for(int l = 1, pos_check, neg_check; l <= numl; l++){
		//check for pure literal
		if(!*(assignment + l - 1)){
			pos_check = 0;
			neg_check = 0;
			for(int c = 0; c < numc; c++){
				if(!*(res_list + c) && Contains((formula + c * numl), numl, l))
					pos_check = 1;
				if(!*(res_list + c) && Contains((formula + c * numl), numl, l * -1))
					neg_check = 1;
				if(pos_check && neg_check)
					break;
			}
			//set it to true, if pure literal is positive or to false, if it is negative
			if(pos_check && !neg_check)
				*(assignment + l - 1) = 1;
			
			if(!pos_check && neg_check)
				*(assignment + l - 1) = -1;
			
			//check, which clauses become true with new assignment
			if(*(assignment + l - 1)){
				for(int c = 0; c < numc; c++){
					if(!*(res_list + c))
						*(res_list + c) = Clause_Check((formula + c * numl), numl, assignment);
				}
			}
		}
	}
	return;
}

