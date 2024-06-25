#!/bin/bash
#SBATCH --partition medium
#SBATCH -N 4
#SBATCH -n 4
#SBATCH --ntasks-per-node=1
module load cmake
module load openmpi
module load gcc
module load python
mkdir -p build && cd build
cmake .. 
make

mpirun -np 2 ./SATMPI -a dpllp -f ../test/data/input_3_3.txt

#venv/bin/python3 benchmark.py