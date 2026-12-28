cmake_minimum_required(VERSION 3.10)
project(SafeInt VERSION 3.0.30)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED True)

# The source files, and the functions that define the tests, are here
include(../SafeIntTests.cmake)
enable_testing()

# test for cl.exe
find_program(MSVC_CL "cl.exe")

if(NOT MSVC_CL)
    message(STATUS "Skipping MSVC testing")
    return()
endif()

message(STATUS "MSVC available, configuring MSVC tests")
set(CMAKE_CXX_COMPILER ${MSVC_CL})

# the standard level is already at C++11, which is what we need for runtime tests
# /permissive- rejects non-portable code that the compiler otherwise allows.
# It is already the default for C++20 and later.
# 4738 is only for 32-bit, storing a float in memory might be slower.
# The Windows headers also cause this one.
add_compile_options(/Wall /permissive- /wd4710 /wd4711 /wd4738)

# Runtime tests
safeint_add_runtime_tests(msvc "")
safeint_add_c_runtime_test(msvc "" /wd4464)
target_sources(safe_math_test_msvc PRIVATE ${SAFEINT_C_TEST_DIR}/compile_test.c)

# Compile time tests
safeint_add_compile_test(CompileTest_msvc /wd4711 /wd4710)
safeint_add_compile_test(CompileTest_msvc14 /std:c++14 /wd4711)
safeint_add_compile_test(CompileTest_msvc17 /std:c++17)
safeint_add_compile_test(CompileTest_msvc20 /std:c++20)
safeint_add_compile_test(CompileTest_msvc23 /std:c++latest)
safeint_add_compile_test(CompileTest_msvc_noexcept /wd4711 /wd4710 /EHsc)
safeint_add_c_compile_test(msvc -Wall /wd4464)
