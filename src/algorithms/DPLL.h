//
// Created by Frederik on 19.05.2024.
//

#ifndef SATMPI_DPLL_H
#define SATMPI_DPLL_H

#include "../algorithms.h"

class SATSolverDPLL : public SAT{
private:
    // vars here

public:
    SATSolverDPLL() = default;
    void initialize(std::istream &in) override;
    bool solve() override;
};

#endif //SATMPI_DPLL_H
