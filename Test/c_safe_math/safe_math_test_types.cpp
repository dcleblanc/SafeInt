// Licensed under the MIT License.
// Copyright David LeBlanc - dcl@dleblanc.net
#if defined _MSC_VER
// Inline expansion warnings
#pragma warning(disable:4710 4711)
#endif

#include "safe_math_test.h"
#include <limits>

// Tests for the cast functions, and for the functions named with C types (long, long long, etc.)
// that forward to the fixed size versions covered by the other tests.

extern "C" void cast_test();
extern "C" void named_type_test();

// Each of these is converted to the input type, so that every function gets
// values on both sides of the limits of all the smaller types.
static const std::uint64_t cast_values[] =
{
	0, 1, 2,
	0x7e, 0x7f, 0x80, 0x81, 0xfe, 0xff, 0x100, 0x101,
	0x7ffe, 0x7fff, 0x8000, 0x8001, 0xfffe, 0xffff, 0x10000, 0x10001,
	0x7ffffffe, 0x7fffffff, 0x80000000, 0x80000001, 0xfffffffe, 0xffffffff, 0x100000000, 0x100000001,
	0x7ffffffffffffffe, 0x7fffffffffffffff, 0x8000000000000000, 0x8000000000000001,
	// Negative numbers, if the input is signed
	0xffffffffffffffff, 0xfffffffffffffffe,
	0xffffffffffffff81, 0xffffffffffffff80, 0xffffffffffffff7f, 0xffffffffffffff00, 0xfffffffffffffeff,
	0xffffffffffff8001, 0xffffffffffff8000, 0xffffffffffff7fff, 0xffffffffffff0000, 0xfffffffffffeffff,
	0xffffffff80000001, 0xffffffff80000000, 0xffffffff7fffffff, 0xffffffff00000000, 0xfffffffeffffffff
};

template <typename To, typename From>
bool cast_is_safe(From in)
{
	if (in < static_cast<From>(1) && in != 0)
	{
		// Negative
		return std::numeric_limits<To>::is_signed &&
			static_cast<std::int64_t>(in) >= static_cast<std::int64_t>((std::numeric_limits<To>::min)());
	}

	return static_cast<std::uint64_t>(in) <= static_cast<std::uint64_t>((std::numeric_limits<To>::max)());
}

template <typename To, typename From>
void cast_test_base(const char* type_str, int (*check_fcn)(From), To(*safe_fcn)(From))
{
	for (std::size_t i = 0; i < sizeof(cast_values) / sizeof(cast_values[0]); ++i)
	{
		const From in = static_cast<From>(cast_values[i]);
		const bool expected = cast_is_safe<To, From>(in);
		bool actual;

		try
		{
			// These return 0 if safe
			actual = check_fcn(in) == 0;
		}
		catch (...)
		{
			// The check functions should never call safe_math_fail
			throw std::runtime_error(std::string("Unexpected abort in check_cast_") + type_str);
		}

		if (actual != expected)
			throw std::runtime_error(std::string("Failure in check_cast_") + type_str);

		To out = 0;

		try
		{
			out = safe_fcn(in);
			actual = true;
		}
		catch (...)
		{
			actual = false;
		}

		if (actual != expected)
			throw std::runtime_error(std::string("Failure in safe_cast_") + type_str);

		if (actual && out != static_cast<To>(in))
			throw std::runtime_error(std::string("Wrong value in safe_cast_") + type_str);
	}
}

static void cast_tests()
{
	cast_test_base<std::int8_t, std::int32_t>("int8_int32", &check_cast_int8_int32, &safe_cast_int8_int32);
	cast_test_base<std::int8_t, std::int64_t>("int8_int64", &check_cast_int8_int64, &safe_cast_int8_int64);
	cast_test_base<std::int8_t, std::uint32_t>("int8_uint32", &check_cast_int8_uint32, &safe_cast_int8_uint32);
	cast_test_base<std::int8_t, std::uint64_t>("int8_uint64", &check_cast_int8_uint64, &safe_cast_int8_uint64);

	cast_test_base<std::int16_t, std::int32_t>("int16_int32", &check_cast_int16_int32, &safe_cast_int16_int32);
	cast_test_base<std::int16_t, std::int64_t>("int16_int64", &check_cast_int16_int64, &safe_cast_int16_int64);
	cast_test_base<std::int16_t, std::uint32_t>("int16_uint32", &check_cast_int16_uint32, &safe_cast_int16_uint32);
	cast_test_base<std::int16_t, std::uint64_t>("int16_uint64", &check_cast_int16_uint64, &safe_cast_int16_uint64);

	cast_test_base<std::int32_t, std::int64_t>("int32_int64", &check_cast_int32_int64, &safe_cast_int32_int64);
	cast_test_base<std::int32_t, std::uint32_t>("int32_uint32", &check_cast_int32_uint32, &safe_cast_int32_uint32);
	cast_test_base<std::int32_t, std::uint64_t>("int32_uint64", &check_cast_int32_uint64, &safe_cast_int32_uint64);

	cast_test_base<std::int64_t, std::uint64_t>("int64_uint64", &check_cast_int64_uint64, &safe_cast_int64_uint64);

	cast_test_base<std::uint8_t, std::int32_t>("uint8_int32", &check_cast_uint8_int32, &safe_cast_uint8_int32);
	cast_test_base<std::uint8_t, std::int64_t>("uint8_int64", &check_cast_uint8_int64, &safe_cast_uint8_int64);
	cast_test_base<std::uint8_t, std::uint32_t>("uint8_uint32", &check_cast_uint8_uint32, &safe_cast_uint8_uint32);
	cast_test_base<std::uint8_t, std::uint64_t>("uint8_uint64", &check_cast_uint8_uint64, &safe_cast_uint8_uint64);

	cast_test_base<std::uint16_t, std::int32_t>("uint16_int32", &check_cast_uint16_int32, &safe_cast_uint16_int32);
	cast_test_base<std::uint16_t, std::int64_t>("uint16_int64", &check_cast_uint16_int64, &safe_cast_uint16_int64);
	cast_test_base<std::uint16_t, std::uint32_t>("uint16_uint32", &check_cast_uint16_uint32, &safe_cast_uint16_uint32);
	cast_test_base<std::uint16_t, std::uint64_t>("uint16_uint64", &check_cast_uint16_uint64, &safe_cast_uint16_uint64);

	cast_test_base<std::uint32_t, std::int32_t>("uint32_int32", &check_cast_uint32_int32, &safe_cast_uint32_int32);
	cast_test_base<std::uint32_t, std::int64_t>("uint32_int64", &check_cast_uint32_int64, &safe_cast_uint32_int64);
	cast_test_base<std::uint32_t, std::uint64_t>("uint32_uint64", &check_cast_uint32_uint64, &safe_cast_uint32_uint64);

	cast_test_base<std::uint64_t, std::int64_t>("uint64_int64", &check_cast_uint64_int64, &safe_cast_uint64_int64);

	cast_test_base<char, int>("char_int", &check_cast_char_int, &safe_cast_char_int);
	cast_test_base<char, unsigned int>("char_uint", &check_cast_char_uint, &safe_cast_char_uint);
	cast_test_base<char, long>("char_long", &check_cast_char_long, &safe_cast_char_long);
	cast_test_base<char, long long>("char_longlong", &check_cast_char_longlong, &safe_cast_char_longlong);
	cast_test_base<char, unsigned long long>("char_ulonglong", &check_cast_char_ulonglong, &safe_cast_char_ulonglong);

	cast_test_base<signed char, int>("schar_int", &check_cast_schar_int, &safe_cast_schar_int);
	cast_test_base<signed char, unsigned int>("schar_uint", &check_cast_schar_uint, &safe_cast_schar_uint);
	cast_test_base<signed char, long>("schar_long", &check_cast_schar_long, &safe_cast_schar_long);
	cast_test_base<signed char, long long>("schar_longlong", &check_cast_schar_longlong, &safe_cast_schar_longlong);
	cast_test_base<signed char, unsigned long long>("schar_ulonglong", &check_cast_schar_ulonglong, &safe_cast_schar_ulonglong);

	cast_test_base<unsigned char, int>("uchar_int", &check_cast_uchar_int, &safe_cast_uchar_int);
	cast_test_base<unsigned char, unsigned int>("uchar_uint", &check_cast_uchar_uint, &safe_cast_uchar_uint);
	cast_test_base<unsigned char, long>("uchar_long", &check_cast_uchar_long, &safe_cast_uchar_long);
	cast_test_base<unsigned char, long long>("uchar_longlong", &check_cast_uchar_longlong, &safe_cast_uchar_longlong);
	cast_test_base<unsigned char, unsigned long long>("uchar_ulonglong", &check_cast_uchar_ulonglong, &safe_cast_uchar_ulonglong);

	cast_test_base<short, int>("short_int", &check_cast_short_int, &safe_cast_short_int);
	cast_test_base<short, unsigned int>("short_uint", &check_cast_short_uint, &safe_cast_short_uint);
	cast_test_base<short, long>("short_long", &check_cast_short_long, &safe_cast_short_long);
	cast_test_base<short, long long>("short_longlong", &check_cast_short_longlong, &safe_cast_short_longlong);
	cast_test_base<short, unsigned long long>("short_ulonglong", &check_cast_short_ulonglong, &safe_cast_short_ulonglong);

	cast_test_base<unsigned short, int>("ushort_int", &check_cast_ushort_int, &safe_cast_ushort_int);
	cast_test_base<unsigned short, unsigned int>("ushort_uint", &check_cast_ushort_uint, &safe_cast_ushort_uint);
	cast_test_base<unsigned short, long>("ushort_long", &check_cast_ushort_long, &safe_cast_ushort_long);
	cast_test_base<unsigned short, long long>("ushort_longlong", &check_cast_ushort_longlong, &safe_cast_ushort_longlong);
	cast_test_base<unsigned short, unsigned long long>("ushort_ulonglong", &check_cast_ushort_ulonglong, &safe_cast_ushort_ulonglong);

	cast_test_base<int, unsigned int>("int_uint", &check_cast_int_uint, &safe_cast_int_uint);
	cast_test_base<int, long>("int_long", &check_cast_int_long, &safe_cast_int_long);
	cast_test_base<int, unsigned long>("int_ulong", &check_cast_int_ulong, &safe_cast_int_ulong);
	cast_test_base<int, long long>("int_longlong", &check_cast_int_longlong, &safe_cast_int_longlong);
	cast_test_base<int, unsigned long long>("int_ulonglong", &check_cast_int_ulonglong, &safe_cast_int_ulonglong);

	cast_test_base<unsigned int, int>("uint_int", &check_cast_uint_int, &safe_cast_uint_int);
	cast_test_base<unsigned int, long>("uint_long", &check_cast_uint_long, &safe_cast_uint_long);
	cast_test_base<unsigned int, unsigned long>("uint_ulong", &check_cast_uint_ulong, &safe_cast_uint_ulong);
	cast_test_base<unsigned int, long long>("uint_longlong", &check_cast_uint_longlong, &safe_cast_uint_longlong);
	cast_test_base<unsigned int, unsigned long long>("uint_ulonglong", &check_cast_uint_ulonglong, &safe_cast_uint_ulonglong);

	cast_test_base<long, unsigned long>("long_ulong", &check_cast_long_ulong, &safe_cast_long_ulong);
	cast_test_base<long, long long>("long_longlong", &check_cast_long_longlong, &safe_cast_long_longlong);
	cast_test_base<long, unsigned long long>("long_ulonglong", &check_cast_long_ulonglong, &safe_cast_long_ulonglong);

	cast_test_base<unsigned long, long>("ulong_long", &check_cast_ulong_long, &safe_cast_ulong_long);
	cast_test_base<unsigned long, long long>("ulong_longlong", &check_cast_ulong_longlong, &safe_cast_ulong_longlong);
	cast_test_base<unsigned long, unsigned long long>("ulong_ulonglong", &check_cast_ulong_ulonglong, &safe_cast_ulong_ulonglong);

	cast_test_base<long long, unsigned long long>("longlong_ulonglong", &check_cast_longlong_ulonglong, &safe_cast_longlong_ulonglong);

	cast_test_base<unsigned long long, long long>("ulonglong_longlong", &check_cast_ulonglong_longlong, &safe_cast_ulonglong_longlong);
}

template <typename T, typename U>
void named_type_test_case(const char* name, bool (*check_fcn)(T, U, T*), T(*safe_fcn)(T, U), T t, U u, bool expected, T value)
{
	// Start with something that isn't the answer, so that we will notice if it isn't written
	T ret = 99;
	bool actual = check_fcn(t, u, &ret);

	if (actual != expected)
		throw std::runtime_error(std::string("Failure in check_") + name);

	if (actual && ret != value)
		throw std::runtime_error(std::string("Wrong value in check_") + name);

	try
	{
		ret = safe_fcn(t, u);
		actual = true;
	}
	catch (...)
	{
		actual = false;
	}

	if (actual != expected)
		throw std::runtime_error(std::string("Failure in safe_") + name);

	if (actual && ret != value)
		throw std::runtime_error(std::string("Wrong value in safe_") + name);
}

// The inputs are volatile so that the compiler can't work out the answers ahead of time.
template <typename T>
struct named_type_values
{
	static T get_max() { volatile T t = (std::numeric_limits<T>::max)(); return t; }
	static T get_min() { volatile T t = (std::numeric_limits<T>::min)(); return t; }
	static T get(int i) { volatile T t = static_cast<T>(i); return t; }
};

#define NAMED_TYPE_CASE(op, t_name, T, u_name, U, x, y, expected, value) \
	named_type_test_case<T, U>(#op "_" #t_name "_" #u_name, \
		&check_##op##_##t_name##_##u_name, &safe_##op##_##t_name##_##u_name, x, y, expected, static_cast<T>(value))

// One that works, and one that doesn't for each operator
#define TEST_NAMED_TYPES(t_name, T, u_name, U) \
	NAMED_TYPE_CASE(add, t_name, T, u_name, U, named_type_values<T>::get(6), named_type_values<U>::get(2), true, 8); \
	NAMED_TYPE_CASE(add, t_name, T, u_name, U, named_type_values<T>::get_max(), named_type_values<U>::get(1), false, 0); \
	NAMED_TYPE_CASE(sub, t_name, T, u_name, U, named_type_values<T>::get(6), named_type_values<U>::get(2), true, 4); \
	NAMED_TYPE_CASE(sub, t_name, T, u_name, U, named_type_values<T>::get_min(), named_type_values<U>::get(1), false, 0); \
	NAMED_TYPE_CASE(mul, t_name, T, u_name, U, named_type_values<T>::get(6), named_type_values<U>::get(2), true, 12); \
	NAMED_TYPE_CASE(mul, t_name, T, u_name, U, named_type_values<T>::get_max(), named_type_values<U>::get(2), false, 0); \
	NAMED_TYPE_CASE(div, t_name, T, u_name, U, named_type_values<T>::get(6), named_type_values<U>::get(2), true, 3); \
	NAMED_TYPE_CASE(div, t_name, T, u_name, U, named_type_values<T>::get(6), named_type_values<U>::get(0), false, 0)

static void named_type_tests()
{
	TEST_NAMED_TYPES(int, int, int, int);
	TEST_NAMED_TYPES(int, int, uint, unsigned int);
	TEST_NAMED_TYPES(int, int, long, long);
	TEST_NAMED_TYPES(int, int, ulong, unsigned long);
	TEST_NAMED_TYPES(int, int, longlong, long long);
	TEST_NAMED_TYPES(int, int, ulonglong, unsigned long long);

	TEST_NAMED_TYPES(uint, unsigned int, int, int);
	TEST_NAMED_TYPES(uint, unsigned int, uint, unsigned int);
	TEST_NAMED_TYPES(uint, unsigned int, long, long);
	TEST_NAMED_TYPES(uint, unsigned int, ulong, unsigned long);
	TEST_NAMED_TYPES(uint, unsigned int, longlong, long long);
	TEST_NAMED_TYPES(uint, unsigned int, ulonglong, unsigned long long);

	TEST_NAMED_TYPES(long, long, int, int);
	TEST_NAMED_TYPES(long, long, uint, unsigned int);
	TEST_NAMED_TYPES(long, long, long, long);
	TEST_NAMED_TYPES(long, long, ulong, unsigned long);
	TEST_NAMED_TYPES(long, long, longlong, long long);
	TEST_NAMED_TYPES(long, long, ulonglong, unsigned long long);

	TEST_NAMED_TYPES(ulong, unsigned long, int, int);
	TEST_NAMED_TYPES(ulong, unsigned long, uint, unsigned int);
	TEST_NAMED_TYPES(ulong, unsigned long, long, long);
	TEST_NAMED_TYPES(ulong, unsigned long, ulong, unsigned long);
	TEST_NAMED_TYPES(ulong, unsigned long, longlong, long long);
	TEST_NAMED_TYPES(ulong, unsigned long, ulonglong, unsigned long long);

	TEST_NAMED_TYPES(longlong, long long, int, int);
	TEST_NAMED_TYPES(longlong, long long, uint, unsigned int);
	TEST_NAMED_TYPES(longlong, long long, long, long);
	TEST_NAMED_TYPES(longlong, long long, ulong, unsigned long);
	TEST_NAMED_TYPES(longlong, long long, longlong, long long);
	TEST_NAMED_TYPES(longlong, long long, ulonglong, unsigned long long);

	TEST_NAMED_TYPES(ulonglong, unsigned long long, int, int);
	TEST_NAMED_TYPES(ulonglong, unsigned long long, uint, unsigned int);
	TEST_NAMED_TYPES(ulonglong, unsigned long long, long, long);
	TEST_NAMED_TYPES(ulonglong, unsigned long long, ulong, unsigned long);
	TEST_NAMED_TYPES(ulonglong, unsigned long long, longlong, long long);
	TEST_NAMED_TYPES(ulonglong, unsigned long long, ulonglong, unsigned long long);
}

// These look like simple functions a customer might write. The output variable is initialized,
// and then returned, which is what it takes for gcc to drop a write made using the wrong pointer type.
#if defined __GNUC__
#define TEST_NOINLINE __attribute__((noinline))
#else
#define TEST_NOINLINE
#endif

template <typename T>
struct output_test
{
	typedef bool (*check_fcn)(T, T, T*);

	template <check_fcn fcn>
	TEST_NOINLINE static T run(T t, T u)
	{
		T ret = 99;

		if (!fcn(t, u, &ret))
			return 98;

		return ret;
	}
};

#define TEST_OUTPUT(name, T) \
	if (output_test<T>::run<&check_add_##name##_##name>(6, 2) != 8 || \
		output_test<T>::run<&check_sub_##name##_##name>(6, 2) != 4 || \
		output_test<T>::run<&check_mul_##name##_##name>(6, 2) != 12 || \
		output_test<T>::run<&check_div_##name##_##name>(6, 2) != 3) \
		throw std::runtime_error("Output not written for " #name)

static void output_tests()
{
	TEST_OUTPUT(int, int);
	TEST_OUTPUT(uint, unsigned int);
	TEST_OUTPUT(long, long);
	TEST_OUTPUT(ulong, unsigned long);
	TEST_OUTPUT(longlong, long long);
	TEST_OUTPUT(ulonglong, unsigned long long);
}

extern "C" void cast_test()
{
	try
	{
		cast_tests();
		std::cout << "Cast tests completed" << std::endl;
	}
	catch (std::exception& err)
	{
		std::cout << "Error: Cast tests failed - " << err.what() << std::endl;
	}
}

extern "C" void named_type_test()
{
	try
	{
		named_type_tests();
		output_tests();
		std::cout << "Named type tests completed" << std::endl;
	}
	catch (std::exception& err)
	{
		std::cout << "Error: Named type tests failed - " << err.what() << std::endl;
	}
}
