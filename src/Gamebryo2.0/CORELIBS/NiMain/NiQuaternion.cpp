// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiMain/NiQuaternion.cpp).
#include <assert.h>
#include <float.h>
#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint3.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiQuaternion.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStream.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTPointerMap.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMatrix3.h"
#include "Gamebryo2.0/CORELIBS/NiSystem/NiSystem.h"
#include <math.h>
#include "SDK/BSMemory/MemoryHeap.h"
#include <string.h>

// GLOBAL PC1.2.1 0x00A7EAB0 XB1.2.1 0x8204698C PC1.2 0x00A9A140 PC1.1 0x00A4E4E8 PC1.0 0x00A3D958 XB1.0 ?. Name src: OR PDB
const float NiQuaternion::ms_fEpsilon = 0.001f;

// GLOBAL PC1.2.1 0x00B27110 XB1.2.1 ? PC1.2 0x00B2DD30 PC1.1 0x00AE61CC PC1.0 0x00AD0BBC XB1.0 ?. Name src: Gamebryo 1.2.2.6
const NiQuaternion NiQuaternion::IDENTITY(1.0f, 0.0f, 0.0f, 0.0f);


// Name src: inferred.
// FUNCTION PC1.2.1 0x0072E190 XB1.2.1 ? PC1.2 0x008F9BB0 PC1.1 0x00768BB0 PC1.0 0x00856360 XB1.0 ?.
template <>
inline NiTPointerMap<unsigned int,float>::~NiTPointerMap()
{
    this->RemoveAll();
}

static const float ISQRT_NEIGHBORHOOD = 0.959066f;
static const float ISQRT_SCALE = 1.000311f;
static float ISQRT_ADDITIVE_CONSTANT = ISQRT_SCALE / (float)sqrt(ISQRT_NEIGHBORHOOD);
static float ISQRT_FACTOR = ISQRT_SCALE * (-0.5f / (ISQRT_NEIGHBORHOOD * (float)sqrt(ISQRT_NEIGHBORHOOD)));

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline float NiQuaternion::ISqrt_approx_in_neighborhood(float value)
{
    return ISQRT_ADDITIVE_CONSTANT +
        (value - ISQRT_NEIGHBORHOOD) * ISQRT_FACTOR;
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0072FAC0 XB1.2.1 0x8262BBC8 PC1.2 0x00902820 PC1.1 0x007737F0 PC1.0 0x00773A90 XB1.0 ?.
void NiQuaternion::FastNormalize()
{
    float s = m_fX*m_fX + m_fY*m_fY + m_fZ*m_fZ + m_fW*m_fW; // length^2
    float k = ISqrt_approx_in_neighborhood(s);

    if (s <= 0.91521198f) {
        k *= ISqrt_approx_in_neighborhood(k * k * s);

        if (s <= 0.65211970f) {
            k *= ISqrt_approx_in_neighborhood(k * k * s);
        }
    }

    m_fX *= k;
    m_fY *= k;
    m_fZ *= k;
    m_fW *= k;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x00714CC0 XB1.2.1 ? PC1.2 0x008E0350 PC1.1 0x007242B0 PC1.0 0x00724510 XB1.0 ?.
NiQuaternion NiQuaternion::operator-() const
{
    return NiQuaternion(-m_fW, -m_fX, -m_fY, -m_fZ);
}

// GLOBAL PC1.2.1 0x00B27120 XB1.2.1 0x82A4FEF0 PC1.2 0x00B2DD40 PC1.1 0x00AE61C0 PC1.0 0x00AD0BB0 XB1.0 ?. Name src: inferred
static int s_aiNext[3] = { 1, 2, 0 };

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x007150F0 XB1.2.1 0x826099B0 PC1.2 0x008E0780 PC1.1 0x00724660 PC1.0 0x007248C0 XB1.0 ?.
void NiQuaternion::FromRotation(const NiMatrix3& rot)
{
    // Algorithm in Ken Shoemake's article in 1987 SIGGraPH course notes
    // article "Quaternion Calculus and Fast Animation".

    float fTrace = rot.GetEntry(0,0) + rot.GetEntry(1,1) + rot.GetEntry(2,2);
    float fRoot;

    if ( fTrace > 0.0f )
    {
        // |w| > 1/2, may as well choose w > 1/2
        fRoot = NiSqrt(fTrace+1.0f);  // 2w
        m_fW = 0.5f*fRoot;
        fRoot = 0.5f/fRoot;  // 1/(4w)

        m_fX = (rot.GetEntry( 2,1 ) - rot.GetEntry( 1,2 )) * fRoot;
        m_fY = (rot.GetEntry( 0,2 ) - rot.GetEntry( 2,0 )) * fRoot;
        m_fZ = (rot.GetEntry( 1,0 ) - rot.GetEntry( 0,1 )) * fRoot;
    }
    else
    {
        // |w| <= 1/2
        static int next[3] = { 1, 2, 0 };
        int i = 0;
        if ( rot.GetEntry( 1,1 ) > rot.GetEntry( 0,0 ) )
            i = 1;
        if ( rot.GetEntry( 2,2 ) > rot.GetEntry( i,i ) ) 
            i = 2;
        int j = next[i];
        int k = next[j];

        fRoot = NiSqrt(rot.GetEntry( i,i ) - 
            rot.GetEntry( j,j ) - rot.GetEntry( k,k ) + 1.0f);
        float* quat[3] = { &m_fX, &m_fY, &m_fZ };
        *quat[i] = 0.5f*fRoot;
        fRoot = 0.5f/fRoot;
        m_fW = (rot.GetEntry( k,j ) - rot.GetEntry( j,k )) * fRoot;
        *quat[j] = (rot.GetEntry( j,i ) + rot.GetEntry( i,j )) * fRoot;
        *quat[k] = (rot.GetEntry( k,i ) + rot.GetEntry( i,k )) * fRoot;
    }
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00715340 XB1.2.1 0x82609C10 PC1.2 0x008E09D0 PC1.1 0x00724840 PC1.0 0x00724AA0 XB1.0 ?.
void NiQuaternion::Normalize()
{
     float fLength = m_fW * m_fW + m_fX * m_fX + m_fY * m_fY + m_fZ * m_fZ;
     float fInvLength = 1.0f / NiSqrt(fLength);
     *this = *this * fInvLength;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x007152A0 XB1.2.1 ? PC1.2 0x008E0930 PC1.1 0x007247A0 PC1.0 0x00724A00 XB1.0 ?.
void NiQuaternion::Snap()
{
    const float epsilon = 1e-08f;
    if (NiAbs(m_fX) <= epsilon && m_fX != 0.0f)
    {
        //assert(NiAbs(m_fX) > 1e-32f);
        m_fX = 0.0f;
    }

    if (NiAbs(m_fY) <= epsilon  && m_fY != 0.0f)
    {
        //assert(NiAbs(m_fY) > 1e-32f);
        m_fY = 0.0f;
    }

    if (NiAbs(m_fZ) <= epsilon && m_fZ != 0.0f)
    {
        //assert(NiAbs(m_fZ) > 1e-32f);
        m_fZ = 0.0f;
    }

    if (NiAbs(m_fW) <= epsilon && m_fW != 0.0f)
    {
        //assert(NiAbs(m_fW) > 1e-32f);
        m_fW = 0.0f;
    }

}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x007154B0 XB1.2.1 0x82609D30 PC1.2 0x008E0AB0 PC1.1 0x00724990 PC1.0 0x00724BF0 XB1.0 ?.
void NiQuaternion::SaveBinary(NiStream& stream)
{
    Snap();
    NiStreamSaveBinary(stream, m_fW);
    NiStreamSaveBinary(stream, m_fX);
    NiStreamSaveBinary(stream, m_fY);
    NiStreamSaveBinary(stream, m_fZ);
}

// Name src: Gamebryo 1.2.2.6. Args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x007153C0 XB1.2.1 0x82609C98 PC1.2 0x008E0A50 PC1.1 0x007248B0 PC1.0 0x00724B10 XB1.0 ?.
char* NiQuaternion::GetViewerString(const char* pcPrefix) const
{
    unsigned int uiLen = strlen(pcPrefix) + 128;
    char* pcString = NiAlloc(char, uiLen);
    NiSprintf(pcString, uiLen, "%s: (w=%g,x=%g,y=%g,z=%g)", pcPrefix, 
        m_fW, m_fX, m_fY, m_fZ); 
    return pcString;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 F0x0073B770 XB1.2.1 ? PC1.2 F0x009582F0 PC1.1 F0x00616C30 PC1.0 F0x006BBAD0 XB1.0 ?.
bool NiQuaternion::operator==(
    const NiQuaternion& other) const
{
    return m_fW == other.m_fW && m_fX == other.m_fX && m_fY == other.m_fY && m_fZ == other.m_fZ;
}

// Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00714C40 XB1.2.1 0x82609438 PC1.2 0x008E02D0 PC1.1 0x00724230 PC1.0 0x00724490 XB1.0 ?.
NiQuaternion::NiQuaternion(float w, float x, float y, float z) :
    m_fW(w), m_fX(x), m_fY(y), m_fZ(z)
{
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00715420 XB1.2.1 ? PC1.2 F0x008D4C10 PC1.1 0x00724910 PC1.0 0x00724B70 XB1.0 ?.
void NiQuaternion::LoadBinary(NiStream& stream)
{
    NiStreamLoadBinary(stream, m_fW);
    NiStreamLoadBinary(stream, m_fX);
    NiStreamLoadBinary(stream, m_fY);
    NiStreamLoadBinary(stream, m_fZ);
}

// FUNCTION PC1.2.1 0x0072EF70 XB1.2.1 ? PC1.2 0x008FA990 PC1.1 0x00771750 PC1.0 0x007B43F0 XB1.0 ?.
template class NiTPointerMap<unsigned int, float >;

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x00714CF0 XB1.2.1 ? PC1.2 0x008E0380 PC1.1 0x007242E0 PC1.0 0x00724540 XB1.0 ?.
NiQuaternion NiQuaternion::operator*(const NiQuaternion& other) const
{
    return NiQuaternion(other.m_fW * m_fW - other.m_fX * m_fX - other.m_fY * m_fY - other.m_fZ * m_fZ, m_fX * other.m_fW + other.m_fX * m_fW + other.m_fZ * m_fY - m_fZ * other.m_fY, m_fY * other.m_fW + other.m_fY * m_fW + other.m_fX * m_fZ - other.m_fZ * m_fX, m_fZ * other.m_fW + other.m_fZ * m_fW + m_fX * other.m_fY - other.m_fX * m_fY);
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x00714C60 XB1.2.1 0x82609450 PC1.2 0x008E02F0 PC1.1 0x00724250 PC1.0 0x007244B0 XB1.0 ?.
NiQuaternion NiQuaternion::operator+(const NiQuaternion& other) const
{
    return NiQuaternion(other.m_fW + m_fW, other.m_fX + m_fX, other.m_fY + m_fY, other.m_fZ + m_fZ);
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x00714C90 XB1.2.1 ? PC1.2 0x008E0320 PC1.1 0x00724280 PC1.0 0x007244E0 XB1.0 ?.
NiQuaternion NiQuaternion::operator-(const NiQuaternion& other) const
{
    return NiQuaternion(m_fW - other.m_fW, m_fX - other.m_fX, m_fY - other.m_fY, m_fZ - other.m_fZ);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00714D80 XB1.2.1 0x82609590 PC1.2 0x008E0410 PC1.1 0x00724370 PC1.0 0x007245D0 XB1.0 ?.
NiQuaternion NiQuaternion::UnitInverse(const NiQuaternion& p)
{
    // assert:  p is unit length

    return NiQuaternion(p.m_fW, -p.m_fX, -p.m_fY, -p.m_fZ);
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0072FBA0 XB1.2.1 ? PC1.2 0x00902900 PC1.1 - PC1.0 - XB1.0 ?.
float NiQuaternion::CounterWarp(float t, float fCos)
{
    const float ATTENUATION = 0.82279687f;
    const float WORST_CASE_SLOPE = 0.58549219f;

    float fFactor = 1.0f - ATTENUATION * fCos;
    fFactor *= fFactor;
    float fK = WORST_CASE_SLOPE * fFactor;

    return t*(fK*t*(2.0f*t - 3.0f) + 1.0f + fK);
}

// Name & args src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x00714DB0 XB1.2.1 0x82609648 PC1.2 0x008E0440 PC1.1 0x007243A0 PC1.0 0x00724600 XB1.0 ?.
NiQuaternion NiQuaternion::Log(const NiQuaternion& q)
{
    float m_fW = q.m_fW;
    float angle;
    if (-1.0f < m_fW)
    {
        if (m_fW < 1.0f)
            angle = (float)acos(m_fW);
        else
            angle = 0.0f;
    }
    else
        angle = NI_PI;
    float sn = (float)sin(angle);
    float coeff = fabs(sn) < 0.001f ? 1.0f : angle / sn;
    return NiQuaternion(0.0f, coeff * q.m_fX, coeff * q.m_fY, coeff * q.m_fZ);
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00714E70 XB1.2.1 0x826096F0 PC1.2 0x008E0500 PC1.1 0x00724430 PC1.0 0x00724690 XB1.0 ?.
NiQuaternion NiQuaternion::Intermediate(const NiQuaternion& q0, const NiQuaternion& q1, const NiQuaternion& q2)
{
    NiQuaternion inv = UnitInverse(q1);
    NiQuaternion exp = Exp(-0.25f * (Log(inv * q0) + Log(inv * q2)));
    return q1 * exp;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00714F80 XB1.2.1 0x826095C0 PC1.2 0x008E0610 PC1.1 0x00724520 PC1.0 0x00724780 XB1.0 ?.
NiQuaternion NiQuaternion::Squad(float t, const NiQuaternion& p, const NiQuaternion& a, const NiQuaternion& b, const NiQuaternion& q)
{
    return Slerp(2.0f * t * (1.0f - t), Slerp(t, p, q), Slerp(t, a, b));
}

// Name & args src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x00715000 XB1.2.1 0x826098F0 PC1.2 0x008E0690 PC1.1 0x00724590 PC1.0 0x007247F0 XB1.0 ?.
void NiQuaternion::ToAngleAxis(float& angle, NiPoint3& axis) const
{
    float sqrLength = m_fX * m_fX + m_fY * m_fY + m_fZ * m_fZ;
    float length = (float)sqrt(sqrLength);
    if (length < 0.001f)
    {
        angle = 0.0f;
        axis.x = 0.0f;
        axis.y = 0.0f;
        axis.z = 0.0f;
        return;
    }
    float m_fW = this->m_fW;
    float a;
    if (-1.0f < m_fW)
    {
        if (m_fW < 1.0f)
            a = (float)acos(m_fW);
        else
            a = 0.0f;
    }
    else
        a = NI_PI;
        angle = 2.0f * NiACos(m_fW);
        float invLength = 1.0f/length;
    axis.x = m_fX * invLength;
    axis.y = m_fY * invLength;
    axis.z = m_fZ * invLength;
}

// Name src: OR PDB. Body: Gamebryo 2.3 donor.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiQuaternion::FromAngleAxis(float angle, const NiPoint3& axis)
{
    float fHalfAngle = angle * 0.5f;
    float sn;
    NiSinCos(fHalfAngle, sn, m_fW);
    m_fX = axis.x * sn;
    m_fY = axis.y * sn;
    m_fZ = axis.z * sn;
}

// Name src: OR PDB. Body: Gamebryo 2.3 donor.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiQuaternion::FromAngleAxisY(float fAngle)
{
    NiSinCos(fAngle * 0.5f, m_fY, m_fW);
    m_fX = m_fZ = 0.0f;
}

// Name src: OR PDB. Body: Gamebryo 2.3 donor.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiQuaternion::FromAngleAxisZ(float fAngle)
{
    NiSinCos(fAngle * 0.5f, m_fZ, m_fW);
    m_fX = m_fY = 0.0f;
}

