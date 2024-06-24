#!/bin/bash
#SBATCH --partition medium
#SBATCH -N 4
#SBATCH -n 4
#SBATCH --ntasks-per-node=1
export SCOREP_ENABLE_TRACING=true
module load cmake
module load openmpi
module load scorep
module load gcc
module load python
module load otf2 
module load cubew 
mkdir -p build && cd build
SCOREP_WRAPPER=off cmake .. -DCMAKE_C_COMPILER=scorep-gcc -DCMAKE_CXX_COMPILER=scorep-g++
make
mpirun -np 2 ./SATMPI -a dpll -f ../test/data/input_3_3.txt
#venv/bin/python3 benchmark.py