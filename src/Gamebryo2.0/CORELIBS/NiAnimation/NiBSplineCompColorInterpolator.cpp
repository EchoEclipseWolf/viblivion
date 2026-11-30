// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiAnimation/NiBSplineCompColorInterpolator.cpp).
#include <assert.h>
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiAnimationPCH.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiBSplineBasisData.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiBSplineColorInterpolator.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiBSplineCompColorInterpolator.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiBSplineData.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiBSplineInterpolator.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCloningProcess.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStream.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiViewerStrings.h"

// INIT PC1.2.1 0x00A074A0 XB1.2.1 ? PC1.2 0x00A143A0 PC1.1 0x009E3120 PC1.0 0x009D1AF0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3E5F0 XB1.2.1 0x82A86DC8 PC1.2 0x00BA9378 PC1.1 0x00B6516C PC1.0 0x00B4B4F4 XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(NiBSplineCompColorInterpolator, NiBSplineColorInterpolator);

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiBSplineCompColorInterpolator::CopyMembers(NiBSplineCompColorInterpolator* pkDest, NiCloningProcess& kCloning)
{
    NiBSplineColorInterpolator::CopyMembers(pkDest, kCloning);
    pkDest->m_afCompScalars[0] = m_afCompScalars[0];
    pkDest->m_afCompScalars[1] = m_afCompScalars[1];
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006E63D0 XB1.2.1 0x8268F8F0 PC1.2 0x009823B0 PC1.1 0x007862E0 PC1.0 0x00786560 XB1.0 ?.
bool NiBSplineCompColorInterpolator::Update(float fTime, NiObjectNET* pkInterpTarget, NiColorA& kValue)
{
    if (!TimeHasChanged(fTime))
    {
        kValue = m_kColorAValue;
        return true;
    }

    if (NiBSplineData::INVALID_HANDLE != m_kColorACPHandle)
    {
        // Normalize the time to the range of the keys
        float fNormTime = (fTime - m_fStartTime)/(m_fEndTime - m_fStartTime);
        float afValues[4];

        assert(m_spData);
        assert(m_spBasisData);
        m_spData->GetCompactedValueDegree3(fNormTime, (float*)afValues, 4, 
            m_spBasisData, m_kColorACPHandle, 
            m_afCompScalars[COLORA_OFFSET], 
            m_afCompScalars[COLORA_RANGE]);
        m_kColorAValue = NiColorA(afValues[0], afValues[1], afValues[2], 
            afValues[3]);
    }
    
    kValue = m_kColorAValue;

    m_fLastTime = fTime;
    return true;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x00977C50 XB1.2.1 ? PC1.2 F0x004B20C0 PC1.1 F0x004A0610 PC1.0 F0x00775F20 XB1.0 ?.
bool NiBSplineCompColorInterpolator::UsesCompressedControlPoints() const
{
    return true;
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006E64C0 XB1.2.1 0x8268FA30 PC1.2 0x009824A0 PC1.1 0x007863C0 PC1.0 0x00786640 XB1.0 ?.
NiObject* NiBSplineCompColorInterpolator::CreateClone(NiCloningProcess& kCloning)
{
    NiBSplineCompColorInterpolator* pkClone = new 
        NiBSplineCompColorInterpolator;
    CopyMembers(pkClone, kCloning);
    return pkClone;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006E6570 XB1.2.1 0x8268FAC0 PC1.2 0x00982550 PC1.1 0x00786460 PC1.0 0x007866E0 XB1.0 ?.
NiObject* NiBSplineCompColorInterpolator::CreateObject()
{
    return new NiBSplineCompColorInterpolator;
}

// FUNCTION PC1.2.1 F0x006ED1B0 XB1.2.1 ? PC1.2 F0x00987A40 PC1.1 F0x007DEF10 PC1.0 F0x007DEE70 XB1.0 ?.
NiBSplineCompColorInterpolator::~NiBSplineCompColorInterpolator()
{
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006E65F0 XB1.2.1 0x8268FB48 PC1.2 0x009825D0 PC1.1 0x007864D0 PC1.0 0x00786750 XB1.0 ?.
void NiBSplineCompColorInterpolator::LoadBinary(NiStream& kStream)
{
    NiBSplineColorInterpolator::LoadBinary(kStream);
    NiStreamLoadBinary(kStream, m_afCompScalars, NUM_SCALARS);
}

// Name & args src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 F0x006E5D50 XB1.2.1 ? PC1.2 F0x00982330 PC1.1 0x00786260 PC1.0 F0x007864F0 XB1.0 ?.
bool NiBSplineCompColorInterpolator::RegisterStreamables(NiStream& kStream)
{
    return NiBSplineColorInterpolator::RegisterStreamables(kStream) ? true : false;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006E6630 XB1.2.1 0x8268FBA8 PC1.2 0x00982610 PC1.1 0x00786510 PC1.0 0x00786790 XB1.0 ?.
void NiBSplineCompColorInterpolator::SaveBinary(NiStream& kStream)
{
    NiBSplineColorInterpolator::SaveBinary(kStream);
    NiStreamSaveBinary(kStream, m_afCompScalars, NUM_SCALARS);
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006E6390 XB1.2.1 0x8268F860 PC1.2 0x00982350 PC1.1 0x00786280 PC1.0 0x00786510 XB1.0 ?.
bool NiBSplineCompColorInterpolator::IsEqual(NiObject* pkObject)
{
    if (!NiBSplineColorInterpolator::IsEqual(pkObject))
    {
        return false;
    }

    NiBSplineCompColorInterpolator* pkDest = 
        (NiBSplineCompColorInterpolator*) pkObject;

    for (unsigned int ui = 0; ui < NUM_SCALARS; ui++)
    {
        if (m_afCompScalars[ui] != pkDest->m_afCompScalars[ui])
            return false;
    }

    return true;
}

// Name src: EXE. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x006E6670 XB1.2.1 0x8268FC08 PC1.2 0x00982650 PC1.1 0x00786550 PC1.0 0x007867D0 XB1.0 ?.
void NiBSplineCompColorInterpolator::GetViewerStrings(NiViewerStringsArray* pkStrings)
{
    NiBSplineColorInterpolator::GetViewerStrings(pkStrings);

    pkStrings->Add(NiGetViewerString(
        NiBSplineCompColorInterpolator::ms_RTTI.GetName()));   
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006E6380 XB1.2.1 0x8268F858 PC1.2 0x00982040 PC1.1 F0x00786250 PC1.0 0x00785AA0 XB1.0 ?.
void NiBSplineCompColorInterpolator::LinkObject(NiStream& kStream)
{
    NiBSplineColorInterpolator::LinkObject(kStream);
}
