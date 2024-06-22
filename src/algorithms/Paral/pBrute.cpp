//
// Created by Frederik on 15.06.2024.
//

#include <stdexcept>
#include "pBrute.h"
/*
 *Author: Pascal Brockmann
 *Date: 09.06.2024
 *initiator-function for a SAT-solver bruteforce algorithm
 *initiates the brute-force-procedure
 *formula is pointer to formula-array
 *numc is number of clauses, numl is number of literals (dimensions of array)
 *return 1 if satisfiable, 0 if not
 */
void SATSolverBruteP::initialize(std::istream &in) {
    while (!in.eof()) {
        std::string s;
        in >> s;
        if (s == "cnf")
            break;
    }
    in >> numl;
    in >> numc;

    if(numl > 64){
        throw std::invalid_argument("input numl is too big");
    }

    int num;
    formula = std::vector<std::vector<int>>(numc);
    for(int c = 0; c < numc; c++){
        formula[c] = std::vector<int>(numl);
        while (true){
            in >> num;
            if(num==0)
                break;
            if(num > 0)
                formula[c][num - 1] = num;
            if(num < 0)
                formula[c][num * -1 - 1] = num;
        }
    }


    MPI_Comm_size(MPI_COMM_WORLD, &world_size);
    MPI_Comm_rank(MPI_COMM_WORLD, &world_rank);
    MPI_Win_allocate_shared(sizeof(bool), sizeof(bool), MPI_INFO_NULL, MPI_COMM_WORLD, &isfinished, &win);

    *isfinished = false;
}

/*
 *SAT-solver using bruteforce algorithm
 *sequential
 *formula is pointer to formula-array
 *numc is number of clauses and numl is number of literals (dimensions of array)
 *return 1 if satisfiable, 0 if not
 */
bool SATSolverBruteP::solve() {
    //create array for assignment of variables and set all of them to false
    std::vector<std::vector<bool>> binnum2(world_size);
    
    //check every binary number from 0 to 2^numl - 1, if it satisfies the formula
    unsigned long long n = pow(2, numl);
    unsigned long long partition = n/world_size;

    for(int i=0; i< world_size; i++){
        binnum2[i] = std::vector<bool>(numl, false);
        unsigned long long tmp = world_rank*partition;
        for(;tmp!=0;){
            bool b = tmp&1;
            tmp = tmp >> 1;
            binnum2[i].push_back(b);
        }
    }




    for(unsigned long long control = world_rank*partition; control <= world_rank*partition+partition; control++){
        if(mpi(binnum2[world_rank])){
            *isfinished = true;
            break;
        }
        if(*isfinished)
            break;

    //increase binnum by 1
        for(int i = 0; control && i < numl; i++){
            if(binnum2[world_rank][i] == 0){
                binnum2[world_rank][i] = true;
                break;
            }
            if(binnum2[world_rank][i] == 1)
                binnum2[world_rank][i] = false;
        }



    }
    MPI_Barrier(MPI_COMM_WORLD);

    return *isfinished;
}

/*
 *Checks if binary number in binnum is at its maximum
 *binnum array used to store a binary number
 *len is length of array
 */
int SATSolverBruteP::Is_Max(const std::vector<bool>& binnum, int len) {
    for(int i = 0; i < len; i++){
        if(binnum[i] == 0)
            return 0;
    }
    return 1;
}

bool SATSolverBruteP::mpi(std::vector<bool> binnum){
    int control = 1;
    int satcheck = 0;
        //check, if binnum is at max
        if(Is_Max(binnum, numl))
            control = 0;

        //check for binary number in binnum, if it satisfies formula
        for(int c = 0; c < numc; c++){
            for(int l = 0; l < numl; l++){
                if((formula[c][l] > 0 && binnum[l] == 1) || (formula[c][l] < 0 && binnum[l] == 0)){
                    satcheck++;
                    break;
                }
            }
        }
        if(satcheck == numc){
            return true;
        }            
        return false;
}
