#pragma once

#define HIGH_PRECISION

#ifdef HIGH_PRECISION

typedef long long fixed;

#define FRACTIONAL_BITS 24

inline fixed i_to_fx(long long i)
{
	return i << FRACTIONAL_BITS;
}

inline fixed f_to_fx(float f)
{
	return (1 << FRACTIONAL_BITS) * f;
}

inline fixed fx_mul(fixed a, fixed b)
{
	return (a * b) >> FRACTIONAL_BITS;
}

inline fixed fx_div(fixed a, fixed b)
{
	if (b != 0)
	{
		return (a << FRACTIONAL_BITS) / b;
	}

	return a > 0 ? INT32_MAX : INT32_MIN;
}

inline fixed fx_int(fixed a)
{
	return (a >> FRACTIONAL_BITS) << FRACTIONAL_BITS;
}

inline fixed fx_frac(fixed a)
{
	return a & ((1 << FRACTIONAL_BITS) - 1);
}

inline int fx_to_i(fixed a)
{
	return a >> FRACTIONAL_BITS;
}

inline float fx_to_f(fixed a)
{
	return a / (float)(1 << FRACTIONAL_BITS);
}

#endif

#ifndef HIGH_PRECISION

typedef int fixed;

#define FRACTIONAL_BITS 16

inline fixed i_to_fx(int i)
{
	return i << FRACTIONAL_BITS;
}

inline fixed f_to_fx(float f)
{
	return (1 << FRACTIONAL_BITS) * f;
}

inline fixed fx_mul(fixed a, fixed b)
{
	return ((long long)a * b) >> FRACTIONAL_BITS;
}

inline fixed fx_div(fixed a, fixed b)
{
	if (b != 0)
	{
		return ((long long)a << FRACTIONAL_BITS) / b;
	}

	return a > 0 ? INT32_MAX : INT32_MIN;
}

inline fixed fx_int(fixed a)
{
	return (a >> FRACTIONAL_BITS) << FRACTIONAL_BITS;
}

inline fixed fx_frac(fixed a)
{
	return a & ((1 << FRACTIONAL_BITS) - 1);
}

inline int fx_to_i(fixed a)
{
	return a >> FRACTIONAL_BITS;
}

inline float fx_to_f(fixed a)
{
	return a / (float)(1 << FRACTIONAL_BITS);
}

#endif