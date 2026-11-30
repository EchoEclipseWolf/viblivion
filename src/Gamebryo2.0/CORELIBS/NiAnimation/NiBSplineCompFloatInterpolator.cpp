// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiAnimation/NiBSplineCompFloatInterpolator.cpp).
#include <assert.h>
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiAnimationPCH.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiBSplineBasisData.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiBSplineColorInterpolator.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiBSplineCompFloatInterpolator.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiBSplineData.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiBSplineFloatInterpolator.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiBSplineInterpolator.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCloningProcess.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStream.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiViewerStrings.h"

// INIT PC1.2.1 0x00A07320 XB1.2.1 ? PC1.2 0x00A14220 PC1.1 0x009E2FA0 PC1.0 0x009D1970 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3E5B4 XB1.2.1 0x82A86DC0 PC1.2 0x00BA933C PC1.1 0x00B6510C PC1.0 0x00B4B494 XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(NiBSplineCompFloatInterpolator, NiBSplineFloatInterpolator);

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiBSplineCompFloatInterpolator::CopyMembers(NiBSplineCompFloatInterpolator* pkDest, NiCloningProcess& kCloning)
{
    NiBSplineFloatInterpolator::CopyMembers(pkDest, kCloning);
    pkDest->m_afCompScalars[0] = m_afCompScalars[0];
    pkDest->m_afCompScalars[1] = m_afCompScalars[1];
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006E60E0 XB1.2.1 0x8268F550 PC1.2 0x00982090 PC1.1 0x00785FF0 PC1.0 0x00786290 XB1.0 ?.
bool NiBSplineCompFloatInterpolator::Update(float fTime, NiObjectNET* pkInterpTarget, float& fValue)
{
    if (!TimeHasChanged(fTime))
    {
        fValue = m_fFloatValue;
        return true;
    }

    if (NiBSplineData::INVALID_HANDLE != m_kFloatCPHandle)
    {
        // Normalize the time to the range of the keys
        float fNormTime = (fTime - m_fStartTime)/(m_fEndTime - m_fStartTime);

        assert(m_spData);
        assert(m_spBasisData);
        m_spData->GetCompactedValueDegree3(fNormTime, &m_fFloatValue, 1, 
            m_spBasisData, m_kFloatCPHandle, 
            m_afCompScalars[FLOAT_OFFSET], 
            m_afCompScalars[FLOAT_RANGE]);
    }
    
    fValue = m_fFloatValue;

    m_fLastTime = fTime;
    return true;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x00977C50 XB1.2.1 ? PC1.2 F0x004B20C0 PC1.1 F0x004A0610 PC1.0 F0x00775F20 XB1.0 ?.
bool NiBSplineCompFloatInterpolator::UsesCompressedControlPoints() const
{
    return true;
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006E6170 XB1.2.1 0x8268F608 PC1.2 0x00982120 PC1.1 0x00786060 PC1.0 0x00786300 XB1.0 ?.
NiObject* NiBSplineCompFloatInterpolator::CreateClone(NiCloningProcess& kCloning)
{
    NiBSplineCompFloatInterpolator* pkClone = new 
        NiBSplineCompFloatInterpolator;
    CopyMembers(pkClone, kCloning);
    return pkClone;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006E6220 XB1.2.1 0x8268F698 PC1.2 0x009821D0 PC1.1 0x00786100 PC1.0 0x007863A0 XB1.0 ?.
NiObject* NiBSplineCompFloatInterpolator::CreateObject()
{
    return new NiBSplineCompFloatInterpolator;
}

// FUNCTION PC1.2.1 F0x006ED1B0 XB1.2.1 ? PC1.2 F0x00987A40 PC1.1 F0x007DEF10 PC1.0 F0x007DEE70 XB1.0 ?.
NiBSplineCompFloatInterpolator::~NiBSplineCompFloatInterpolator()
{
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006E62A0 XB1.2.1 0x8268F720 PC1.2 0x00982250 PC1.1 0x00786170 PC1.0 0x00786410 XB1.0 ?.
void NiBSplineCompFloatInterpolator::LoadBinary(NiStream& kStream)
{
    NiBSplineFloatInterpolator::LoadBinary(kStream);
    NiStreamLoadBinary(kStream, m_afCompScalars, NUM_SCALARS);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006E62E0 XB1.2.1 0x8268F780 PC1.2 0x00982290 PC1.1 0x007861B0 PC1.0 0x00786450 XB1.0 ?.
void NiBSplineCompFloatInterpolator::SaveBinary(NiStream& kStream)
{
    NiBSplineFloatInterpolator::SaveBinary(kStream);
    NiStreamSaveBinary(kStream, m_afCompScalars, NUM_SCALARS);
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006E60A0 XB1.2.1 0x8268F4C0 PC1.2 0x00982050 PC1.1 0x00785FA0 PC1.0 0x00786240 XB1.0 ?.
bool NiBSplineCompFloatInterpolator::IsEqual(NiObject* pkObject)
{
    if (!NiBSplineFloatInterpolator::IsEqual(pkObject))
    {
        return false;
    }

    NiBSplineCompFloatInterpolator* pkDest = 
        (NiBSplineCompFloatInterpolator*) pkObject;

    for (unsigned int ui = 0; ui < NUM_SCALARS; ui++)
    {
        if (m_afCompScalars[ui] != pkDest->m_afCompScalars[ui])
            return false;
    }

    return true;
}

// Name src: EXE. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x006E6320 XB1.2.1 0x8268F7E0 PC1.2 0x009822D0 PC1.1 0x007861F0 PC1.0 0x00786490 XB1.0 ?.
void NiBSplineCompFloatInterpolator::GetViewerStrings(NiViewerStringsArray* pkStrings)
{
    NiBSplineFloatInterpolator::GetViewerStrings(pkStrings);

    pkStrings->Add(NiGetViewerString(
        NiBSplineCompFloatInterpolator::ms_RTTI.GetName()));   
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006E5D50 XB1.2.1 0x8268EB68 PC1.2 0x00982330 PC1.1 F0x00786260 PC1.0 0x007864F0 XB1.0 ?.
bool NiBSplineCompFloatInterpolator::RegisterStreamables(NiStream& kStream)
{
    if (!NiBSplineFloatInterpolator::RegisterStreamables(kStream))
    {
        return false;
    }
    return true;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x006E6380 XB1.2.1 ? PC1.2 F0x00982040 PC1.1 0x00786250 PC1.0 F0x00785AA0 XB1.0 ?.
void NiBSplineCompFloatInterpolator::LinkObject(NiStream& kStream)
{
    NiBSplineFloatInterpolator::LinkObject(kStream);
}
