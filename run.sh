#!/bin/bash
#SBATCH --partition medium
#SBATCH -N 1
#SBATCH -n 1
#SBATCH --ntasks-per-node=1
module load cmake
module load gcc
module load python
module load openmpi
rm -rf build/
mkdir -p build && cd build
cmake ..
make

# Directory to scan
TARGET_DIR="../test/data4/"

# Initialize an empty array to hold file paths
file_list=()

# Loop through the files in the target directory
for file in "$TARGET_DIR"/*; do
    # Add the file path to the array
    file_list+=("$file")
done

algos=( "brute" "dp" "dpll" "brutep" "dpp" "dpllp" "cdcl" "cdclp" ) # "brute" "dp" "dpll" "brutep" "dpllp"

#mpirun --bind-to core --map-by core  ./SATMPI -a dpll -f ../test/data/input_1_1.txt
#mpirun --bind-to core --map-by core  ./test_with_libs

for value in "${algos[@]}" 
do
  for input in "${file_list[@]}"
  do
    echo "mpirun -N 1 -n 1 ./SATMPI -a ${value} -f ${input}"
    mpirun --bind-to core --map-by core  ./SATMPI -a "${value}" -f "${input}"
  done
done
