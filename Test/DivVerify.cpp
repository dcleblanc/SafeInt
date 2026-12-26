// Copyright (c) Microsoft Corporation. All rights reserved.
// Licensed under the MIT License.

#include "TestMain.h"
#include "TestCase.h"

static void DivVerifyUint64Uint64()
{
    TestVector< std::uint64_t, std::uint64_t, OpType::Div > tests;
    TestCase< std::uint64_t, std::uint64_t, OpType::Div > test = tests.GetNext();

    while (!tests.Done())
    {
      std::uint64_t ret;
      if( SafeDivide(test.x, test.y, ret) != test.fExpected )
      {
         //assert(false);
          err_msg( "Error in case uint64_uint64: ", test.x, test.y, test.fExpected );
      }

      // Now test throwing version
      bool fSuccess = true;
      try
      {
         SafeInt<std::uint64_t> si(test.x);
         si /= test.y;
      }
      catch(...)
      {
         fSuccess = false;
      }

      if( fSuccess != test.fExpected )
      {
          err_msg( "Error in case uint64_uint64 throw: ", test.x, test.y, test.fExpected );
      }

      // Also need to test the version that assigns back out
      // to a plain int, as it has different logic
      fSuccess = true;
      try
      {
         std::uint64_t x(test.x);
         x /= SafeInt<std::uint64_t>(test.y);
      }
      catch(...)
      {
         fSuccess = false;
      }

      if( fSuccess != test.fExpected )
      {
          err_msg( "Error in case uint64_uint64 throw: ", test.x, test.y, test.fExpected );
      }

      test = tests.GetNext();
   }
}

static void DivVerifyUint64Uint32()
{
    TestVector< std::uint64_t, std::uint32_t, OpType::Div > tests;
    TestCase< std::uint64_t, std::uint32_t, OpType::Div > test = tests.GetNext();

    while (!tests.Done())
    {
      std::uint64_t ret;
      if( SafeDivide(test.x, test.y, ret) != test.fExpected )
      {
         //assert(false);
         err_msg( "Error in case uint64_uint32: ", test.x, test.y, test.fExpected );
      }

      // Now test throwing version
      bool fSuccess = true;
      try
      {
         SafeInt<std::uint64_t> si(test.x);
         si /= test.y;
      }
      catch(...)
      {
         fSuccess = false;
      }

      if( fSuccess != test.fExpected )
      {
          err_msg( "Error in case uint64_uint32 throw: ", test.x, test.y, test.fExpected );
      }

      // Also need to test the version that assigns back out
      // to a plain int, as it has different logic
      fSuccess = true;
      try
      {
         std::uint64_t x(test.x);
         x /= SafeInt<std::uint32_t>(test.y);
      }
      catch(...)
      {
         fSuccess = false;
      }

      if( fSuccess != test.fExpected )
      {
          err_msg( "Error in case uint64_uint32 throw: ", test.x, test.y, test.fExpected );
      }

      test = tests.GetNext();
   }
}

static void DivVerifyUint64Uint16()
{
    TestVector< std::uint64_t, std::uint16_t, OpType::Div > tests;
    TestCase< std::uint64_t, std::uint16_t, OpType::Div > test = tests.GetNext();

    while (!tests.Done())
    {
      std::uint64_t ret;
      if( SafeDivide(test.x, test.y, ret) != test.fExpected )
      {
         //assert(false);
          err_msg( "Error in case uint64_uint16: ", test.x, test.y, test.fExpected );
      }

      // Now test throwing version
      bool fSuccess = true;
      try
      {
         SafeInt<std::uint64_t> si(test.x);
         si /= test.y;
      }
      catch(...)
      {
         fSuccess = false;
      }

      if( fSuccess != test.fExpected )
      {
          err_msg( "Error in case uint64_uint16 throw: ", test.x, test.y, test.fExpected );
      }

      // Also need to test the version that assigns back out
      // to a plain int, as it has different logic
      fSuccess = true;
      try
      {
         std::uint64_t x(test.x);
         x /= SafeInt<std::uint16_t>(test.y);
      }
      catch(...)
      {
         fSuccess = false;
      }

      if( fSuccess != test.fExpected )
      {
          err_msg( "Error in case uint64_uint16 throw: ", test.x, test.y, test.fExpected );
      }

      test = tests.GetNext();
   }
}

static void DivVerifyUint64Uint8()
{
    TestVector< std::uint64_t, std::uint8_t, OpType::Div > tests;
    TestCase< std::uint64_t, std::uint8_t, OpType::Div > test = tests.GetNext();

    while (!tests.Done())
    {
      std::uint64_t ret;
      if( SafeDivide(test.x, test.y, ret) != test.fExpected )
      {
         //assert(false);
          err_msg( "Error in case uint64_uint8: ", test.x, test.y, test.fExpected );
      }

      // Now test throwing version
      bool fSuccess = true;
      try
      {
         SafeInt<std::uint64_t> si(test.x);
         si /= test.y;
      }
      catch(...)
      {
         fSuccess = false;
      }

      if( fSuccess != test.fExpected )
      {
          err_msg( "Error in case uint64_uint8 throw: ", test.x, test.y, test.fExpected );
      }

      // Also need to test the version that assigns back out
      // to a plain int, as it has different logic
      fSuccess = true;
      try
      {
         std::uint64_t x(test.x);
         x /= SafeInt<std::uint8_t>(test.y);
      }
      catch(...)
      {
         fSuccess = false;
      }

      if( fSuccess != test.fExpected )
      {
          err_msg( "Error in case uint64_uint8 throw: ", test.x, test.y, test.fExpected );
      }

      test = tests.GetNext();
   }
}

static void DivVerifyUint64Int64()
{
    TestVector< std::uint64_t, std::int64_t, OpType::Div > tests;
    TestCase< std::uint64_t, std::int64_t, OpType::Div > test = tests.GetNext();

    while (!tests.Done())
    {
      std::uint64_t ret;
      if( SafeDivide(test.x, test.y, ret) != test.fExpected )
      {
         //assert(false);
          err_msg( "Error in case uint64_int64: ", test.x, test.y, test.fExpected );
      }

      // Now test throwing version
      bool fSuccess = true;
      try
      {
         SafeInt<std::uint64_t> si(test.x);
         si /= test.y;
      }
      catch(...)
      {
         fSuccess = false;
      }

      if( fSuccess != test.fExpected )
      {
          err_msg( "Error in case uint64_int64 throw: ", test.x, test.y, test.fExpected );
      }

      // Also need to test the version that assigns back out
      // to a plain int, as it has different logic
      fSuccess = true;
      try
      {
         std::uint64_t x(test.x);
         x /= SafeInt<std::int64_t>(test.y);
      }
      catch(...)
      {
         fSuccess = false;
      }

      if( fSuccess != test.fExpected )
      {
          err_msg( "Error in case uint64_int64 throw: ", test.x, test.y, test.fExpected );
      }

      test = tests.GetNext();
   }
}

static void DivVerifyUint64Int64_2()
{
    TestVector< std::int64_t, std::uint64_t, OpType::Div2 > tests;
    TestCase< std::int64_t, std::uint64_t, OpType::Div2 > test = tests.GetNext();

    while (!tests.Done())
    {
      // Now test throwing version
      bool fSuccess = true;
      try
      {
         SafeInt<std::int64_t> si(test.x);
         SafeInt<std::int64_t> si2;

         si2 = test.y / si;
      }
      catch(...)
      {
         fSuccess = false;
      }

      if( fSuccess != test.fExpected )
      {
          err_msg( "Error in case int64_uint64_2 throw: ", test.x, test.y, test.fExpected );
      }

      test = tests.GetNext();
   }
}

static void DivVerifyUint64Int32()
{
    TestVector< std::uint64_t, std::int32_t, OpType::Div > tests;
    TestCase< std::uint64_t, std::int32_t, OpType::Div > test = tests.GetNext();

    while (!tests.Done())
    {
      std::uint64_t ret;
      if( SafeDivide(test.x, test.y, ret) != test.fExpected )
      {
         //assert(false);
          err_msg( "Error in case uint64_int64: ", test.x, test.y, test.fExpected );
      }

      // Now test throwing version
      bool fSuccess = true;
      try
      {
         SafeInt<std::uint64_t> si(test.x);
         si /= test.y;
      }
      catch(...)
      {
         fSuccess = false;
      }

      if( fSuccess != test.fExpected )
      {
          err_msg( "Error in case uint64_int32 throw: ", test.x, test.y, test.fExpected );
      }

      // Also need to test the version that assigns back out
      // to a plain int, as it has different logic
      fSuccess = true;
      try
      {
         std::uint64_t x(test.x);
         x /= SafeInt<std::int64_t>(test.y);
      }
      catch(...)
      {
         fSuccess = false;
      }

      if( fSuccess != test.fExpected )
      {
          err_msg( "Error in case uint64_int64 throw: ", test.x, test.y, test.fExpected );
      }

      test = tests.GetNext();
   }
}

static void DivVerifyUint64Int32_2()
{
    TestVector< std::int32_t, std::uint64_t, OpType::Div2 > tests;
    TestCase< std::int32_t, std::uint64_t, OpType::Div2 > test = tests.GetNext();

    while (!tests.Done())
    {
      // Now test throwing version
      bool fSuccess = true;
      try
      {
         SafeInt<std::int32_t> si(test.x);
         SafeInt<std::int32_t> si2;

         si2 = test.y / si;
      }
      catch(...)
      {
         fSuccess = false;
      }

      if( fSuccess != test.fExpected )
      {
          err_msg( "Error in case int32_uint64_2 throw: ", test.x, test.y, test.fExpected );
      }

      test = tests.GetNext();
   }
}

static void DivVerifyUint64Int16()
{
    TestVector< std::uint64_t, std::int16_t, OpType::Div > tests;
    TestCase< std::uint64_t, std::int16_t, OpType::Div > test = tests.GetNext();

    while (!tests.Done())
    {
      std::uint64_t ret;
      if( SafeDivide(test.x, test.y, ret) != test.fExpected )
      {
         //assert(false);
          err_msg( "Error in case uint64_int64: ", test.x, test.y, test.fExpected );
      }

      // Now test throwing version
      bool fSuccess = true;
      try
      {
         SafeInt<std::uint64_t> si(test.x);
         si /= test.y;
      }
      catch(...)
      {
         fSuccess = false;
      }

      if( fSuccess != test.fExpected )
      {
          err_msg( "Error in case uint64_int32 throw: ", test.x, test.y, test.fExpected );
      }

      // Also need to test the version that assigns back out
      // to a plain int, as it has different logic
      fSuccess = true;
      try
      {
         std::uint64_t x(test.x);
         x /= SafeInt<std::int64_t>(test.y);
      }
      catch(...)
      {
         fSuccess = false;
      }

      if( fSuccess != test.fExpected )
      {
          err_msg( "Error in case uint64_int16 throw: ", test.x, test.y, test.fExpected );
      }

      test = tests.GetNext();
   }
}

static void DivVerifyUint64Int16_2()
{
    TestVector< std::int16_t, std::uint64_t, OpType::Div2 > tests;
    TestCase< std::int16_t, std::uint64_t, OpType::Div2 > test = tests.GetNext();

    while (!tests.Done())
    {
      // Now test throwing version
      bool fSuccess = true;
      try
      {
         SafeInt<std::int32_t> si(test.x);
         SafeInt<std::int32_t> si2;

         si2 = test.y / si;
      }
      catch(...)
      {
         fSuccess = false;
      }

      if( fSuccess != test.fExpected )
      {
          err_msg( "Error in case int16_uint64_2 throw: ", test.x, test.y, test.fExpected );
      }

      test = tests.GetNext();
   }
}

static void DivVerifyUint64Int8()
{
    TestVector< std::uint64_t, std::int8_t, OpType::Div > tests;
    TestCase< std::uint64_t, std::int8_t, OpType::Div > test = tests.GetNext();

    while (!tests.Done())
    {
      std::uint64_t ret;
      if( SafeDivide(test.x, test.y, ret) != test.fExpected )
      {
         //assert(false);
          err_msg( "Error in case uint64_int64: ", test.x, test.y, test.fExpected );
      }

      // Now test throwing version
      bool fSuccess = true;
      try
      {
         SafeInt<std::uint64_t> si(test.x);
         si /= test.y;
      }
      catch(...)
      {
         fSuccess = false;
      }

      if( fSuccess != test.fExpected )
      {
          err_msg( "Error in case uint64_int32 throw: ", test.x, test.y, test.fExpected );
      }

      // Also need to test the version that assigns back out
      // to a plain int, as it has different logic
      fSuccess = true;
      try
      {
         std::uint64_t x(test.x);
         x /= SafeInt<std::int64_t>(test.y);
      }
      catch(...)
      {
         fSuccess = false;
      }

      if( fSuccess != test.fExpected )
      {
          err_msg( "Error in case uint64_int8 throw: ", test.x, test.y, test.fExpected );
      }

      test = tests.GetNext();
   }
}

static void DivVerifyUint64Int8_2()
{
    TestVector< std::int8_t, std::uint64_t, OpType::Div2 > tests;
    TestCase< std::int8_t, std::uint64_t, OpType::Div2 > test = tests.GetNext();

    while (!tests.Done())
    {
      // Now test throwing version
      bool fSuccess = true;
      try
      {
         SafeInt<std::int32_t> si(test.x);
         SafeInt<std::int32_t> si2;

         si2 = test.y / si;
      }
      catch(...)
      {
         fSuccess = false;
      }

      if( fSuccess != test.fExpected )
      {
          err_msg( "Error in case int8_uint64_2 throw: ", test.x, test.y, test.fExpected );
      }

      test = tests.GetNext();
   }
}

static void DivVerifyInt64Int64()
{
    TestVector< std::int64_t, std::int64_t, OpType::Div > tests;
    TestCase< std::int64_t, std::int64_t, OpType::Div > test = tests.GetNext();

    while (!tests.Done())
    {
      std::int64_t ret;
      if( SafeDivide(test.x, test.y, ret) != test.fExpected )
      {
         //assert(false);
          err_msg( "Error in case int64_int64: ", test.x, test.y, test.fExpected );
      }

      // Now test throwing version
      bool fSuccess = true;
      try
      {
         SafeInt<std::int64_t> si(test.x);
         si /= test.y;
      }
      catch(...)
      {
         fSuccess = false;
      }

      if( fSuccess != test.fExpected )
      {
         err_msg( "Error in case int64_int64 throw: ", test.x, test.y, test.fExpected );
      }

      // Also need to test the version that assigns back out
      // to a plain int, as it has different logic
      fSuccess = true;
      try
      {
         std::int64_t x(test.x);
         x /= SafeInt<std::int64_t>(test.y);
      }
      catch(...)
      {
         fSuccess = false;
      }

      if( fSuccess != test.fExpected )
      {
          err_msg( "Error in case int64_int64 throw: ", test.x, test.y, test.fExpected );
      }

      test = tests.GetNext();
   }
}

static void DivVerifyInt64Int64_2()
{
    TestVector< std::int64_t, std::int64_t, OpType::Div > tests;
    TestCase< std::int64_t, std::int64_t, OpType::Div > test = tests.GetNext();

    while (!tests.Done())
    {
      // Now test throwing version
      bool fSuccess = true;
      try
      {
         SafeInt<std::int64_t> si(test.y);
         SafeInt<std::int64_t> si2;

         si2 = test.x / si;
      }
      catch(...)
      {
         fSuccess = false;
      }

      if( fSuccess != test.fExpected )
      {
          err_msg( "Error in case int64_int64 throw: ", test.x, test.y, test.fExpected );
      }

      tests.GetNext();
   }
}

static void DivVerifyInt64Int32()
{
    TestVector< std::int64_t, std::int32_t, OpType::Div > tests;
    TestCase< std::int64_t, std::int32_t, OpType::Div > test = tests.GetNext();

    while (!tests.Done())
    {
      std::int64_t ret;
      if( SafeDivide(test.x, test.y, ret) != test.fExpected )
      {
         //assert(false);
          err_msg( "Error in case int64_int32: ", test.x, test.y, test.fExpected );
      }

      // Now test throwing version
      bool fSuccess = true;
      try
      {
         SafeInt<std::int64_t> si(test.x);
         si /= test.y;
      }
      catch(...)
      {
         fSuccess = false;
      }

      if( fSuccess != test.fExpected )
      {
          err_msg( "Error in case int64_int32 throw: ", test.x, test.y, test.fExpected );
      }

      // Also need to test the version that assigns back out
      // to a plain int, as it has different logic
      fSuccess = true;
      try
      {
         std::int64_t x(test.x);
         x /= SafeInt<std::int32_t>(test.y);
      }
      catch(...)
      {
         fSuccess = false;
      }

      if( fSuccess != test.fExpected )
      {
          err_msg( "Error in case int64_int32 throw: ", test.x, test.y, test.fExpected );
      }

      test = tests.GetNext();
   }
}

static void DivVerifyInt64Int32_2()
{
    TestVector< std::int64_t, std::int32_t, OpType::Div2 > tests;
    TestCase< std::int64_t, std::int32_t, OpType::Div2 > test = tests.GetNext();

    while (!tests.Done())
    {
      // Now test throwing version
      bool fSuccess = true;
      try
      {
         SafeInt<std::int32_t> si(test.y);
         SafeInt<std::int32_t> si2;

         si2 = test.x / si;
      }
      catch(...)
      {
         fSuccess = false;
      }

      if( fSuccess != test.fExpected )
      {
          err_msg( "Error in case int64_int32_2 throw: ", test.x, test.y, test.fExpected );
      }

      test = tests.GetNext();
   }
}

static void DivVerifyInt64Uint64()
{
    TestVector< std::int64_t, std::uint64_t, OpType::Div > tests;
    TestCase< std::int64_t, std::uint64_t, OpType::Div > test = tests.GetNext();

    while (!tests.Done())
    {
      std::int64_t ret;
      if( SafeDivide(test.x, test.y, ret) != test.fExpected )
      {
         //assert(false);
          err_msg( "Error in case int64_uint64: ", test.x, test.y, test.fExpected );
      }

      // Now test throwing version
      bool fSuccess = true;
      try
      {
         SafeInt<std::int64_t> si(test.x);
         si /= test.y;
      }
      catch(...)
      {
         fSuccess = false;
      }

      if( fSuccess != test.fExpected )
      {
          err_msg( "Error in case int64_uint64 throw: ", test.x, test.y, test.fExpected );
      }

      // Also need to test the version that assigns back out
      // to a plain int, as it has different logic
      fSuccess = true;
      try
      {
         std::int64_t x(test.x);
         x /= SafeInt<std::uint64_t>(test.y);
      }
      catch(...)
      {
         fSuccess = false;
      }

      if( fSuccess != test.fExpected )
      {
         err_msg( "Error in case int64_uint64 throw: ", test.x, test.y, test.fExpected );
      }

      test = tests.GetNext();
   }
}

static void DivVerifyInt64Uint64_2()
{
    TestVector< std::uint64_t, std::int64_t, OpType::Div2 > tests;
    TestCase< std::uint64_t, std::int64_t, OpType::Div2 > test = tests.GetNext();

    while (!tests.Done())
    {
      // Now test throwing version
      bool fSuccess = true;
      try
      {
         SafeInt<std::uint64_t> si(test.x);
         SafeInt<std::uint64_t> si2;

         si2 = test.y / si;
      }
      catch(...)
      {
         fSuccess = false;
      }

      if( fSuccess != test.fExpected )
      {
         err_msg( "Error in case int64_uint64_3 throw: ", test.x, test.y, test.fExpected );
      }

      test = tests.GetNext();
   }
}

static void DivVerifyInt64Uint32()
{
    TestVector< std::int64_t, std::uint32_t, OpType::Div > tests;
    TestCase< std::int64_t, std::uint32_t, OpType::Div > test = tests.GetNext();

    while (!tests.Done())
    {
      std::int64_t ret;
      if( SafeDivide(test.x, test.y, ret) != test.fExpected )
      {
         //assert(false);
         err_msg( "Error in case int64_uint32: ", test.x, test.y, test.fExpected );
      }

      // Now test throwing version
      bool fSuccess = true;
      try
      {
         SafeInt<std::int64_t> si(test.x);
         si /= test.y;
      }
      catch(...)
      {
         fSuccess = false;
      }

      if( fSuccess != test.fExpected )
      {
         err_msg( "Error in case int64_uint32 throw: ", test.x, test.y, test.fExpected );
      }

      // Also need to test the version that assigns back out
      // to a plain int, as it has different logic
      fSuccess = true;
      try
      {
         std::int64_t x(test.x);
         x /= SafeInt<std::uint32_t>(test.y);
      }
      catch(...)
      {
         fSuccess = false;
      }

      if( fSuccess != test.fExpected )
      {
         err_msg( "Error in case int64_uint32 throw: ", test.x, test.y, test.fExpected );
      }

      test = tests.GetNext();
   }
}

static void DivVerifyInt64Uint32_2()
{
    TestVector< std::int64_t, std::uint32_t, OpType::Div2 > tests;
    TestCase< std::int64_t, std::uint32_t, OpType::Div2 > test = tests.GetNext();

    while (!tests.Done())
    {
      // Now test throwing version
      bool fSuccess = true;
      try
      {
         SafeInt<std::uint32_t> si(test.y);
         SafeInt<std::uint32_t> si2;

         si2 = test.x / si;
      }
      catch(...)
      {
         fSuccess = false;
      }

      if( fSuccess != test.fExpected )
      {
         err_msg( "Error in case int64_uint32_2 throw: ", test.x, test.y, test.fExpected );
      }

      test = tests.GetNext();
   }
}

// Exercises DivisionCornerCaseHelper2: both types signed, sizeof(lhs) < sizeof(rhs).
// Key case: INT32_MIN / SafeInt<int64_t>(-1) succeeds because result fits in int64_t.
static void DivVerifyInt32Int64_2()
{
    TestVector< std::int32_t, std::int64_t, OpType::Div2 > tests;
    TestCase< std::int32_t, std::int64_t, OpType::Div2 > test = tests.GetNext();

    while (!tests.Done())
    {
      bool fSuccess = true;
      try
      {
         SafeInt<std::int64_t> si(test.y);
         SafeInt<std::int64_t> si2;

         si2 = test.x / si;
      }
      catch(...)
      {
         fSuccess = false;
      }

      if( fSuccess != test.fExpected )
      {
          err_msg( "Error in case int32_int64_2 throw: ", test.x, test.y, test.fExpected );
      }

      test = tests.GetNext();
   }
}

template <typename T, typename U>
void DivVerifyBase(const char* types)
{
    TestVector< T, U, OpType::Div > tests;
    TestCase< T, U, OpType::Div > test = tests.GetNext();

    while (!tests.Done())
    {
      T ret;
      if( SafeDivide(test.x, test.y, ret) != test.fExpected )
      {
         err_msg( std::string("Error in case ") + types + ": ", test.x, test.y, test.fExpected );
      }

      // Now test throwing version
      bool fSuccess = true;
      try
      {
         SafeInt<T> si(test.x);
         si /= test.y;
      }
      catch(...)
      {
         fSuccess = false;
      }

      if( fSuccess != test.fExpected )
      {
         err_msg( std::string("Error in case ") + types + " throw (1): ", test.x, test.y, test.fExpected );
      }

      // Also need to test the version that assigns back out
      // to a plain int, as it has different logic
      fSuccess = true;
      try
      {
         T x(test.x);
         x /= SafeInt<U>(test.y);
      }
      catch(...)
      {
         fSuccess = false;
      }

      if( fSuccess != test.fExpected )
      {
         err_msg( std::string("Error in case ") + types + " throw (2): ", test.x, test.y, test.fExpected );
      }

      test = tests.GetNext();
   }
}

// Signed / uint64 always succeeds unless the divisor is 0, so a pass/fail check
// cannot catch a wrong answer. These tables also have the expected result.
// Key case: min int divided by its own magnitude is -1. For anything smaller than
// int64, that is not the same as dividing by min int cast to uint64, which is 0.
template < typename T >
struct DivValue
{
   T x;
   std::uint64_t y;
   T result;
};

static const DivValue< std::int8_t > int8_uint64_values[] =
{
   { (std::int8_t)0x80, 0x1, (std::int8_t)0x80 },
   { (std::int8_t)0x80, 0x2, (std::int8_t)0xc0 },
   { (std::int8_t)0x80, 0x7f, -1 },
   { (std::int8_t)0x80, 0x80, -1 },
   { (std::int8_t)0x80, 0x81, 0 },
   { (std::int8_t)0x80, 0x100, 0 },
   { (std::int8_t)0x80, 0xffffffffffffff80, 0 },
   { (std::int8_t)0x80, 0xffffffffffffffff, 0 },

   { (std::int8_t)0x81, 0x7f, -1 },
   { (std::int8_t)0x81, 0x80, 0 },
   { (std::int8_t)0xff, 0x1, -1 },
   { (std::int8_t)0xff, 0x2, 0 },
   { (std::int8_t)0xff, 0x80, 0 },
   { (std::int8_t)0xff, 0xffffffffffffffff, 0 },

   { (std::int8_t)0x7f, 0x1, (std::int8_t)0x7f },
   { (std::int8_t)0x7f, 0x7f, 1 },
   { (std::int8_t)0x7f, 0x80, 0 },
   { (std::int8_t)0x7f, 0xffffffffffffffff, 0 },
};

static const DivValue< std::int16_t > int16_uint64_values[] =
{
   { (std::int16_t)0x8000, 0x1, (std::int16_t)0x8000 },
   { (std::int16_t)0x8000, 0x2, (std::int16_t)0xc000 },
   { (std::int16_t)0x8000, 0x7fff, -1 },
   { (std::int16_t)0x8000, 0x8000, -1 },
   { (std::int16_t)0x8000, 0x8001, 0 },
   { (std::int16_t)0x8000, 0x10000, 0 },
   { (std::int16_t)0x8000, 0xffffffffffff8000, 0 },
   { (std::int16_t)0x8000, 0xffffffffffffffff, 0 },

   { (std::int16_t)0x8001, 0x7fff, -1 },
   { (std::int16_t)0x8001, 0x8000, 0 },
   { (std::int16_t)0xffff, 0x1, -1 },
   { (std::int16_t)0xffff, 0x2, 0 },
   { (std::int16_t)0xffff, 0x8000, 0 },
   { (std::int16_t)0xffff, 0xffffffffffffffff, 0 },

   { (std::int16_t)0x7fff, 0x1, (std::int16_t)0x7fff },
   { (std::int16_t)0x7fff, 0x7fff, 1 },
   { (std::int16_t)0x7fff, 0x8000, 0 },
   { (std::int16_t)0x7fff, 0xffffffffffffffff, 0 },
};

static const DivValue< std::int32_t > int32_uint64_values[] =
{
   { (std::int32_t)0x80000000, 0x1, (std::int32_t)0x80000000 },
   { (std::int32_t)0x80000000, 0x2, (std::int32_t)0xc0000000 },
   { (std::int32_t)0x80000000, 0x7fffffff, -1 },
   { (std::int32_t)0x80000000, 0x80000000, -1 },
   { (std::int32_t)0x80000000, 0x80000001, 0 },
   { (std::int32_t)0x80000000, 0x100000000, 0 },
   { (std::int32_t)0x80000000, 0xffffffff80000000, 0 },
   { (std::int32_t)0x80000000, 0xffffffffffffffff, 0 },

   { (std::int32_t)0x80000001, 0x7fffffff, -1 },
   { (std::int32_t)0x80000001, 0x80000000, 0 },
   { (std::int32_t)0xffffffff, 0x1, -1 },
   { (std::int32_t)0xffffffff, 0x2, 0 },
   { (std::int32_t)0xffffffff, 0x80000000, 0 },
   { (std::int32_t)0xffffffff, 0xffffffffffffffff, 0 },

   { (std::int32_t)0x7fffffff, 0x1, (std::int32_t)0x7fffffff },
   { (std::int32_t)0x7fffffff, 0x7fffffff, 1 },
   { (std::int32_t)0x7fffffff, 0x80000000, 0 },
   { (std::int32_t)0x7fffffff, 0xffffffffffffffff, 0 },
};

static const DivValue< std::int64_t > int64_uint64_values[] =
{
   { (std::int64_t)0x8000000000000000, 0x1, (std::int64_t)0x8000000000000000 },
   { (std::int64_t)0x8000000000000000, 0x2, (std::int64_t)0xc000000000000000 },
   { (std::int64_t)0x8000000000000000, 0x7fffffffffffffff, -1 },
   { (std::int64_t)0x8000000000000000, 0x8000000000000000, -1 },
   { (std::int64_t)0x8000000000000000, 0x8000000000000001, 0 },
   { (std::int64_t)0x8000000000000000, 0xffffffffffffffff, 0 },

   { (std::int64_t)0x8000000000000001, 0x7fffffffffffffff, -1 },
   { (std::int64_t)0x8000000000000001, 0x8000000000000000, 0 },
   { (std::int64_t)0xffffffffffffffff, 0x1, -1 },
   { (std::int64_t)0xffffffffffffffff, 0x2, 0 },
   { (std::int64_t)0xffffffffffffffff, 0x8000000000000000, 0 },
   { (std::int64_t)0xffffffffffffffff, 0xffffffffffffffff, 0 },

   { (std::int64_t)0x7fffffffffffffff, 0x1, (std::int64_t)0x7fffffffffffffff },
   { (std::int64_t)0x7fffffffffffffff, 0x7fffffffffffffff, 1 },
   { (std::int64_t)0x7fffffffffffffff, 0x8000000000000000, 0 },
   { (std::int64_t)0x7fffffffffffffff, 0xffffffffffffffff, 0 },
};

template < typename T, size_t N >
void DivVerifySignedUint64Values(const char* types, const DivValue< T > (&tests)[N])
{
   for( size_t i = 0; i < N; ++i )
   {
      const DivValue< T >& test = tests[i];

      T ret = 0;
      if( !SafeDivide(test.x, test.y, ret) || ret != test.result )
      {
         err_msg( std::string("Error in case ") + types + " value: ", test.x, test.y, true );
      }

      // Now test throwing version
      bool fSuccess = true;
      ret = 0;
      try
      {
         SafeInt<T> si(test.x);
         si /= test.y;
         ret = si;
      }
      catch(...)
      {
         fSuccess = false;
      }

      if( !fSuccess || ret != test.result )
      {
         err_msg( std::string("Error in case ") + types + " value throw (1): ", test.x, test.y, true );
      }

      // Also need to test the version that assigns back out
      // to a plain int, as it has different logic
      fSuccess = true;
      ret = test.x;
      try
      {
         ret /= SafeInt<std::uint64_t>(test.y);
      }
      catch(...)
      {
         fSuccess = false;
      }

      if( !fSuccess || ret != test.result )
      {
         err_msg( std::string("Error in case ") + types + " value throw (2): ", test.x, test.y, true );
      }

      // With SafeInt<uint64_t> on the right, the result is a uint64_t,
      // so this must throw if the answer is negative
      fSuccess = true;
      std::uint64_t ret64 = 0;
      try
      {
         ret64 = test.x / SafeInt<std::uint64_t>(test.y);
      }
      catch(...)
      {
         fSuccess = false;
      }

      const bool fExpected = test.result >= 0;
      if( fSuccess != fExpected || ( fSuccess && ret64 != (std::uint64_t)test.result ) )
      {
         err_msg( std::string("Error in case ") + types + " value throw (3): ", test.x, test.y, fExpected );
      }
   }
}

namespace div_verify
{

void DivVerify()
{
    std::cout << "Verifying Division:" << std::endl;

   // Unsigned int64, unsigned cases
   DivVerifyUint64Uint64();
   DivVerifyUint64Uint32();
   DivVerifyUint64Uint16();
   DivVerifyUint64Uint8();

   // Unsigned int64, signed cases
   DivVerifyUint64Int64();
   DivVerifyUint64Int64_2();
   DivVerifyUint64Int32();
   DivVerifyUint64Int32_2();
   DivVerifyUint64Int16();
   DivVerifyUint64Int16_2();
   DivVerifyUint64Int8();
   DivVerifyUint64Int8_2();

   // int64, signed
   DivVerifyInt64Int64();
   DivVerifyInt64Int64_2();
   DivVerifyInt64Int32();
   DivVerifyInt64Int32_2();
   // 16 and 8-bit cases do not go down
   // any individual paths

   // int64, unsigned
   DivVerifyInt64Uint64();
   DivVerifyInt64Uint64_2();
   DivVerifyInt64Uint32();
   DivVerifyInt64Uint32_2();

   // int32 lhs / SafeInt<int64> rhs - DivisionCornerCaseHelper2
   DivVerifyInt32Int64_2();

   // uint32 and int32, all 32 and 64-bit cases
   DivVerifyBase< std::uint32_t, std::uint64_t >("uint32_uint64");
   DivVerifyBase< std::uint32_t, std::uint32_t >("uint32_uint32");
   DivVerifyBase< std::uint32_t, std::int64_t >("uint32_int64");
   DivVerifyBase< std::uint32_t, std::int32_t >("uint32_int32");
   DivVerifyBase< std::int32_t, std::uint64_t >("int32_uint64");
   DivVerifyBase< std::int32_t, std::uint32_t >("int32_uint32");
   DivVerifyBase< std::int32_t, std::int64_t >("int32_int64");
   DivVerifyBase< std::int32_t, std::int32_t >("int32_int32");

   // signed, uint64, with result values
   DivVerifySignedUint64Values("int8_uint64", int8_uint64_values);
   DivVerifySignedUint64Values("int16_uint64", int16_uint64_values);
   DivVerifySignedUint64Values("int32_uint64", int32_uint64_values);
   DivVerifySignedUint64Values("int64_uint64", int64_uint64_values);
}

} //end namespace