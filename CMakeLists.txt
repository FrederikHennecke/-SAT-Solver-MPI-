cmake_minimum_required(VERSION 3.14)

set(SAT_PROJECT_NAME
        SATMPI
)
set(SAT_SOURCE_DIR
        src
)
set(SAT_SOURCE
        ${SAT_SOURCE_DIR}/main.cpp
        src/algorithms/DPLL.cpp
        src/algorithms/DPLL.h
        src/algorithms/CDCL.cpp
        src/algorithms/CDCL.h
        src/algorithms/template_algo.h
        src/algorithms/utils.h
)
set(SAT_LIBRARIES_DIR
        libs
)

set(LIBRARY_NAME
        SATMPI
)
project(${SAT_PROJECT_NAME})


# GoogleTest requires at least C++14
set(CMAKE_CXX_STANDARD 14)
set(CMAKE_CXX_STANDARD_REQUIRED ON)


include(FetchContent)
FetchContent_Declare(
        googletest
        GIT_REPOSITORY https://github.com/google/googletest.git
        GIT_TAG 33af80a883ddc33d9c0fac0a5b4578301efb18de
)
# For Windows: Prevent overriding the parent project's compiler/linker settings
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(googletest)
enable_testing()

FetchContent_Declare(
        cxxopts
        GIT_REPOSITORY https://github.com/jarro2783/cxxopts.git
        GIT_TAG 59656709c0c58fcd0ed18b38e02938dbe05284c5
)
FetchContent_MakeAvailable(cxxopts)

###########
# Project #
###########
add_executable(${SAT_PROJECT_NAME} ${SAT_SOURCE})

# find_package(MPI REQUIRED)
find_package(OpenMP REQUIRED)

foreach(LIBRARY ${SAT_LIBRARIES})
    add_subdirectory("${SAT_LIBRARIES_DIR}/${LIBRARY}")
endforeach(LIBRARY)
target_link_libraries(${SAT_PROJECT_NAME} ${SAT_LIBRARIES})
target_link_libraries(${SAT_PROJECT_NAME}  cxxopts::cxxopts)

if (NOT (TARGET gtest AND TARGET gtest_main))
    message(FATAL_ERROR "gtest and gtest_main targets NOT found")
endif()