// Copyright (c) Microsoft Corporation. All rights reserved.
// Licensed under the MIT License.

#include "TestMain.h"
#include "TestCase.h"

template <typename T, typename U>
void SubVerifyBase(const char* types)
{
    TestVector< T, U, OpType::Sub > tests;
    TestCase< T, U, OpType::Sub > test = tests.GetNext();

    while (!tests.Done())
    {
        T ret;
        if (SafeSubtract(test.x, test.y, ret) != test.fExpected)
        {
            std::string msg = std::string("Error in case ") + types;
            err_msg(msg.c_str(), test.x, test.y, test.fExpected);
        }

        // Now test throwing version
        bool fSuccess = true;
        SafeInt<T> si(test.x);
        try
        {
            si -= test.y;
        }
        catch (...)
        {
            fSuccess = false;
        }

        if (fSuccess != test.fExpected)
        {
            std::string msg = std::string("Error in case ") + types + " throw (1): ";
            err_msg(msg.c_str(), test.x, test.y, test.fExpected);
        }

        // If it threw, the original value must be left alone
        if (!fSuccess && *si.data_ptr() != test.x)
        {
            std::string msg = std::string("Error in case ") + types + " value changed after throw: ";
            err_msg(msg.c_str(), test.x, test.y, test.fExpected);
        }

        // Also need to test the version that assigns back out
        // to a plain int, as it has different logic
        fSuccess = true;
        try
        {
            T x(test.x);
            x -= SafeInt<U>(test.y);
        }
        catch (...)
        {
            fSuccess = false;
        }

        if (fSuccess != test.fExpected)
        {
            std::string msg = std::string("Error in case ") + types + " throw (2): ";
            err_msg(msg.c_str(), test.x, test.y, test.fExpected);
        }

        test = tests.GetNext();
    }
}

// Exercises SubtractionState_UintInt642: unsigned 32-bit or smaller - SafeInt<int64_t>.
// Key case: negating INT64_MIN is undefined behavior, so it has to be done as unsigned.
struct SubValue
{
    std::uint32_t x;
    std::int64_t y;
    bool fExpected;
    std::int64_t result;
};

static const SubValue uint32_int64_2_values[] =
{
    { 0,          0,                                 true,  0 },
    { 1,          0,                                 true,  1 },
    { 0xffffffff, 0,                                 true,  0xffffffff },
    { 0,          1,                                 true,  -1 },
    { 0xffffffff, 1,                                 true,  0xfffffffe },
    { 0,          (std::int64_t)0x7fffffffffffffff, true,  (std::int64_t)0x8000000000000001 },
    { 1,          (std::int64_t)0x7fffffffffffffff, true,  (std::int64_t)0x8000000000000002 },
    { 0xffffffff, (std::int64_t)0x7fffffffffffffff, true,  (std::int64_t)0x8000000100000000 },

    { 0,          -1,                                true,  1 },
    { 0xffffffff, -1,                                true,  0x100000000 },
    { 0,          (std::int64_t)0x8000000000000001, true,  (std::int64_t)0x7fffffffffffffff },
    { 1,          (std::int64_t)0x8000000000000001, false, 0 },
    { 1,          (std::int64_t)0x8000000000000002, true,  (std::int64_t)0x7fffffffffffffff },
    { 0xffffffff, (std::int64_t)0x8000000100000000, true,  (std::int64_t)0x7fffffffffffffff },
    { 0xffffffff, (std::int64_t)0x80000000ffffffff, false, 0 },

    { 0,          (std::int64_t)0x8000000000000000, false, 0 },
    { 1,          (std::int64_t)0x8000000000000000, false, 0 },
    { 0xffffffff, (std::int64_t)0x8000000000000000, false, 0 },
};

static void SubVerifyUint32Int64_2()
{
    for (size_t i = 0; i < COUNTOF(uint32_int64_2_values); ++i)
    {
        const SubValue& test = uint32_int64_2_values[i];

        bool fSuccess = true;
        std::int64_t ret = 0;
        try
        {
            ret = test.x - SafeInt<std::int64_t>(test.y);
        }
        catch (...)
        {
            fSuccess = false;
        }

        if (fSuccess != test.fExpected || (fSuccess && ret != test.result))
        {
            err_msg("Error in case uint32_int64_2 throw: ", test.x, test.y, test.fExpected);
        }
    }
}

// On some platforms, std::int64_t is long, and long long is a different type.
// Check that long long also compiles, and gets the right answer.
struct SubLongLongValue
{
    long long x;
    unsigned long long y;
    bool fExpected;
    long long result;
};

static const SubLongLongValue longlong_ulonglong_values[] =
{
    { 0,                                0,                   true,  0 },
    { 6,                                2,                   true,  4 },
    { 0,                                1,                   true,  -1 },
    { -1,                               1,                   true,  -2 },
    { 0x7fffffffffffffff,               0x7fffffffffffffff,  true,  0 },
    { 0x7fffffffffffffff,               0xffffffffffffffff,  true,  (long long)0x8000000000000000 },
    { 0x7ffffffffffffffe,               0xffffffffffffffff,  false, 0 },
    { 0,                                0x8000000000000000,  true,  (long long)0x8000000000000000 },
    { -1,                               0x8000000000000000,  false, 0 },
    { (long long)0x8000000000000000,    0,                   true,  (long long)0x8000000000000000 },
    { (long long)0x8000000000000000,    1,                   false, 0 },
};

static void SubVerifyLongLong()
{
    for (size_t i = 0; i < COUNTOF(longlong_ulonglong_values); ++i)
    {
        const SubLongLongValue& test = longlong_ulonglong_values[i];

        long long ret = 99;
        bool fSuccess = SafeSubtract(test.x, test.y, ret);

        if (fSuccess != test.fExpected || (fSuccess && ret != test.result))
        {
            err_msg("Error in case longlong_ulonglong: ", test.x, test.y, test.fExpected);
        }

        // Now test throwing version
        fSuccess = true;
        ret = 99;
        try
        {
            SafeInt<long long> si(test.x);
            si -= test.y;
            ret = si;
        }
        catch (...)
        {
            fSuccess = false;
        }

        if (fSuccess != test.fExpected || (fSuccess && ret != test.result))
        {
            err_msg("Error in case longlong_ulonglong throw: ", test.x, test.y, test.fExpected);
        }
    }
}

namespace sub_verify
{

void SubVerify()
{
    std::cout << "Verifying Subtraction:" << std::endl;

    // Unsigned int64, unsigned cases
    SubVerifyBase< std::uint64_t, std::uint64_t>("uint64_uint64");
    SubVerifyBase< std::uint64_t, std::uint32_t >("uint64_uint32");
    SubVerifyBase< std::uint64_t, std::uint16_t >("uint64_uint16");
    SubVerifyBase< std::uint64_t, std::uint8_t >("uint64_uint8");

    // Unsigned int64, signed cases
    SubVerifyBase< std::uint64_t, std::int64_t >("uint64_int64");
    SubVerifyBase< std::uint64_t, std::int32_t >("uint64_int32");
    SubVerifyBase< std::uint64_t, std::int16_t >("uint64_int16");
    SubVerifyBase< std::uint64_t, std::int8_t >("uint64_int8");

    /////////////////////////////////////
    SubVerifyBase< std::uint32_t, std::uint64_t >("uint32_uint64");
    SubVerifyBase< std::uint32_t, std::uint32_t >("uint32_uint32");
    SubVerifyBase< std::uint32_t, std::int64_t >("uint32_int64");
    SubVerifyBase< std::uint32_t, std::int32_t >("uint32_int32");

    SubVerifyBase< std::int32_t, std::uint64_t >("int32_uint64");
    SubVerifyBase< std::int32_t, std::uint32_t >("int32_uint32");
    SubVerifyBase< std::int32_t, std::int64_t >("int32_int64");
    SubVerifyBase< std::int32_t, std::int32_t >("int32_int32");

    // Unsigned int8, unsigned cases
    SubVerifyBase< std::uint8_t, std::uint64_t >("uint8_uint64");
    SubVerifyBase< std::uint8_t, std::uint32_t >("uint8_uint32");
    SubVerifyBase< std::uint8_t, std::uint16_t >("uint8_uint16");
    SubVerifyBase< std::uint8_t, std::uint8_t >("uint8_uint8");

    // Unsigned int8, signed cases
    SubVerifyBase< std::uint8_t, std::int64_t >("uint8_int64");
    SubVerifyBase< std::uint8_t, std::int32_t >("uint8_int32");
    SubVerifyBase< std::uint8_t, std::int16_t >("uint8_int16");
    SubVerifyBase< std::uint8_t, std::int8_t >("uint8_int8");

    /////////////////////////////////////

    // Signed int64, unsigned cases
    SubVerifyBase< std::int64_t, std::uint64_t >("int64_uint64");
    SubVerifyBase< std::int64_t, std::uint32_t >("int64_uint32");
    SubVerifyBase< std::int64_t, std::uint16_t >("int64_uint16");
    SubVerifyBase< std::int64_t, std::uint8_t >("int64_uint8");

    // Signed int64, signed cases
    SubVerifyBase< std::int64_t, std::int64_t >("int64_int64");
    SubVerifyBase< std::int64_t, std::int32_t >("int64_int32");
    SubVerifyBase< std::int64_t, std::int16_t >("int64_int16");
    SubVerifyBase< std::int64_t, std::int8_t >("int64_int8");

    /////////////////////////////////////

    // Signed int8, unsigned cases
    SubVerifyBase< std::int8_t, std::uint64_t >("int8_uint64");
    SubVerifyBase< std::int8_t, std::uint32_t >("int8_uint32");
    SubVerifyBase< std::int8_t, std::uint16_t >("int8_uint16");
    SubVerifyBase< std::int8_t, std::uint8_t >("int8_uint8");

    // Signed int8, signed cases
    SubVerifyBase< std::int8_t, std::int64_t >("int8_int64");
    SubVerifyBase< std::int8_t, std::int32_t >("int8_int32");
    SubVerifyBase< std::int8_t, std::int16_t >("int8_int16");
    SubVerifyBase< std::int8_t, std::int8_t >("int8_int8");

    // uint32 lhs - SafeInt<int64> rhs
    SubVerifyUint32Int64_2();
    SubVerifyLongLong();
}

}

namespace negation_verify
{
    template < typename T >
    void NegationVerifyT()
    {
        T minInt = std::numeric_limits<T>::min();
        T test = 2;
        bool result = false;
        T out = 0;

        try
        {
            out = -SafeInt< T >(minInt);
        }
        catch (...)
        {
            result = true;
        }

        if (result == false)
            std::cerr << "Error in NegationVerifyT throw (1): " << std::endl;

        try
        {
            out = -SafeInt< T >(test);
        }
        catch (...)
        {
            result = false;
        }

        if (result == false)
            std::cerr << "Error in NegationVerifyT throw (2): " << std::endl;

        // Now try the non-throwing version

        result = SafeNegation(minInt, out);

        if (result != false)
            std::cerr << "Error in NegationVerifyT nothrow (1): " << std::endl;

        result = SafeNegation(test, out);

        if (result == false)
            std::cerr << "Error in NegationVerifyT nothrow (2): " << std::endl;
    }

    static void NegationVerifyAll()
    {
        NegationVerifyT< std::int8_t>();
        NegationVerifyT< std::int16_t>();
        NegationVerifyT< std::int32_t>();
        NegationVerifyT< std::int64_t>();
    }

    void NegationVerify()
    {
        std::cout << "Verifying Negation:" << std::endl;
        NegationVerifyAll();
    }
}