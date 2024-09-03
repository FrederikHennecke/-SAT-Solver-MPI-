#!/bin/bash
#SBATCH --partition medium
#SBATCH -N 4
#SBATCH -n 4
#SBATCH --ntasks-per-node=1
export SCOREP_ENABLE_TRACING=true
export SCOREP_TOTAL_MEMORY=64M
module load cmake
module load scorep
module load gcc
module load python
module load otf2 
module load cubew 
module load openmpi
rm -rf build/
mkdir -p build && cd build
SCOREP_WRAPPER=off cmake .. -DCMAKE_C_COMPILER=scorep-gcc -DCMAKE_CXX_COMPILER=scorep-g++
make

algos=( "dp" "cdcl") # "brute" "dp" "dpll" "brutep" "dpllp" "dpp"
inputs=( "../test/data/input_8_7.txt" ) #"../test/data/input_2_2.txt" "../test/data/input_3_3.txt" "../test/data/input_3_5.txt"

for value in "${algos[@]}" 
do
  for input in "${inputs[@]}"
  do
    echo "${value} -- ${input}"
    mpirun --bind-to core --map-by core ./SATMPI -a "${value}" -f "${input}"
  done
done
