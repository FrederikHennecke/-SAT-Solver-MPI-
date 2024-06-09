#ifndef SATMPI_CDCL_H
#define SATMPI_CDCL_H

#include "../algorithms.h"
#include <vector>
#include <iostream>
#include <random>
#include <algorithm>


enum RetVal {
    r_satisfied,   // the formula has been satisfied
    r_unsatisfied, // the formula has been unsatisfied
    r_normal       // the formula is unresolved so far
};


class SATSolverCDCL : public SAT{
private:
    /*
     * 1 - assigned true
     * 0 - assigned false
     * -1 - unassigned
     */
    std::vector<int> literals;
    std::vector<std::vector<int>> literal_list_per_clause;
    std::vector<int> literal_frequency;
    std::vector<int> literal_polarity;
    std::vector<int> original_literal_frequency;
    int literal_count;
    int clause_count;
    int kappa_antecedent; // antecedent of the conflict, kappa
    std::vector<int> literal_decision_level;
    std::vector<int> literal_antecedent;
    int assigned_literal_count;
    bool already_unsatisfied;
    int pick_counter;
    std::random_device random_generator;
    std::mt19937 generator;

    int unit_propagate(int);
    void assign_literal(int, int, int);
    void unassign_literal(int);
    static int literal_to_variable_index(int);
    int conflict_analysis_and_backtrack(int);
    std::vector<int> &resolve(std::vector<int> &,int);
    int pick_branching_variable();
    bool all_variables_assigned() const;

public:
    SATSolverCDCL() : generator(random_generator()) {}
    void initialize(std::istream &in) override;
    int CDCL();
    bool solve() override;
};

#endif //SATMPI_CDCL_H
