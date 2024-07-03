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

inputs=(
  "../test/data4/40bits_10.dimacs.cnf"
)

#inputs=( 
#  "../test/data4/38bits_10.dimacs.cnf" 
#  "../test/data4/40bits_10.dimacs.cnf" 
#  "../test/data4/42bits_12.dimacs.cnf" 
#  "../test/data4/44bits_11.dimacs.cnf" 
#  "../test/data4/46bits_11.dimacs.cnf" 
#  "../test/data4/46bits_12.dimacs.cnf" 
#  "../test/data4/46bits_14.dimacs.cnf" 
#  "../test/data4/48bits_11.dimacs.cnf" 
#  "../test/data4/48bits_12.dimacs.cnf" 
#  "../test/data4/48bits_13.dimacs.cnf" 
#  "../test/data4/48bits_14.dimacs.cnf" )

algos=( "cdcl" "dpll" ) # "brute" "dp" "dpll" "brutep" "dpllp" 

#mpirun --bind-to core --map-by core  ./SATMPI -a dpll -f ../test/data/input_1_1.txt
#mpirun --bind-to core --map-by core  ./test_with_libs

for value in "${algos[@]}" 
do
  for input in "${inputs[@]}"
  do
    echo "mpirun -N 1 -n 1 ./SATMPI -a ${value} -f ${input}"
    mpirun --bind-to core --map-by core  ./SATMPI -a "${value}" -f "${input}"
  done
done
