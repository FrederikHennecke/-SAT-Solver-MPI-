//
// Created by Frederik on 18.05.2024.
//

#include "main.h"
#include "algorithms/DPLL.h"
#include <cxxopts.hpp>
#include <iostream>

int main(int argc, char** argv){
    // TODO add options
    cxxopts::Options options("SAT_Solver_MPI", "Parallel SAT Solver");
    options.add_options() ("v,verbose", "Enable debug logging", cxxopts::value<bool>()->default_value("false"));

    cxxopts::ParseResult result = options.parse(argc, argv);
    std::cout << "Hello world!" << std::endl;

    CNF cnf = {0,0, nullptr};
    std::cout << solve(cnf) << std::endl;
}
