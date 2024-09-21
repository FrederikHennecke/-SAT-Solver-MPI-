cmake_minimum_required(VERSION 3.14)

option(BUILD_TESTS "Build the tests" ON)

set(SAT_PROJECT_NAME
        SATMPI
)
set(SAT_SOURCE_DIR
        src
)
set(SAT_SOURCE
        ${SAT_SOURCE_DIR}/main.cpp
        src/algorithms.h
        src/algorithms/Sequ/DPLL.cpp
        src/algorithms/Sequ/DPLL.h
        src/algorithms/Sequ/DP.cpp
        src/algorithms/Sequ/DP.h
        src/algorithms/Sequ/CDCL.cpp
        src/algorithms/Sequ/CDCL.h
        src/algorithms/Sequ/bruteforce.cpp
        src/algorithms/Sequ/bruteforce.h
        src/algorithms/Sequ/DP.cpp
        src/algorithms/Sequ/DP.h
        src/algorithms/Paral/algos.h
        src/algorithms/Paral/pBrute.h
        src/algorithms/Paral/pBrute.cpp
        src/algorithms/Paral/pDPLL.h
        src/algorithms/Paral/pDPLL.cpp
        src/algorithms/Paral/pDP.h
        src/algorithms/Paral/pDP.cpp
        src/algorithms/Paral/pCDCL.h
        src/algorithms/Paral/pCDCL.cpp
)

set( CMAKE_CXX_FLAGS_DEBUG_INIT "-fstack-protector" )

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
        cxxopts
        GIT_REPOSITORY https://github.com/jarro2783/cxxopts.git
        GIT_TAG 59656709c0c58fcd0ed18b38e02938dbe05284c5
)
FetchContent_MakeAvailable(cxxopts)

###########
# Project #
###########
add_executable(${SAT_PROJECT_NAME} ${SAT_SOURCE})

find_package(MPI REQUIRED)
find_package(OpenMP REQUIRED)

foreach(LIBRARY ${SAT_LIBRARIES})
    add_subdirectory("${SAT_LIBRARIES_DIR}/${LIBRARY}")
endforeach(LIBRARY)
target_link_libraries(${SAT_PROJECT_NAME} ${SAT_LIBRARIES})
target_link_libraries(${SAT_PROJECT_NAME}  cxxopts::cxxopts)
target_link_libraries(${SAT_PROJECT_NAME}  OpenMP::OpenMP_CXX)
if (OPENMP_FOUND)
    set (CMAKE_C_FLAGS "${CMAKE_C_FLAGS} ${OpenMP_C_FLAGS}")
    set (CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} ${OpenMP_CXX_FLAGS}")
    set (CMAKE_EXE_LINKER_FLAGS "${CMAKE_EXE_LINKER_FLAGS} ${OpenMP_EXE_LINKER_FLAGS}")
endif()
target_link_libraries(${SAT_PROJECT_NAME}  MPI::MPI_CXX)


if(1)
    include(FetchContent)
    FetchContent_Declare(
        googletest
        GIT_REPOSITORY https://github.com/google/googletest.git
        GIT_TAG 33af80a883ddc33d9c0fac0a5b4578301efb18de
    )
    # For Windows: Prevent overriding the parent project's compiler/linker settings
    set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
    FetchContent_MakeAvailable(googletest)
    include (CTest)


    if (NOT (TARGET gtest AND TARGET gtest_main))
        message(FATAL_ERROR "gtest and gtest_main targets NOT found")
    endif()

    enable_testing()

    macro(m_add_test TESTNAME)
        add_executable(${TESTNAME} ${ARGN})
        target_link_libraries(${TESTNAME} GTest::gtest_main GTest::gmock)
        target_link_libraries(${SAT_PROJECT_NAME} OpenMP::OpenMP_CXX)
        if (OPENMP_FOUND)
            set (CMAKE_C_FLAGS "${CMAKE_C_FLAGS} ${OpenMP_C_FLAGS}")
            set (CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} ${OpenMP_CXX_FLAGS}")
            set (CMAKE_EXE_LINKER_FLAGS "${CMAKE_EXE_LINKER_FLAGS} ${OpenMP_EXE_LINKER_FLAGS}")
        endif()
        target_link_libraries(${TESTNAME}  MPI::MPI_CXX)
    endmacro()

    macro(m_add_test_with_libs TESTNAME)
        set(flags)
        set(args)
        set(listArgs SOURCES LIBRARIES)

        cmake_parse_arguments(arg "${flags}" "${args}" "${listArgs}" ${ARGN})

        add_executable(${TESTNAME} ${arg_SOURCES})
        target_link_libraries(${TESTNAME} PUBLIC GTest::gtest_main GTest::gmock ${arg_LIBRARIES})
    endmacro()

    m_add_test_with_libs(
            test_with_libs
            SOURCES
                src/algorithms.h
                src/algorithms/Sequ/CDCL.cpp
                src/algorithms/Sequ/DP.cpp
                src/algorithms/Sequ/DPLL.cpp
                src/algorithms/Sequ/bruteforce.cpp
                src/algorithms/Paral/algos.h
                src/algorithms/Paral/pBrute.cpp
                src/algorithms/Paral/pDPLL.cpp
                src/algorithms/Paral/pDP.cpp
                src/algorithms/Paral/pCDCL.cpp
                test/unitTest.cpp
            LIBRARIES
                OpenMP::OpenMP_CXX
                MPI::MPI_CXX
    )
    add_custom_target(
            test_memcheck
            COMMAND ${CMAKE_CTEST_COMMAND} --force-new-ctest-process --test-action memcheck
            COMMAND ${CMAKE_COMMAND} -E cat "${CMAKE_BINARY_DIR}/Testing/Temporary/MemoryChecker.*.log"
            WORKING_DIRECTORY "${CMAKE_BINARY_DIR}")
endif()

target_link_libraries(${SAT_PROJECT_NAME}  MPI::MPI_CXX)
