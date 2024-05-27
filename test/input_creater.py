# cnfgen and minisat have to be installed for this script
import os

from cnfgen import PigeonholePrinciple

if os.path.exists("data/filepath.txt"):
    os.remove("data/filepath.txt")

with open("data/filepath.txt", "a") as file:
    for i in range(1, 10):
        for j in range(1, 10):
            F = PigeonholePrinciple(i, j)
            F.to_file(f"data/input_{i}_{j}.txt")
            print(F.is_satisfiable(cmd="minisat"))
            b = 1 if F.is_satisfiable(cmd="minisat") else 0
            file.write(f"../test/data/input_{i}_{j}.txt {b}\n")
