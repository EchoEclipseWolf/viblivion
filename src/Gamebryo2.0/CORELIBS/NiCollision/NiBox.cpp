// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiCollision/NiBox.cpp).
#include <assert.h>
#include <float.h>
#include "Gamebryo2.0/CORELIBS/NiCollision/NiBox.h"
#include "Gamebryo2.0/CORELIBS/NiCollision/NiBoxBV.h"
#include "Gamebryo2.0/CORELIBS/NiCollision/NiCollisionPCH.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMath.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStream.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTransform.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiViewerStrings.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMatrix3.h"
#include "Gamebryo2.0/CORELIBS/NiSystem/NiSystem.h"
#include <string.h>



// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
static inline bool NiBoxPointNotEqual(const NiPoint3& left,
    const NiPoint3& right)
{
    return left.x != right.x || left.y != right.y || left.z != right.z;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x0096EF70 XB1.2.1 ? PC1.2 0x006D0250 PC1.1 0x006B5B30 PC1.0 0x006B59A0 XB1.0 ?.
bool NiBox::operator==(const NiBox& box) const
{
    if (NiBoxPointNotEqual(m_kCenter, box.m_kCenter))
        return false;

    for (int i = 0; i < 3; i++)
    {
        if (NiBoxPointNotEqual(m_akAxis[i], box.m_akAxis[i]) ||
            m_afExtent[i] != box.m_afExtent[i])
            return false;
    }
    return true;
}

// Name src: Gamebryo 2.3.0.1. Args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0096E980 XB1.2.1 0x8289AF70 PC1.2 0x006CFC60 PC1.1 0x006B5550 PC1.0 0x006B53C0 XB1.0 ?.
void NiBox::CreateFromData(unsigned short usQuantity, const NiPoint3* pkVertex)
{
    assert(usQuantity > 0 && pkVertex);

    // Compute mean of points.
    float fMinX, fMaxX, fMinY, fMaxY, fMinZ, fMaxZ;
    fMinX = fMaxX = pkVertex[0].x;
    fMinY = fMaxY = pkVertex[0].y;
    fMinZ = fMaxZ = pkVertex[0].z;
    m_kCenter = pkVertex[0];
    unsigned short i;
    for (i = 1; i < usQuantity; i++)
    {
        m_kCenter += pkVertex[i];

        if (pkVertex[i].x < fMinX)
            fMinX = pkVertex[i].x;
        else if (pkVertex[i].x > fMaxX)
            fMaxX = pkVertex[i].x;

        if (pkVertex[i].y < fMinY)
            fMinY = pkVertex[i].y;
        else if (pkVertex[i].y > fMaxY)
            fMaxY = pkVertex[i].y;

        if (pkVertex[i].z < fMinZ)
            fMinZ = pkVertex[i].z;
        else if (pkVertex[i].z > fMaxZ)
            fMaxZ = pkVertex[i].z;
    }

    m_kCenter = m_kCenter / ((float)(usQuantity));

    // Check if data is volumetric
    if (fMinX == fMaxX || fMinY == fMaxY || fMinZ == fMaxZ)
    {
        // This case is degenerate, and there is no strategy for optimizing
        // the bounding box, other than using axis alignment.  Also, to give
        // the box some depth, an arbituary value of 0.1 is used.
        m_akAxis[0] = NiPoint3(1.0f, 0.0f, 0.0f);
        m_akAxis[1] = NiPoint3(0.0f, 1.0f, 0.0f);
        m_akAxis[2] = NiPoint3(0.0f, 0.0f, 1.0f);
        float fXLength = (fMaxX - fMinX) * 0.5f;
        float fYLength = (fMaxY - fMinY) * 0.5f;
        float fZLength = (fMaxZ - fMinZ) * 0.5f;

        if (fXLength <= 0.0f)
            fXLength = 0.1f;
        if (fYLength <= 0.0f)
            fYLength = 0.1f;
        if (fZLength <= 0.0f)
            fZLength = 0.1f;

        m_afExtent[0] = fXLength;
        m_afExtent[1] = fYLength;
        m_afExtent[2] = fZLength;

        return;
    }

    // Compute covariances of points. The division by quantity is not necessary since the
    // eigenvalues of the matrix are not used, only the eigenvectors.
    NiMatrix3 kCovar = NiMatrix3::ZERO;
    NiPoint3 kDiff;
    for (i = 0; i < usQuantity; i++)
    {
        kDiff = pkVertex[i] - m_kCenter;
        kCovar.SetEntry(0, 0, 
            kCovar.GetEntry(0,0) + (m_kCenter.x * m_kCenter.x));
        kCovar.SetEntry(0, 1, 
            kCovar.GetEntry(0,1) + (m_kCenter.x * m_kCenter.y));
        kCovar.SetEntry(0, 2, 
            kCovar.GetEntry(0,2) + (m_kCenter.x * m_kCenter.z));
        kCovar.SetEntry(1, 1, 
            kCovar.GetEntry(1,1) + (m_kCenter.y * m_kCenter.y));
        kCovar.SetEntry(1, 2, 
            kCovar.GetEntry(1,2) + (m_kCenter.y * m_kCenter.z));
        kCovar.SetEntry(2, 2, 
            kCovar.GetEntry(2,2) + (m_kCenter.z * m_kCenter.z));
    }
    kCovar.SetEntry(1, 0, kCovar.GetEntry(0, 1));
    kCovar.SetEntry(2, 0, kCovar.GetEntry(0, 2));
    kCovar.SetEntry(2, 1, kCovar.GetEntry(1, 2));

    float afEigenvalue[3];
    kCovar.EigenSolveSymmetric(afEigenvalue, m_akAxis);

    // Box axes are the eigenvectors of the covariance matrix with adjusted
    // lengths to enclose the points.
    NiPoint3 kMin = pkVertex[0] - m_kCenter;
    NiPoint3 kMax = kMin;
    for (i = 1; i < usQuantity; i++)
    {
        kDiff = pkVertex[i] - m_kCenter;

        float fDot = kDiff.Dot(m_akAxis[0]);
        if (fDot < kMin.x)
            kMin.x = fDot;
        else if (fDot > kMax.x)
            kMax.x = fDot;

        fDot = kDiff.Dot(m_akAxis[1]);
        if (fDot < kMin.y)
            kMin.y = fDot;
        else if (fDot > kMax.y)
            kMax.y = fDot;

        fDot = kDiff.Dot(m_akAxis[2]);
        if (fDot < kMin.z)
            kMin.z = fDot;
        else if (fDot > kMax.z)
            kMax.z = fDot;
    }

    m_kCenter += (0.5f * (kMax.x + kMin.x)) * m_akAxis[0];
    m_kCenter += (0.5f * (kMax.y + kMin.y)) * m_akAxis[1];
    m_kCenter += (0.5f * (kMax.z + kMin.z)) * m_akAxis[2];
    m_afExtent[0] = 0.5f * (kMax.x - kMin.x);
    m_afExtent[1] = 0.5f * (kMax.y - kMin.y);
    m_afExtent[2] = 0.5f * (kMax.z - kMin.z);
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (NiStreamLoadBinary -> NiStreamLoadFloats).
// FUNCTION PC1.2.1 0x0096F020 XB1.2.1 0x8289B5A8 PC1.2 0x006D0340 PC1.1 0x006B5BE0 PC1.0 0x006B5A50 XB1.0 ?.
void NiBox::LoadBinary(NiStream& stream)
{
    m_kCenter.LoadBinary(stream);
    for (int i = 0; i < 3; i++)
        m_akAxis[i].LoadBinary(stream);
#if OBLIVION_VERSION >= OBLIVION_1_2_0214
    NiStreamLoadFloats(stream, m_afExtent, 3);
#else
    // 1.2 change: extents went through the new out-of-line NiStreamLoadFloats helper.
    NiStreamLoadBinary(stream, m_afExtent, 3);
#endif
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (NiStreamSaveBinary -> NiStreamSaveFloats).
// FUNCTION PC1.2.1 0x0096F060 XB1.2.1 0x8289B618 PC1.2 0x006D0380 PC1.1 0x006B5C30 PC1.0 0x006B5AA0 XB1.0 ?.
void NiBox::SaveBinary(NiStream& stream)
{
    m_kCenter.SaveBinary(stream);
    for (int i = 0; i < 3; i++)
        m_akAxis[i].SaveBinary(stream);
#if OBLIVION_VERSION >= OBLIVION_1_2_0214
    NiStreamSaveFloats(stream, m_afExtent, 3);
#else
    // 1.2 change: extents went through the new out-of-line NiStreamSaveFloats helper.
    NiStreamSaveBinary(stream, m_afExtent, 3);
#endif
}
