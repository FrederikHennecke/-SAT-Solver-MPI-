#include<string.h>

int BF_Procedure(int *formula, int numc, int numl);
int Is_Max(int *binnum, int numl);


/*
 *Author: Pascal Brockmann
 *Date: 09.06.2024
 *initiator-function for a SAT-solver bruteforce algorithm
 *initiates the brute-force-procedure 
 *formula is pointer to formula-array
 *numc is number of clauses, numl is number of literals (dimensions of array)
 *return 1 if satisfiable, 0 if not
 */
int SequBF(int *formula, int numc, int numl){
	return BF_Procedure(formula, numc, numl);
}



/*
 *SAT-solver using bruteforce algorithm
 *sequential
 *formula is pointer to formula-array
 *numc is number of clauses and numl is number of literals (dimensions of array)
 *return 1 if satisfiable, 0 if not
 */
int BF_Procedure(int *formula, int numc, int numl){
	
	//create array for assignment of variables and set all of them to false
	int binnum[numl];
	memset(binnum, 0, numl * sizeof(int));
	
	//check every binary number from 0 to 2^numl - 1, if it satisfies the formula
	for(int control = 1, satcheck; control;){
		
		//check, if binnum is at max
		if(Is_Max(&binnum[0], numl))
			control = 0;
		
		//check for binary number in binnum, if it satisfies formula
		satcheck = 0;
		for(int c = 0; c < numc; c++){
			for(int l = 0; l < numl; l++){
				if((*(formula + c * numl + l) > 0 && binnum[l] == 1) || (*(formula + c * numl + l) < 0 && binnum[l] == 0)){
					satcheck++;
					break;
				}
			}
		}
		if(satcheck == numc)
			return 1;
			
		//increase binnum by 1
		for(int i = 0; control && i < numl; i++){
			if(binnum[i] == 0){
				binnum[i] = 1;
				break;
			}
			if(binnum[i] == 1)
				binnum[i] = 0;
		}
	}
	
	return 0;
}



/*
 *Checks if binary number in binnum is at its maximum
 *binnum array used to store a binary number
 *len is length of array
 */
int Is_Max(int *binnum, int len){	

	for(int i = 0; i < len; i++){
		if(*(binnum + i) == 0)
			return 0;
	}
	return 1;
}
