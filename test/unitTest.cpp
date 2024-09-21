//
// Created by Frederik on 27.05.2024.
//


#include "unitTest.h"


TEST(Solver, Bruteforce){
    GTEST_SKIP();
    std::string path;
    bool b;
    std::ifstream myfile("../test/data/filepath.txt");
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
    GTEST_SKIP();
    std::string path;
    bool b;
    std::ifstream myfile("../test/data/filepath.txt");
    while (myfile >> path >> b){
        std::cout << path << " " << (bool)b << std::endl;
        std::ifstream in(path);
        SAT* solver = new SATSolverDPP;
        solver->initialize(in);
        EXPECT_EQ(solver->solve(), (bool)b);
    }
}

TEST(Solver, DPLL){
    GTEST_SKIP();
    std::string path;
    bool b;
    std::ifstream myfile("../test/data5/filepath.txt");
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

TEST(Solver, pCDCL){
    GTEST_SKIP();
    MPI_Init(nullptr, nullptr);
    std::string path;
    bool b;
    std::ifstream myfile("../test/data/filepath.txt");
    while (myfile >> path >> b){
        std::cout << path << " " << (bool)b << std::endl;
        std::ifstream in(path);
        SAT* solver = new SATSolverCDCLP;
        solver->initialize(in);
        EXPECT_EQ(solver->solve(), (bool)b);
    }
    MPI_Finalize();
}

TEST(Solver, CDCL_all){
    GTEST_SKIP();
    std::string path;
    int b;
    std::ifstream myfile("../test/data5/filepath.txt");
    std::string line;
    while (std::getline(myfile, line)){
        std::cout << line << std::endl;
        std::istringstream iss(line);
        if (!(iss >> path >> b)) {
        std::cerr << "Error reading line: " << line << std::endl;
        continue; // Skip this line and move to the next
    }
    std::cout << path << " " << b << " ";
    std::ifstream in(path);
    SAT* solver = new SATSolverCDCL;
    solver->initialize(in);
    EXPECT_EQ(solver->solve(), (bool)b);
    std::cout << "solved" << std::endl;
    in.close();
    }
}

TEST(Solver, BruteP){
    MPI_Init(nullptr, nullptr);
    std::string path;
    bool b;
    std::ifstream myfile("../test/data/filepath.txt");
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