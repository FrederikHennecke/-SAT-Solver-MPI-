//
// Created by Frederik on 27.05.2024.
//


#include "unitTest.h"


TEST(Solver, Bruteforce){
    GTEST_SKIP();
    std::string path;
    bool b;
    std::ifstream myfile("../test/data/filepath2.txt");
    while (myfile >> path >> b){
        std::cout << path << " " << (bool)b << std::endl;
        std::ifstream in(path);
        SAT* solver = new SATSolverBrute;
        solver->initialize(in);
        EXPECT_EQ(solver->solve(), (bool)b);
    }
}

TEST(Solver, DP){
    GTEST_SKIP();
    std::string path;
    bool b;
    std::ifstream myfile("../test/data/filepath.txt");
    while (myfile >> path >> b){
        std::cout << path << " " << (bool)b << std::endl;
        std::ifstream in(path);
        SAT* solver = new SATSolverCDCL;
        solver->initialize(in);
        EXPECT_EQ(solver->solve(), (bool)b);
    }
}

TEST(Solver, pDP){
    std::string path;
    bool b;
    std::ifstream myfile("../test/data/filepath.txt");
    while (myfile >> path >> b){
        std::cout << path << " " << (bool)b << std::endl;
        std::ifstream in(path);
        SAT* solver = new SATSolverCDCL;
        solver->initialize(in);
        EXPECT_EQ(solver->solve(), (bool)b);
    }
}

TEST(Solver, DPLL){
    GTEST_SKIP();
    std::string path;
    bool b;
    std::ifstream myfile("../test/data/filepath.txt");
    while (myfile >> path >> b){
        std::cout << path << " " << (bool)b << std::endl;
        std::ifstream in(path);
        SAT* solver = new SATSolverDPLL;
        solver->initialize(in);
        EXPECT_EQ(solver->solve(), (bool)b);
    }
}


TEST(Solver, CDCL){
    GTEST_SKIP();
    std::string path;
    bool b;
    std::ifstream myfile("../test/data/filepath.txt");
    while (myfile >> path >> b){
        std::cout << path << " " << (bool)b << std::endl;
        std::ifstream in(path);
        SAT* solver = new SATSolverCDCL;
        solver->initialize(in);
        EXPECT_EQ(solver->solve(), (bool)b);
    }
}

TEST(Solver, BruteP){
    GTEST_SKIP();
    MPI_Init(nullptr, nullptr);
    std::string path;
    bool b;
    std::ifstream myfile("../test/data/filepath2.txt");
    while (myfile >> path >> b){
        std::cout << path << " " << (bool)b << std::endl;
        std::ifstream in(path);
        SAT* solver = new SATSolverBruteP;
        solver->initialize(in);
        EXPECT_EQ(solver->solve(), (bool)b);
    }
    MPI_Finalize();
}

TEST(Solver, DPLLP){
    GTEST_SKIP();
    MPI_Init(nullptr, nullptr);
    std::string path;
    bool b;
    std::ifstream myfile("../test/data/filepath.txt");
    while (myfile >> path >> b){
        std::cout << path << " " << (bool)b << std::endl;
        std::ifstream in(path);
        SAT* solver = new SATSolverDPLLP();
        solver->initialize(in);
        EXPECT_EQ(solver->solve(), (bool)b);
    }
    MPI_Finalize();
}