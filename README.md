# **Parallel SAT Solver**

This repository contains a C++ implementation of several SAT solvers, including Brute Force, DP (Davis-Putnam), DPLL (Davis-Putnam-Logemann-Loveland), and CDCL (Conflict-Driven Clause Learning), with both sequential and parallel versions. The project utilizes **MPI** for parallelization and **Googletest** for unit testing.

## **Project Structure**

```
.
├── CMakeLists.txt       # Build system configuration using CMake
├── src/                 # Source files for the SAT solvers
│   └── Paral/           # Parallel solver files
│   └── Sequ/            # Sequential solvers
│   └── main.cpp         # Main file
├── test/                # Test files and unit tests
│   ├── input.cnf        # Example .cnf file for testing
│   └── test_solver.cpp  # Unit tests using Googletest
└── README.md            # Project overview and setup instructions
```

## **Installation and Setup**

This project uses **CMake** for compiling and managing dependencies.

### **Requirements**

- **C++14** or later
- **MPI** for parallelization
- **Googletest** for unit testing
- **CMake** for build configuration

### **Cloning the Repository**

```bash
git clone git@gitlab.gwdg.de:frederik.hennecke/SAT-Solver-MPI.git
```

### **Building the Project**

To build the project, ensure you have CMake installed and configured:

```bash
mkdir build
cd build
cmake ..
make
```

CMake will automatically handle the dependencies, such as **Googletest** and **MPI**.

### **Running the SAT Solver**

You can execute the SAT solver by specifying the algorithm and input file. The input can be provided as a `.cnf` file or via terminal input.

```bash
./SATMPI --algorithm cdcl --file ./test/input.cnf
```

Available solvers include:
- sequential:
  - `brute`
  - `dp`
  - `dpll`
  - `cdcl`
- parallel:
    - `brutep`
    - `dpp`
    - `dpllp`
    - `cdclp`


For parallel execution, run with MPI:

```bash
mpirun -np 4 ./SATMPI --algorithm cdcl --file ./test/input.cnf
```

In this example, `-np 4` indicates running the solver with 4 processes.

## **Testing**

Unit tests are located in the `test/` directory and are written using the **Googletest** framework.

To run the unit tests, build the project and then execute the test suite:

```bash
cd build
./test_with_libs
```

## **Input Format**

The SAT solvers accept input in the **DIMACS** `.cnf` format, which is a standard format for SAT problems. Example input files are located in the `test/` directory.

### **Example `.cnf` File**

```
c This is an example CNF file
p cnf 3 4
1 -3 0
2 3 -1 0
-1 2 0
-2 -3 0
```

## **License**

This project is licensed under the **MIT License**.
