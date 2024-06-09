//
// Created by Frederik on 27.05.2024.
//

#ifndef SATMPI_BRUTEFORCE_H
#define SATMPI_BRUTEFORCE_H

#include "../algorithms.h"

class SATSolverBrute : public SAT{
private:
    // vars here

public:
    SATSolverBrute() = default;
    void initialize(std::istream &in) override;
    bool solve() override;
};

#endif //SATMPI_BRUTEFORCE_H
