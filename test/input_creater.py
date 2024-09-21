# cnfgen and minisat have to be installed for this script
import os
import random


def generate_cnf_file(num_literals, num_clauses, filename):
    """
    Generates a .cnf file in DIMACS format with random clauses.

    :param num_literals: The number of literals in the formula.
    :param num_clauses: The number of clauses in the formula.
    :param filename: The name of the file to write the CNF formula to.
    """
    with open(filename, 'w') as f:
        # Write the problem line in DIMACS format: p cnf <num_literals> <num_clauses>
        f.write(f"p cnf {num_literals} {num_clauses}\n")

        for _ in range(num_clauses):
            # Randomly choose the number of literals in the clause (between 1 and num_literals)
            clause_size = random.randint(1, num_literals)

            # Generate a clause with `clause_size` random literals
            clause = []
            for _ in range(clause_size):
                # Randomly select a literal, can be positive or negative
                literal = random.randint(1, num_literals)
                if random.choice([True, False]):
                    literal = -literal  # Negate the literal with 50% chance

                clause.append(literal)

            # Append a 0 at the end of the clause and write it to the file
            f.write(" ".join(map(str, clause)) + " 0\n")


os.mkdir("small_random/")

# Example usage:
for l in [10, 15, 20, 25]:
    for n in range(10):
        generate_cnf_file(l, 2 * l, f'small_random/input_{l}_{2 * l}_{n}.cnf')
