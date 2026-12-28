# The source files and targets shared by the clang, gcc and msvc tests.
# Each compiler's CMakeLists.txt supplies only the options for that compiler.
# To add a source file to the tests, add it here.

option(SAFEINT_TEST_FULL "Also run the clang and gcc runtime tests at several optimization levels" OFF)

set(SAFEINT_TEST_DIR ${CMAKE_CURRENT_LIST_DIR})
set(SAFEINT_C_TEST_DIR ${SAFEINT_TEST_DIR}/c_safe_math)

# Used by both the SafeInt and the C library runtime tests
set(SAFEINT_TEST_CASES
    ${SAFEINT_TEST_DIR}/AddTestCase.cpp
    ${SAFEINT_TEST_DIR}/DivTestCase.cpp
    ${SAFEINT_TEST_DIR}/MultTestCase.cpp
    ${SAFEINT_TEST_DIR}/SubTestCase.cpp
)

# AlignVerify.cpp is only in the default test, see safeint_add_runtime_tests
set(SAFEINT_RUNTIME_SOURCES
    ${SAFEINT_TEST_CASES}
    ${SAFEINT_TEST_DIR}/AddVerify.cpp
    ${SAFEINT_TEST_DIR}/CastVerify.cpp
    ${SAFEINT_TEST_DIR}/DivVerify.cpp
    ${SAFEINT_TEST_DIR}/IncDecVerify.cpp
    ${SAFEINT_TEST_DIR}/ModVerify.cpp
    ${SAFEINT_TEST_DIR}/MultVerify.cpp
    ${SAFEINT_TEST_DIR}/ShiftVerify.cpp
    ${SAFEINT_TEST_DIR}/SubVerify.cpp
    ${SAFEINT_TEST_DIR}/TestMain.cpp
    ${SAFEINT_TEST_DIR}/TestMain.h
    ${SAFEINT_TEST_DIR}/../SafeInt.hpp
)

set(SAFEINT_COMPILE_SOURCES
    ${SAFEINT_TEST_DIR}/CompileTest.cpp
    ${SAFEINT_TEST_DIR}/ConstExpr.cpp
    ${SAFEINT_TEST_DIR}/CleanCompile.cpp
    ${SAFEINT_TEST_DIR}/../SafeInt.hpp
)

set(SAFEINT_C_RUNTIME_SOURCES
    ${SAFEINT_TEST_CASES}
    ${SAFEINT_C_TEST_DIR}/safe_math_test.c
    ${SAFEINT_C_TEST_DIR}/safe_math_test.h
    ${SAFEINT_C_TEST_DIR}/safe_math_test_add.cpp
    ${SAFEINT_C_TEST_DIR}/safe_math_test_div.cpp
    ${SAFEINT_C_TEST_DIR}/safe_math_test_mult.cpp
    ${SAFEINT_C_TEST_DIR}/safe_math_test_sub.cpp
    ${SAFEINT_C_TEST_DIR}/safe_math_test_types.cpp
    ${SAFEINT_TEST_DIR}/../safe_math.h
    ${SAFEINT_TEST_DIR}/../safe_math_impl.h
)

set(SAFEINT_C_COMPILE_SOURCES
    ${SAFEINT_C_TEST_DIR}/safe_math_compile.c
    ${SAFEINT_C_TEST_DIR}/compile_test.c
    ${SAFEINT_TEST_DIR}/../safe_math.h
    ${SAFEINT_TEST_DIR}/../safe_math_impl.h
)

# In all of these, any arguments after the named ones are compiler options.

# An executable that is run as a test, and fails if it prints an error
function(safeint_add_test_executable name)
    add_executable(${name} ${ARGN})
    add_test(NAME ${name} COMMAND ${name})
    set_tests_properties(${name} PROPERTIES FAIL_REGULAR_EXPRESSION "Error")
endfunction()

# The SafeInt runtime tests:
# SafeIntTest_<compiler>             - the best option this platform has, typically int128
# SafeIntTest_<compiler>_NoIntrinsic - the older, less efficient code that can't use
#                                      either int128 or intrinsics
# SafeIntTest_<compiler>_NoInt128    - intrinsics if we have them, else the same as NoIntrinsic
#
# suffix is added to the end of each name, and can be empty
function(safeint_add_runtime_tests compiler suffix)
    set(name SafeIntTest_${compiler}${suffix})
    safeint_add_test_executable(${name} ${SAFEINT_RUNTIME_SOURCES} ${SAFEINT_TEST_DIR}/AlignVerify.cpp)
    target_compile_definitions(${name} PRIVATE SAFEINT_TEST_ALIGN)
    target_compile_options(${name} PRIVATE ${ARGN})

    set(name SafeIntTest_${compiler}_NoIntrinsic${suffix})
    safeint_add_test_executable(${name} ${SAFEINT_RUNTIME_SOURCES})
    target_compile_definitions(${name} PRIVATE SAFEINT_USE_INTRINSICS=0 SAFEINT_HAS_INT128=0)
    target_compile_options(${name} PRIVATE ${ARGN})

    # The Microsoft compiler does not have int128, so this would repeat the default test
    if(NOT compiler STREQUAL "msvc")
        set(name SafeIntTest_${compiler}_NoInt128${suffix})
        safeint_add_test_executable(${name} ${SAFEINT_RUNTIME_SOURCES})
        target_compile_definitions(${name} PRIVATE SAFEINT_HAS_INT128=0)
        target_compile_options(${name} PRIVATE ${ARGN})
    endif()
endfunction()

# The C library runtime test, safe_math_test_<compiler>
function(safeint_add_c_runtime_test compiler suffix)
    set(name safe_math_test_${compiler}${suffix})
    safeint_add_test_executable(${name} ${SAFEINT_C_RUNTIME_SOURCES})
    target_compile_options(${name} PRIVATE ${ARGN})
endfunction()

# Compilation tests, these are good if they just build
function(safeint_add_compile_test name)
    add_executable(${name} ${SAFEINT_COMPILE_SOURCES})
    target_compile_options(${name} PRIVATE ${ARGN})
endfunction()

# clang and gcc only.
# CompileTest_<compiler>14 uses int128 for multiplication on most platforms. These check
# that the intrinsics, and the older code, also work with constexpr.
function(safeint_add_multiply_compile_tests compiler)
    safeint_add_compile_test(CompileTest_${compiler}14_NoInt128 ${ARGN} -std=c++14)
    target_compile_definitions(CompileTest_${compiler}14_NoInt128 PRIVATE SAFEINT_HAS_INT128=0)

    safeint_add_compile_test(CompileTest_${compiler}14_NoIntrinsic ${ARGN} -std=c++14)
    target_compile_definitions(CompileTest_${compiler}14_NoIntrinsic PRIVATE
        SAFEINT_USE_INTRINSICS=0 SAFEINT_HAS_INT128=0)
endfunction()

function(safeint_add_c_compile_test compiler)
    add_executable(safe_math_compile_${compiler} ${SAFEINT_C_COMPILE_SOURCES})
    target_compile_options(safe_math_compile_${compiler} PRIVATE ${ARGN})
endfunction()

# clang and gcc only.
# Probe whether the C++ standard library headers are still usable under
# -std=c++98.  As of gcc 13 / libstdc++ 13, even <cstdint> hard-errors
# under c++98 mode (#error in <bits/c++0x_warning.h>), so the c++98
# CompileTest target is unbuildable on those toolchains. clang on Linux uses
# libstdc++ by default, so it inherits this restriction.
function(safeint_add_cxx98_compile_test compiler)
    string(TOUPPER ${compiler} upper_name)
    set(has_cpp98 SAFEINT_${upper_name}_HAS_CPP98)

    if(NOT DEFINED ${has_cpp98})
        try_compile(${has_cpp98}
            ${CMAKE_CURRENT_BINARY_DIR}/cxx98_probe
            ${SAFEINT_TEST_DIR}/cxx98_probe.cpp
            COMPILE_DEFINITIONS -std=c++98)
    endif()

    if(${has_cpp98})
        safeint_add_compile_test(CompileTest_${compiler}98
            -D SAFEINT_USE_CPLUSCPLUS_98 ${ARGN} -std=c++98 -fno-exceptions)
    else()
        message(STATUS "Skipping CompileTest_${compiler}98: c++98 headers not usable on this toolchain")
    endif()
endfunction()

# clang and gcc only, does nothing unless configured with -DSAFEINT_TEST_FULL=ON
#
# Repeats every runtime test at several optimization levels, built the way users
# build, without -ftrapv or sanitizers. Those options define what happens on
# signed overflow, so they can hide a problem that only appears when the
# optimizer assumes that overflow cannot happen.
#
# There is no O0, because it is optimization that exposes undefined behavior.
# O3 does not replace O2, some problems only show up at O2.
function(safeint_add_full_runtime_tests compiler)
    if(NOT SAFEINT_TEST_FULL)
        return()
    endif()

    # Do not inherit the options that the other tests use
    get_property(saved_options DIRECTORY PROPERTY COMPILE_OPTIONS)
    set_property(DIRECTORY PROPERTY COMPILE_OPTIONS "")

    foreach(level O2 O3 Os)
        safeint_add_runtime_tests(${compiler} _${level} -${level})
        safeint_add_c_runtime_test(${compiler} _${level} -${level})
    endforeach()

    set_property(DIRECTORY PROPERTY COMPILE_OPTIONS "${saved_options}")
endfunction()
