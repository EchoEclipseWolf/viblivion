// File src: TDU PDB (d:/eden-prog/games/testdrive/dev/libs/xenon/middleware/havok3.1.1/include/common/hkmath/hkmath.h).

#include <hkmath/hkMath.h>

/* bit view of a float (hkMath.cpp) */
// Type location src: inferred.
union fi
{
	float f;  // Name src: inferred
	int i;  // Name src: inferred
	unsigned u;  // Name src: inferred
};

// Name src: TDU PDB.
// FUNCTION PC1.2.1 0x008B1EE0 XB1.2.1 ? PC1.2 0x0070A320 PC1.1 0x007596D0 PC1.0 0x007596D0 XB1.0 ?.
hkBool HK_CALL hkMath::equal(hkReal a, hkReal b, hkReal epsilon)
{
	return hkBool(static_cast<hkReal>(::fabs(a - b)) < epsilon);
}

// Name src: TDU PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x00910FC0 XB1.2.1 0x82835248 PC1.2 0x00769230 PC1.1 0x00802EC0 PC1.0 0x00802D70 XB1.0 ?.
hkReal HK_CALL hkMath::asin(hkReal r)
{
	if (::fabsf(r) >= 1.0f)
	{
		r = (r > 0.0f) ? 0.5f * 3.14159265358979f : -0.5f * 3.14159265358979f;
		return r;
	}
	return ::asinf(r);
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x008ECA90 XB1.2.1 ? PC1.2 0x00744CA0 PC1.1 0x007D4090 PC1.0 0x007D4050 XB1.0 ?.
hkReal HK_CALL hkMath::hkFloor(hkReal r)
{
	//interpert as int
	fi convert;
	convert.f = r;

	//mask out the fractional part
	int fracMask = 0xff800000;

	//mask out the sign and mantissa
	unsigned exp = convert.u & 0x7f800000;

	//work out the exponent
	//
	//shift down to bottom of number
	exp >>= 0x017;
	//subtract bias of 127
	exp -= 0x07f;

	//rshift is used to shift the fracmask (down to the fractional part)
	int rshift = 0x17 - int(exp);

	//if the exponent is greater than 0x17 (23 bits), then we don't need a
	//frackmask (there is no fractional part, not enough bits to store it)
	//i.e. if rshift >= 0, then leave alone, otherwise set rshift to zero
	int sign = ~(rshift >> 0x01f);
	rshift &= sign;

	int nexp = (convert.i) & 0x7fffffff;
	nexp = (nexp - 1) >> 0x01f;
	//if the number had no bits, the sign is also destroyed
	convert.i &= ~nexp;

	// In the case of sign preserving with AND, we end up with frackmask >>
	// exp, else frackmask = 0xffffffff
	fracMask >>= (0x17 & sign) - rshift;
	fracMask |= ~sign;

	//find out whether the floating point is negative
	//sign -> 0xffffffff if neg. 0x00000000 otherwise
	sign = int(convert.u & 0x80000000);
	sign >>= 0x01f;

	int addMask = 0x00800000;

	//if the number is negative AND NOT whole
	//we increase it's magnitude, this is due
	//to the definition of floor
	addMask >>= int(exp);
	//if negative, do the addition (broadcast with sign)
	addMask &= sign;
	//check to see if there was anything in the fractional part
	addMask &= ~((convert.i & (~fracMask)) - 1);
	convert.i += addMask;

	convert.i &= fracMask;

	//if the exponent is negative AND the number is positive
	//then the number is less than 1.0f and floor sets it to 0.0f
	//if it is negative, it gets set to -1.0f
	nexp = int(exp);
	nexp = nexp >> 0x01f;
	//note: 0xbf800000 is -1.0f - which we need to assign in (easier than calculating)
	exp = (0xbf800000 & nexp) & sign;
	convert.i &= ~nexp;
	convert.u |= exp;

	return convert.f;
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x008ECB30 XB1.2.1 0x82805548 PC1.2 0x00744D40 PC1.1 0x007D4130 PC1.0 0x007D40F0 XB1.0 ?.
int HK_CALL hkMath::hkFloatToInt(hkReal r)
{
	//interpert as int
	fi convert;
	convert.f = r;

	//mask out the fractional part
	int fracMask = 0xff800000;

	//mask out the sign and mantissa
	unsigned int exp = convert.u & 0x7f800000;

	//work out the exponent
	//
	//shift down to bottom of number
	exp >>= 0x017;
	//subtract bias of 127
	exp -= 0x07f;

	//now split the exp into two shift magnitudes, a left
	//shift and a right shift, one of which must be 0
	int lshift = int(exp) - 0x17;
	int rshift = 0x17 - int(exp);

	//if lshift is <=0, then set to zero, otherwise set rshift to zero
	int sign = (lshift-1) >> 0x01f;
	lshift &= ~sign;
	rshift &= sign;

	int nexp = (convert.i) & 0x7fffffff;
	nexp = (nexp - 1) >> 0x01f;
	//if the number had no bits, the sign is also destroyed
	convert.i &= ~nexp;

	// In the case of sign preserving with AND, we end up with frackmask >>
	// exp, else frackmask = 0xffffffff
	fracMask >>= (0x17 & sign) - rshift;
	fracMask |= ~sign;

	//find out whether the floating point is negative
	//sign -> 0xffffffff if neg. 0x00000000 otherwise
	sign = int(convert.u & 0x80000000);
	sign >>= 0x01f;

	//get rid of the exponent and sign
	convert.i &= 0x007fffff;
	//insert the 1 that is assumed in the floating point standard
	convert.i |= 0x00800000;

	//truncate
	convert.i &= fracMask;

	//if the sign is negative, convert to 2's complement
	//otherwise leave untouched (ie subtract x from 0 or
	//subtract from x from 2x => -x or x)
	int temp = 0x0;
	temp = (convert.i << 0x01) - 1;
	temp |= sign;
	convert.i = (temp - convert.i) + 1;

	//if the exponent is negative, then the number is less than 1.0f
	//and float to int truncates that to 0
	nexp = int(exp);
	nexp = ~(nexp >> 0x1f);
	convert.i &= nexp;

	//shift mantissa to correct place (one of these will be zero)
	convert.i >>= rshift;
	convert.i <<= lshift;

	return convert.i;
}

// Name src: TDU PDB.
// FUNCTION PC1.2.1 0x008AC0D0 XB1.2.1 ? PC1.2 0x00704490 PC1.1 F0x00753B10 PC1.0 F0x004A4CF0 XB1.0 ?.
template float hkMath::max2<float>(float, float);

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008ECBB0 XB1.2.1 ? PC1.2 0x00744DC0 PC1.1 0x007D41B0 PC1.0 0x007D4170 XB1.0 ?.
float hkMath::atan2fApproximation(float x, float y)
{
	float fx = hkMath::fabs(x);
	float fy = hkMath::fabs(y);
	float result;
	const float c2 = -0.121079f;
	const float c3 = 3.14159265358979f * 0.25f - 1.0f - c2;
	if (fx <= fy)
	{
		fy += 1.1920928955078125e-7f;
		float a = fx / fy;
		result = a;
		result += c2 * a * a;
		result += c3 * a * a * a;
	}
	else
	{
		fx += 1.1920928955078125e-7f;
		float a = fy / fx;
		result = a;
		result += c2 * a * a;
		result += c3 * a * a * a;
		result = 3.14159265358979f * 0.5f - result;
	}
	if (y < 0.0f)
	{
		result = HK_REAL_PI - result;
	}
	if (x < 0.0f)
	{
		result = -result;
	}
	return result;
}
