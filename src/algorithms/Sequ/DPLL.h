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
    std::vector<std::vector<short>> _formula;
    std::vector<short> _assignment;

public:
    SATSolverDPLL() = default;
    void initialize(std::istream &in) override;
    bool solve() override;
    int DPLL_Procedure(std::vector<std::vector<short>> formula, std::vector<short> assignment);
    void Assignment_Check(std::vector<std::vector<short>>& formula, std::vector<short> assignment);
    void Unit_Propagation(std::vector<std::vector<short>>& formula, std::vector<short>& assignmen);
    void Pure_Lit_Elim(std::vector<std::vector<short>>& formula, std::vector<short>& assignment);
    int Contains(std::vector<short> vec, short i);
};
#endif //SATMPI_DPLL_H
