#ifndef SATMPI_CDCLP_H
#define SATMPI_CDCLP_H

#include "algos.h"

class SATSolverCDCLP : public SAT{
private:
    int numl{};
    int numc{};
    int world_size{};
    int world_rank{};
    int conflict_int{};
    std::vector<std::vector<int>> formula;
    std::vector<int> assignment;
    std::vector<int> start_assignments;
    std::vector<int> decision;
    std::map<int, double> counter;

    std::map<int, std::vector<int>> literal_watch;
    std::vector<std::vector<int>> clauses_literal_watched;

    std::vector<long> lubySequence;
    int luby_mult{};
    int luby_minu{};
    long luby_base = 512;
    int conflict_before_restart = 0;
    int conflict_limit{};

    int message_received{};
    MPI_Request request{}, recv_request{};
    int received_message{};

public:
    SATSolverCDCLP() = default;
    void initialize(std::istream &in) override;
    bool solve() override;
    int Procedure();
    int Unit_Propagation();

    int bcp(int literal);

    void VSIDS_initialize();

    int VSIDS_decide();

    void VSIDS_decay();

    void VSIDS_conflict(const std::vector<int> &conflictClause);

    void assign(int variable);

    bool all_vars_assigned();

    std::vector<int> Analyze_Conflict();

    void create_watchList();

    void Restart();

    std::array<int, 4> check_status(const std::vector<int> &clause, int A, int B);

    std::vector<int> two_watch_propogate(int variable);

    std::pair<int,int> Backjump(int &Imp_count);

    int add_learned_clause_to(std::vector<int> &Learned_c);

    int generateLuby();

    void reset_luby();

    static bool isPowerOfTwo(int n);

    int VSIDS_partition();
};

#endif //SATMPI_CDCLP_H
