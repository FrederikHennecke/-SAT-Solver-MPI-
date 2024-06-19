//
// Created by Frederik on 19.05.2024.
//

#ifndef SATMPI_DPLL_H
#define SATMPI_DPLL_H

#include "../../algorithms.h"

class SATSolverDPLL : public SAT{
private:
    int numl{};
    int numc{};
    std::vector<std::vector<short>> formula;
    std::vector<short> assignment;

public:
    SATSolverDPLL() = default;
    void initialize(std::istream &in) override;
    bool solve() override;
    int SequDPLL();
    int DPLL_Procedure();
    void Assignment_Check();
    void Unit_Propagation();
    void Pure_Lit_Elim();
    int Contains(std::vector<short> vec, short i);
};

#endif //SATMPI_DPLL_H
