// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiAnimation/NiBSplineFloatInterpolator.cpp).
#include <assert.h>
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiAnimationPCH.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiBSplineBasisData.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiBSplineData.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiBSplineFloatInterpolator.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiBSplineInterpolator.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCloningProcess.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStream.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiViewerStrings.h"

// INIT PC1.2.1 0x00A06EA0 XB1.2.1 ? PC1.2 0x00A13DA0 PC1.1 0x009E2B20 PC1.0 0x009D14F0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3E49C XB1.2.1 0x82A86DA8 PC1.2 0x00BA9224 PC1.1 0x00B6502C PC1.0 0x00B4B3B4 XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(NiBSplineFloatInterpolator, NiBSplineInterpolator);

// Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006E5490 XB1.2.1 0x8268E630 PC1.2 0x00981470 PC1.1 0x007853E0 PC1.0 0x007856A0 XB1.0 ?.
NiBSplineFloatInterpolator::NiBSplineFloatInterpolator(NiBSplineData* pkData, UInt32 kFloatCPHandle, NiBSplineBasisData* pkBasisData) : NiBSplineInterpolator(pkData, 
    pkBasisData), m_kFloatCPHandle(kFloatCPHandle)
{
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006E5620 XB1.2.1 0x8268E870 PC1.2 0x009815E0 PC1.1 0x00785570 PC1.0 0x00785800 XB1.0 ?.
bool NiBSplineFloatInterpolator::Update(float fTime, NiObjectNET* pkInterpTarget, float& fValue)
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
        m_spData->GetValueDegree3(fNormTime, &m_fFloatValue, 1, 
            m_spBasisData, m_kFloatCPHandle);
    }
    
    fValue = m_fFloatValue;

    m_fLastTime = fTime;
    return true;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x006CE190 XB1.2.1 ? PC1.2 F0x009759B0 PC1.1 F0x00727460 PC1.0 F0x00787F50 XB1.0 ?.
UInt16 NiBSplineFloatInterpolator::GetChannelCount() const
{
    return 1;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006E54D0 XB1.2.1 ? PC1.2 0x009814B0 PC1.1 0x00785450 PC1.0 0x007856E0 XB1.0 ?.
UInt32 NiBSplineFloatInterpolator::GetDimension(UInt16 usChannel) const
{
    if (FLOAT == usChannel)
        return 1;
    else
        return 0;
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006E54E0 XB1.2.1 ? PC1.2 0x009814C0 PC1.1 0x00785460 PC1.0 0x007856F0 XB1.0 ?.
UInt32 NiBSplineFloatInterpolator::GetControlHandle(UInt16 usChannel) const
{
    switch(usChannel)
    {
        case FLOAT:
            return m_kFloatCPHandle;
    }
    return NiBSplineData::INVALID_HANDLE;
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006E5500 XB1.2.1 0x8268E718 PC1.2 0x009814E0 PC1.1 0x00785480 PC1.0 0x00785710 XB1.0 ?.
void NiBSplineFloatInterpolator::SetControlHandle(UInt32 kControlHandle, UInt16 usChannel)
{
    switch(usChannel)
    {
        case FLOAT:
            m_kFloatCPHandle = kControlHandle;
            break;
    }
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006E56A0 XB1.2.1 0x8268E920 PC1.2 0x00981660 PC1.1 0x007855E0 PC1.0 0x00785870 XB1.0 ?.
NiObject* NiBSplineFloatInterpolator::CreateClone(NiCloningProcess& kCloning)
{
    NiBSplineFloatInterpolator* pkClone = new 
        NiBSplineFloatInterpolator;
    CopyMembers(pkClone, kCloning);
    return pkClone;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006E5520 XB1.2.1 0x8268E730 PC1.2 0x00981500 PC1.1 0x007854A0 PC1.0 0x00785730 XB1.0 ?.
void NiBSplineFloatInterpolator::CopyMembers(NiBSplineFloatInterpolator* pkDest, NiCloningProcess& kCloning)
{
    NiBSplineInterpolator::CopyMembers(pkDest, kCloning);

    pkDest->m_fFloatValue = m_fFloatValue;

    pkDest->m_kFloatCPHandle = m_kFloatCPHandle;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006E5550 XB1.2.1 0x8268E778 PC1.2 0x00981530 PC1.1 0x007854D0 PC1.0 0x00785760 XB1.0 ?.
NiObject* NiBSplineFloatInterpolator::CreateObject()
{
    return new NiBSplineFloatInterpolator;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006E5740 XB1.2.1 0x8268EA10 PC1.2 0x00981700 PC1.1 0x00785670 PC1.0 0x00785900 XB1.0 ?.
void NiBSplineFloatInterpolator::LoadBinary(NiStream& kStream)
{
    NiBSplineInterpolator::LoadBinary(kStream);
    NiStreamLoadBinary(kStream, m_fFloatValue);
    NiStreamLoadBinary(kStream, m_kFloatCPHandle);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006E57A0 XB1.2.1 0x8268E9A0 PC1.2 0x00981760 PC1.1 0x007856D0 PC1.0 0x00785960 XB1.0 ?.
void NiBSplineFloatInterpolator::SaveBinary(NiStream& kStream)
{
    NiBSplineInterpolator::SaveBinary(kStream);

    NiStreamSaveBinary(kStream, m_fFloatValue);
    NiStreamSaveBinary(kStream, m_kFloatCPHandle);
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006E55E0 XB1.2.1 0x8268E7F0 PC1.2 0x009815A0 PC1.1 0x00785530 PC1.0 0x007857C0 XB1.0 ?.
bool NiBSplineFloatInterpolator::IsEqual(NiObject* pkObject)
{
    if (!NiBSplineInterpolator::IsEqual(pkObject))
    {
        return false;
    }

    NiBSplineFloatInterpolator* pkDest = 
        (NiBSplineFloatInterpolator*) pkObject;

    if (m_fFloatValue != pkDest->m_fFloatValue)
    {
        return false;
    }

    if (pkDest->m_kFloatCPHandle != m_kFloatCPHandle)
    {
        return false;
    }

    return true;
}

// Name src: EXE. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x006E5800 XB1.2.1 0x8268EA80 PC1.2 0x009817C0 PC1.1 0x00785730 PC1.0 0x007859C0 XB1.0 ?.
void NiBSplineFloatInterpolator::GetViewerStrings(NiViewerStringsArray* pkStrings)
{
    NiBSplineInterpolator::GetViewerStrings(pkStrings);

    pkStrings->Add(NiGetViewerString(NiBSplineFloatInterpolator::ms_RTTI
        .GetName()));

    pkStrings->Add(NiGetViewerString("m_fFloatValue", m_fFloatValue));
    
    pkStrings->Add(NiGetViewerString("m_kFloatCPHandle",
        m_kFloatCPHandle));
    
}

// Name & args & locals src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 F0x006E6710 XB1.2.1 ? PC1.2 F0x00981060 PC1.1 0x00785420 PC1.0 F0x00786870 XB1.0 ?.
bool NiBSplineFloatInterpolator::GetChannelPosed(UInt16 usChannel) const
{
    if (usChannel == 0)
        return GetControlPointCount(usChannel) <= 0;
    return false;
}

// Name & args src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 F0x006E50D0 XB1.2.1 ? PC1.2 F0x00981090 PC1.1 F0x00785030 PC1.0 F0x007852F0 XB1.0 ?.
UInt32 NiBSplineFloatInterpolator::GetDegree(UInt16 usChannel) const
{
    return usChannel == 0 ? 3 : 0;
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006E55C0 XB1.2.1 0x8268D910 PC1.2 F0x00981190 PC1.1 0x00786720 PC1.0 F0x007869C0 XB1.0 ?.
bool NiBSplineFloatInterpolator::RegisterStreamables(NiStream& kStream)
{
    if (!NiBSplineInterpolator::RegisterStreamables(kStream))
    {
        return false;
    }
    return true;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x006EB530 XB1.2.1 ? PC1.2 F0x008E6390 PC1.1 F0x00786710 PC1.0 F0x0075E970 XB1.0 ?.
void NiBSplineFloatInterpolator::LinkObject(NiStream& kStream)
{
    NiBSplineInterpolator::LinkObject(kStream);
}

// FUNCTION PC1.2.1 F0x006ED1B0 XB1.2.1 ? PC1.2 F0x00987A40 PC1.1 F0x007DEF10 PC1.0 F0x007DEE70 XB1.0 ?.
NiBSplineFloatInterpolator::~NiBSplineFloatInterpolator()
{
}
