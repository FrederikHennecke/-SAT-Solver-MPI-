#!/bin/bash
#SBATCH --partition medium
module load cmake
module load openmpi
module load python
mkdir -p build && cd build
cmake ..
make
python ../test/benchmark.py