//
// Created by Frederik on 27.05.2024.
//

#ifndef SATMPI_BRUTEFORCE_H
#define SATMPI_BRUTEFORCE_H

#include "../../algorithms.h"
#include<cmath>
#include<cstring>
#include<cstdlib>

class SATSolverBrute : public SAT{
private:
    int numl{};
    int numc{};
    std::vector<std::vector<int>> formula;


public:
    SATSolverBrute() = default;
    void initialize(std::istream &in) override;
    bool solve() override;
    static int Is_Max(const std::vector<bool>& binnum, int len);
};

#endif //SATMPI_BRUTEFORCE_H
