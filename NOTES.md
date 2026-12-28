# Temporary handoff notes: DELETE THIS FILE BEFORE MERGING

These notes carry the state of the `weverything` branch from a Mac to a Windows computer (and Linux), for David and for Claude Code. When the checklist is done, run `git rm NOTES.md`, commit, and push.

## To start on Windows

Check out the `weverything` branch, start Claude Code in the project directory, and say:

> Read NOTES.md and work through the Windows checklist.

## Ground rules

- `SafeInt.hpp`, `safe_math.h` and `safe_math_impl.h` are the product. They need to stay stable. Explain any change to them and get David's approval first.
- Test and CMake files can be changed more freely, but show the change.
- David commits and pushes, unless he asks otherwise.
- Do not silence a warning just to get a clean build. Find out what it means first. Two warnings on the Mac led to a real bug and to a test that never ran.

## Branches

`weverything` is built on top of `full-runtime-tests`, which is built on `master` (3.0.30). Neither is merged. Merge `full-runtime-tests` first. If it is squash-merged, rebase this branch with:

    git fetch
    git rebase --onto origin/master 32b7dba weverything

## What changed

In `full-runtime-tests`:

- Source lists and test targets are in one file, `Test/SafeIntTests.cmake`. Each compiler's `CMakeLists.txt` has only its own options.
- `-DSAFEINT_TEST_FULL=ON` adds clang and gcc runtime tests at `-O2`, `-O3` and `-Os`, without `-ftrapv` or sanitizers. It does nothing for Visual Studio.
- README and helpfile updates. An unused `Test/CMakeLists.txt` was removed.

In `weverything`:

- `SafeInt.hpp`, three lines:
  - `DivisionNegativeCornerCaseHelper::NegativeCornerCase` is now `SAFEINT_CONSTEXPR14`. Before, `constexpr SafeInt<int> b = 10u / SafeInt<int>(-2);` did not compile.
  - Two `(T)( -t )` casts, in `NegativeThrow` and `Negative`, to silence a clang warning. The value does not change.
- `Test/ConstExpr.cpp`:
  - The C++14 tests now run for C++14 **and later**. Before, C++17, 20 and 23 skipped them.
  - New tests: `TestUnsignedDivNegative` and `TestMultiplyHelpers`.
  - Multiplication checks are skipped only for Visual Studio with intrinsics, because the Microsoft intrinsics are not constexpr. `TestMultiplyHelpers` covers the helpers that do not need intrinsics.
- `PreDecTestUint8` is now called. It never ran before.
- Test functions used in only one file are now `static`, so that a compiler can warn if one is never called.
- The Visual Studio 2015 and 2017 projects, and `Test/ConstExpr_Intrinsics.cpp`, are deleted. CMake is the only build.
- `/permissive-` was added to all the Visual Studio builds.

## What has been tested

On a Mac with Apple clang 21, everything builds without warnings and all 32 tests pass. On that Mac, g++ is also Apple clang.

**Not tested: any Visual Studio compiler, and real gcc.** For Visual Studio, only the generated compile commands were checked.

## Windows checklist

Use a Developer Command Prompt for Visual Studio, so that `cl.exe` is found. From the project directory:

    rmdir /s /q build
    mkdir build
    cd build
    cmake -DCLANG_PLUS_PLUS=OFF -DGCC_PLUS_PLUS=OFF ..
    cmake --build . --config Debug
    cmake --build . --config Release
    ctest -C Debug --output-on-failure
    ctest -C Release --output-on-failure

The two `OFF` options skip clang and gcc if they are installed. The Visual Studio generator ignores the compiler that our CMake files select, so those tests would be built with cl.exe and options it does not understand.

- [ ] The `cmake` output says "MSVC available, configuring MSVC tests"
- [ ] Debug builds. Write down any warnings (the tests use `/Wall`, so there may be some from the system headers)
- [ ] Release builds
- [ ] `ctest` passes in Debug: 3 tests (`SafeIntTest_msvc`, `SafeIntTest_msvc_NoIntrinsic`, `safe_math_test_msvc`)
- [ ] `ctest` passes in Release: the same 3 tests
- [ ] Repeat for 32-bit, with `cmake -A Win32` in a separate build directory. There, SafeInt does not use intrinsics at all

### Where problems are most likely

1. `Test/ConstExpr.cpp`, in `CompileTest_msvc14`, `17`, `20` and `23`. Many of its checks are new to C++17 and later.
2. `TestMultiplyHelpers` with intrinsics on. This was only simulated on the Mac.
3. `/permissive-` errors. `Test/AlignVerify.cpp` is the best suspect, because the old projects never built it.
4. Warnings about unused `static` functions in the test files. Check whether the function should be called before removing it.

### Known problem, not fixed yet

`CompileTest_msvc_noexcept` does not do what its name says. It passes `/EHsc`, which turns exceptions **on**. To test without exceptions, `/EHsc` has to be removed, and CMake may also be adding it through `CMAKE_CXX_FLAGS`. Decide what to do about it once the rest works.

## Linux checklist

    rm -rf build && mkdir build && cd build
    cmake -DSAFEINT_TEST_FULL=ON ..
    make -j8
    ctest --output-on-failure

- [ ] `g++ --version` shows real gcc, not clang
- [ ] The build has no errors. Write down any warnings
- [ ] `ctest` passes: 32 tests with both compilers, or 16 with one

`Test/ConstExpr.cpp` already skips two division checks for gcc ("gcc is not happy with this one"). gcc may object to more, now that these tests also run for C++17 and later.

### 32-bit on Linux (optional)

This works on an Intel or AMD computer, not on ARM. 64-bit Linux normally runs 32-bit programs directly, but the 32-bit libraries have to be installed. On Debian or Ubuntu:

    sudo apt install gcc-multilib g++-multilib

Then, from the project directory:

    mkdir build32 && cd build32
    cmake -DCMAKE_C_FLAGS=-m32 -DCMAKE_CXX_FLAGS=-m32 -DSAFEINT_TEST_FULL=ON ..
    make -j8
    ctest --output-on-failure

- [ ] 32-bit `ctest` passes

It is worth doing because there is no int128 in 32-bit code, so the default build uses the compiler's builtin functions, and `long` and `size_t` are 32 bits. On the Mac, eight of the test files were compiled for 32-bit Intel without warnings, but nothing was linked or run.

If something fails, check these first. Neither would be a mistake in the integer math:

- Floating point casts: 32-bit gcc uses the older x87 instructions, which keep extra precision. See if it still fails with `-m32 -msse2 -mfpmath=sse`.
- clang fails to link with `__mulodi4` undefined: older versions of clang need its own runtime library for this, `-rtlib=compiler-rt`.

Delete `build32` afterwards, because `.gitignore` only covers `build/`.

## Results

Write results here, with the compiler version, so they carry back to the other computers.

| System | Compiler version | Result |
|---|---|---|
| Mac (ARM) | Apple clang 21 | 32 of 32 pass, no warnings |
| Windows x64 | | |
| Windows 32-bit | | |
| Linux 64-bit | | |
| Linux 32-bit | | |
