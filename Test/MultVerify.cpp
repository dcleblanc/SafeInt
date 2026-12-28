// Copyright (c) Microsoft Corporation. All rights reserved.
// Licensed under the MIT License.

#include "TestMain.h"
#include "TestCase.h"

namespace mult_verify
{

// If the multiplication succeeded, then the exact answer fits in T, so it has to match the low bits
// of the unsigned 64-bit answer. This lets us check values without needing a larger type.
template <typename T, typename U>
T ExpectedProduct(T t, U u)
{
	return (T)( (std::uint64_t)t * (std::uint64_t)u );
}

static void MultVerifyUint64Uint64()
{
	TestVector< std::uint64_t, std::uint64_t, OpType::Mult > tests;
	TestCase<std::uint64_t, std::uint64_t, OpType::Mult > test = tests.GetNext();

	while( !tests.Done() )
	{
		const std::uint64_t expected = ExpectedProduct(test.x, test.y);

		std::uint64_t ret = 0;
		bool fSuccess = SafeMultiply(test.x, test.y, ret);
		if( fSuccess != test.fExpected || ( fSuccess && ret != expected ) )
		{
			//assert(false);
			err_msg( "Error in case uint64_uint64: ", test.x, test.y, test.fExpected );
		}

		// Now test throwing version
		fSuccess = true;
		ret = 0;
		try
		{
			SafeInt<std::uint64_t> si(test.x);
			si *= test.y;
			ret = si;
		}
		catch(...)
		{
			fSuccess = false;
		}

		if( fSuccess != test.fExpected || ( fSuccess && ret != expected ) )
		{
			err_msg( "Error in case uint64_uint64 throw: ", test.x, test.y, test.fExpected );
		}

		test = tests.GetNext();
	}
}

static void MultVerifyUint64Uint()
{
	TestVector< std::uint64_t, std::uint32_t, OpType::Mult > tests;
	TestCase<std::uint64_t, std::uint32_t, OpType::Mult > test = tests.GetNext();

	while (!tests.Done())
	{
		const std::uint64_t expected = ExpectedProduct(test.x, test.y);

		std::uint64_t ret = 0;
		bool fSuccess = SafeMultiply(test.x, test.y, ret);
		if( fSuccess != test.fExpected || ( fSuccess && ret != expected ) )
		{
			//assert(false);
			err_msg( "Error in case uint64_uint32: ", test.x, test.y, test.fExpected );
		}

		fSuccess = true;
		ret = 0;
		try
		{
			SafeInt<std::uint64_t> si(test.x);
			si *= test.y;
			ret = si;
		}
		catch(...)
		{
			fSuccess = false;
		}

		if( fSuccess != test.fExpected || ( fSuccess && ret != expected ) )
		{
			err_msg( "Error in case uint64_uint32 throw: ", test.x, test.y, test.fExpected );
		}

		test = tests.GetNext();
	}
}

static void MultVerifyUintUint64()
{
	TestVector< std::uint32_t, std::uint64_t, OpType::Mult > tests;
	TestCase<std::uint32_t, std::uint64_t, OpType::Mult > test = tests.GetNext();

	while (!tests.Done())
	{
		const std::uint32_t expected = ExpectedProduct(test.x, test.y);

		std::uint32_t ret = 0;
		bool fSuccess = SafeMultiply(test.x, test.y, ret);
		if( fSuccess != test.fExpected || ( fSuccess && ret != expected ) )
		{
			//assert(false);
			err_msg( "Error in case uint32_uint64: ", test.x, test.y, test.fExpected );
		}

		fSuccess = true;
		ret = 0;
		try
		{
			SafeInt<std::uint32_t> si(test.x);
			si *= test.y;
			ret = si;
		}
		catch(...)
		{
			fSuccess = false;
		}

		if( fSuccess != test.fExpected || ( fSuccess && ret != expected ) )
		{
			err_msg( "Error in case uint32_uint64 throw: ", test.x, test.y, test.fExpected );
		}

		test = tests.GetNext();
	}
}

static void MultVerifyUint32Uint32()
{
	TestVector< std::uint32_t, std::uint32_t, OpType::Mult > tests;
	TestCase<std::uint32_t, std::uint32_t, OpType::Mult > test = tests.GetNext();

	while (!tests.Done())
	{
		const std::uint32_t expected = ExpectedProduct(test.x, test.y);

		std::uint32_t ret = 0;
		bool fSuccess = SafeMultiply(test.x, test.y, ret);
		if( fSuccess != test.fExpected || ( fSuccess && ret != expected ) )
		{
			//assert(false);
			err_msg("Error in case uint32_uint32: ", test.x, test.y, test.fExpected);
		}

		fSuccess = true;
		ret = 0;
		try
		{
			SafeInt<std::uint32_t> si(test.x);
			si *= test.y;
			ret = si;
		}
		catch (...)
		{
			fSuccess = false;
		}

		if( fSuccess != test.fExpected || ( fSuccess && ret != expected ) )
		{
			err_msg("Error in case uint32_uint32 throw: ", test.x, test.y, test.fExpected);
		}

		test = tests.GetNext();
	}
}

static void MultVerifyUintInt64()
{
	TestVector< std::uint32_t, std::int64_t, OpType::Mult > tests;
	TestCase<std::uint32_t, std::int64_t, OpType::Mult > test = tests.GetNext();

	while (!tests.Done())
	{
		const std::uint32_t expected = ExpectedProduct(test.x, test.y);

		std::uint32_t ret = 0;
		bool fSuccess = SafeMultiply(test.x, test.y, ret);
		if( fSuccess != test.fExpected || ( fSuccess && ret != expected ) )
		{
			//assert(false);
			err_msg( "Error in case uint32_int64: ", test.x, test.y, test.fExpected ); 
		}

		fSuccess = true;
		ret = 0;
		try
		{
			SafeInt<std::uint32_t> si(test.x);
			si *= test.y;
			ret = si;
		}
		catch(...)
		{
			fSuccess = false;
		}

		if( fSuccess != test.fExpected || ( fSuccess && ret != expected ) )
		{
			err_msg( "Error in case uint32_int64 throw: ", test.x, test.y, test.fExpected );
		}

		test = tests.GetNext();
	}
}

static void MultVerifyUint32Int32()
{
	TestVector< std::uint32_t, std::int32_t, OpType::Mult > tests;
	TestCase<std::uint32_t, std::int32_t, OpType::Mult > test = tests.GetNext();

	while (!tests.Done())
	{
		const std::uint32_t expected = ExpectedProduct(test.x, test.y);

		std::uint32_t ret = 0;
		bool fSuccess = SafeMultiply(test.x, test.y, ret);
		if( fSuccess != test.fExpected || ( fSuccess && ret != expected ) )
		{
			//assert(false);
			err_msg("Error in case uint32_int32: ", test.x, test.y, test.fExpected);
		}

		fSuccess = true;
		ret = 0;
		try
		{
			SafeInt<std::uint32_t> si(test.x);
			si *= test.y;
			ret = si;
		}
		catch (...)
		{
			fSuccess = false;
		}

		if( fSuccess != test.fExpected || ( fSuccess && ret != expected ) )
		{
			err_msg("Error in case uint32_int32 throw: ", test.x, test.y, test.fExpected);
		}

		test = tests.GetNext();
	}
}

static void MultVerifyUint64Int64()
{
	TestVector< std::uint64_t, std::int64_t, OpType::Mult > tests;
	TestCase<std::uint64_t, std::int64_t, OpType::Mult > test = tests.GetNext();

	while (!tests.Done())
	{
		const std::uint64_t expected = ExpectedProduct(test.x, test.y);

		std::uint64_t ret = 0;
		bool fSuccess = SafeMultiply(test.x, test.y, ret);
		if( fSuccess != test.fExpected || ( fSuccess && ret != expected ) )
		{
			//assert(false);
			err_msg( "Error in case uint64_int64: ", test.x, test.y, test.fExpected );
		}

		fSuccess = true;
		ret = 0;
		try
		{
			SafeInt<std::uint64_t> si(test.x);
			si *= test.y;
			ret = si;
		}
		catch(...)
		{
			fSuccess = false;
		}

		if( fSuccess != test.fExpected || ( fSuccess && ret != expected ) )
		{
			err_msg( "Error in case uint64_int64 throw: ", test.x, test.y, test.fExpected );
		}

		test = tests.GetNext();
	}
}

static void MultVerifyUint64Int()
{
	TestVector< std::uint64_t, std::int32_t, OpType::Mult > tests;
	TestCase<std::uint64_t, std::int32_t, OpType::Mult > test = tests.GetNext();

	while (!tests.Done())
	{
		const std::uint64_t expected = ExpectedProduct(test.x, test.y);

		std::uint64_t ret = 0;
		bool fSuccess = SafeMultiply(test.x, test.y, ret);
		if( fSuccess != test.fExpected || ( fSuccess && ret != expected ) )
		{
			//assert(false);
			err_msg( "Error in case uint64_int32: ", test.x, test.y, test.fExpected );
		}

		fSuccess = true;
		ret = 0;
		try
		{
			SafeInt<std::uint64_t> si(test.x);
			si *= test.y;
			ret = si;
		}
		catch(...)
		{
			fSuccess = false;
		}

		if( fSuccess != test.fExpected || ( fSuccess && ret != expected ) )
		{
			err_msg( "Error in case uint64_int32 throw: ", test.x, test.y, test.fExpected );
		}
		test = tests.GetNext();
	}
}

static void MultVerifyInt64Int64()
{
	TestVector< std::int64_t, std::int64_t, OpType::Mult > tests;
	TestCase<std::int64_t, std::int64_t, OpType::Mult > test = tests.GetNext();

	while (!tests.Done())
	{
		const std::int64_t expected = ExpectedProduct(test.x, test.y);

		std::int64_t ret = 0;
		bool fSuccess = SafeMultiply(test.x, test.y, ret);
		if( fSuccess != test.fExpected || ( fSuccess && ret != expected ) )
		{
			//assert(false);
			err_msg( "Error in case int64_int64: ", test.x, test.y, test.fExpected );
		}

		fSuccess = true;
		ret = 0;
		try
		{
			SafeInt<std::int64_t> si(test.x);
			si *= test.y;
			ret = si;
		}
		catch(...)
		{
			fSuccess = false;
		}

		if( fSuccess != test.fExpected || ( fSuccess && ret != expected ) )
		{
			err_msg( "Error in case int64_int64 throw: ", test.x, test.y, test.fExpected );
		}

		test = tests.GetNext();
	}
}

static void MultVerifyInt64Uint64()
{
	TestVector< std::int64_t, std::uint64_t, OpType::Mult > tests;
	TestCase<std::int64_t, std::uint64_t, OpType::Mult > test = tests.GetNext();

	while (!tests.Done())
	{
		const std::int64_t expected = ExpectedProduct(test.x, test.y);

		std::int64_t ret = 0;
		bool fSuccess = SafeMultiply(test.x, test.y, ret);
		if( fSuccess != test.fExpected || ( fSuccess && ret != expected ) )
		{
			//assert(false);
			err_msg( "Error in case int64_uint64: ", test.x, test.y, test.fExpected );
		}

		fSuccess = true;
		ret = 0;
		try
		{
			SafeInt<std::int64_t> si(test.x);
			si *= test.y;
			ret = si;
		}
		catch(...)
		{
			fSuccess = false;
		}

		if( fSuccess != test.fExpected || ( fSuccess && ret != expected ) )
		{
			err_msg( "Error in case int64_uint64 throw: ", test.x, test.y, test.fExpected );
		}

		test = tests.GetNext();
	}
}

static void MultVerifyInt64Int()
{
	TestVector< std::int64_t, std::int32_t, OpType::Mult > tests;
	TestCase<std::int64_t, std::int32_t, OpType::Mult > test = tests.GetNext();

	while (!tests.Done())
	{
		const std::int64_t expected = ExpectedProduct(test.x, test.y);

		std::int64_t ret = 0;
		bool fSuccess = SafeMultiply(test.x, test.y, ret);
		if( fSuccess != test.fExpected || ( fSuccess && ret != expected ) )
		{
			//assert(false);
			err_msg( "Error in case int64_int32: ", test.x, test.y, test.fExpected );
		}

		fSuccess = true;
		ret = 0;
		try
		{
			SafeInt<std::int64_t> si(test.x);
			si *= test.y;
			ret = si;
		}
		catch(...)
		{
			fSuccess = false;
		}

		if( fSuccess != test.fExpected || ( fSuccess && ret != expected ) )
		{
			err_msg( "Error in case int64_int32 throw: ", test.x, test.y, test.fExpected );
		}

		test = tests.GetNext();
	}
}


static void MultVerifyInt64Uint32()
{
	TestVector< std::int64_t, std::uint32_t, OpType::Mult > tests;
	TestCase<std::int64_t, std::uint32_t, OpType::Mult > test = tests.GetNext();

	while (!tests.Done())
	{
		const std::int64_t expected = ExpectedProduct(test.x, test.y);

		std::int64_t ret = 0;
		bool fSuccess = SafeMultiply(test.x, test.y, ret);
		if( fSuccess != test.fExpected || ( fSuccess && ret != expected ) )
		{
			//assert(false);
			err_msg( "Error in case int64_uint32: ", test.x, test.y, test.fExpected );
		}

		fSuccess = true;
		ret = 0;
		try
		{
			SafeInt<std::int64_t> si(test.x);
			si *= test.y;
			ret = si;
		}
		catch(...)
		{
			fSuccess = false;
		}

		if( fSuccess != test.fExpected || ( fSuccess && ret != expected ) )
		{
			err_msg( "Error in case int64_uint32 throw: ", test.x, test.y, test.fExpected );
		}

		test = tests.GetNext();
	}
}

static void MultVerifyInt32Int64()
{
	TestVector< std::int32_t, std::int64_t, OpType::Mult > tests;
	TestCase<std::int32_t, std::int64_t, OpType::Mult > test = tests.GetNext();

	while (!tests.Done())
	{
		const std::int32_t expected = ExpectedProduct(test.x, test.y);

		std::int32_t ret = 0;
		bool fSuccess = SafeMultiply(test.x, test.y, ret);
		if( fSuccess != test.fExpected || ( fSuccess && ret != expected ) )
		{
			//assert(false);
			err_msg( "Error in case int_int64: ", test.x, test.y, test.fExpected );
		}

		fSuccess = true;
		ret = 0;
		try
		{
			SafeInt<std::int32_t> si(test.x);
			si *= test.y;
			ret = si;
		}
		catch(...)
		{
			fSuccess = false;
		}

		if( fSuccess != test.fExpected || ( fSuccess && ret != expected ) )
		{
			err_msg( "Error in case int_int64 throw: ", test.x, test.y, test.fExpected );
		}

		test = tests.GetNext();
	}
}

static void MultVerifyInt32Int32()
{
	TestVector< std::int32_t, std::int32_t, OpType::Mult > tests;
	TestCase<std::int32_t, std::int32_t, OpType::Mult > test = tests.GetNext();

	while (!tests.Done())
	{
		const std::int32_t expected = ExpectedProduct(test.x, test.y);

		std::int32_t ret = 0;
		bool fSuccess = SafeMultiply(test.x, test.y, ret);
		if( fSuccess != test.fExpected || ( fSuccess && ret != expected ) )
		{
			//assert(false);
			err_msg("Error in case int32_int32: ", test.x, test.y, test.fExpected);
		}

		fSuccess = true;
		ret = 0;
		try
		{
			SafeInt<std::int32_t> si(test.x);
			si *= test.y;
			ret = si;
		}
		catch (...)
		{
			fSuccess = false;
		}

		if( fSuccess != test.fExpected || ( fSuccess && ret != expected ) )
		{
			err_msg("Error in case int32_int32 throw: ", test.x, test.y, test.fExpected);
		}

		test = tests.GetNext();
	}
}

static void MultVerifyInt32Uint64()
{
	TestVector< std::int32_t, std::uint64_t, OpType::Mult > tests;
	TestCase<std::int32_t, std::uint64_t, OpType::Mult > test = tests.GetNext();

	while (!tests.Done())
	{
		const std::int32_t expected = ExpectedProduct(test.x, test.y);

		std::int32_t ret = 0;
		bool fSuccess = SafeMultiply(test.x, test.y, ret);
		if( fSuccess != test.fExpected || ( fSuccess && ret != expected ) )
		{
			//assert(false);
			err_msg( "Error in case int_uint64: ", test.x, test.y, test.fExpected );
		}

		fSuccess = true;
		ret = 0;
		try
		{
			SafeInt<std::int32_t> si(test.x);
			si *= test.y;
			ret = si;
		}
		catch(...)
		{
			fSuccess = false;
		}

		if( fSuccess != test.fExpected || ( fSuccess && ret != expected ) )
		{
			err_msg( "Error in case int_uint64 throw: ", test.x, test.y, test.fExpected );
		}

		test = tests.GetNext();
	}
}

static void MultVerifyInt32Uint32()
{
	TestVector< std::int32_t, std::uint32_t, OpType::Mult > tests;
	TestCase<std::int32_t, std::uint32_t, OpType::Mult > test = tests.GetNext();

	while (!tests.Done())
	{
		const std::int32_t expected = ExpectedProduct(test.x, test.y);

		std::int32_t ret = 0;
		bool fSuccess = SafeMultiply(test.x, test.y, ret);
		if( fSuccess != test.fExpected || ( fSuccess && ret != expected ) )
		{
			//assert(false);
			err_msg("Error in case int_uint32: ", test.x, test.y, test.fExpected);
		}

		fSuccess = true;
		ret = 0;
		try
		{
			SafeInt<std::int32_t> si(test.x);
			si *= test.y;
			ret = si;
		}
		catch (...)
		{
			fSuccess = false;
		}

		if( fSuccess != test.fExpected || ( fSuccess && ret != expected ) )
		{
			err_msg("Error in case int_uint32 throw: ", test.x, test.y, test.fExpected);
		}

		test = tests.GetNext();
	}
}

static const TestCase< std::uint8_t, std::uint8_t, OpType::Mult > uint8_uint8[] =
{
	{ 0,	0, true },
	{ 1,	0, true },
	{ 2,	0, true },
	{ 4,	0, true },
	{ 0x10,	0, true },
	{ 0x20,	0, true },
	{ 0x7f,	0, true },
	{ 0x80,	0, true },
	{ 0xc0,	0, true },
	{ 0xe0,	0, true },
	{ 0xff,	0, true },

	{ 0,	1, true },
	{ 1,	1, true },
	{ 2,	1, true },
	{ 4,	1, true },
	{ 0x10,	1, true },
	{ 0x20,	1, true },
	{ 0x7f,	1, true },
	{ 0x80,	1, true },
	{ 0xc0,	1, true },
	{ 0xe0,	1, true },
	{ 0xff,	1, true },

	{ 0,	2, true },
	{ 1,	2, true },
	{ 2,	2, true },
	{ 4,	2, true },
	{ 0x10,	2, true },
	{ 0x20,	2, true },
	{ 0x7f,	2, true },
	{ 0x80,	2, false },
	{ 0xc0,	2, false },
	{ 0xe0,	2, false },
	{ 0xff,	2, false },

	{ 0,	4, true },
	{ 1,	4, true },
	{ 2,	4, true },
	{ 4,	4, true },
	{ 0x10,	4, true },
	{ 0x20,	4, true },
	{ 0x3f,	4, true },
	{ 0x40,	4, false },
	{ 0x7f,	4, false },
	{ 0x80,	4, false },
	{ 0xc0,	4, false },
	{ 0xe0,	4, false },
	{ 0xff,	4, false },

	{ 0,	0x10, true },
	{ 1,	0x10, true },
	{ 2,	0x10, true },
	{ 4,	0x10, true },
	{ 0x0f,	0x10, true },
	{ 0x10,	0x10, false },
	{ 0x20,	0x10, false },
	{ 0x7f,	0x10, false },
	{ 0x80,	0x10, false },
	{ 0xc0,	0x10, false },
	{ 0xe0,	0x10, false },
	{ 0xff,	0x10, false },

	{ 0,	0x20, true },
	{ 1,	0x20, true },
	{ 2,	0x20, true },
	{ 4,	0x20, true },
	{ 7,	0x20, true },
	{ 0x10,	0x20, false },
	{ 0x20,	0x20, false },
	{ 0x7f,	0x20, false },
	{ 0x80,	0x20, false },
	{ 0xc0,	0x20, false },
	{ 0xe0,	0x20, false },
	{ 0xff,	0x20, false },

	{ 0,	0x7f, true },
	{ 1,	0x7f, true },
	{ 2,	0x7f, true },
	{ 4,	0x7f, false },
	{ 0x10,	0x7f, false },
	{ 0x20,	0x7f, false },
	{ 0x7f,	0x7f, false },
	{ 0x80,	0x7f, false },
	{ 0xc0,	0x7f, false },
	{ 0xe0,	0x7f, false },
	{ 0xff,	0x7f, false },

	{ 0,	0x40, true },
	{ 1,	0x40, true },
	{ 2,	0x40, true },
	{ 3,	0x40, true },
	{ 4,	0x40, false },
	{ 0x10,	0x40, false },
	{ 0x20,	0x40, false },
	{ 0x7f,	0x40, false },
	{ 0x80,	0x40, false },
	{ 0xc0,	0x40, false },
	{ 0xe0,	0x40, false },
	{ 0xff,	0x40, false },

	{ 0,	0x80, true },
	{ 1,	0x80, true },
	{ 2,	0x80, false },
	{ 4,	0x80, false },
	{ 0x10,	0x80, false },
	{ 0x20,	0x80, false },
	{ 0x7f,	0x80, false },
	{ 0x80,	0x80, false },
	{ 0xc0,	0x80, false },
	{ 0xe0,	0x80, false },
	{ 0xff,	0x80, false },

	{ 0,	0xff, true },
	{ 1,	0xff, true },
	{ 2,	0xff, false },
	{ 4,	0xff, false },
	{ 0x10,	0xff, false },
	{ 0x20,	0xff, false },
	{ 0x7f,	0xff, false },
	{ 0x80,	0xff, false },
	{ 0xc0,	0xff, false },
	{ 0xe0,	0xff, false },
	{ 0xff,	0xff, false },
};

static void MultVerifyUint8Uint8()
{
	size_t i;

	for( i = 0; i < COUNTOF(uint8_uint8); ++i )
	{
		const std::uint8_t expected = ExpectedProduct(uint8_uint8[i].x, uint8_uint8[i].y);

		std::uint8_t ret = 0;
		bool fSuccess = SafeMultiply(uint8_uint8[i].x, uint8_uint8[i].y, ret);
		if( fSuccess != uint8_uint8[i].fExpected || ( fSuccess && ret != expected ) )
		{
			//assert(false);
			err_msg( "Error in case uint8_uint8: ", (unsigned int)uint8_uint8[i].x, (unsigned int)uint8_uint8[i].y, uint8_uint8[i].fExpected );
		}

		// Now test throwing version
		fSuccess = true;
		ret = 0;
		try
		{
			SafeInt<std::uint8_t> si(uint8_uint8[i].x);
			si *= uint8_uint8[i].y;
			ret = si;
		}
		catch(...)
		{
			fSuccess = false;
		}

		if( fSuccess != uint8_uint8[i].fExpected || ( fSuccess && ret != expected ) )
		{
			err_msg( "Error in case uint8_uint8 throw: ", (unsigned int)uint8_uint8[i].x, (unsigned int)uint8_uint8[i].y, uint8_uint8[i].fExpected );
		}
	}
}

// 16-bit inputs are promoted to int, and any product above INT_MAX overflows it.
// 0xb504 * 0xb504 is the largest square that fits in an int, 0xb505 * 0xb505 does not.
static const TestCase< std::uint16_t, std::uint16_t, OpType::Mult > uint16_uint16[] =
{
	{ 0,	0, true },
	{ 1,	0, true },
	{ 2,	0, true },
	{ 4,	0, true },
	{ 0x7f,	0, true },
	{ 0xff,	0, true },
	{ 0x100,	0, true },
	{ 0x101,	0, true },
	{ 0x7fff,	0, true },
	{ 0x8000,	0, true },
	{ 0xb504,	0, true },
	{ 0xb505,	0, true },
	{ 0xfffe,	0, true },
	{ 0xffff,	0, true },

	{ 0,	1, true },
	{ 1,	1, true },
	{ 2,	1, true },
	{ 4,	1, true },
	{ 0x7f,	1, true },
	{ 0xff,	1, true },
	{ 0x100,	1, true },
	{ 0x101,	1, true },
	{ 0x7fff,	1, true },
	{ 0x8000,	1, true },
	{ 0xb504,	1, true },
	{ 0xb505,	1, true },
	{ 0xfffe,	1, true },
	{ 0xffff,	1, true },

	{ 0,	2, true },
	{ 1,	2, true },
	{ 2,	2, true },
	{ 4,	2, true },
	{ 0x7f,	2, true },
	{ 0xff,	2, true },
	{ 0x100,	2, true },
	{ 0x101,	2, true },
	{ 0x7fff,	2, true },
	{ 0x8000,	2, false },
	{ 0xb504,	2, false },
	{ 0xb505,	2, false },
	{ 0xfffe,	2, false },
	{ 0xffff,	2, false },

	{ 0,	4, true },
	{ 1,	4, true },
	{ 2,	4, true },
	{ 4,	4, true },
	{ 0x7f,	4, true },
	{ 0xff,	4, true },
	{ 0x100,	4, true },
	{ 0x101,	4, true },
	{ 0x3fff,	4, true },
	{ 0x4000,	4, false },
	{ 0x7fff,	4, false },
	{ 0x8000,	4, false },
	{ 0xb504,	4, false },
	{ 0xb505,	4, false },
	{ 0xfffe,	4, false },
	{ 0xffff,	4, false },

	{ 0,	0xff, true },
	{ 1,	0xff, true },
	{ 2,	0xff, true },
	{ 4,	0xff, true },
	{ 0x7f,	0xff, true },
	{ 0xff,	0xff, true },
	{ 0x100,	0xff, true },
	{ 0x101,	0xff, true },
	{ 0x102,	0xff, false },
	{ 0x7fff,	0xff, false },
	{ 0x8000,	0xff, false },
	{ 0xb504,	0xff, false },
	{ 0xb505,	0xff, false },
	{ 0xfffe,	0xff, false },
	{ 0xffff,	0xff, false },

	{ 0,	0x100, true },
	{ 1,	0x100, true },
	{ 2,	0x100, true },
	{ 4,	0x100, true },
	{ 0x7f,	0x100, true },
	{ 0xff,	0x100, true },
	{ 0x100,	0x100, false },
	{ 0x101,	0x100, false },
	{ 0x7fff,	0x100, false },
	{ 0x8000,	0x100, false },
	{ 0xb504,	0x100, false },
	{ 0xb505,	0x100, false },
	{ 0xfffe,	0x100, false },
	{ 0xffff,	0x100, false },

	{ 0,	0x101, true },
	{ 1,	0x101, true },
	{ 2,	0x101, true },
	{ 4,	0x101, true },
	{ 0x7f,	0x101, true },
	{ 0xff,	0x101, true },
	{ 0x100,	0x101, false },
	{ 0x101,	0x101, false },
	{ 0x7fff,	0x101, false },
	{ 0x8000,	0x101, false },
	{ 0xb504,	0x101, false },
	{ 0xb505,	0x101, false },
	{ 0xfffe,	0x101, false },
	{ 0xffff,	0x101, false },

	{ 0,	0x7fff, true },
	{ 1,	0x7fff, true },
	{ 2,	0x7fff, true },
	{ 3,	0x7fff, false },
	{ 4,	0x7fff, false },
	{ 0x7f,	0x7fff, false },
	{ 0xff,	0x7fff, false },
	{ 0x100,	0x7fff, false },
	{ 0x101,	0x7fff, false },
	{ 0x7fff,	0x7fff, false },
	{ 0x8000,	0x7fff, false },
	{ 0xb504,	0x7fff, false },
	{ 0xb505,	0x7fff, false },
	{ 0xfffe,	0x7fff, false },
	{ 0xffff,	0x7fff, false },

	{ 0,	0x8000, true },
	{ 1,	0x8000, true },
	{ 2,	0x8000, false },
	{ 4,	0x8000, false },
	{ 0x7f,	0x8000, false },
	{ 0xff,	0x8000, false },
	{ 0x100,	0x8000, false },
	{ 0x101,	0x8000, false },
	{ 0x7fff,	0x8000, false },
	{ 0x8000,	0x8000, false },
	{ 0xb504,	0x8000, false },
	{ 0xb505,	0x8000, false },
	{ 0xfffe,	0x8000, false },
	{ 0xffff,	0x8000, false },

	{ 0,	0xb504, true },
	{ 1,	0xb504, true },
	{ 2,	0xb504, false },
	{ 4,	0xb504, false },
	{ 0x7f,	0xb504, false },
	{ 0xff,	0xb504, false },
	{ 0x100,	0xb504, false },
	{ 0x101,	0xb504, false },
	{ 0x7fff,	0xb504, false },
	{ 0x8000,	0xb504, false },
	{ 0xb504,	0xb504, false },
	{ 0xb505,	0xb504, false },
	{ 0xfffe,	0xb504, false },
	{ 0xffff,	0xb504, false },

	{ 0,	0xb505, true },
	{ 1,	0xb505, true },
	{ 2,	0xb505, false },
	{ 4,	0xb505, false },
	{ 0x7f,	0xb505, false },
	{ 0xff,	0xb505, false },
	{ 0x100,	0xb505, false },
	{ 0x101,	0xb505, false },
	{ 0x7fff,	0xb505, false },
	{ 0x8000,	0xb505, false },
	{ 0xb504,	0xb505, false },
	{ 0xb505,	0xb505, false },
	{ 0xfffe,	0xb505, false },
	{ 0xffff,	0xb505, false },

	{ 0,	0xfffe, true },
	{ 1,	0xfffe, true },
	{ 2,	0xfffe, false },
	{ 4,	0xfffe, false },
	{ 0x7f,	0xfffe, false },
	{ 0xff,	0xfffe, false },
	{ 0x100,	0xfffe, false },
	{ 0x101,	0xfffe, false },
	{ 0x7fff,	0xfffe, false },
	{ 0x8000,	0xfffe, false },
	{ 0xb504,	0xfffe, false },
	{ 0xb505,	0xfffe, false },
	{ 0xfffe,	0xfffe, false },
	{ 0xffff,	0xfffe, false },

	{ 0,	0xffff, true },
	{ 1,	0xffff, true },
	{ 2,	0xffff, false },
	{ 4,	0xffff, false },
	{ 0x7f,	0xffff, false },
	{ 0xff,	0xffff, false },
	{ 0x100,	0xffff, false },
	{ 0x101,	0xffff, false },
	{ 0x7fff,	0xffff, false },
	{ 0x8000,	0xffff, false },
	{ 0xb504,	0xffff, false },
	{ 0xb505,	0xffff, false },
	{ 0xfffe,	0xffff, false },
	{ 0xffff,	0xffff, false },
};

static void MultVerifyUint16Uint16()
{
	size_t i;

	for( i = 0; i < COUNTOF(uint16_uint16); ++i )
	{
		const std::uint32_t expected = (std::uint32_t)uint16_uint16[i].x * (std::uint32_t)uint16_uint16[i].y;

		std::uint16_t ret = 0;
		bool fSuccess = SafeMultiply(uint16_uint16[i].x, uint16_uint16[i].y, ret);
		if( fSuccess != uint16_uint16[i].fExpected || ( fSuccess && ret != expected ) )
		{
			err_msg( "Error in case uint16_uint16: ", uint16_uint16[i].x, uint16_uint16[i].y, uint16_uint16[i].fExpected );
		}

		// Now test throwing version
		fSuccess = true;
		ret = 0;
		try
		{
			SafeInt<std::uint16_t> si(uint16_uint16[i].x);
			si *= uint16_uint16[i].y;
			ret = si;
		}
		catch(...)
		{
			fSuccess = false;
		}

		if( fSuccess != uint16_uint16[i].fExpected || ( fSuccess && ret != expected ) )
		{
			err_msg( "Error in case uint16_uint16 throw: ", uint16_uint16[i].x, uint16_uint16[i].y, uint16_uint16[i].fExpected );
		}
	}
}

#if !defined __GNUC__
#pragma warning( disable: 4309 )
#endif

static const TestCase< std::int8_t, std::int8_t, OpType::Mult > int8_int8[] =
{
	{ (std::int8_t)0,	0, true },
	{ (std::int8_t)1,	0, true },
	{ (std::int8_t)2,	0, true },
	{ (std::int8_t)4,	0, true },
	{ (std::int8_t)0x10,	0, true },
	{ (std::int8_t)0x20,	0, true },
	{ (std::int8_t)0x7f,	0, true },
	{ (std::int8_t)0x80,	0, true },
	{ (std::int8_t)0xc0,	0, true },
	{ (std::int8_t)0xe0,	0, true },
	{ (std::int8_t)0xfe,	0, true },
	{ (std::int8_t)0xff,	0, true },

	{ (std::int8_t)0,	1, true },
	{ (std::int8_t)1,	1, true },
	{ (std::int8_t)2,	1, true },
	{ (std::int8_t)4,	1, true },
	{ (std::int8_t)0x10,	1, true },
	{ (std::int8_t)0x20,	1, true },
	{ (std::int8_t)0x7f,	1, true },
	{ (std::int8_t)0x80,	1, true },
	{ (std::int8_t)0xc0,	1, true },
	{ (std::int8_t)0xe0,	1, true },
	{ (std::int8_t)0xfe,	1, true },
	{ (std::int8_t)0xff,	1, true },

	{ (std::int8_t)0,	2, true },
	{ (std::int8_t)1,	2, true },
	{ (std::int8_t)2,	2, true },
	{ (std::int8_t)4,	2, true },
	{ (std::int8_t)0x10,	2, true },
	{ (std::int8_t)0x20,	2, true },
	{ (std::int8_t)0x3f,	2, true },
	{ (std::int8_t)0x40,	2, false },
	{ (std::int8_t)0x7f,	2, false },
	{ (std::int8_t)0x80,	2, false },
	{ (std::int8_t)0xc0,	2, true },
	{ (std::int8_t)0xe0,	2, true },
	{ (std::int8_t)0xfe,	2, true },
	{ (std::int8_t)0xff,	2, true },

	{ (std::int8_t)0,	4, true },
	{ (std::int8_t)1,	4, true },
	{ (std::int8_t)2,	4, true },
	{ (std::int8_t)4,	4, true },
	{ (std::int8_t)0x10,	4, true },
	{ (std::int8_t)0x1f,	4, true },
	{ (std::int8_t)0x20,	4, false },
	{ (std::int8_t)0x7f,	4, false },
	{ (std::int8_t)0x80,	4, false },
	{ (std::int8_t)0xc0,	4, false },
	{ (std::int8_t)0xdf,	4, false },
	{ (std::int8_t)0xe0,	4, true },
	{ (std::int8_t)0xfe,	4, true },
	{ (std::int8_t)0xff,	4, true },

	{ (std::int8_t)0,	0x10, true },
	{ (std::int8_t)1,	0x10, true },
	{ (std::int8_t)2,	0x10, true },
	{ (std::int8_t)4,	0x10, true },
	{ (std::int8_t)7,	0x10, true },
	{ (std::int8_t)8,	0x10, false },
	{ (std::int8_t)0x10,	0x10, false },
	{ (std::int8_t)0x20,	0x10, false },
	{ (std::int8_t)0x7f,	0x10, false },
	{ (std::int8_t)0x80,	0x10, false },
	{ (std::int8_t)0xc0,	0x10, false },
	{ (std::int8_t)0xe0,	0x10, false },
	{ (std::int8_t)0xf7,	0x10, false },
	{ (std::int8_t)0xf8,	0x10, true },
	{ (std::int8_t)0xfe,	0x10, true },
	{ (std::int8_t)0xff,	0x10, true },

	{ (std::int8_t)0,	0x20, true },
	{ (std::int8_t)1,	0x20, true },
	{ (std::int8_t)2,	0x20, true },
	{ (std::int8_t)3,	0x20, true },
	{ (std::int8_t)4,	0x20, false },
	{ (std::int8_t)0x10,	0x20, false },
	{ (std::int8_t)0x20,	0x20, false },
	{ (std::int8_t)0x7f,	0x20, false },
	{ (std::int8_t)0x80,	0x20, false },
	{ (std::int8_t)0xc0,	0x20, false },
	{ (std::int8_t)0xe0,	0x20, false },
	{ (std::int8_t)0xfb,	0x20, false },
	{ (std::int8_t)0xfc,	0x20, true },
	{ (std::int8_t)0xfe,	0x20, true },
	{ (std::int8_t)0xff,	0x20, true },

	{ (std::int8_t)0,	0x40, true },
	{ (std::int8_t)1,	0x40, true },
	{ (std::int8_t)2,	0x40, false },
	{ (std::int8_t)3,	0x40, false },
	{ (std::int8_t)4,	0x40, false },
	{ (std::int8_t)0x10,	0x40, false },
	{ (std::int8_t)0x20,	0x40, false },
	{ (std::int8_t)0x7f,	0x40, false },
	{ (std::int8_t)0x80,	0x40, false },
	{ (std::int8_t)0xc0,	0x40, false },
	{ (std::int8_t)0xe0,	0x40, false },
	{ (std::int8_t)0xfd,	0x40, false },
	{ (std::int8_t)0xfe,	0x40, true },
	{ (std::int8_t)0xff,	0x40, true },

	{ (std::int8_t)0,	0x7f, true },
	{ (std::int8_t)1,	0x7f, true },
	{ (std::int8_t)2,	0x7f, false },
	{ (std::int8_t)4,	0x7f, false },
	{ (std::int8_t)0x10,	0x7f, false },
	{ (std::int8_t)0x20,	0x7f, false },
	{ (std::int8_t)0x7f,	0x7f, false },
	{ (std::int8_t)0x80,	0x7f, false },
	{ (std::int8_t)0xc0,	0x7f, false },
	{ (std::int8_t)0xe0,	0x7f, false },
	{ (std::int8_t)0xfe,	0x7f, false },
	{ (std::int8_t)0xff,	0x7f, true },

	{ (std::int8_t)0,	(std::int8_t)0x80, true },
	{ (std::int8_t)1,	(std::int8_t)0x80, true },
	{ (std::int8_t)2,	(std::int8_t)0x80, false },
	{ (std::int8_t)3,	(std::int8_t)0x80, false },
	{ (std::int8_t)4,	(std::int8_t)0x80, false },
	{ (std::int8_t)0x10,	(std::int8_t)0x80, false },
	{ (std::int8_t)0x20,	(std::int8_t)0x80, false },
	{ (std::int8_t)0x7f,	(std::int8_t)0x80, false },
	{ (std::int8_t)0x80,	(std::int8_t)0x80, false },
	{ (std::int8_t)0xc0,	(std::int8_t)0x80, false },
	{ (std::int8_t)0xe0,	(std::int8_t)0x80, false },
	{ (std::int8_t)0xfe,	(std::int8_t)0x80, false },
	{ (std::int8_t)0xff,	(std::int8_t)0x80, false },

	{ (std::int8_t)0,	(std::int8_t)0xfe, true },
	{ (std::int8_t)1,	(std::int8_t)0xfe, true },
	{ (std::int8_t)2,	(std::int8_t)0xfe, true },
	{ (std::int8_t)4,	(std::int8_t)0xfe, true },
	{ (std::int8_t)0x10,	(std::int8_t)0xfe, true },
	{ (std::int8_t)0x20,	(std::int8_t)0xfe, true },
	{ (std::int8_t)0x40,	(std::int8_t)0xfe, true },
	{ (std::int8_t)0x41,	(std::int8_t)0xfe, false },
	{ (std::int8_t)0x7f,	(std::int8_t)0xfe, false },
	{ (std::int8_t)0x80,	(std::int8_t)0xfe, false },
	{ (std::int8_t)0xc0,	(std::int8_t)0xfe, false },
	{ (std::int8_t)0xdf,	(std::int8_t)0xfe, true },
	{ (std::int8_t)0xe0,	(std::int8_t)0xfe, true },
	{ (std::int8_t)0xff,	(std::int8_t)0xfe, true },

	{ (std::int8_t)0,	(std::int8_t)0xff, true },
	{ (std::int8_t)1,	(std::int8_t)0xff, true },
	{ (std::int8_t)2,	(std::int8_t)0xff, true },
	{ (std::int8_t)4,	(std::int8_t)0xff, true },
	{ (std::int8_t)0x10,	(std::int8_t)0xff, true },
	{ (std::int8_t)0x20,	(std::int8_t)0xff, true },
	{ (std::int8_t)0x7f,	(std::int8_t)0xff, true },
	{ (std::int8_t)0x80,	(std::int8_t)0xff, false },
	{ (std::int8_t)0xc0,	(std::int8_t)0xff, true },
	{ (std::int8_t)0xe0,	(std::int8_t)0xff, true },
	{ (std::int8_t)0xff,	(std::int8_t)0xff, true },
};

#if !defined __GNUC__
#pragma warning( default: 4309 )
#endif

static void MultVerifyInt8Int8()
{
	size_t i;

	for( i = 0; i < COUNTOF(int8_int8); ++i )
	{
		const std::int8_t expected = ExpectedProduct(int8_int8[i].x, int8_int8[i].y);

		std::int8_t ret = 0;
		bool fSuccess = SafeMultiply(int8_int8[i].x, int8_int8[i].y, ret);
		if( fSuccess != int8_int8[i].fExpected || ( fSuccess && ret != expected ) )
		{
			//assert(false);
			err_msg( "Error in case int8_int8: ", (unsigned int)int8_int8[i].x, (unsigned int)int8_int8[i].y, int8_int8[i].fExpected );
		}

		// Now test throwing version
		fSuccess = true;
		ret = 0;
		try
		{
			SafeInt<std::int8_t> si(int8_int8[i].x);
			si *= int8_int8[i].y;
			ret = si;
		}
		catch(...)
		{
			fSuccess = false;
		}

		if( fSuccess != int8_int8[i].fExpected || ( fSuccess && ret != expected ) )
		{
			err_msg( "Error in case int8_int8 throw: ", (unsigned int)int8_int8[i].x, (unsigned int)int8_int8[i].y, int8_int8[i].fExpected );
		}
	}
}

void MultVerify()
{
	std::cout << "Verifying Multiplication:" << std::endl;

	MultVerifyUint64Uint64();
	MultVerifyUint64Uint();
	MultVerifyUint64Int64();
	MultVerifyUint64Int();

	MultVerifyUintUint64();
	MultVerifyUint32Uint32();
	MultVerifyUintInt64();
	MultVerifyUint32Int32();

	MultVerifyInt64Int64();
	MultVerifyInt64Uint64();
	MultVerifyInt64Int();
	MultVerifyInt64Uint32();

	MultVerifyInt32Uint64();
	MultVerifyInt32Uint32();
	MultVerifyInt32Int64();
	MultVerifyInt32Int32();

	// TBD 16 and 8-bit complete
	MultVerifyInt8Int8();
	MultVerifyUint8Uint8();
	MultVerifyUint16Uint16();
}

}