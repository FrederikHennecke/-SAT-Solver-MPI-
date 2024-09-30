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
    int world_size{};
    int world_rank{};
    bool isfinished{};

    std::vector<std::vector<int>> formula;
    int message_received{};
    MPI_Request request{}, recv_request{};
    int received_message{};


public:
    SATSolverBruteP() = default;
    void initialize(std::istream &in) override;
    bool solve() override;
    bool procedure();
    static int Is_Max(const std::vector<bool>& binnum, int len);
    bool mpi(std::vector<bool> &binnum);
};


#endif //SATMPI_PBRUTE_H
