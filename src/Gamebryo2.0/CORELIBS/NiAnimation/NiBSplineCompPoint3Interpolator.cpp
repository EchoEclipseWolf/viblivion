// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiAnimation/NiBSplineCompPoint3Interpolator.cpp).
#include <assert.h>
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiAnimationPCH.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiBSplineBasisData.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiBSplineCompPoint3Interpolator.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiBSplineData.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiBSplineInterpolator.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiBSplinePoint3Interpolator.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCloningProcess.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStream.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiViewerStrings.h"

// INIT PC1.2.1 0x00A071A0 XB1.2.1 ? PC1.2 0x00A140A0 PC1.1 0x009E2E20 PC1.0 0x009D17F0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3E548 XB1.2.1 0x82A86DB8 PC1.2 0x00BA92D0 PC1.1 0x00B650D4 PC1.0 0x00B4B45C XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(NiBSplineCompPoint3Interpolator, NiBSplinePoint3Interpolator);

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiBSplineCompPoint3Interpolator::CopyMembers(NiBSplineCompPoint3Interpolator* pkDest, NiCloningProcess& kCloning)
{
    NiBSplinePoint3Interpolator::CopyMembers(pkDest, kCloning);
    pkDest->m_afCompScalars[0] = m_afCompScalars[0];
    pkDest->m_afCompScalars[1] = m_afCompScalars[1];
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006E5DB0 XB1.2.1 0x8268F158 PC1.2 0x00981D50 PC1.1 0x00785CE0 PC1.0 0x00785F80 XB1.0 ?.
bool NiBSplineCompPoint3Interpolator::Update(float fTime, NiObjectNET* pkInterpTarget, NiPoint3& kValue)
{
    if (!TimeHasChanged(fTime))
    {
        kValue = m_kPoint3Value;
        return true;
    }

    if (NiBSplineData::INVALID_HANDLE != m_kPoint3CPHandle)
    {
        // Normalize the time to the range of the keys
        float fNormTime = (fTime - m_fStartTime)/(m_fEndTime - m_fStartTime);
        float afValues[4];

        assert(m_spData);
        assert(m_spBasisData);
        m_spData->GetCompactedValueDegree3(fNormTime, (float*)afValues, 3, 
            m_spBasisData, m_kPoint3CPHandle, 
            m_afCompScalars[POINT3_OFFSET], 
            m_afCompScalars[POINT3_RANGE]);
        m_kPoint3Value = NiPoint3(afValues[0], afValues[1], afValues[2]);
    }
    
    kValue = m_kPoint3Value;

    m_fLastTime = fTime;
    return true;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x00977C50 XB1.2.1 ? PC1.2 F0x004B20C0 PC1.1 F0x004A0610 PC1.0 F0x00775F20 XB1.0 ?.
bool NiBSplineCompPoint3Interpolator::UsesCompressedControlPoints() const
{
    return true;
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006E5E90 XB1.2.1 0x8268F270 PC1.2 0x00981E30 PC1.1 0x00785DB0 PC1.0 0x00786050 XB1.0 ?.
NiObject* NiBSplineCompPoint3Interpolator::CreateClone(NiCloningProcess& kCloning)
{
    NiBSplineCompPoint3Interpolator* pkClone = new 
        NiBSplineCompPoint3Interpolator;
    CopyMembers(pkClone, kCloning);
    return pkClone;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006E5F40 XB1.2.1 0x8268F300 PC1.2 0x00981EE0 PC1.1 0x00785E50 PC1.0 0x007860F0 XB1.0 ?.
NiObject* NiBSplineCompPoint3Interpolator::CreateObject()
{
    return new NiBSplineCompPoint3Interpolator;
}

// FUNCTION PC1.2.1 F0x006ED1B0 XB1.2.1 ? PC1.2 F0x00987A40 PC1.1 F0x007DEF10 PC1.0 F0x007DEE70 XB1.0 ?.
NiBSplineCompPoint3Interpolator::~NiBSplineCompPoint3Interpolator()
{
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006E5FC0 XB1.2.1 0x8268F388 PC1.2 0x00981F60 PC1.1 0x00785EC0 PC1.0 0x00786160 XB1.0 ?.
void NiBSplineCompPoint3Interpolator::LoadBinary(NiStream& kStream)
{
    NiBSplinePoint3Interpolator::LoadBinary(kStream);
    NiStreamLoadBinary(kStream, m_afCompScalars, NUM_SCALARS);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006E6000 XB1.2.1 0x8268F3E8 PC1.2 0x00981FA0 PC1.1 0x00785F00 PC1.0 0x007861A0 XB1.0 ?.
void NiBSplineCompPoint3Interpolator::SaveBinary(NiStream& kStream)
{
    NiBSplinePoint3Interpolator::SaveBinary(kStream);
    NiStreamSaveBinary(kStream, m_afCompScalars, NUM_SCALARS);
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006E5D70 XB1.2.1 0x8268F0C8 PC1.2 0x00981D10 PC1.1 0x00785C90 PC1.0 0x00785F30 XB1.0 ?.
bool NiBSplineCompPoint3Interpolator::IsEqual(NiObject* pkObject)
{
    if (!NiBSplinePoint3Interpolator::IsEqual(pkObject))
    {
        return false;
    }

    NiBSplineCompPoint3Interpolator* pkDest = 
        (NiBSplineCompPoint3Interpolator*) pkObject;

    for (unsigned int ui = 0; ui < NUM_SCALARS; ui++)
    {
        if (m_afCompScalars[ui] != pkDest->m_afCompScalars[ui])
            return false;
    }

    return true;
}

// Name src: EXE. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x006E6040 XB1.2.1 0x8268F448 PC1.2 0x00981FE0 PC1.1 0x00785F40 PC1.0 0x007861E0 XB1.0 ?.
void NiBSplineCompPoint3Interpolator::GetViewerStrings(NiViewerStringsArray* pkStrings)
{
    NiBSplinePoint3Interpolator::GetViewerStrings(pkStrings);

    pkStrings->Add(NiGetViewerString(
        NiBSplineCompPoint3Interpolator::ms_RTTI.GetName()));   
}

// Name & args src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 F0x006E5D50 XB1.2.1 ? PC1.2 F0x00982330 PC1.1 F0x00786260 PC1.0 F0x007864F0 XB1.0 ?.
bool NiBSplineCompPoint3Interpolator::RegisterStreamables(NiStream& kStream)
{
    return NiBSplinePoint3Interpolator::RegisterStreamables(kStream) ? true : false;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x006E6380 XB1.2.1 ? PC1.2 F0x00982040 PC1.1 F0x00786250 PC1.0 F0x00785AA0 XB1.0 ?.
void NiBSplineCompPoint3Interpolator::LinkObject(NiStream& kStream)
{
    NiBSplinePoint3Interpolator::LinkObject(kStream);
}
