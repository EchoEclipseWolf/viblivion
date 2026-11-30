// File src: TDU PDB (d:/eden-prog/games/testdrive/dev/libs/xenon/middleware/havok3.1.1/include/common/hkmath/linear/hkmatrix3.h).
// SetTranspose and changeBasis are in hkMatrix3_vc8.cpp.

#include <hkmath/hkMath.h>
#include <hkbase/htl/hkAlgorithm.h>
#include <hkmath/linear/hkMatrix3.h>
#include <hkmath/linear/hkRotation.h>
#include <hkmath/linear/hkVector4Util.h>

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008D2830 XB1.2.1 ? PC1.2 0x0072AAA0 PC1.1 0x007A6650 PC1.0 0x007A67A0 XB1.0 ?.
void hkMatrix3::transpose()
{
	hkMatrix3& m = *this;
	hkAlgorithm::swap(m(0,1), m(1,0));
	hkAlgorithm::swap(m(0,2), m(2,0));
	hkAlgorithm::swap(m(1,2), m(2,1));
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x008D29E0 XB1.2.1 ? PC1.2 0x0072AC50 PC1.1 0x007A6800 PC1.0 0x007A6950 XB1.0 ?.
void hkMatrix3::add(const hkMatrix3& a)
{
	m_col0.add4(a.m_col0);
	m_col1.add4(a.m_col1);
	m_col2.add4(a.m_col2);
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x008D2A20 XB1.2.1 ? PC1.2 0x0072AC90 PC1.1 0x007A6840 PC1.0 0x007A6990 XB1.0 ?.
void hkMatrix3::sub(const hkMatrix3& a)
{
	m_col0.sub4(a.m_col0);
	m_col1.sub4(a.m_col1);
	m_col2.sub4(a.m_col2);
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x008D2A60 XB1.2.1 ? PC1.2 0x0072ACD0 PC1.1 0x007A6880 PC1.0 0x007A69D0 XB1.0 ?.
void hkMatrix3::mul(const hkSimdReal& scale)
{
	m_col0.mul4(scale);
	m_col1.mul4(scale);
	m_col2.mul4(scale);
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x008D2AB0 XB1.2.1 0x827E8640 PC1.2 0x0072AD20 PC1.1 0x007A68D0 PC1.0 0x007A6A20 XB1.0 ?.
void hkMatrix3::setMul(const hkMatrix3& aTb, const hkMatrix3& bTc)
{
	hkVector4Util::rotatePoints(aTb, &bTc.getColumn(0), 3, &getColumn(0));
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x008D2B10 XB1.2.1 ? PC1.2 0x0072AD80 PC1.1 0x007A6930 PC1.0 0x007A6A80 XB1.0 ?.
void hkMatrix3::setMulInverse(const hkMatrix3& aTb, const hkRotation& cTb)
{
	hkRotation bTc;
	// Transpose written in place.
	{
		hkUint32* d = reinterpret_cast<hkUint32*>(&bTc);
		const hkUint32* o = reinterpret_cast<const hkUint32*>(&cTb);
		d[0] = o[0];
		d[5] = o[5];
		d[10] = o[10];
		d[1] = o[4];
		d[4] = o[1];
		d[2] = o[8];
		d[8] = o[2];
		d[6] = o[9];
		d[9] = o[6];
		hkReal* f = reinterpret_cast<hkReal*>(&bTc);
		f[3] = 0.0f;
		f[7] = 0.0f;
		f[11] = 0.0f;
	}
	hkVector4Util::rotatePoints(aTb, &bTc.getColumn(0), 3, &getColumn(0));
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x008D2BD0 XB1.2.1 ? PC1.2 0x0072AE40 PC1.1 0x007A69F0 PC1.0 0x007A6B40 XB1.0 ?.
void hkMatrix3::setCrossSkewSymmetric(const hkVector4& r)
{
	getColumn(0).set(0.0f, r(2), -r(1));
	getColumn(1).set(-r(2), 0.0f, r(0));
	getColumn(2).set(r(1), -r(0), 0.0f);
}

// Name src: OR PDB. Args & locals src: FNV PDB.
// FUNCTION PC1.2.1 0x008D2C20 XB1.2.1 0x827E8740 PC1.2 0x0072AE90 PC1.1 0x007A6A40 PC1.0 0x007A6B90 XB1.0 ?.
void hkMatrix3::mul(const hkMatrix3& a)
{
	hkMatrix3 temp;
	temp.setMul(*this, a);
	m_col0 = temp.m_col0;
	m_col1 = temp.m_col1;
	m_col2 = temp.m_col2;
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x008D28B0 XB1.2.1 ? PC1.2 0x0072AB20 PC1.1 0x007A66D0 PC1.0 0x007A6820 XB1.0 ?.
hkResult hkMatrix3::invert(hkReal epsilon)
{
	hkVector4 row0;
	row0.setCross(getColumn(1), getColumn(2));
	hkVector4 row1;
	row1.setCross(getColumn(2), getColumn(0));
	hkVector4 row2;
	row2.setCross(getColumn(0), getColumn(1));
	const hkQuadReal det4 = getColumn(0).dot3(row0).getQuad();
	hkReal determinant;
	_mm_store_ss(&determinant, det4);
	if (hkMath::fabs(determinant) > epsilon * epsilon * epsilon)
	{
		hkVector4 scale;
		scale.getQuad() = _mm_div_ss(_mm_set_ss(1.0f), det4);
		scale.getQuad() = _mm_shuffle_ps(scale.getQuad(), scale.getQuad(), 0);
		getColumn(0).setMul4(scale, row0);
		getColumn(1).setMul4(scale, row1);
		getColumn(2).setMul4(scale, row2);
		transpose();
		return HK_SUCCESS;
	}
	return HK_FAILURE;
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x008D2860 XB1.2.1 ? PC1.2 0x0072AAD0 PC1.1 0x007A6680 PC1.0 0x007A67D0 XB1.0 ?.
void hkMatrix3::setTranspose(const hkMatrix3& s)
{
	hkUint32* d = reinterpret_cast<hkUint32*>(this);
	const hkUint32* o = reinterpret_cast<const hkUint32*>(&s);
	d[0] = o[0];
	d[5] = o[5];
	d[10] = o[10];
	d[3] = 0;
	d[7] = 0;
	d[11] = 0;
	d[1] = o[4];
	d[4] = o[1];
	d[2] = o[8];
	d[8] = o[2];
	d[6] = o[9];
	d[9] = o[6];
}

// Name src: OR PDB. Args & locals src: FNV PDB.
// FUNCTION PC1.2.1 0x008D2C60 XB1.2.1 ? PC1.2 0x0072AED0 PC1.1 0x007A6A80 PC1.0 0x007A6BD0 XB1.0 ?.
void hkMatrix3::changeBasis(const hkRotation& r)
{
	hkMatrix3 temp;
	temp.setMulInverse(*this, r);
	setMul(r, temp);
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 F0x0088FE00 XB1.2.1 ? PC1.2 F0x006E8190 PC1.1 F0x00718B80 PC1.0 F0x00718DF0 XB1.0 ?.
void hkVector4::setMul3(const hkMatrix3& a, const hkVector4& b)
{
	_setMul3(a, b);
}
