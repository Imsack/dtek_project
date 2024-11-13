#pragma once

typedef long long fixed;

#define FRACTIONAL_BITS 20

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
	return (a / b) << FRACTIONAL_BITS;
}

inline fixed fx_int(fixed a)
{
	return (a >> FRACTIONAL_BITS) << FRACTIONAL_BITS;
}

inline fixed fx_frac(fixed a)
{
	return a & ((1 << FRACTIONAL_BITS) - 1);
}

inline long long fx_to_i(fixed a)
{
	return a >> FRACTIONAL_BITS;
}

inline float fx_to_f(fixed a)
{
	return a / (float)(1 << FRACTIONAL_BITS);
}