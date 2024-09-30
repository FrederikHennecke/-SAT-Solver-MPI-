//
// Created by Frederik on 09.06.2024.
//

#ifndef SATMPI_DPP_H
#define SATMPI_DPP_H


#include "algos.h"

class SATSolverDPP : public SAT{
private:
    int numl{};
    int numc{};
    int world_size{};
    int world_rank{};
    std::vector<std::vector<int>> formula;
    std::vector<int>res_list;
    std::vector<int> assignment;

    int message_received{};
    MPI_Request request{}, recv_request{};
    int received_message{};

public:
    SATSolverDPP() = default;
    void initialize(std::istream &in) override;
    bool solve() override;
    static int Contains(std::vector<int>& v, int i);
    int DP_Procedure();
    void Unit_Propagation();
    void Eliminate_Not_CNF();
    void Pure_Lit_Elim();
};


#endif //SATMPI_DPP_H
