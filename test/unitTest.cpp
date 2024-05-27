//
// Created by Frederik on 27.05.2024.
//

#include <fstream>
#include "unitTest.h"
#include "../cmake-build-debug/_deps/googletest-src/googletest/include/gtest/gtest.h"
#include "../src/algorithms/utils.h"
#include "../src/algorithms/DPLL.h"
#include "../src/algorithms/CDCL.h"
#include "../src/algorithms/bruteforce.h"

TEST(utils, Bruteforce){
    std::string path;
    int b;
    std::ifstream myfile("../test/data/filepath.txt");
    while (myfile >> path >> b)
    {
        CNF cnf = {0,0,nullptr};
        readInput(cnf, path);
        EXPECT_EQ(brute::solve(cnf), b);
    }
}

TEST(utils, DPLL){
    std::string path;
    bool b;
    std::ifstream myfile("../test/data/filepath.txt");
    while (myfile >> path >> b)
    {
        CNF cnf = {0,0,nullptr};
        readInput(cnf, path);
        EXPECT_EQ(dpll::solve(cnf), b);
    }
}

TEST(utils, CDCL){
    std::string path;
    bool b;
    std::ifstream myfile("../test/data/filepath.txt");
    while (myfile >> path >> b)
    {
        CNF cnf = {0,0,nullptr};
        readInput(cnf, path);
        EXPECT_EQ(cdcl::solve(cnf), b);
    }
}