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
    std::vector<std::vector<short>> _formula;
    std::vector<short> _assignment;

    int message_received{};
    MPI_Request request{}, recv_request{};
    int received_message{};

public:
    SATSolverDPLLP() = default;
    void initialize(std::istream &in) override;
    bool solve() override;
    int DPLL_Procedure(std::vector<std::vector<short>> formula, std::vector<short> assignment);
    void Assignment_Check(std::vector<std::vector<short>>& formula, std::vector<short> assignment);
    void Unit_Propagation(std::vector<std::vector<short>>& formula, std::vector<short>& assignmen);
    void Pure_Lit_Elim(std::vector<std::vector<short>>& formula, std::vector<short>& assignment);
    int Contains(std::vector<short> vec, short i);
};

#endif //SATMPI_DPLLP_H
