module load cmake
module load openmpi
mkdir -p build && cd build
cmake ..
make
