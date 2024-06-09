#include<math.h>
#include<string.h>

int BF_Procedure(int *formula, int numc, int numl);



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
	
	//create array for true and false combinations
	int binnum[numl];
	int max = pow(2, numl);
	
	//check every binary number from 0 to max - 1, if it satisfies the formula
	for(int i = 0, k, num, satcheck; i < max; i++){
		//calculate binary code for number
		memset(binnum, 0, numl * sizeof(int));
		num = i;
		k = 0;
		while(num > 0){
			if((num % 2) == 1)
				binnum[k] = 1;
			k++;
			num /= 2;
		}
		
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
	}
	
	return 0;
}
