//
// Created by Frederik on 09.06.2024.
//

#ifndef SATMPI_DP_H
#define SATMPI_DP_H


#include "../../algorithms.h"

class SATSolverDP : public SAT{
private:
    int numl{};
    int numc{};
    std::vector<std::vector<int>> formula;
    std::vector<int>res_list;
    std::vector<int> assignment;

public:
    SATSolverDP() = default;
    void initialize(std::istream &in) override;
    bool solve() override;
    static int Contains(std::vector<int>& v, int i);
    int DP_Procedure();
    void Unit_Propagation();
    void Eliminate_Not_CNF();
    void Pure_Lit_Elim();
};


#endif //SATMPI_DP_H
