#ifndef SATMPI_CDCL_H
#define SATMPI_CDCL_H

#include "../../algorithms.h"
#include <random>
#include <chrono>
#include <map>
#include <algorithm>


class SATSolverCDCL : public SAT{
private:
    int numl{};
    int numc{};
    int conflict_int{};
    std::vector<std::vector<int>> formula;
    std::vector<int> assignment;
    std::vector<int> back;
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

public:
    SATSolverCDCL() = default;
    void initialize(std::istream &in) override;
    bool solve() override;
    int Procedure();
    int Unit_Propagation();

    int bcp(int literal);

    void VSIDS_init();

    int VSIDS_decide();

    void VSIDS_decay();

    void VSIDS_conflict(const std::vector<int> &conflictClause);

    void assign(int variable);

    bool all_vars_assigned();

    std::vector<int> Analyze_Conflict();

    void create_watchList();

    void Restart();

    std::tuple<std::tuple<int, int>, std::tuple<int, int>> check_status(const std::vector<int> &clause, int A, int B);

    std::vector<int> two_watch_propogate(int variable);

    std::pair<int,int> Backjump(int &Imp_count);

    int add_learned_clause_to(std::vector<int> Learned_c);

    int generateLuby();

    void reset_luby();

    static bool isPowerOfTwo(int n);
};

#endif //SATMPI_CDCL_H
