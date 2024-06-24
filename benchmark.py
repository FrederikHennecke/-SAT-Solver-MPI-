import subprocess
import os

executable_name = "build/SATMPI"
executable_path = os.path.join(os.getcwd(), executable_name)

algo_lst = ["brute", "dp", "dpll", "brutep", "dpllp"] # "cdcl"
test_lst = ["test/data/input_2_2.txt", "test/data/input_5_5.txt", "test/data/input_6_6.txt"]
output_file = "benchmark_out.txt"
elapsed_seconds = []

for algo in algo_lst:
    start_param = []
    if algo in ["brutep", "dpllp"]:
        start_param = ["mpiexec", "-np", "4"]
    for test in test_lst:
        test_path = os.path.join(os.getcwd(), test)
        print(" ".join(start_param + [executable_path, "-a", algo, "-f", test_path]))
        output = subprocess.run(args=(start_param+[executable_path, "-a", algo, "-f", test_path]), capture_output=True, text=True)
        print(output)
        lines = output.stdout.split("\n")
        print(lines)
        sec = lines[1].replace("elapsed time in ms:", "")
        elapsed_seconds.append(f"{algo}, {float(sec)}")

with open(output_file, "w+") as f:
    for line in elapsed_seconds:
        f.write(f"{line}\n")