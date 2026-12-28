cmake_minimum_required(VERSION 3.10)
project(SafeInt VERSION 3.0.30)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED True)

# The source files, and the functions that define the tests, are here
include(../SafeIntTests.cmake)
enable_testing()

# test for g++
find_program(GCC_PLUS_PLUS "g++")

if(NOT GCC_PLUS_PLUS)
    message(STATUS "Skipping g++ testing")
    return()
endif()

message(STATUS "g++ available, configuring g++ tests")
set(CMAKE_CXX_COMPILER ${GCC_PLUS_PLUS})

# The C library tests have .c files, which need the matching C compiler.
# Otherwise, they are built with the system default (cc), which may be a
# different compiler that doesn't accept the options used here.
find_program(GCC_C "gcc")

if(GCC_C)
    set(CMAKE_C_COMPILER ${GCC_C})
endif()

# the standard level is already at C++11, which is what we need for runtime tests
add_compile_options(-O3 -ftrapv)

# Runtime tests
# Note - -fsanitize=undefined isn't currently working with g++ and cmake
# if you go build from the old makefile in Test/GccTest, it does work
# -fsanitize-trap=undefined does work in clang++, so we have coverage there
safeint_add_runtime_tests(gcc "")

# gcc only drops writes made through the wrong pointer type at -O2, -O3 hides the problem
safeint_add_c_runtime_test(gcc "" -O2)

safeint_add_full_runtime_tests(gcc)

# Compile time tests
safeint_add_compile_test(CompileTest_gcc -Wall)

foreach(version 14 17 20 23)
    safeint_add_compile_test(CompileTest_gcc${version} -Wall -std=c++${version})
endforeach()

safeint_add_compile_test(CompileTest_gcc14_NoEH -Wall -std=c++14 -fno-exceptions)
safeint_add_multiply_compile_tests(gcc -Wall)
safeint_add_cxx98_compile_test(gcc -Wall)
safeint_add_c_compile_test(gcc -Wall)
