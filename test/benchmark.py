import subprocess

executable_path = "./build/SATMPI"

algo_lst = ["brute", "dp", "dpll", "brutep", "dpllp"] # "cdcl"
test_lst = ["/test/data/input_4_4.txt", "/test/data/input_5_5.txt", "/test/data/input_6_6.txt", "/test/data/input_7_7.txt", "/test/data/input_8_8.txt", "/test/data/input_9_9.txt"]
output_file = "benchmark_out.txt"
elapsed_seconds = []

for algo in algo_lst:
    for test in test_lst:
        output = subprocess.run([executable_path, "-a", algo, "-f", test], shell=True, capture_output=True, text=True).stdout
        lines = output.split("\n")
        print(output)
        sec = lines[1].replace("elapsed time in ms: ")
        elapsed_seconds.append(f"{algo}, {float(sec)}")

with open(output_file, "w+") as f:
    for line in elapsed_seconds:
        f.write(f"{line}\n")