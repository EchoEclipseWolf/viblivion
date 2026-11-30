// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiAnimation/NiBSplinePoint3Interpolator.cpp).
#include <assert.h>
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiAnimationPCH.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiBSplineBasisData.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiBSplineData.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiBSplineInterpolator.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiBSplinePoint3Interpolator.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCloningProcess.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStream.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiViewerStrings.h"

// INIT PC1.2.1 0x00A06D20 XB1.2.1 ? PC1.2 0x00A13C20 PC1.1 0x009E29A0 PC1.0 0x009D1370 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3E428 XB1.2.1 0x82A86DA0 PC1.2 0x00BA91B0 PC1.1 0x00B64FAC PC1.0 0x00B4B334 XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(NiBSplinePoint3Interpolator, NiBSplineInterpolator);

// Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006E5090 XB1.2.1 0x8268E188 PC1.2 0x00981020 PC1.1 0x00784FF0 PC1.0 0x007852B0 XB1.0 ?.
NiBSplinePoint3Interpolator::NiBSplinePoint3Interpolator(NiBSplineData* pkData, UInt32 kPoint3CPHandle, NiBSplineBasisData* pkBasisData) : NiBSplineInterpolator(pkData,
    pkBasisData), m_kPoint3CPHandle(kPoint3CPHandle)
{
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006E51D0 XB1.2.1 0x8268E1D8 PC1.2 0x009811B0 PC1.1 0x00785130 PC1.0 0x007853F0 XB1.0 ?.
bool NiBSplinePoint3Interpolator::Update(float fTime, NiObjectNET* pkInterpTarget, NiPoint3& kValue)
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
        float afValues[3];

        assert(m_spData);
        assert(m_spBasisData);
        m_spData->GetValueDegree3(fNormTime, (float*)afValues, 3, 
            m_spBasisData, m_kPoint3CPHandle);
        m_kPoint3Value = NiPoint3(afValues[0], afValues[1], afValues[2]);
    }
    
    kValue = m_kPoint3Value;

    m_fLastTime = fTime;
    return true;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x006CE190 XB1.2.1 ? PC1.2 F0x009759B0 PC1.1 F0x00727460 PC1.0 F0x00787F50 XB1.0 ?.
UInt16 NiBSplinePoint3Interpolator::GetChannelCount() const
{
    return 1;
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006E50F0 XB1.2.1 ? PC1.2 0x009810B0 PC1.1 0x00785050 PC1.0 0x00785310 XB1.0 ?.
UInt32 NiBSplinePoint3Interpolator::GetControlHandle(UInt16 usChannel) const
{
    switch(usChannel)
    {
        case POINT3:
            return m_kPoint3CPHandle;
        default:
            return NiBSplineData::INVALID_HANDLE;
    }
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006E5110 XB1.2.1 0x8268E100 PC1.2 0x009810D0 PC1.1 0x00785070 PC1.0 0x00785330 XB1.0 ?.
void NiBSplinePoint3Interpolator::SetControlHandle(UInt32 kControlHandle, UInt16 usChannel)
{
    switch(usChannel)
    {
        case POINT3:
            m_kPoint3CPHandle = kControlHandle;
            break;
    }
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006E52A0 XB1.2.1 0x8268E2E8 PC1.2 0x00981280 PC1.1 0x007851F0 PC1.0 0x007854B0 XB1.0 ?.
NiObject* NiBSplinePoint3Interpolator::CreateClone(NiCloningProcess& kCloning)
{
    NiBSplinePoint3Interpolator* pkClone = new 
        NiBSplinePoint3Interpolator;
    CopyMembers(pkClone, kCloning);
    return pkClone;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006E5130 XB1.2.1 0x8268E118 PC1.2 0x009810F0 PC1.1 0x00785090 PC1.0 0x00785350 XB1.0 ?.
void NiBSplinePoint3Interpolator::CopyMembers(NiBSplinePoint3Interpolator* pkDest, NiCloningProcess& kCloning)
{
    NiBSplineInterpolator::CopyMembers(pkDest, kCloning);

    pkDest->m_kPoint3Value = m_kPoint3Value;
    pkDest->m_kPoint3CPHandle = m_kPoint3CPHandle;

}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006E5160 XB1.2.1 0x8268E380 PC1.2 0x00981120 PC1.1 0x007850D0 PC1.0 0x00785390 XB1.0 ?.
NiObject* NiBSplinePoint3Interpolator::CreateObject()
{
    return new NiBSplinePoint3Interpolator;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006E5380 XB1.2.1 0x8268E518 PC1.2 0x00981360 PC1.1 0x007852D0 PC1.0 0x00785590 XB1.0 ?.
void NiBSplinePoint3Interpolator::LoadBinary(NiStream& kStream)
{
    NiBSplineInterpolator::LoadBinary(kStream);

    m_kPoint3Value.LoadBinary(kStream);
    NiStreamLoadBinary(kStream, m_kPoint3CPHandle);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006E53C0 XB1.2.1 0x8268E3F8 PC1.2 0x009813A0 PC1.1 0x00785310 PC1.0 0x007855D0 XB1.0 ?.
void NiBSplinePoint3Interpolator::SaveBinary(NiStream& kStream)
{
    NiBSplineInterpolator::SaveBinary(kStream);

    m_kPoint3Value.SaveBinary(kStream);
    NiStreamSaveBinary(kStream, m_kPoint3CPHandle);
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006E5340 XB1.2.1 0x8268E468 PC1.2 0x00981320 PC1.1 0x00785290 PC1.0 0x00785550 XB1.0 ?.
bool NiBSplinePoint3Interpolator::IsEqual(NiObject* pkObject)
{
    if (!NiBSplineInterpolator::IsEqual(pkObject))
    {
        return false;
    }

    NiBSplinePoint3Interpolator* pkDest = 
        (NiBSplinePoint3Interpolator*) pkObject;

    if (m_kPoint3Value != pkDest->m_kPoint3Value)
    {
        return false;
    }

    if (pkDest->m_kPoint3CPHandle != m_kPoint3CPHandle)
    {
        return false;
    }

    return true;
}

// Name src: EXE. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x006E5400 XB1.2.1 0x8268E588 PC1.2 0x009813E0 PC1.1 0x00785350 PC1.0 0x00785610 XB1.0 ?.
void NiBSplinePoint3Interpolator::GetViewerStrings(NiViewerStringsArray* pkStrings)
{
    NiBSplineInterpolator::GetViewerStrings(pkStrings);

    pkStrings->Add(NiGetViewerString(NiBSplinePoint3Interpolator::ms_RTTI
        .GetName()));

    // m_kPoint3Value->GetViewerString(pkStrings);
    
    pkStrings->Add(NiGetViewerString("m_kPoint3CPHandle",
        m_kPoint3CPHandle));
    
}

// Name & args & locals src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 F0x006E6710 XB1.2.1 ? PC1.2 F0x00981060 PC1.1 F0x00785420 PC1.0 F0x00786870 XB1.0 ?.
bool NiBSplinePoint3Interpolator::GetChannelPosed(UInt16 usChannel) const
{
    if (usChannel == 0)
        return GetControlPointCount(usChannel) <= 0;
    return false;
}

// Name & args src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x006E50D0 XB1.2.1 ? PC1.2 F0x00981090 PC1.1 0x00785030 PC1.0 0x007852F0 XB1.0 ?.
UInt32 NiBSplinePoint3Interpolator::GetDimension(UInt16 usChannel) const
{
    return usChannel == 0 ? 3 : 0;
}

// Name & args src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 F0x006E50D0 XB1.2.1 ? PC1.2 F0x00981090 PC1.1 F0x00785030 PC1.0 F0x007852F0 XB1.0 ?.
UInt32 NiBSplinePoint3Interpolator::GetDegree(UInt16 usChannel) const
{
    return usChannel == 0 ? 3 : 0;
}

// Name & args src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 F0x006E55C0 XB1.2.1 ? PC1.2 0x00981190 PC1.1 F0x00786720 PC1.0 F0x007869C0 XB1.0 ?.
bool NiBSplinePoint3Interpolator::RegisterStreamables(NiStream& kStream)
{
    return NiBSplineInterpolator::RegisterStreamables(kStream) ? true : false;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x006EB530 XB1.2.1 ? PC1.2 F0x008E6390 PC1.1 F0x00786710 PC1.0 F0x0075E970 XB1.0 ?.
void NiBSplinePoint3Interpolator::LinkObject(NiStream& kStream)
{
    NiBSplineInterpolator::LinkObject(kStream);
}

// FUNCTION PC1.2.1 F0x006ED1B0 XB1.2.1 ? PC1.2 F0x00987A40 PC1.1 F0x007DEF10 PC1.0 F0x007DEE70 XB1.0 ?.
NiBSplinePoint3Interpolator::~NiBSplinePoint3Interpolator()
{
}
