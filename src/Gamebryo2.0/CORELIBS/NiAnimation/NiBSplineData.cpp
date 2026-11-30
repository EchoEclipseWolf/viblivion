// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiAnimation/NiBSplineData.cpp).
#include <assert.h>
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiAnimationPCH.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiBSplineBasisData.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiBSplineData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCompUtility.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStream.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiViewerStrings.h"
#include <string.h>

// INIT PC1.2.1 0x00A077A0 XB1.2.1 ? PC1.2 0x00A146A0 PC1.1 0x009E3420 PC1.0 0x009D1DF0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3E6F0 XB1.2.1 0x82A86DD8 PC1.2 0x00BA9478 PC1.1 0x00B65240 PC1.0 0x00B4B5C8 XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(NiBSplineData, NiObject);

// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
NiBSplineData::NiBSplineData()
    : m_pafControlPoints(0), m_pasCompactControlPoints(0),
      m_uiControlPointCount(0), m_uiCompactControlPointCount(0)
{
}

// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 0x00786FD0 PC1.0 0x00787250 XB1.0 ?.
NiBSplineData::~NiBSplineData()
{
    delete[] m_pafControlPoints;
    delete[] m_pasCompactControlPoints;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
NiBSplineData::Handle NiBSplineData::InsertControlPoints(
    const float* points, UInt32 count, UInt32 dimension)
{
    const UInt32 oldCount = m_uiControlPointCount;
    const UInt32 newCount = oldCount + count * dimension;
    float* replacement = new float[newCount];
    memcpy(replacement, m_pafControlPoints, oldCount * sizeof(float));
    memcpy(replacement + oldCount, points,
        (newCount - oldCount) * sizeof(float));
    m_uiControlPointCount = newCount;
    delete[] m_pafControlPoints;
    m_pafControlPoints = replacement;
    return oldCount;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
const float* NiBSplineData::GetControlPoint(Handle handle, UInt32 index,
    UInt32 dimension) const
{
    return m_pafControlPoints + handle + index * dimension;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
const SInt16* NiBSplineData::GetCompactControlPoint(Handle handle,
    UInt32 index, UInt32 dimension) const
{
    return m_pasCompactControlPoints + handle + index * dimension;
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (+unsigned int j;{; -;unsigned int j; +}; +float).
// FUNCTION PC1.2.1 0x006E72F0 XB1.2.1 0x82690950 PC1.2 0x00983280 PC1.1 0x007870D0 PC1.0 0x00787350 XB1.0 ?.
void NiBSplineData::GetValueDegree3(float fTime, float* afPos, unsigned int uiDimension, NiBSplineBasisData* pkBasisData, Handle kControlPointHandle) const
{
    assert(afPos);
    assert(pkBasisData != NULL);
    assert(kControlPointHandle != INVALID_HANDLE);

    int iMin, iMax;
    NiBSplineBasis<float, 3>& kBasis = pkBasisData->GetDegree3Basis();
    kBasis.Compute(fTime, iMin, iMax);

    const float* pfSource = GetControlPoint(kControlPointHandle,
        iMin, uiDimension);

    unsigned int j;
    {
        float fBasisValue = kBasis.GetValue(0);
        for (j = 0; j < uiDimension; j++)
            afPos[j] = fBasisValue * (*pfSource++);
    }

    for (int i = iMin + 1, iIndex = 1; i <= iMax; i++, iIndex++)
    {
        float fBasisValue = kBasis.GetValue(iIndex);
        for (j = 0; j < uiDimension; j++)
            afPos[j] += fBasisValue * (*pfSource++);
    }
}

// Name & args src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x006E7470 XB1.2.1 0x82690B40 PC1.2 0x00983400 PC1.1 0x00787250 PC1.0 0x007874D0 XB1.0 ?.
void NiBSplineData::GetCompactedValueDegree3(float fTime, float* afPos, unsigned int uiDimension, NiBSplineBasisData* pkBasisData, Handle kControlPointHandle, float fOffset, float fHalfRange) const
{
    int iMin;
    int iMax;
    NiBSplineBasis<float, 3>& kBasis = pkBasisData->GetDegree3Basis();
    kBasis.Compute(fTime, iMin, iMax);

    const SInt16* psSource = GetCompactControlPoint(
        kControlPointHandle, iMin, uiDimension);
    float afSource[16];
    const UInt32 uiNumItems = uiDimension * 4;
    NiCompUtility::DecompressFloatArray(psSource, uiNumItems,
        fOffset, fHalfRange, afSource, uiNumItems);

    UInt32 srcIdx = 0;
    float fBasisValue = kBasis.GetValue(0);
    UInt32 j;
    for (j = 0; j < uiDimension; ++j)
        afPos[j] = fBasisValue * afSource[srcIdx++];

    for (int i = iMin + 1, basisIndex = 1;
        i <= iMax; ++i, ++basisIndex)
    {
        fBasisValue = kBasis.GetValue(basisIndex);
        for (j = 0; j < uiDimension; ++j)
            afPos[j] += fBasisValue * afSource[srcIdx++];
    }
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (restructured).
// FUNCTION PC1.2.1 0x006E7640 XB1.2.1 0x82690DB8 PC1.2 0x009835D0 PC1.1 0x00787410 PC1.0 0x00787690 XB1.0 ?.
void NiBSplineData::LoadBinary(NiStream& kStream)
{
    NiObject::LoadBinary(kStream);
    NiStreamLoadBinary(kStream, m_uiControlPointCount);
    if (m_uiControlPointCount)
    {
        m_pafControlPoints = new float[m_uiControlPointCount];
        NiStreamLoadBinary(kStream, m_pafControlPoints,
            m_uiControlPointCount);
    }
    if (kStream.GetFileVersion() >= 0x14000001)
    {
        NiStreamLoadBinary(kStream, m_uiCompactControlPointCount);
        if (m_uiCompactControlPointCount)
        {
            m_pasCompactControlPoints =
                new SInt16[m_uiCompactControlPointCount];
            NiStreamLoadBinary(kStream, m_pasCompactControlPoints,
                m_uiCompactControlPointCount);
        }
    }
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006E7740 XB1.2.1 0x82690EF0 PC1.2 0x009836D0 PC1.1 0x007874F0 PC1.0 0x00787770 XB1.0 ?.
void NiBSplineData::SaveBinary(NiStream& kStream)
{
    NiObject::SaveBinary(kStream);
    NiStreamSaveBinary(kStream, m_uiControlPointCount);
    if (m_uiControlPointCount)
    {
        NiStreamSaveBinary(kStream, m_pafControlPoints, 
            m_uiControlPointCount);
    }

    NiStreamSaveBinary(kStream, m_uiCompactControlPointCount);
    if (m_uiCompactControlPointCount)
    {
        NiStreamSaveBinary(kStream, m_pasCompactControlPoints, 
            m_uiCompactControlPointCount);
    }
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006E7280 XB1.2.1 0x82690340 PC1.2 0x00983210 PC1.1 0x00787080 PC1.0 0x00787300 XB1.0 ?.
bool NiBSplineData::IsEqual(NiObject* pkObject)
{
    if (!NiObject::IsEqual(pkObject))
    {
        return false;
    }

    NiBSplineData* pkData = (NiBSplineData*) pkObject;
    if (pkData->m_uiControlPointCount != m_uiControlPointCount ||
        pkData->m_uiCompactControlPointCount != m_uiCompactControlPointCount)
    {
        return false;
    }

    return true;
}

// Name src: EXE. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x006E7800 XB1.2.1 0x82690FC8 PC1.2 0x00983790 PC1.1 0x007875B0 PC1.0 0x00787830 XB1.0 ?.
void NiBSplineData::GetViewerStrings(NiViewerStringsArray* pStrings)
{
    NiObject::GetViewerStrings(pStrings);

    pStrings->Add(NiGetViewerString(NiBSplineData::ms_RTTI.GetName()));

    pStrings->Add(NiGetViewerString("m_uiControlPointCount",
        m_uiControlPointCount));

    pStrings->Add(NiGetViewerString("m_uiCompactControlPointCount",
        m_uiCompactControlPointCount));
}

// FUNCTION PC1.2.1 0x006E72B0 XB1.2.1 0x826908E0 PC1.2 0x00983240 PC1.1 0x007870B0 PC1.0 0x00787330 XB1.0 ?.

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006E71E0 XB1.2.1 0x826902C8 PC1.2 0x00983190 PC1.1 0x00787000 PC1.0 0x00787280 XB1.0 ?.
NiObject* NiBSplineData::CreateObject()
{
    return new NiBSplineData;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x006E7270 XB1.2.1 ? PC1.2 F0x009741F0 PC1.1 F0x00774AF0 PC1.0 F0x0072AB40 XB1.0 ?.
bool NiBSplineData::RegisterStreamables(NiStream& stream)
{
    return NiObject::RegisterStreamables(stream);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x006E7260 XB1.2.1 ? PC1.2 F0x008FF610 PC1.1 F0x0079E6B0 PC1.0 F0x0068F0D0 XB1.0 ?.
void NiBSplineData::LinkObject(NiStream& stream)
{
    NiObject::LinkObject(stream);
}
