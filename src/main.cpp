//
// Created by Frederik on 18.05.2024.
//


#include "main.h"
#include <bitset>
#include "algorithms/Sequ/DPLL.h"
#include "algorithms/Sequ/CDCL.h"
#include "algorithms/Sequ/bruteforce.h"
#include "algorithms/Sequ/DP.h"
#include "algorithms/Paral/pBrute.h"
#include "algorithms/Paral/pDPLL.h"
#include <chrono>
#include <cxxopts.hpp>
#include <iostream>
#include <fstream>

int main(int argc, char** argv){
    auto start = std::chrono::system_clock::now();
    cxxopts::Options options("SAT_Solver_MPI", "Parallel SAT Solver");
    options.add_options() ("v,verbose", "Enable debug logging", cxxopts::value<bool>()->default_value("false"))
                            ("a,algorithm", "set algorithm to be used", cxxopts::value<std::string>()->default_value("dpll"))
                            ("f,file", "set file to be read, default is standard input", cxxopts::value<std::string>()->default_value(""));

    cxxopts::ParseResult result = options.parse(argc, argv);
    std::ifstream fp;
    std::istream &in = (!result["f"].as<std::string>().empty()) ? [&]() -> std::istream& {
        fp.open(result["f"].as<std::string>());
        if (!fp) abort();
        return fp;
    }()
            : std::cin;
    bool isParallel = false;
    int world_rank = 0;
    int world_size = 1;
    MPI_Init(&argc, &argv);
    MPI_Comm_rank(MPI_COMM_WORLD, &world_rank);
    MPI_Comm_size(MPI_COMM_WORLD, &world_size);
    SAT* solver;
    if(result["a"].as<std::string>() == "dp"){
        solver = new SATSolverDP();
    }   
    else if(result["a"].as<std::string>() == "dpll"){
        solver = new SATSolverDPLL();
    }
    else if(result["a"].as<std::string>() == "cdcl"){
        solver = new SATSolverCDCL();
    }
    else if(result["a"].as<std::string>() == "brute"){
        solver = new SATSolverBrute();
    }
    else if(result["a"].as<std::string>() == "brutep") {
        isParallel = true;
        solver = new SATSolverBruteP();
    } else if(result["a"].as<std::string>() == "dpllp") {
        isParallel = true;
        if(std::bitset<32>(world_size).count() != 1 && world_size>=2){
            std::cout << "world_size has to be a power of 2" << std::endl;
            return 1; 
        }
        solver = new SATSolverDPLLP();
    } else{
        std::cout << "Could not find algorithm, using cdcl as default" << std::endl;
        solver = new SATSolverCDCL();
    }
    int init = 0;
    MPI_Initialized(&init);
    bool results;
    if(!isParallel && world_rank == 0){
        solver->initialize(in);
        results = solver->solve();
    } else if(isParallel){
        std::cout << world_rank << "-here1" << std::endl;
        solver->initialize(in);
        std::cout << world_rank << "-here2" << std::endl;
        MPI_Barrier(MPI_COMM_WORLD);
        results = solver->solve();
    }
    if(init)
        MPI_Barrier(MPI_COMM_WORLD);
    if(world_rank == 0)
        std::cout << results << std::endl;
    if(init)
        MPI_Finalize();

    if(world_rank == 0){
        auto end = std::chrono::high_resolution_clock::now();
        double elapsed_time_ms = std::chrono::duration<double, std::milli>(end-start).count();
        std::cout << "elapsed time in ms: " << elapsed_time_ms << std::endl;
    }
}
