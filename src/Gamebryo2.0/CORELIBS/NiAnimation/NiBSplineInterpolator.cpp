// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiAnimation/NiBSplineInterpolator.cpp).
#include <assert.h>
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiAnimationPCH.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiBSplineBasisData.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiBSplineData.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiBSplineInterpolator.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCloningProcess.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStream.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiViewerStrings.h"

// INIT PC1.2.1 0x00A095E0 XB1.2.1 ? PC1.2 0x00A15EE0 PC1.1 0x009EA520 PC1.0 0x009D8ED0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3EF9C XB1.2.1 0x82A87048 PC1.2 0x00BA9B9C PC1.1 0x00B67074 PC1.0 0x00B4D3EC XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(NiBSplineInterpolator, NiInterpolator);

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x0069D990 XB1.2.1 ? PC1.2 F0x004D9B30 PC1.1 F0x0055F310 PC1.0 F0x006E2710 XB1.0 ?.
bool NiBSplineInterpolator::UsesCompressedControlPoints() const { return false; }

// Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006ED140 XB1.2.1 0x82696310 PC1.2 0x009879D0 PC1.1 0x007DEEA0 PC1.0 0x007DEE00 XB1.0 ?.
NiBSplineInterpolator::NiBSplineInterpolator(NiBSplineData* pkData, NiBSplineBasisData* pkBasisData) :  m_fStartTime(NI_INFINITY),
    m_fEndTime(-NI_INFINITY), m_spData(pkData), m_spBasisData(pkBasisData)
{
}

// Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006ED1B0 XB1.2.1 0x826963C8 PC1.2 0x00987A40 PC1.1 0x007DEF10 PC1.0 0x007DEE70 XB1.0 ?.
NiBSplineInterpolator::~NiBSplineInterpolator()
{
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006ED090 XB1.2.1 0x82695FD8 PC1.2 0x00987910 PC1.1 0x007DEDD0 PC1.0 0x007DED50 XB1.0 ?.
void NiBSplineInterpolator::GetActiveTimeRange(float& fBeginTime, float& fEndTime) const
{
    if (fBeginTime == NI_INFINITY && fEndTime == -NI_INFINITY)
    {
        fBeginTime = 0.0f;
        fEndTime = 0.0f;
    }
    else
    {
        fBeginTime = m_fStartTime;
        fEndTime = m_fEndTime;
    }
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006ED0E0 XB1.2.1 0x82696028 PC1.2 0x00987970 PC1.1 0x007DEE30 PC1.0 0x007DEDA0 XB1.0 ?.
UInt32 NiBSplineInterpolator::GetAllocatedSize(UInt16 usChannel) const
{
    assert(usChannel < GetChannelCount());
    if (UsesCompressedControlPoints())
    {
        return GetControlPointCount(usChannel) * GetDimension(usChannel) * 
            sizeof(short);
    }
    else
    {
        return GetControlPointCount(usChannel) * GetDimension(usChannel) * 
            sizeof(float);
    }
}

// Name & args src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x006ED260 XB1.2.1 0x826960D0 PC1.2 0x00987AF0 PC1.1 0x007DEFB0 PC1.0 0x007DEF10 XB1.0 ?.
UInt32 NiBSplineInterpolator::GetControlPointCount(UInt16 usChannel) const
{
    if(usChannel >= GetChannelCount())
        return 0;
    if (m_spData == 0 || NiBSplineData::INVALID_HANDLE == GetControlHandle(usChannel))
        return 0;
    return m_spBasisData->GetDegree3Basis().m_iQuantity;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006ED2B0 XB1.2.1 0x826964A8 PC1.2 0x00987B40 PC1.1 0x007DF000 PC1.0 0x007DEF60 XB1.0 ?.
void NiBSplineInterpolator::CopyMembers(NiBSplineInterpolator* pkDest, NiCloningProcess& kCloning)
{
    NiInterpolator::CopyMembers(pkDest, kCloning);
    pkDest->m_fEndTime = m_fEndTime;
    pkDest->m_fStartTime = m_fStartTime;    
    pkDest->m_spData = m_spData;

    // Because the basis data caches values, it should not be shared
    // across objects. There is a chance that the two new scene graphs
    // could be updated in separate threads. Therefore, the basis data
    // should be cloned, but only once per scene graph clone operation.
    if (m_spBasisData)
    {
        pkDest->m_spBasisData = (NiBSplineBasisData*)m_spBasisData->
            CreateSharedClone(kCloning);
    }
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006ED420 XB1.2.1 0x82696508 PC1.2 0x00987C90 PC1.1 0x007DF1A0 PC1.0 0x007DF100 XB1.0 ?.
void NiBSplineInterpolator::LoadBinary(NiStream& kStream)
{
    NiInterpolator::LoadBinary(kStream);
    NiStreamLoadBinary(kStream, m_fStartTime);
    NiStreamLoadBinary(kStream, m_fEndTime);
    m_spData = (NiBSplineData*) kStream.ResolveLinkID();
    m_spBasisData = (NiBSplineBasisData*) kStream.ResolveLinkID();
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006ED330 XB1.2.1 0x82696170 PC1.2 0x00987BC0 PC1.1 0x007DF0B0 PC1.0 0x007DF010 XB1.0 ?.
bool NiBSplineInterpolator::RegisterStreamables(NiStream& kStream)
{
    if (!NiInterpolator::RegisterStreamables(kStream))
        return false;

    if (m_spData)
        m_spData->RegisterStreamables(kStream);

    if (m_spBasisData)
        m_spBasisData->RegisterStreamables(kStream);

    return true;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006ED500 XB1.2.1 0x826965A0 PC1.2 0x00987D70 PC1.1 0x007DF280 PC1.0 0x007DF1E0 XB1.0 ?.
void NiBSplineInterpolator::SaveBinary(NiStream& kStream)
{
    NiInterpolator::SaveBinary(kStream);
    NiStreamSaveBinary(kStream, m_fStartTime);
    NiStreamSaveBinary(kStream, m_fEndTime);
    kStream.SaveLinkID(m_spData);
    kStream.SaveLinkID(m_spBasisData);
}

// Name & args src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 F0x0047CFC0 XB1.2.1 ? PC1.2 0x00987960 PC1.1 0x007DEE20 PC1.0 F0x00772FD0 XB1.0 ?.
NiInterpolator* NiBSplineInterpolator::GetSequenceInterpolator(float fStartTime, float fEndTime)
{
    return 0;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x006EC2D0 XB1.2.1 ? PC1.2 F0x00986AF0 PC1.1 0x007DEE90 PC1.0 F0x007E51D0 XB1.0 ?.
void NiBSplineInterpolator::LinkObject(NiStream& kStream)
{
    NiInterpolator::LinkObject(kStream);
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006ED370 XB1.2.1 0x82696200 PC1.2 0x00987C00 PC1.1 0x007DF0F0 PC1.0 0x007DF050 XB1.0 ?.
bool NiBSplineInterpolator::IsEqual(NiObject* pkOther)
{
    if (!NiInterpolator::IsEqual(pkOther))
        return false;

    const NiBSplineInterpolator* pkOtherInterp = (const NiBSplineInterpolator*)
        pkOther;
    if (m_fStartTime == pkOtherInterp->m_fStartTime &&
        m_fEndTime == pkOtherInterp->m_fEndTime)
    {
        return true;
    }
    
    if ((m_spData && !pkOtherInterp->m_spData) ||
        (!m_spData && pkOtherInterp->m_spData) ||
        (m_spData && !m_spData->IsEqual(pkOtherInterp->m_spData)))
    {
        return false;
    }

    if ((m_spBasisData && !pkOtherInterp->m_spBasisData) ||
        (!m_spBasisData && pkOtherInterp->m_spBasisData) ||
        (m_spBasisData && 
        !m_spBasisData->IsEqual(pkOtherInterp->m_spBasisData)))
    {
        return false;
    }

    return false;
}

// Name src: EXE. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x006ED580 XB1.2.1 0x82696640 PC1.2 0x00987DF0 PC1.1 0x007DF2F0 PC1.0 0x007DF250 XB1.0 ?.
void NiBSplineInterpolator::GetViewerStrings(NiViewerStringsArray* pkStrings)
{
    NiInterpolator::GetViewerStrings(pkStrings);

    pkStrings->Add(NiGetViewerString(
        NiBSplineInterpolator::ms_RTTI.GetName()));
    pkStrings->Add(NiGetViewerString("m_fStartTime",
        m_fStartTime));
    pkStrings->Add(NiGetViewerString("m_fEndTime",
        m_fEndTime));
    
    if (m_spData)
        m_spData->GetViewerStrings(pkStrings);

    if (m_spBasisData)
        m_spBasisData->GetViewerStrings(pkStrings);
}
