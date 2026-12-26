cmake_minimum_required(VERSION 3.10)
project(SafeInt_clang VERSION 3.0.30)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED True)

# The source files, and the functions that define the tests, are here
include(../SafeIntTests.cmake)
enable_testing()

# test for clang++
find_program(CLANG_PLUS_PLUS "clang++")

if(NOT CLANG_PLUS_PLUS)
    message(STATUS "Clang compiler not available, skipping")
    return()
endif()

message(STATUS "clang++ available, configuring clang tests")
set(CMAKE_CXX_COMPILER ${CLANG_PLUS_PLUS})

# The C library tests have .c files, which need the matching C compiler.
# Otherwise, they are built with the system default (cc), which may be a
# different compiler that doesn't accept the options used here.
find_program(CLANG_C "clang")

if(CLANG_C)
    set(CMAKE_C_COMPILER ${CLANG_C})
endif()

# the standard level is already at C++11, which is what we need for runtime tests
add_compile_options(-O3 -ftrapv)

# Runtime tests
# Coverage will vary, depending on the capabilities of the platform.
# We cannot force coverage for options that aren't supported.
safeint_add_runtime_tests(clang "" -Werror -fsanitize=undefined -fsanitize-trap=undefined)

safeint_add_c_runtime_test(clang ""
    -Wall
    -Wextra
    -Werror
    -Wno-old-style-cast
    # Ignore warning about using long long
    -Wno-c++98-compat-pedantic
    # Do not care if the test harness isn't padded precisely
    -Wno-padded
    # This should be a false positive, nodiscard is wrapped in detection logic
    # Note - this warning is -Wno-cxx-attribute-extension on v14 on Apple
    # but is -Wc++17-attribute-ext on v15 on Linux
    # Not worried about -Wglobal-constructors in test code
    -Wno-global-constructors
    # Enable this when upgrading to new compiler version, or if just want to check
    # -Weverything
)

safeint_add_full_runtime_tests(clang)

# Compile time tests
set(warnings -Wall -Wextra -Werror)

safeint_add_compile_test(CompileTest_clang ${warnings})

foreach(version 14 17 20 23)
    safeint_add_compile_test(CompileTest_clang${version} ${warnings} -std=c++${version})
endforeach()

foreach(version 14 17)
    safeint_add_compile_test(CompileTest_clang${version}_NoEH ${warnings} -std=c++${version} -fno-exceptions)
endforeach()

safeint_add_multiply_compile_tests(clang ${warnings})
safeint_add_cxx98_compile_test(clang ${warnings})

safeint_add_c_compile_test(clang
    -Wall
    -Wextra
    -Wincompatible-pointer-types
    -Wreserved-identifier
    -Wdeclaration-after-statement
    -Wc++98-compat
    -Werror
    # As per clang documentation, enable this periodically to check, -Wall, -Wextra
    # won't give you experimental warnings.
    #   -Weverything
)
