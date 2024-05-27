//
// Created by Frederik on 27.05.2024.
//
#include <iostream>
#include "utils.h"

void readInput(CNF cnf, const std::string& filename) {
    char fline[64];
    int numl, numc, i = 0;
    // FILE *fp = fopen(R"(C:\Users\Frederik\Documents\Uni\PCHPC\SAT-Solver-MPI\test\data\input_1_1.txt)", "r");
    FILE *fp = fopen(filename.c_str(), "r");
    if(fp == nullptr){
        printf("Could not open file\n");
        fclose(fp);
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
            formula[c][l] = atoi(fline + i);
            while(!isspace(fline[i]))
                i++;
            i++;
        }
    }*/

    //create and fill formula-array for bruteforce algorithm
    int formula[numc][numl];
    int num;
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
    cnf.n = numc;
    cnf.m = numl;
    cnf.arr = *formula;
}
