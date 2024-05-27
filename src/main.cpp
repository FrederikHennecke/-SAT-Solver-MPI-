//
// Created by Frederik on 18.05.2024.
//

#include "main.h"
#include "algorithms/DPLL.h"
#include "algorithms/CDCL.h"
#include <cxxopts.hpp>
#include <iostream>
#include <fstream>

int main(int argc, char** argv){
    // TODO add options
    cxxopts::Options options("SAT_Solver_MPI", "Parallel SAT Solver");
    options.add_options() ("v,verbose", "Enable debug logging", cxxopts::value<bool>()->default_value("false"))
                            ("a,algorithm", "set algorithm to be used", cxxopts::value<std::string>()->default_value("dpll"))
                            ("f,file", "set file to be read, default is standard input", cxxopts::value<std::string>()->default_value(""));

    cxxopts::ParseResult result = options.parse(argc, argv);
    std::cout << "Hello world!" << std::endl;


    CNF cnf = {0,0, nullptr};
    readInput(cnf, result["f"].as<std::string>());
    std::cout << cnf.n << cnf.m << std::endl;

    if(result["a"].as<std::string>() == "dpll")
        std::cout << dpll::solve(cnf) << std::endl;
    else if(result["a"].as<std::string>() == "cdcl")
        std::cout << cdcl::solve(cnf) << std::endl;
    else
        std::cout << "Could not find algorithm" << std::endl;
}
