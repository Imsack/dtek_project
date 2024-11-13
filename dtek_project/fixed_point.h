#pragma once

typedef int fixed;

#define FRACTIONAL_BITS 16

inline fixed int_to_fp(int i)
{
	return i << FRACTIONAL_BITS;
}

inline fixed float_to_fp(float f)
{
	return (1 << FRACTIONAL_BITS) * f;
}

inline fixed fp_mul(fixed a, fixed b)
{
	return (a * b) >> FRACTIONAL_BITS;
}

inline fixed fp_div(fixed a, fixed b)
{
	return (a / b) << FRACTIONAL_BITS;
}

inline fixed fp_int(fixed a)
{
	return (a >> FRACTIONAL_BITS) << FRACTIONAL_BITS;
}

inline fixed fp_frac(fixed a)
{
	return a & 0xFFFF;
}

inline int fp_to_int(fixed a)
{
	return a >> FRACTIONAL_BITS;
}

inline float fp_to_float(fixed a)
{
	return a / (float)(1 << 16);
}