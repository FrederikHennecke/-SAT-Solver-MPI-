//
// Created by Frederik on 15.06.2024.
//

#ifndef SATMPI_PBRUTE_H
#define SATMPI_PBRUTE_H

#include "algos.h"

class SATSolverBruteP : public SAT{
private:
    int numl{};
    int numc{};
    std::vector<std::vector<int>> formula;


public:
    SATSolverBruteP() = default;
    void initialize(std::istream &in) override;
    bool solve() override;
    static int Is_Max(const std::vector<bool>& binnum, int len);
};


#endif //SATMPI_PBRUTE_H
