# SafeInt
SafeInt is a class library for C++ that manages integer overflows.

As of July, 2022, there is also a C library that checks casting, multiplication, division, addition and subtraction for all combinations of signed and unsigned 32-bit and 64-bit integers. The C library has been validated against the same test vectors as SafeInt. It consists of two files, safe_math.h, and safe_math_impl.h.

Now updated to keep the entire history of the class from the time it first was checked into CodePlex. 

March, 2018 - added support for constexpr, also enforcing a requirement that --std=c++11 or --std=c++14
has to be used for gcc or clang, minimum Visual Studio compiler version TBD.

Note - I do not accept pull requests for the core header, but may for test files, etc. The best thing to do is to give me a bit of sample code that allows me to repro the problem, and I'll fix it in the same style as the rest of the library. It's also critical that this library remain stable, so I will be conservative with changes.

My bug priority is as follows:

0) It either accepts invalid math, or throws with valid math. These have been very rare, but I try to turn these around in hours, not days.
1) There might be a way to make things more efficient - for example, a pending bug to use intrinsics is something I'll take.
1a) There's a cool new thing in the standard you'd like me to support, for example constexpr support was added most recently.
2) You are trying to use the library in an unsupported environment, and you'd like changes so it builds cleanly with your compiler settings. Depending on what this entails, I'll do my best to work with these.
3) The code could be tidier - while the goal is to use very clean, standard C++, it's nearly 7300 LOC, and it isn't perfect. I might take these if I happen to be making changes in that area. Or if you can show me that a change results in more efficient assembly, which makes it category (1).

Note - the large Archive directory tree has been moved to the archive branch, and deleted from master. It is only of dubious historical interest.

## Building and running the tests

SafeInt is header-only, so there is nothing to build in order to use it. To build and run the tests on Linux or a Mac, start from the project directory:

```sh
mkdir build
cd build
cmake ..
make -j8
ctest --output-on-failure
```

The tests are built with each of clang++, g++ and cl.exe that CMake finds. The `cmake` output shows which ones were skipped. On a Mac, g++ is normally another name for Apple clang.

### Options

Pass options to `cmake`, for example `cmake -DSAFEINT_TEST_FULL=ON ..`

| Option | Default | Purpose |
|---|---|---|
| `SAFEINT_TEST_FULL` | `OFF` | Also run the clang and gcc runtime tests at `-O2`, `-O3` and `-Os`, without `-ftrapv` or sanitizers. This takes longer to build. Please use it when changing the headers, because some problems only show up when the optimizer takes advantage of undefined behavior. |
| `SAFEINT_BUILD_TESTING` | `ON`, or `OFF` when SafeInt is part of another CMake project | Build the tests. Turn this off if you only want to install the headers. |

To list the options and their current values, run `cmake -LH ..` from the build directory.

### Adding a test file

The source files and test targets shared by all the compilers are in `Test/SafeIntTests.cmake`. The `CMakeLists.txt` for each compiler has only the options for that compiler.
