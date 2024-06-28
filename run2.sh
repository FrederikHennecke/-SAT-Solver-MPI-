#!/bin/bash
#SBATCH --partition medium
#SBATCH -N 4
#SBATCH -n 4
#SBATCH --ntasks-per-node=1
module load cmake
module load gcc
module load python
module load openmpi
rm -rf build/
mkdir -p build && cd build
cmake ..
make

algos=( "brute" "brutep" ) # "brute" "dp" "dpll" "brutep" "dpllp" 
inputs=( "../test/data/input_5_6.txt" ) #"../test/data/input_2_2.txt" "../test/data/input_3_3.txt" "../test/data/input_3_5.txt"

for value in "${algos[@]}" 
do
  for input in "${inputs[@]}"
  do
    echo "${value} -- ${input}"
    mpirun --bind-to core --map-by core ./SATMPI -a "${value}" -f "${input}"
  done
done
