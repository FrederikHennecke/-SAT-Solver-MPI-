#include <stdexcept>
#include "pBrute.h"
#include <algorithm>

/**
 * Initializes the SAT solver with a CNF (Conjunctive Normal Form) formula from an input stream.
 * @param in Input stream containing the CNF formula in DIMACS format. The stream is expected
 *           to contain a header line with the keyword "cnf" followed by the number of literals
 *           and clauses, and then the clauses themselves.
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

    MPI_Irecv(&received_message, 1, MPI_INT, MPI_ANY_SOURCE, 0, MPI_COMM_WORLD, &request);
}

/**
 * Synconizes results of all processes and starts BF-procedure
 * @return if its true or false
 */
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

/**
 * Gerenate assignment vector, assign searchspace for each process, 
 * @return if its true or false
 */
bool SATSolverBruteP::procedure() {
    //create array for assignment of variables and set all of them to false, call function mpi, increase assignment vector by 1
    std::vector<bool> binnum = std::vector<bool>(numl, false);
    
    //check every binary number from 0 to 2^numl - 1, if it satisfies the formula
    unsigned long long n = pow(2, numl); // 65536
    unsigned long long partition = n/world_size; // 16384
    
    unsigned long long tmp = world_rank*partition; // 0, 16384, 32768, 49152
    for(int i = 0;tmp!=0; i++){
        bool b = tmp&1;
        tmp = tmp >> 1;
        binnum[i] = b;
    }

    for(unsigned long long control = world_rank*partition; control <= world_rank*partition+partition; control++){
         // Check for stop signal
         
        MPI_Test(&request, &message_received, MPI_STATUS_IGNORE);
        if (message_received) {
            return true;
        }

        if(mpi(binnum)){
            return true;
        }

        //increase binnum by 1
        for(int i = 0; control && i < numl; i++){
            if(binnum[i] == 0){
                binnum[i] = true;
                break;
            }
            if(binnum[i] == 1)
                binnum[i] = false;
        }
    }
    return (bool) false;
}

/**
 * checks if assignment vector is at maxc
 * @param assignmentvector binnum
 * @return if its at max or not
 */
int SATSolverBruteP::Is_Max(const std::vector<bool>& binnum, int len) {
    for(int i = 0; i < len; i++){
        if(binnum[i] == 0)
            return 0;
    }
    return 1;
}

/**
 * checks for assignment vector binnum, if formula is satisfied or not
 * @param assignmentvector binnum
 * @return if its true or false
 */
bool SATSolverBruteP::mpi(std::vector<bool>& binnum){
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
