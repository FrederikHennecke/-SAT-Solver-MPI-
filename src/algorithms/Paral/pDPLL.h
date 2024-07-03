//
// Created by Frederik on 19.05.2024.
//

#ifndef SATMPI_DPLLP_H
#define SATMPI_DPLLP_H

#include "algos.h"

class SATSolverDPLLP : public SAT{
private:
    int numl{};
    int numc{};
    int world_size{};
    int world_rank{};
    MPI_Win win{};
    std::vector<std::vector<short>> formula;
    std::vector<short> assignment;

    int flag{};
    MPI_Request request{}, recv_request{};
    int stopSignal{};

public:
    SATSolverDPLLP() = default;
    void initialize(std::istream &in) override;
    void print_assignment();
    bool solve() override;
    int DPLL_Procedure();
    void Assignment_Check();
    void Unit_Propagation();
    void Pure_Lit_Elim();
    int Contains(std::vector<short> vec, short i);
};

#endif //SATMPI_DPLLP_H
