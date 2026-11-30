// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiMain/Win32/NiMatrix3.cpp).
#include <assert.h>
#include "Gamebryo2.0/CORELIBS/NiMain/NiMath.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMatrix3.h"
#include "Gamebryo2.0/CORELIBS/NiSystem/NiSystem.h"
#include <math.h>
#include <string.h>

// GLOBAL PC1.2.1 0x00B26DC4 XB1.2.1 0x82A4FEBC PC1.2 0x00B2D9E4 PC1.1 0x00AE6120 PC1.0 0x00AD0B10 XB1.0 ? NiMatrix3::IDENTITY. Name src: Gamebryo 1.2.2.6
const NiMatrix3 NiMatrix3::IDENTITY(NiPoint3(1.0f, 0.0f, 0.0f), NiPoint3(0.0f, 1.0f, 0.0f), NiPoint3(0.0f, 0.0f, 1.0f));
// GLOBAL PC1.2.1 0x00B3FADC XB1.2.1 0x82A85480 PC1.2 0x00BA49DC PC1.1 0x00B62384 PC1.0 0x00B48704 XB1.0 ? NiMatrix3::ZERO. Name src: Gamebryo 1.2.2.6
const NiMatrix3 NiMatrix3::ZERO;

// Name & args src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x0070FCC0 XB1.2.1 ? PC1.2 0x008DB320 PC1.1 0x007168B0 PC1.0 0x00716B10 XB1.0 ?.
NiMatrix3::NiMatrix3(const NiPoint3& col0, const NiPoint3& col1, const NiPoint3& col2)
{
    m_pEntry[0][0] = col0.x;
    m_pEntry[1][0] = col0.y;
    m_pEntry[2][0] = col0.z;
    m_pEntry[0][1] = col1.x;
    m_pEntry[1][1] = col1.y;
    m_pEntry[2][1] = col1.z;
    m_pEntry[0][2] = col2.x;
    m_pEntry[1][2] = col2.y;
    m_pEntry[2][2] = col2.z;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0070FD10 XB1.2.1 ? PC1.2 0x008DB370 PC1.1 0x00716900 PC1.0 0x00716B60 XB1.0 ?.
void NiMatrix3::MakeIdentity()
{
    m_pEntry[0][0] = 1.0f;
    m_pEntry[0][1] = 0.0f;
    m_pEntry[0][2] = 0.0f;
    m_pEntry[1][0] = 0.0f;
    m_pEntry[1][1] = 1.0f;
    m_pEntry[1][2] = 0.0f;
    m_pEntry[2][0] = 0.0f;
    m_pEntry[2][1] = 0.0f;
    m_pEntry[2][2] = 1.0f;
}

// Name src: Gamebryo 1.2.2.6. Args src: Gamebryo 2.3.0.1. Locals src: OR PDB. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x0070FD30 XB1.2.1 0x82606038 PC1.2 0x008DB390 PC1.1 0x00716930 PC1.0 0x00716B90 XB1.0 ?.
void NiMatrix3::MakeXRotation(float fAngle)
{
    float sn, cs;
    NiSinCos(fAngle, sn, cs);
    
    m_pEntry[0][0] = 1.0f;
    m_pEntry[0][1] = 0.0f;
    m_pEntry[0][2] = 0.0f;
    m_pEntry[1][0] = 0.0f;
    m_pEntry[1][1] = cs;
    m_pEntry[1][2] = sn;
    m_pEntry[2][0] = 0.0f;
    m_pEntry[2][1] = -sn;
    m_pEntry[2][2] = cs;
}

// Name src: Gamebryo 1.2.2.6. Args src: Gamebryo 2.3.0.1. Locals src: OR PDB. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x0070FD80 XB1.2.1 0x826060C8 PC1.2 0x008DB3E0 PC1.1 0x00716980 PC1.0 0x00716BE0 XB1.0 ?.
void NiMatrix3::MakeYRotation(float fAngle)
{
    float sn, cs;
    NiSinCos(fAngle, sn, cs);
    
    m_pEntry[0][0] = cs;
    m_pEntry[0][1] = 0.0f;
    m_pEntry[0][2] = -sn;
    m_pEntry[1][0] = 0.0f;
    m_pEntry[1][1] = 1.0f;
    m_pEntry[1][2] = 0.0f;
    m_pEntry[2][0] = sn;
    m_pEntry[2][1] = 0.0f;
    m_pEntry[2][2] = cs;
}

// Name src: Gamebryo 1.2.2.6. Locals src: OR PDB.
// FUNCTION PC1.2.1 0x0070FFC0 XB1.2.1 ? PC1.2 0x008DB620 PC1.1 0x00716B90 PC1.0 0x00716DF0 XB1.0 ?.
NiMatrix3 NiMatrix3::operator+(const NiMatrix3& matrix) const
{
    NiMatrix3 result = *this;
    result.m_pEntry[0][0] = result.m_pEntry[0][0] + matrix.m_pEntry[0][0];
    result.m_pEntry[0][1] = matrix.m_pEntry[0][1] + result.m_pEntry[0][1];
    result.m_pEntry[0][2] = matrix.m_pEntry[0][2] + result.m_pEntry[0][2];
    result.m_pEntry[1][0] = matrix.m_pEntry[1][0] + result.m_pEntry[1][0];
    result.m_pEntry[1][1] = matrix.m_pEntry[1][1] + result.m_pEntry[1][1];
    result.m_pEntry[1][2] = matrix.m_pEntry[1][2] + result.m_pEntry[1][2];
    result.m_pEntry[2][0] = matrix.m_pEntry[2][0] + result.m_pEntry[2][0];
    result.m_pEntry[2][1] = matrix.m_pEntry[2][1] + result.m_pEntry[2][1];
    result.m_pEntry[2][2] = matrix.m_pEntry[2][2] + result.m_pEntry[2][2];
    return result;
}

// Name src: Gamebryo 1.2.2.6. Locals src: OR PDB.
// FUNCTION PC1.2.1 0x00710030 XB1.2.1 ? PC1.2 0x008DB690 PC1.1 0x00716C30 PC1.0 0x00716E90 XB1.0 ?.
NiMatrix3 NiMatrix3::operator-(const NiMatrix3& matrix) const
{
    NiMatrix3 result = *this;
    result.m_pEntry[0][0] = result.m_pEntry[0][0] - matrix.m_pEntry[0][0];
    result.m_pEntry[0][1] = result.m_pEntry[0][1] - matrix.m_pEntry[0][1];
    result.m_pEntry[0][2] = result.m_pEntry[0][2] - matrix.m_pEntry[0][2];
    result.m_pEntry[1][0] = result.m_pEntry[1][0] - matrix.m_pEntry[1][0];
    result.m_pEntry[1][1] = result.m_pEntry[1][1] - matrix.m_pEntry[1][1];
    result.m_pEntry[1][2] = result.m_pEntry[1][2] - matrix.m_pEntry[1][2];
    result.m_pEntry[2][0] = result.m_pEntry[2][0] - matrix.m_pEntry[2][0];
    result.m_pEntry[2][1] = result.m_pEntry[2][1] - matrix.m_pEntry[2][1];
    result.m_pEntry[2][2] = result.m_pEntry[2][2] - matrix.m_pEntry[2][2];
    return result;
}

// Name src: Gamebryo 1.2.2.6. Args src: Gamebryo 2.3.0.1. Locals src: OR PDB. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x0070FDD0 XB1.2.1 0x82606158 PC1.2 0x008DB430 PC1.1 0x007169D0 PC1.0 0x00716C30 XB1.0 ?.
void NiMatrix3::MakeZRotation(float fAngle)
{
    float sn, cs;
    NiSinCos(fAngle, sn, cs);

    m_pEntry[0][0] = cs;
    m_pEntry[0][1] = sn;
    m_pEntry[0][2] = 0.0f;
    m_pEntry[1][0] = -sn;
    m_pEntry[1][1] = cs;
    m_pEntry[1][2] = 0.0f;
    m_pEntry[2][0] = 0.0f;
    m_pEntry[2][1] = 0.0f;
    m_pEntry[2][2] = 1.0f;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x00710400 XB1.2.1 0x82607C18 PC1.2 0x008DBA60 PC1.1 0x007170A0 PC1.0 0x00717300 XB1.0 ?.
NiMatrix3 NiMatrix3::Transpose() const
{
    float t[3][3];
    t[0][0] = m_pEntry[0][0];
    t[0][1] = m_pEntry[0][1];
    t[0][2] = m_pEntry[0][2];
    t[1][0] = m_pEntry[1][0];
    t[1][1] = m_pEntry[1][1];
    t[1][2] = m_pEntry[1][2];
    t[2][0] = m_pEntry[2][0];
    t[2][1] = m_pEntry[2][1];
    t[2][2] = m_pEntry[2][2];
#if OBLIVION_VERSION < OBLIVION_1_2_0214
    // 1.0/1.1: VS2003 has no NRVO; the result is built in place by the column ctor.
    NiPoint3 kRow0(t[0][0], t[0][1], t[0][2]);
    NiPoint3 kRow1(t[1][0], t[1][1], t[1][2]);
    NiPoint3 kRow2(t[2][0], t[2][1], t[2][2]);
    return NiMatrix3(kRow0, kRow1, kRow2);
#else
    NiMatrix3 result;
    result.m_pEntry[0][0] = t[0][0];
    result.m_pEntry[1][0] = t[0][1];
    result.m_pEntry[2][0] = t[0][2];
    result.m_pEntry[0][1] = t[1][0];
    result.m_pEntry[1][1] = t[1][1];
    result.m_pEntry[2][1] = t[1][2];
    result.m_pEntry[0][2] = t[2][0];
    result.m_pEntry[1][2] = t[2][1];
    result.m_pEntry[2][2] = t[2][2];
    return result;
#endif
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x007101F0 XB1.2.1 ? PC1.2 0x008DB850 PC1.1 0x00716E60 PC1.0 0x007170C0 XB1.0 ?.
NiPoint3 NiMatrix3::operator*(const NiPoint3& p) const
{
    return NiPoint3(m_pEntry[0][0] * p.x + m_pEntry[0][1] * p.y + m_pEntry[0][2] * p.z, m_pEntry[1][0] * p.x + m_pEntry[1][1] * p.y + m_pEntry[1][2] * p.z, m_pEntry[2][0] * p.x + m_pEntry[2][1] * p.y + m_pEntry[2][2] * p.z);
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x007102B0 XB1.2.1 ? PC1.2 0x008DB910 PC1.1 0x00716F20 PC1.0 0x00717180 XB1.0 ?.
bool NiMatrix3::Inverse(NiMatrix3& inv) const
{
    // Invert a 3x3 using cofactors.  This is about 8 times faster than
    // the Numerical Recipes code which uses Gaussian elimination.

    inv.m_pEntry[0][0] = m_pEntry[1][1]*m_pEntry[2][2]-
        m_pEntry[1][2]*m_pEntry[2][1];
    inv.m_pEntry[0][1] = m_pEntry[0][2]*m_pEntry[2][1]-
        m_pEntry[0][1]*m_pEntry[2][2];
    inv.m_pEntry[0][2] = m_pEntry[0][1]*m_pEntry[1][2]-
        m_pEntry[0][2]*m_pEntry[1][1];
    inv.m_pEntry[1][0] = m_pEntry[1][2]*m_pEntry[2][0]-
        m_pEntry[1][0]*m_pEntry[2][2];
    inv.m_pEntry[1][1] = m_pEntry[0][0]*m_pEntry[2][2]-
        m_pEntry[0][2]*m_pEntry[2][0];
    inv.m_pEntry[1][2] = m_pEntry[0][2]*m_pEntry[1][0]-
        m_pEntry[0][0]*m_pEntry[1][2];
    inv.m_pEntry[2][0] = m_pEntry[1][0]*m_pEntry[2][1]-
        m_pEntry[1][1]*m_pEntry[2][0];
    inv.m_pEntry[2][1] = m_pEntry[0][1]*m_pEntry[2][0]-
        m_pEntry[0][0]*m_pEntry[2][1];
    inv.m_pEntry[2][2] = m_pEntry[0][0]*m_pEntry[1][1]-
        m_pEntry[0][1]*m_pEntry[1][0];

    float fDet = m_pEntry[0][0]*inv.m_pEntry[0][0]+
        m_pEntry[0][1]*inv.m_pEntry[1][0]+
        m_pEntry[0][2]*inv.m_pEntry[2][0];
    if ( NiAbs(fDet) <= 1e-06f )
        return false;

    float fInvdet = 1.0f/fDet;
    for (int row = 0; row < 3; row++)
    {
        for (int col = 0; col < 3; col++)
        {
            inv.m_pEntry[row][col] *= fInvdet;
        }
    }

    return true;
}

// Name & locals src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x007103C0 XB1.2.1 0x82607B98 PC1.2 0x008DBA20 PC1.1 0x00717020 PC1.0 0x00717280 XB1.0 ?.
NiMatrix3 NiMatrix3::Inverse() const
{
    NiMatrix3 inv;
    if (Inverse(inv) == false)
    {
        inv.m_pEntry[0][0] = 0.0f;
        inv.m_pEntry[1][0] = 0.0f;
        inv.m_pEntry[2][0] = 0.0f;
        inv.m_pEntry[0][1] = 0.0f;
        inv.m_pEntry[1][1] = 0.0f;
        inv.m_pEntry[2][1] = 0.0f;
        inv.m_pEntry[0][2] = 0.0f;
        inv.m_pEntry[1][2] = 0.0f;
        inv.m_pEntry[2][2] = 0.0f;
    }
    return inv;
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00710490 XB1.2.1 0x82606BC8 PC1.2 0x008DBAF0 PC1.1 0x00717120 PC1.0 0x00717380 XB1.0 ?.
NiMatrix3 NiMatrix3::TransposeTimes(const NiMatrix3& mat) const
{
    NiMatrix3 prd;

    prd.m_pEntry[0][0] =
        m_pEntry[0][0]*mat.m_pEntry[0][0]+
        m_pEntry[1][0]*mat.m_pEntry[1][0]+
        m_pEntry[2][0]*mat.m_pEntry[2][0];
    prd.m_pEntry[1][0] =
        m_pEntry[0][1]*mat.m_pEntry[0][0]+
        m_pEntry[1][1]*mat.m_pEntry[1][0]+
        m_pEntry[2][1]*mat.m_pEntry[2][0];
    prd.m_pEntry[2][0] =
        m_pEntry[0][2]*mat.m_pEntry[0][0]+
        m_pEntry[1][2]*mat.m_pEntry[1][0]+
        m_pEntry[2][2]*mat.m_pEntry[2][0];
    prd.m_pEntry[0][1] =
        m_pEntry[0][0]*mat.m_pEntry[0][1]+
        m_pEntry[1][0]*mat.m_pEntry[1][1]+
        m_pEntry[2][0]*mat.m_pEntry[2][1];
    prd.m_pEntry[1][1] =
        m_pEntry[0][1]*mat.m_pEntry[0][1]+
        m_pEntry[1][1]*mat.m_pEntry[1][1]+
        m_pEntry[2][1]*mat.m_pEntry[2][1];
    prd.m_pEntry[2][1] =
        m_pEntry[0][2]*mat.m_pEntry[0][1]+
        m_pEntry[1][2]*mat.m_pEntry[1][1]+
        m_pEntry[2][2]*mat.m_pEntry[2][1];
    prd.m_pEntry[0][2] =
        m_pEntry[0][0]*mat.m_pEntry[0][2]+
        m_pEntry[1][0]*mat.m_pEntry[1][2]+
        m_pEntry[2][0]*mat.m_pEntry[2][2];
    prd.m_pEntry[1][2] =
        m_pEntry[0][1]*mat.m_pEntry[0][2]+
        m_pEntry[1][1]*mat.m_pEntry[1][2]+
        m_pEntry[2][1]*mat.m_pEntry[2][2];
    prd.m_pEntry[2][2] =
        m_pEntry[0][2]*mat.m_pEntry[0][2]+
        m_pEntry[1][2]*mat.m_pEntry[1][2]+
        m_pEntry[2][2]*mat.m_pEntry[2][2];

    return prd;
}

// Name src: Gamebryo 2.3.0.1. Args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00710580 XB1.2.1 0x82606D48 PC1.2 0x008DBBE0 PC1.1 0x00717230 PC1.0 0x00717490 XB1.0 ?.
void NiMatrix3::TransformVertices(const NiMatrix3& rot, const NiPoint3& trn, unsigned int uiVertexCount, const NiPoint3* pInVertex, NiPoint3* pOutVertex)
{
    // out = rot*in + trn
    for (unsigned int i = 0; i < uiVertexCount; i++)
    {
        pOutVertex[i].x = trn.x +
            rot.m_pEntry[0][0]*pInVertex[i].x +
            rot.m_pEntry[0][1]*pInVertex[i].y +
            rot.m_pEntry[0][2]*pInVertex[i].z;
        pOutVertex[i].y = trn.y +
            rot.m_pEntry[1][0]*pInVertex[i].x +
            rot.m_pEntry[1][1]*pInVertex[i].y +
            rot.m_pEntry[1][2]*pInVertex[i].z;
        pOutVertex[i].z = trn.z +
            rot.m_pEntry[2][0]*pInVertex[i].x +
            rot.m_pEntry[2][1]*pInVertex[i].y +
            rot.m_pEntry[2][2]*pInVertex[i].z;
    }
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x007107A0 XB1.2.1 ? PC1.2 0x008DBE00 PC1.1 0x00717450 PC1.0 0x007176B0 XB1.0 ?.
void NiMatrix3::TransformNormals(const NiMatrix3& rot, unsigned int uiNormalCount, const NiPoint3* pInNormal, NiPoint3* pOutNormal)
{
    // out = transpose(rot)*in
    for (unsigned int i = 0; i < uiNormalCount; i++)
    {
        pOutNormal[i].x =
            rot.m_pEntry[0][0]*pInNormal[i].x +
            rot.m_pEntry[1][0]*pInNormal[i].y +
            rot.m_pEntry[2][0]*pInNormal[i].z;
        pOutNormal[i].y =
            rot.m_pEntry[0][1]*pInNormal[i].x +
            rot.m_pEntry[1][1]*pInNormal[i].y +
            rot.m_pEntry[2][1]*pInNormal[i].z;
        pOutNormal[i].z =
            rot.m_pEntry[0][2]*pInNormal[i].x +
            rot.m_pEntry[1][2]*pInNormal[i].y +
            rot.m_pEntry[2][2]*pInNormal[i].z;
    }
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00711AE0 XB1.2.1 0x82607C78 PC1.2 0x008DD140 PC1.1 0x00718500 PC1.0 0x00718760 XB1.0 ?.
void NiMatrix3::EigenSolveSymmetric(float afEigenvalue[3], NiPoint3 akEigenvector[3])
{
    NiMatrix3 kMat = *this;
    float afSubd[2];
    bool bReflection = kMat.Tridiagonal(afEigenvalue, afSubd);
    bool bConverged = kMat.QLAlgorithm(afEigenvalue, afSubd);
    assert(bConverged);

    // The columns of the matrix are the eigenvectors.  The tridiagonal
    // algorithm produces a reflection matrix, and the QL algorithm
    // postmultiplies by rotations.  The end result is a reflection matrix.
    // The last column has its signs changed to produce a rotation matrix,
    // therefore allowing an application to use the columns for a right-hand
    // coordinate system.
    akEigenvector[0].x = kMat.m_pEntry[0][0];
    akEigenvector[0].y = kMat.m_pEntry[1][0];
    akEigenvector[0].z = kMat.m_pEntry[2][0];
    akEigenvector[1].x = kMat.m_pEntry[0][1];
    akEigenvector[1].y = kMat.m_pEntry[1][1];
    akEigenvector[1].z = kMat.m_pEntry[2][1];
    if (bReflection)
    {
        akEigenvector[2].x = -kMat.m_pEntry[0][2];
        akEigenvector[2].y = -kMat.m_pEntry[1][2];
        akEigenvector[2].z = -kMat.m_pEntry[2][2];
    }
    else
    {
        akEigenvector[2].x = kMat.m_pEntry[0][2];
        akEigenvector[2].y = kMat.m_pEntry[1][2];
        akEigenvector[2].z = kMat.m_pEntry[2][2];
    }
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00710990 XB1.2.1 ? PC1.2 0x008DBFF0 PC1.1 0x00717640 PC1.0 0x007178A0 XB1.0 ?.
bool NiMatrix3::Tridiagonal(float afDiag[3], float afSubd[2])
{
    // Householder reduction T = Q^t M Q
    //   Input:   
    //     mat, symmetric 3x3 matrix M
    //   Output:  
    //     mat, orthogonal matrix Q
    //     diag, diagonal entries of T
    //     subd, subdiagonal entries of T (T is symmetric)

    float fM00 = m_pEntry[0][0];
    float fM01 = m_pEntry[0][1];
    float fM02 = m_pEntry[0][2];
    float fM11 = m_pEntry[1][1];
    float fM12 = m_pEntry[1][2];
    float fM22 = m_pEntry[2][2];

    afDiag[0] = fM00;

    const float fEpsilon = 1e-08f;
    if (NiAbs(fM02) >= fEpsilon)
    {
        afSubd[0] = NiSqrt(fM01 * fM01 + fM02 * fM02);
        float fInvLength = 1.0f / afSubd[0];
        fM01 *= fInvLength;
        fM02 *= fInvLength;
        float fTmp = 2.0f * fM01 * fM12 + fM02 * (fM22 - fM11);
        afDiag[1] = fM11 + fM02 * fTmp;
        afDiag[2] = fM22 - fM02 * fTmp;
        afSubd[1] = fM12 - fM01 * fTmp;
        m_pEntry[0][0] = 1.0f;
        m_pEntry[0][1] = 0.0f;
        m_pEntry[0][2] = 0.0f;
        m_pEntry[1][0] = 0.0f;
        m_pEntry[1][1] = fM01;
        m_pEntry[1][2] = fM02;
        m_pEntry[2][0] = 0.0f;
        m_pEntry[2][1] = fM02;
        m_pEntry[2][2] = -fM01;
        return true;
    }
    else
    {
        afDiag[1] = fM11;
        afDiag[2] = fM22;
        afSubd[0] = fM01;
        afSubd[1] = fM12;
        m_pEntry[0][0] = 1.0f;
        m_pEntry[0][1] = 0.0f;
        m_pEntry[0][2] = 0.0f;
        m_pEntry[1][0] = 0.0f;
        m_pEntry[1][1] = 1.0f;
        m_pEntry[1][2] = 0.0f;
        m_pEntry[2][0] = 0.0f;
        m_pEntry[2][1] = 0.0f;
        m_pEntry[2][2] = 1.0f;
        return false;
    }
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00710B00 XB1.2.1 ? PC1.2 0x008DC160 PC1.1 0x00717760 PC1.0 0x007179C0 XB1.0 ?.
bool NiMatrix3::QLAlgorithm(float afDiag[3], float afSubd[2])
{
    const int iMax = 32;
    for (int i = 0; i < iMax; i++)
    {
        float fSum, fDiff, fDiscr, fEValue0, fEValue1, fCos, fSin, fTmp;
        int iRow;

        fSum = NiAbs(afDiag[0]) + NiAbs(afDiag[1]);
        if (NiAbs(afSubd[0]) + fSum == fSum)
        {
            // The matrix is effectively
            //       +-        -+
            //   M = | d0  0  0 |
            //       | 0  d1 s1 |
            //       | 0  s1 d2 |
            //       +-        -+

            afSubd[0] = 0.0f;

            // Test if the matrix is already diagonal.
            fSum = NiAbs(afDiag[1]) + NiAbs(afDiag[2]);
            if (NiAbs(afSubd[1]) + fSum == fSum)
            {
                // The current orthogonal matrix and the diagonal array do
                // not need to be updated. 
                afSubd[1] = 0.0f;
                return true;
            }

            // Compute the eigenvalues as roots of a quadratic equation.
            fSum = afDiag[1] + afDiag[2];
            fDiff = afDiag[1] - afDiag[2];
            fDiscr = NiSqrt(fDiff * fDiff + 4.0f * afSubd[1] * afSubd[1]);
            fEValue0 = 0.5f * (fSum - fDiscr);
            fEValue1 = 0.5f * (fSum + fDiscr);

            // Compute the Givens rotation.
            if (fDiff >= 0.0f)
            {
                fCos = afSubd[1];
                fSin = afDiag[1] - fEValue0;
            }
            else
            {
                fCos = afDiag[2] - fEValue0;
                fSin = afSubd[1];
            }
            fTmp = 1.0f / NiSqrt(fCos * fCos + fSin * fSin);
            fCos *= fTmp;
            fSin *= fTmp;

            // Postmultiply the current orthogonal matrix with the Givens
            // rotation.
            for (iRow = 0; iRow < 3; iRow++)
            {
                fTmp = m_pEntry[iRow][2];
                m_pEntry[iRow][2] = fSin * m_pEntry[iRow][1] + fCos * fTmp;
                m_pEntry[iRow][1] = fCos * m_pEntry[iRow][1] - fSin * fTmp;
            }

            // Update the tridiagonal matrix.
            afDiag[1] = fEValue0;
            afDiag[2] = fEValue1;
            afSubd[1] = 0.0f;
            return true;
        }

        fSum = NiAbs(afDiag[1]) + NiAbs(afDiag[2]);
        if (NiAbs(afSubd[1]) + fSum == fSum)
        {
            // The matrix is effectively
            //       +-         -+
            //   M = | d0  s0  0 |
            //       | s0  d1  0 |
            //       | 0   0  d2 |
            //       +-         -+

            afSubd[1] = 0.0f;

            // Test if the matrix is already diagonal.
            fSum = NiAbs(afDiag[0]) + NiAbs(afDiag[1]);
            if (NiAbs(afSubd[0]) + fSum == fSum)
            {
                // The current orthogonal matrix and the diagonal array do
                // not need to be updated. 
                afSubd[0] = 0.0f;
                return true;
            }

            // Compute the eigenvalues as roots of a quadratic equation.
            fSum = afDiag[0] + afDiag[1];
            fDiff = afDiag[0] - afDiag[1];
            fDiscr = NiSqrt(fDiff * fDiff + 4.0f * afSubd[0] * afSubd[0]);
            fEValue0 = 0.5f * (fSum - fDiscr);
            fEValue1 = 0.5f * (fSum + fDiscr);

            // Compute the Givens rotation.
            if (fDiff >= 0.0f)
            {
                fCos = afSubd[0];
                fSin = afDiag[0] - fEValue0;
            }
            else
            {
                fCos = afDiag[1] - fEValue0;
                fSin = afSubd[0];
            }
            fTmp = 1.0f / NiSqrt(fCos * fCos + fSin * fSin);
            fCos *= fTmp;
            fSin *= fTmp;

            // Postmultiply the current orthogonal matrix with the Givens
            // rotation.
            for (iRow = 0; iRow < 3; iRow++)
            {
                fTmp = m_pEntry[iRow][1];
                m_pEntry[iRow][1] = fSin * m_pEntry[iRow][0] + fCos * fTmp;
                m_pEntry[iRow][0] = fCos * m_pEntry[iRow][0] - fSin * fTmp;
            }

            // Update the tridiagonal matrix.
            afDiag[0] = fEValue0;
            afDiag[1] = fEValue1;
            afSubd[0] = 0.0f;
            return true;
        }

        // The matrix is
        //       +-        -+
        //   M = | d0 s0  0 |
        //       | s0 d1 s1 |
        //       | 0  s1 d2 |
        //       +-        -+

        // Set up the parameters for the first pass of the QL step.  The
        // value for A is the difference between diagonal term D[2] and the
        // implicit shift suggested by Wilkinson.
        float fRatio = (afDiag[1] - afDiag[0]) / (2.0f * afSubd[0]);
        float fRoot = NiSqrt(1.0f + fRatio * fRatio);
        float fB = afSubd[1];
        float fA = afDiag[2] - afDiag[0];
        if (fRatio >= 0.0f)
            fA += afSubd[0] / (fRatio + fRoot);
        else
            fA += afSubd[0] / (fRatio - fRoot);

        // Compute the Givens rotation for the first pass.
        if (NiAbs(fB) >= NiAbs(fA))
        {
            fRatio = fA / fB;
            fSin = 1.0f / NiSqrt(1.0f + fRatio * fRatio);
            fCos = fRatio * fSin;
        }
        else
        {
            fRatio = fB / fA;
            fCos = 1.0f / NiSqrt(1.0f + fRatio * fRatio);
            fSin = fRatio * fCos;
        }

        // Postmultiply the current orthogonal matrix with the Givens
        // rotation.
        for (iRow = 0; iRow < 3; iRow++)
        {
            fTmp = m_pEntry[iRow][2];
            m_pEntry[iRow][2] = fSin * m_pEntry[iRow][1] + fCos * fTmp;
            m_pEntry[iRow][1] = fCos * m_pEntry[iRow][1] - fSin * fTmp;
        }

        // Set up the parameters for the second pass of the QL step.  The
        // values tmp0 and tmp1 are required to fully update the tridiagonal
        // matrix at the end of the second pass.
        float fTmp0 = (afDiag[1] - afDiag[2]) * fSin +
            2.0f * afSubd[1] * fCos;
        float fTmp1 = fCos * afSubd[0];
        fB = fSin * afSubd[0];
        fA = fCos * fTmp0 - afSubd[1];
        fTmp0 *= fSin;

        // Compute the Givens rotation for the second pass.  The subdiagonal
        // term S[1] in the tridiagonal matrix is updated at this time.
        if (NiAbs(fB) >= NiAbs(fA))
        {
            fRatio = fA / fB;
            fRoot = NiSqrt(1.0f + fRatio * fRatio);
            afSubd[1] = fB * fRoot;
            fSin = 1.0f / fRoot;
            fCos = fRatio * fSin;
        }
        else
        {
            fRatio = fB / fA;
            fRoot = NiSqrt(1.0f + fRatio * fRatio);
            afSubd[1] = fA * fRoot;
            fCos = 1.0f / fRoot;
            fSin = fRatio * fCos;
        }

        // Postmultiply the current orthogonal matrix with the Givens
        // rotation.
        for (iRow = 0; iRow < 3; iRow++)
        {
            fTmp = m_pEntry[iRow][1];
            m_pEntry[iRow][1] = fSin * m_pEntry[iRow][0] + fCos * fTmp;
            m_pEntry[iRow][0] = fCos * m_pEntry[iRow][0] - fSin * fTmp;
        }

        // Complete the update of the tridiagonal matrix.
        float fTmp2 = afDiag[1] - fTmp0;
        afDiag[2] += fTmp0;
        fTmp0 = (afDiag[0] - fTmp2) * fSin + 2.0f * fTmp1 * fCos;
        afSubd[0] = fCos * fTmp0 - fTmp1;
        fTmp0 *= fSin;
        afDiag[1] = fTmp2 + fTmp0;
        afDiag[0] -= fTmp0;
    }
    return false;
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00711300 XB1.2.1 0x826075C8 PC1.2 0x008DC960 PC1.1 0x00717CA0 PC1.0 0x00717F00 XB1.0 ?.
bool NiMatrix3::ToEulerAnglesXYZ(float& rfXAngle, float& rfYAngle,
    float& rfZAngle) const
{
    rfYAngle = -NiASin(m_pEntry[0][2]);
    if (rfYAngle < NI_HALF_PI)
    {
        if (rfYAngle > -NI_HALF_PI)
        {
            rfXAngle = -NiFastATan2(-m_pEntry[1][2], m_pEntry[2][2]);
            rfZAngle = -NiFastATan2(-m_pEntry[0][1], m_pEntry[0][0]);
            return true;
        }
        else
        {
            float fRmY = NiFastATan2(m_pEntry[1][0], m_pEntry[1][1]);
            rfZAngle = 0.0f;
            rfXAngle = fRmY - rfZAngle;
            return false;
        }
    }
    else
    {
        float fRpY = NiFastATan2(m_pEntry[1][0], m_pEntry[1][1]);
        rfZAngle = 0.0f;
        rfXAngle = rfZAngle - fRpY;
        return false;
    }
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00711440 XB1.2.1 0x826076A0 PC1.2 0x008DCAA0 PC1.1 0x00717DB0 PC1.0 0x00718010 XB1.0 ?.
bool NiMatrix3::ToEulerAnglesZXY(float& rfZAngle, float& rfXAngle,
    float& rfYAngle) const
{
    rfXAngle = -NiASin(m_pEntry[2][1]);
    if (rfXAngle < NI_HALF_PI)
    {
        if (rfXAngle > -NI_HALF_PI)
        {
            rfZAngle = -NiFastATan2(-m_pEntry[0][1], m_pEntry[1][1]);
            rfYAngle = -NiFastATan2(-m_pEntry[2][0], m_pEntry[2][2]);
            return true;
        }
        else
        {
            float fRmY = NiFastATan2(m_pEntry[0][2], m_pEntry[0][0]);
            rfYAngle = 0.0f;
            rfZAngle = fRmY - rfYAngle;
            return false;
        }
    }
    else
    {
        float fRpY = NiFastATan2(m_pEntry[0][2], m_pEntry[0][0]);
        rfYAngle = 0.0f;
        rfZAngle = rfYAngle - fRpY;
        return false;
    }
}

// Name src: Gamebryo 1.2.2.6. Locals src: OR PDB.
// FUNCTION PC1.2.1 0x00710190 XB1.2.1 0x82606820 PC1.2 0x008DB7F0 PC1.1 0x00716DE0 PC1.0 0x00717040 XB1.0 ?.
NiMatrix3 NiMatrix3::operator*(float scalar) const
{
    NiMatrix3 result;
    result.m_pEntry[0][0] = scalar * m_pEntry[0][0];
    result.m_pEntry[0][1] = scalar * m_pEntry[0][1];
    result.m_pEntry[0][2] = scalar * m_pEntry[0][2];
    result.m_pEntry[1][0] = scalar * m_pEntry[1][0];
    result.m_pEntry[1][1] = scalar * m_pEntry[1][1];
    result.m_pEntry[1][2] = scalar * m_pEntry[1][2];
    result.m_pEntry[2][0] = scalar * m_pEntry[2][0];
    result.m_pEntry[2][1] = scalar * m_pEntry[2][1];
    result.m_pEntry[2][2] = scalar * m_pEntry[2][2];
    return result;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x0070FF20 XB1.2.1 0x826062E0 PC1.2 0x008DB580 PC1.1 0x00716AF0 PC1.0 0x00716D50 XB1.0 ?.
bool NiMatrix3::operator==(const NiMatrix3& b) const
{
    return m_pEntry[0][0] == b.m_pEntry[0][0] &&
        m_pEntry[0][1] == b.m_pEntry[0][1] &&
        m_pEntry[0][2] == b.m_pEntry[0][2] &&
        m_pEntry[1][0] == b.m_pEntry[1][0] &&
        m_pEntry[1][1] == b.m_pEntry[1][1] &&
        m_pEntry[1][2] == b.m_pEntry[1][2] &&
        m_pEntry[2][0] == b.m_pEntry[2][0] &&
        m_pEntry[2][1] == b.m_pEntry[2][1] &&
        m_pEntry[2][2] == b.m_pEntry[2][2];
}

// Name src: Gamebryo 1.2.2.6. Locals src: OR PDB.
// FUNCTION PC1.2.1 0x007100A0 XB1.2.1 ? PC1.2 0x008DB700 PC1.1 0x00716CD0 PC1.0 0x00716F30 XB1.0 ?.
NiMatrix3 NiMatrix3::operator*(const NiMatrix3& b) const
{
    NiMatrix3 result;
    result.m_pEntry[0][0] = m_pEntry[0][0] * b.m_pEntry[0][0] + m_pEntry[0][1] * b.m_pEntry[1][0] + m_pEntry[0][2] * b.m_pEntry[2][0];
    result.m_pEntry[1][0] = m_pEntry[1][0] * b.m_pEntry[0][0] + m_pEntry[1][1] * b.m_pEntry[1][0] + m_pEntry[1][2] * b.m_pEntry[2][0];
    result.m_pEntry[2][0] = m_pEntry[2][0] * b.m_pEntry[0][0] + m_pEntry[2][1] * b.m_pEntry[1][0] + m_pEntry[2][2] * b.m_pEntry[2][0];
    result.m_pEntry[0][1] = m_pEntry[0][0] * b.m_pEntry[0][1] + m_pEntry[0][1] * b.m_pEntry[1][1] + m_pEntry[0][2] * b.m_pEntry[2][1];
    result.m_pEntry[1][1] = m_pEntry[1][0] * b.m_pEntry[0][1] + m_pEntry[1][1] * b.m_pEntry[1][1] + m_pEntry[1][2] * b.m_pEntry[2][1];
    result.m_pEntry[2][1] = m_pEntry[2][0] * b.m_pEntry[0][1] + m_pEntry[2][1] * b.m_pEntry[1][1] + m_pEntry[2][2] * b.m_pEntry[2][1];
    result.m_pEntry[0][2] = m_pEntry[0][0] * b.m_pEntry[0][2] + m_pEntry[0][1] * b.m_pEntry[1][2] + m_pEntry[0][2] * b.m_pEntry[2][2];
    result.m_pEntry[1][2] = m_pEntry[1][0] * b.m_pEntry[0][2] + m_pEntry[1][1] * b.m_pEntry[1][2] + m_pEntry[1][2] * b.m_pEntry[2][2];
    result.m_pEntry[2][2] = m_pEntry[2][0] * b.m_pEntry[0][2] + m_pEntry[2][1] * b.m_pEntry[1][2] + m_pEntry[2][2] * b.m_pEntry[2][2];
    return result;
}

// Name & args src: Gamebryo 1.2.2.6. Locals src: OR PDB. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00711580 XB1.2.1 0x82607778 PC1.2 0x008DCBE0 PC1.1 0x00717EC0 PC1.0 0x00718120 XB1.0 ?.
void NiMatrix3::FromEulerAnglesXYZ(float fXAngle, float fYAngle, float fZAngle)
{
    NiMatrix3 kXRot, kYRot, kZRot;
    kXRot.MakeXRotation(fXAngle);
    kYRot.MakeYRotation(fYAngle);
    kZRot.MakeZRotation(fZAngle);
    *this = kXRot*(kYRot*kZRot);
}

// Name & args src: Gamebryo 1.2.2.6. Locals src: OR PDB. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x007116A0 XB1.2.1 ? PC1.2 0x008DCD00 PC1.1 0x00718010 PC1.0 0x00718270 XB1.0 ?.
void NiMatrix3::FromEulerAnglesXZY(float fXAngle, float fZAngle, float fYAngle)
{
    NiMatrix3 kXRot, kYRot, kZRot;
    kXRot.MakeXRotation(fXAngle);
    kYRot.MakeYRotation(fYAngle);
    kZRot.MakeZRotation(fZAngle);
    *this = kXRot*(kZRot*kYRot);
}

// Name & args src: Gamebryo 1.2.2.6. Locals src: OR PDB. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x007117C0 XB1.2.1 0x826078F8 PC1.2 0x008DCE20 PC1.1 0x00718160 PC1.0 0x007183C0 XB1.0 ?.
void NiMatrix3::FromEulerAnglesZXY(float fZAngle, float fXAngle, float fYAngle)
{
    NiMatrix3 kXRot, kYRot, kZRot;
    kXRot.MakeXRotation(fXAngle);
    kYRot.MakeYRotation(fYAngle);
    kZRot.MakeZRotation(fZAngle);
    *this = kZRot*(kXRot*kYRot);
}

// Name & args src: Gamebryo 1.2.2.6. Locals src: OR PDB. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x007118E0 XB1.2.1 0x826079B8 PC1.2 0x008DCF40 PC1.1 0x007182C0 PC1.0 0x00718520 XB1.0 ?.
void NiMatrix3::FromEulerAnglesZYX(float fZAngle, float fYAngle, float fXAngle)
{
    NiMatrix3 kXRot, kYRot, kZRot;
    kXRot.MakeXRotation(fXAngle);
    kYRot.MakeYRotation(fYAngle);
    kZRot.MakeZRotation(fZAngle);
    *this = kZRot*(kYRot*kXRot);
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00711B90 XB1.2.1 0x82607D58 PC1.2 0x008DD1F0 PC1.1 0x007185B0 PC1.0 0x00718810 XB1.0 ?.
void NiMatrix3::LoadBinary(NiStream& stream)
{
    for (int row = 0; row < 3; row++)
    {
        for (int col = 0; col < 3; col++)
            NiStreamLoadBinary(stream,m_pEntry[row][col]);
    }
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00711A00 XB1.2.1 ? PC1.2 0x008DD060 PC1.1 0x00718420 PC1.0 0x00718680 XB1.0 ?.
void NiMatrix3::Snap()
{
    const float epsilon = 1e-08f;
    for (int row = 0; row < 3; row++)
    {
        for (int col = 0; col < 3; col++)
        {
            if (NiAbs(m_pEntry[row][col]) <= epsilon && 
                m_pEntry[row][col] != 0.0f)
            {
                // assert(NiAbs > 1e-32f);
                m_pEntry[row][col] = 0.0f;
            }
        }
    }
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00711BF0 XB1.2.1 0x82607E10 PC1.2 0x008DD250 PC1.1 0x00718610 PC1.0 0x00718870 XB1.0 ?.
void NiMatrix3::SaveBinary(NiStream& stream)
{
    Snap();
    for (int row = 0; row < 3; row++)
    {
        for (int col = 0; col < 3; col++)
            NiStreamSaveBinary(stream,m_pEntry[row][col]);
    }
}

// Name src: Gamebryo 1.2.2.6. Args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x00711A50 XB1.2.1 0x82607A78 PC1.2 0x008DD0B0 PC1.1 0x00718470 PC1.0 0x007186D0 XB1.0 ?.
char* NiMatrix3::GetViewerString(const char* pPrefix) const
{
    unsigned int uiLen = strlen(pPrefix) + 128;
    char* pString = NiAlloc(char, uiLen);
    NiSprintf(pString, uiLen, "%s = ((%g,%g,%g),(%g,%g,%g),(%g,%g,%g))",
        pPrefix, 
        m_pEntry[0][0], m_pEntry[0][1], m_pEntry[0][2],
        m_pEntry[1][0],m_pEntry[1][1],m_pEntry[1][2],
        m_pEntry[2][0],m_pEntry[2][1],m_pEntry[2][2]);
    return pString;
}

// Name src: Gamebryo 1.2.2.6. Args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0047D970 XB1.2.1 0x821AD2B8 PC1.2 0x0047D7A0 PC1.1 0x00476250 PC1.0 0x004762E0 XB1.0 ?.

// Name src: Gamebryo 1.2.2.6. Args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x0070FE20 XB1.2.1 0x826061E8 PC1.2 0x008DB480 PC1.1 0x00716A20 PC1.0 0x00716C80 XB1.0 ?.
void NiMatrix3::MakeRotation(float fAngle, float x, float y, float z)
{
    float sn, cs;
    NiSinCos(fAngle, sn, cs);

    float omcs = 1.0f - cs;
    float x2 = x * x;
    float y2 = y * y;
    float z2 = z * z;
    float xym = x * y * omcs;
    float xzm = x * z * omcs;
    float yzm = y * z * omcs;
    float xsin = x * sn;
    float ysin = y * sn;
    float zsin = z * sn;

    m_pEntry[0][0] = x2 * omcs + cs;
    m_pEntry[0][1] = xym + zsin;
    m_pEntry[0][2] = xzm - ysin;
    m_pEntry[1][0] = xym - zsin;
    m_pEntry[1][1] = y2 * omcs + cs;
    m_pEntry[1][2] = yzm + xsin;
    m_pEntry[2][0] = xzm + ysin;
    m_pEntry[2][1] = yzm - xsin;
    m_pEntry[2][2] = z2 * omcs + cs;
}
