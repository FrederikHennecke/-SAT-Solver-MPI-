#include <vector>
#include <iostream>
#include <random>
#include <algorithm>
#include "CDCL.h"

void SATSolverCDCL::initialize(std::istream &in) {
    while (!in.eof()) {
        std::string s;
        in >> s;
        if (s == "cnf")
            break;
    }
    in >> literal_count;
    in >> clause_count;

    assigned_literal_count = 0;
    kappa_antecedent = -1;
    pick_counter = 0;
    already_unsatisfied = false;

    literals = std::vector<int>(literal_count, -1);
    literal_frequency = std::vector<int>(literal_count, 0);
    literal_polarity = std::vector<int>(literal_count, 0);
    literal_list_per_clause = std::vector<std::vector<int>>(clause_count);
    literal_antecedent = std::vector<int>(literal_count, -1);
    literal_decision_level = std::vector<int>(literal_count, -1);

    int literal;
    int literal_count_in_clause;
    for (int i = 0; i < clause_count; i++) {
        literal_count_in_clause = 0;
        while (true) {
            in >> literal;
            if (literal > 0) {
                literal_list_per_clause[i].push_back(literal);
                literal_frequency[literal - 1]++;
                literal_polarity[literal - 1]++;
            } else if (literal < 0) {
                literal_list_per_clause[i].push_back(literal);
                literal_frequency[-1 - literal]++;
                literal_polarity[-1 - literal]--;
            } else {
                if (literal_count_in_clause == 0)
                    already_unsatisfied = true;
                break;
            }
            literal_count_in_clause++;
        }
    }
    original_literal_frequency = std::vector<int>(literal_frequency);
}


int SATSolverCDCL::CDCL() {
    int decision_level = 0;
    if (already_unsatisfied) // empty clause is unsatisfiable
        return RetVal::r_unsatisfied;

    // find existing top level conflicts
    int unit_propagate_result = unit_propagate(decision_level);
    if (unit_propagate_result == RetVal::r_unsatisfied)
        return unit_propagate_result;

    while (literal_count != assigned_literal_count) {
        assign_literal(pick_branching_variable(), ++decision_level, -1);

        while (true) {
            unit_propagate_result = unit_propagate(decision_level);
            if (unit_propagate_result == RetVal::r_unsatisfied) {
                if (decision_level == 0)
                    return unit_propagate_result;

                decision_level = conflict_analysis_and_backtrack(decision_level);
            } else
                break;
        }
    }
    return RetVal::r_satisfied;
}


int SATSolverCDCL::unit_propagate(int decision_level) {
    bool unit_clause_found;
    int false_count;
    int unset_count;
    int literal_index;
    bool satisfied_flag;
    int last_unset_literal = -1;
    do {
        unit_clause_found = false;
        for (int i = 0; i < literal_list_per_clause.size(); i++) {
            false_count = 0;
            unset_count = 0;
            satisfied_flag = false;
            for (int j = 0; j < literal_list_per_clause[i].size(); j++) {
                literal_index = literal_to_variable_index(literal_list_per_clause[i][j]);
                if (literals[literal_index] == -1) {
                    unset_count++;
                    last_unset_literal = j; // store the index, may be needed later
                } else if ((literals[literal_index] == 0 && literal_list_per_clause[i][j] > 0) ||
                           (literals[literal_index] == 1 && literal_list_per_clause[i][j] < 0)) {
                    false_count++;
                } else {
                    satisfied_flag = true;
                    break;
                }
            }
            if (satisfied_flag)
                continue;

            if (unset_count == 1) {
                assign_literal(literal_list_per_clause[i][last_unset_literal], decision_level, i);
                unit_clause_found = true;
                break;
            }
            else if (false_count == literal_list_per_clause[i].size()) {
                kappa_antecedent = i;
                return RetVal::r_unsatisfied;
            }
        }
    } while (unit_clause_found);
    kappa_antecedent = -1;
    return RetVal::r_normal;
}


void SATSolverCDCL::assign_literal(int variable, int decision_level, int antecedent) {
    int literal = literal_to_variable_index(variable);
    int value = variable > 0;
    literals[literal] = value;
    literal_decision_level[literal] = decision_level;
    literal_antecedent[literal] = antecedent;
    literal_frequency[literal] = -1;
    assigned_literal_count++;
}


void SATSolverCDCL::unassign_literal(int literal_index) {
    literals[literal_index] = -1;
    literal_decision_level[literal_index] = -1;
    literal_antecedent[literal_index] = -1;
    literal_frequency[literal_index] = original_literal_frequency[literal_index];
    assigned_literal_count--;
}


int SATSolverCDCL::literal_to_variable_index(int variable) {
    return (variable > 0) ? variable - 1 : -variable - 1;
}


int SATSolverCDCL::conflict_analysis_and_backtrack(int decision_level) {
    std::vector<int> learnt_clause = literal_list_per_clause[kappa_antecedent];
    int conflict_decision_level = decision_level;
    int this_level_count;
    int resolver_literal;
    int literal_index;
    do {
        this_level_count = 0;
        for (int i: learnt_clause) {
            literal_index = literal_to_variable_index(i);
            if (literal_decision_level[literal_index] == conflict_decision_level) {
                this_level_count++;
            }

            if (literal_decision_level[literal_index] == conflict_decision_level &&
                literal_antecedent[literal_index] != -1) {
                resolver_literal = literal_index;
            }
        }
        if (this_level_count == 1)
            break;
        learnt_clause = resolve(learnt_clause, resolver_literal);
    } while (true);
    literal_list_per_clause.push_back(learnt_clause);

    for (int i: learnt_clause) {
        literal_index = literal_to_variable_index(i);
        int update = (i > 0) ? 1 : -1;
        literal_polarity[literal_index] += update;
        if (literal_frequency[literal_index] != -1) {
            literal_frequency[literal_index]++;
        }
        original_literal_frequency[literal_index]++;
    }
    clause_count++;
    int backtracked_decision_level = 0;
    for (int i: learnt_clause) {
        literal_index = literal_to_variable_index(i);
        int decision_level_here = literal_decision_level[literal_index];
        // find the maximum decision level in the clause other than the conflict decision level
        if (decision_level_here != conflict_decision_level && decision_level_here > backtracked_decision_level) {
            backtracked_decision_level = decision_level_here;
        }
    }
    for (int i = 0; i < literals.size(); i++) {
        if (literal_decision_level[i] > backtracked_decision_level) {
            unassign_literal(i); // unassign all literals above the level we backtrack to
        }
    }
    return backtracked_decision_level; // return the level we are at now
}


std::vector<int> &SATSolverCDCL::resolve(std::vector<int> &input_clause, int literal) {
    std::vector<int> second_input = literal_list_per_clause[literal_antecedent[literal]];
    input_clause.insert(input_clause.end(), second_input.begin(), second_input.end());
    for (int i = 0; i < input_clause.size(); i++) {
        if (input_clause[i] == literal + 1 || input_clause[i] == -literal - 1) {
            input_clause.erase(input_clause.begin() + i);
            i--;
        }
    }
    // remove duplicates from the result
    sort(input_clause.begin(), input_clause.end());
    input_clause.erase(unique(input_clause.begin(), input_clause.end()), input_clause.end());
    return input_clause;
}

int SATSolverCDCL::pick_branching_variable() {
    std::uniform_int_distribution<int> choose_branch(1, 10);
    std::uniform_int_distribution<int> choose_literal(0, literal_count - 1);
    int random_value = choose_branch(generator);

    bool too_many_attempts = false;
    int attempt_counter = 0;
    do {
        if (random_value > 4 || assigned_literal_count < literal_count / 2 ||
            too_many_attempts) {
            pick_counter++;
            if (pick_counter == 20 * literal_count) {
                for (int i = 0; i < literals.size(); i++) {
                    original_literal_frequency[i] /= 2;
                    if (literal_frequency[i] != -1) {
                        literal_frequency[i] /= 2;
                    }
                }
                pick_counter = 0;
            }
            // get index of max element
            int variable = std::distance(
                    literal_frequency.begin(),
                    std::max_element(literal_frequency.begin(), literal_frequency.end()));
            if (literal_polarity[variable] >= 0) {
                return variable + 1;
            }
            return -variable - 1;
        } else {
            while (attempt_counter < 10 * literal_count) {
                int variable = choose_literal(generator);
                if (literal_frequency[variable] != -1) {
                    if (literal_polarity[variable] >= 0) {
                        return variable + 1;
                    }
                    return -variable - 1;
                }
                attempt_counter++;
            }
            too_many_attempts = true;
        }
    } while (true);
}

bool SATSolverCDCL::solve() {
    return CDCL() == r_satisfied;
}