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
    std::vector<std::vector<int>> formula;
    std::vector<int>res_list;
    std::vector<int> assignment;

public:
    SATSolverDPLL() = default;
    void initialize(std::istream &in) override;
    bool solve() override;
    int DPLL_Procedure();
    void Pure_Lit_Elim();
    void Unit_Propagation();
    int Clause_Check(std::vector<int>& clause);
    static int Contains(std::vector<int>& array, int i);
    int Sat_Check();
};

#endif //SATMPI_DPLL_H
