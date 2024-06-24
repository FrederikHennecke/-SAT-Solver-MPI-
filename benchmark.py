import subprocess
import os

executable_name = "build/SATMPI"
executable_path = os.path.join(os.path.curdir, executable_name)

algo_lst = ["brute", "dp", "dpll", "brutep", "dpllp"] # "cdcl"
test_lst = ["test/data/input_4_4.txt", "test/data/input_5_5.txt", "test/data/input_6_6.txt"]
output_file = "benchmark_out.txt"
elapsed_seconds = []

for algo in algo_lst:
    for test in test_lst:
        print(" ".join([executable_path, "-a", algo, "-f", test]))
        output = subprocess.run([executable_path, "-a", algo, "-f", test], shell=True, capture_output=True, text=True)
        print(output)
        lines = output.stdout.split("\n")
        sec = lines[1].replace("elapsed time in ms: ")
        elapsed_seconds.append(f"{algo}, {float(sec)}")

with open(output_file, "w+") as f:
    for line in elapsed_seconds:
        f.write(f"{line}\n")