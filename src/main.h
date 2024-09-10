//
// Created by Frederik on 18.05.2024.
//

#ifndef SAT_SOLVER_MPI_MAIN_H
#define SAT_SOLVER_MPI_MAIN_H

#include <string>
#include <bitset>
#include "algorithms/Sequ/DPLL.h"
#include "algorithms/Sequ/CDCL.h"
#include "algorithms/Sequ/bruteforce.h"
#include "algorithms/Sequ/DP.h"
#include "algorithms/Paral/pBrute.h"
#include "algorithms/Paral/pDPLL.h"
#include "algorithms/Paral/pDP.h"
#include "algorithms/Paral/pCDCL.h"
#include <cxxopts.hpp>
#include <iostream>
#include <fstream>

int main(int argc, char** argv);

#endif //SAT_SOLVER_MPI_MAIN_H
