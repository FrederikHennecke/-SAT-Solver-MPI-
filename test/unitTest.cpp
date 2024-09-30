//
// Created by Frederik on 27.05.2024.
//


#include "unitTest.h"


TEST(Solver, Bruteforce){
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
    std::string path;
    bool b;
    std::ifstream myfile("../test/data/filepath2.txt");
    while (myfile >> path >> b){
        std::cout << path << " " << b << std::endl;
        if(!b)
            continue;
        std::ifstream in(path);
        SAT* solver = new SATSolverDP;
        solver->initialize(in);
        EXPECT_EQ(solver->solve(), (bool)b);
    }
}

TEST(Solver, pDP){
    MPI_Init(nullptr, nullptr);
    std::string path;
    bool b;
    std::ifstream myfile("../test/data/filepath2.txt");
    while (myfile >> path >> b){
        std::cout << path << " " << (bool)b << std::endl;
        std::ifstream in(path);
        SAT* solver = new SATSolverDPP;
        solver->initialize(in);
        EXPECT_EQ(solver->solve(), (bool)b);
    }
}

TEST(Solver, DPLL){
    std::string path;
    bool b;
    std::ifstream myfile("../test/data/filepath2.txt");
    while (myfile >> path >> b){
        std::cout << path << " " << (bool)b << std::endl;
        std::ifstream in(path);
        SAT* solver = new SATSolverDPLL;
        solver->initialize(in);
        EXPECT_EQ(solver->solve(), (bool)b);
    }
}


TEST(Solver, CDCL){
    std::string path;
    bool b;
    std::ifstream myfile("../test/data/filepath2.txt");
    while (myfile >> path >> b){
        std::cout << path << " " << (bool)b << std::endl;
        std::ifstream in(path);
        SAT* solver = new SATSolverCDCL;
        solver->initialize(in);
        EXPECT_EQ(solver->solve(), (bool)b);
    }
}

TEST(Solver, pCDCL){
    MPI_Init(nullptr, nullptr);
    std::string path;
    bool b;
    std::ifstream myfile("../test/data/filepath2.txt");
    while (myfile >> path >> b){
        std::cout << path << " " << (bool)b << std::endl;
        std::ifstream in(path);
        SAT* solver = new SATSolverCDCLP;
        solver->initialize(in);
        EXPECT_EQ(solver->solve(), (bool)b);
    }
    MPI_Finalize();
}


TEST(Solver, BruteP){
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
    MPI_Init(nullptr, nullptr);
    std::string path;
    bool b;
    std::ifstream myfile("../test/data/filepath2.txt");
    while (myfile >> path >> b){
        std::cout << path << " " << (bool)b << std::endl;
        std::ifstream in(path);
        SAT* solver = new SATSolverDPLLP();
        solver->initialize(in);
        EXPECT_EQ(solver->solve(), (bool)b);
    }
    MPI_Finalize();
}