//
// Created by Frederik on 09.06.2024.
//

#ifndef SATMPI_DP_H
#define SATMPI_DP_H


#include "../algorithms.h"

class SATSolverDP : public SAT{
private:
    // vars here

public:
    SATSolverDP() = default;
    void initialize(std::istream &in) override;
    bool solve() override;
};


#endif //SATMPI_DP_H
