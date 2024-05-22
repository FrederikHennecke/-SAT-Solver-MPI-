#include<stdio.h>
#include<ctype.h>
#include<stdlib.h>
#include<string.h>
#include"algorithms.h"

/*
 *Author: Pascal Brockmann
 *Date: 22.05.2024
 *read number of clauses, number of literals and formula from document in DIMACS-format
 *use chosen algorithm to test formula for satisfiability
 */
int main(int argc, char* argv[]){

	char fline[64];
	int numl, numc, i = 0;
	FILE *fp = fopen("DIMACS", "r");
	if(fp == NULL){
		printf("Could not open file\n");
		fclose(fp);
		return -1;
	}
	
	
	//ignore commentary lines
	do{
		fgets(fline, 64, fp);
	}while(fline[0] != 'p');
	
	
	//read number of literals and clauses
	while(!isdigit(fline[i]))
		i++;
	numl = atoi((fline + i));

	while(isdigit(fline[i]))
		i++;
	numc = atoi((fline + i + 1));
	
	
	//create and fill formula-array for Davis-Putnam-algorithm
	//gerade auskommentiert, damit sich die beiden Algorithmen zur Array-Erstellung nicht in die Quere kommen!
	/*int formula[numc * 2][numl * 2];
	memset(formula, 0, 2 * numc * 2 * numl * sizeof(int));
	for(int c = 0; c < numc; c++){
		fgets(fline, 64, fp);
		i = 0;
		for(int l = 0; l < numl; l++){
			if((formula[c][l] = atoi((fline + i))) == 0 && l < numl){
				for(int n = l; n < numl; n++){
					formula[c][n] = 0;
				}
				l = numl;
			}
			while(!isspace(fline[i]))
				i++;
			i++;
		}
	}*/
	
	
	//create and fill formula-array for bruteforce algorithm
	int formula[numc][numl];
	int num;
	memset(formula, 0, numc * numl * sizeof(int));
	for(int c = 0; c < numc; c++){
		fgets(fline, 64, fp);
		i = 0;
		while(((num = atoi(fline + i)) != 0)){
			if(num > 0)
				formula[c][num - 1] = num;
			if(num < 0)
				formula[c][num * -1 - 1] = num;
			while(!isspace(fline[i]))
				i++;
			i++;
		}
	}
	
	
	fclose(fp);
	return 0;
}
