#include "main.h"

/**
 * @brief Main function for the Parallel SAT Solver.
 *
 * This function initializes the MPI environment, sets up command line options,
 * and creates the appropriate SAT solver instance based on user input. It handles
 * both sequential and parallel execution of the SAT solver. The function also
 * measures the elapsed time of the solving process and outputs the result.
 *
 * @param argc The number of command line arguments.
 * @param argv The command line arguments.
 * @return int Returns 0 on successful execution, or a non-zero value on failure.
 *
 * Command Line Options:
 * - -a, --algorithm: Specifies the algorithm to be used (default: dpll).
 * - -f, --file: Specifies the input file to be read (default: standard input).
 */
int main(int argc, char** argv){
    cxxopts::Options options("SAT_Solver_MPI", "Parallel SAT Solver");
    options.add_options() ("a,algorithm", "set algorithm to be used", cxxopts::value<std::string>()->default_value("dpll"))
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
    double elapsed_time = - MPI_Wtime();
    MPI_Comm_rank(MPI_COMM_WORLD, &world_rank);
    MPI_Comm_size(MPI_COMM_WORLD, &world_size);
    SAT* solver;
    if(result["a"].as<std::string>() == "dp"){
        solver = new SATSolverDP();
    }  
    else if(result["a"].as<std::string>() == "dpp"){
        isParallel = true;
        solver = new SATSolverDPP();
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
    }
    else if(result["a"].as<std::string>() == "cdclp") {
        isParallel = true;
        solver = new SATSolverCDCLP();
    }
    else if(result["a"].as<std::string>() == "dpll"){
        solver = new SATSolverDPLL();
    }
    else if(result["a"].as<std::string>() == "dpllp") {
        isParallel = true;
        if(std::bitset<32>(world_size).count() != 1 && world_size>=2){
            std::cout << "world_size has to be a power of 2" << std::endl;
            return 1; 
        }
        solver = new SATSolverDPLLP();
    } else{
        std::cout << "Could not find "<< result["a"].as<std::string>() << ", using cdcl as default" << std::endl;
        solver = new SATSolverCDCL();
    }
    int init = 0;
    MPI_Initialized(&init);
    bool results;
    if(isParallel){
        solver->initialize(in);
        results = solver->solve();
    }
    if(world_rank==0)
        std::cout << results << std::endl;
    if(init){
        elapsed_time += MPI_Wtime();
        MPI_Finalize();
    }

    if(world_rank == 0){
        std::cout << "elapsed time in s: " << elapsed_time << std::endl;
    }
}
