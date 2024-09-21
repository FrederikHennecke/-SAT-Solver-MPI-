//
// Created by Frederik on 15.06.2024.
//

#include <stdexcept>
#include "pBrute.h"
#include <algorithm>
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
    MPI_Comm_size(MPI_COMM_WORLD, &world_size);
    MPI_Comm_rank(MPI_COMM_WORLD, &world_rank);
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

    MPI_Irecv(&stopSignal, 1, MPI_INT, MPI_ANY_SOURCE, 0, MPI_COMM_WORLD, &request);
}

bool SATSolverBruteP::solve() {
    bool tmp = procedure();
    for(int i = 0; i < world_size && tmp; i++) {
        if(i != world_rank) {
            // Sending stop signal to all the other processes
            MPI_Isend(&tmp, 1, MPI_INT, i, 0, MPI_COMM_WORLD, &recv_request);
        }
    }
	MPI_Barrier(MPI_COMM_WORLD);
	// synchronize solutions
    int global_sum = 0;
    MPI_Reduce(&tmp, &global_sum, 1, MPI_INT, MPI_SUM, 0, MPI_COMM_WORLD);

    return (bool) global_sum;
}

/*
 *SAT-solver using bruteforce algorithm
 *sequential
 *formula is pointer to formula-array
 *numc is number of clauses and numl is number of literals (dimensions of array)
 *return 1 if satisfiable, 0 if not
 */
bool SATSolverBruteP::procedure() {
    //create array for assignment of variables and set all of them to false
    std::vector<bool> binnum = std::vector<bool>(numl, false);
    
    //check every binary number from 0 to 2^numl - 1, if it satisfies the formula
    unsigned long long n = pow(2, numl); // 65536
    unsigned long long partition = n/world_size; // 16384

    bool solution_found = false; // Shared among threads
    
    unsigned long long tmp = world_rank*partition; // 0, 16384, 32768, 49152
    for(int i = 0;tmp!=0; i++){
        bool b = tmp&1;
        tmp = tmp >> 1;
        binnum[i] = b;
    }

    #pragma omp parallel shared(solution_found)
    {
        // Each thread will have its own local copy of the binary number array
        std::vector<bool> binnum(numl, false);
        unsigned long long local_control;
        unsigned long long start_control = world_rank * partition; // Start of the partition
        unsigned long long end_control = start_control + partition; // End of the partition


        // Distribute workload among threads using OpenMP
        #pragma omp for schedule(static) nowait
        for (local_control = start_control; local_control <= end_control; local_control++) {
            if (solution_found) {
                // If a solution is found by any thread, exit the loop early
                continue;
            }

            // Check for stop signal from MPI
            MPI_Test(&request, &flag, MPI_STATUS_IGNORE);
            if (flag) {
                #pragma omp atomic write
                solution_found = true; // Signal all threads to stop
                continue;
            }

            // Convert local_control (binary number) to binnum array
            unsigned long long tmp = local_control;
            for (int i = 0; tmp != 0 && i < numl; i++) {
                binnum[i] = tmp & 1;
                tmp = tmp >> 1;
            }

            // Check if the current binary assignment satisfies the formula
            if (mpi(binnum)) {
                #pragma omp critical
                {
                    // Mark solution as found (thread-safe)
                    solution_found = true;
                }
                continue;
            }
        }
    }
    return solution_found;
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
