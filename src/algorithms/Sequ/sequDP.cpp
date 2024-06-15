#include<stdio.h>
#include<vector>

int Contains(std::vector<int>& v, int i);
int DP_Procedure(std::vector<std::vector<int>>& formula, int numl);
void Unit_Propagation(std::vector<std::vector<int>>& formula);
void Eliminate_Not_CNF(std::vector<std::vector<int>>& formula);
void Pure_Lit_Elim(std::vector<std::vector<int>>& formula, int numl);


/*
 *Author: Pascal Brockmann
 *Date: 22.05.2024
 *initiator-function for a SAT-solver using the Davis-Putnam-algorithm (DP)
 *creates vector of formula
 *formula is pointer to formula-array
 *numc is number of clauses, numl is number of literals (dimensions of array)
 *return 1 if satisfiable, 0 if not
 */
int SequDP(int *formula, int numc, int numl){

	//create vector of vectors which contains formula
	std::vector<std::vector<int>> vec;
	for(int c = 0; c < numc; c++){
		std::vector<int> v;
		for(int l = 0; l < numl; l++){
			if(*(formula + c * numl + l) != 0)
				v.push_back(*(formula + c * numl + l));
		}
		vec.push_back(v);
	}
	
	return DP_Procedure(vec, numl);
}



/*
 *SAT-solver using the Davis-Putnam-algorithm
 *sequential
 *formula is vector of vectors containing the clauses of formula
 *numl is number of variables of formula
 *return 1 if satisfiable, 0 if not
 */
int DP_Procedure(std::vector<std::vector<int>>& formula, int numl){

	Unit_Propagation(formula);

	Eliminate_Not_CNF(formula);
	
	Pure_Lit_Elim(formula, numl);
		
	//stopping conditions
	if(formula.empty())
		return 1;
	for(unsigned long c = 0; c < formula.size(); c++){
		if(formula.at(c).empty())
			return 0;
	}
	
	//DP-Procedure
	int lit = formula.at(0).at(0);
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
	
	return DP_Procedure(formula, numl);
}



/*
 *checks for unit-clauses, if found, sets variable to true/false and propagates
 *formula is vector of vectors containing the clauses of formula
 */
void Unit_Propagation(std::vector<std::vector<int>>& formula){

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
	return;
}



/*eliminates each clause not in CNF
 *formula is vector of vectors containing the clauses of formula
 */
void Eliminate_Not_CNF(std::vector<std::vector<int>>& formula){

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
void Pure_Lit_Elim(std::vector<std::vector<int>>& formula, int numl){
	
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
	return;
}



/*
 *checks, if vector (clause) contains i
 *returns 1 if vector contains i, else 0
 */
int Contains(std::vector<int>& v, int i){

	for(unsigned long j = 0; j < v.size(); j++){
		if(v.at(j) == i)
			return 1;
	}
	return 0;
}
