// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiMain/NiShadeProperty.cpp).
#include <assert.h>
#include "Gamebryo2.0/CORELIBS/NiMain/NiShadeProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStream.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiViewerStrings.h"

// INIT PC1.2.1 0x00A0A650 XB1.2.1 ? PC1.2 0x00A06330 PC1.1 0x009E9BF0 PC1.0 0x009D85A0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B401B0 XB1.2.1 0x82A859C4 PC1.2 0x00BA4E8C PC1.1 0x00B66E80 PC1.0 0x00B4D1F8 XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(NiShadeProperty, NiProperty);

// INIT PC1.2.1 0x00A0A670 XB1.2.1 ? PC1.2 0x00A06350 PC1.1 0x009E9C10 PC1.0 0x009D85C0 XB1.0 ?.
// DEST PC1.2.1 0x00A26BF0 XB1.2.1 ? PC1.2 0x00A27430 PC1.1 0x009FAA30 PC1.0 0x009E93C0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B401AC XB1.2.1 ? PC1.2 0x00BA4E88 PC1.1 0x00B66E88 PC1.0 0x00B4D200 XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiPointer<NiShadeProperty> NiShadeProperty::ms_spDefault;


// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0073DAB0 XB1.2.1 0x82632AA0 PC1.2 0x008FE6B0 PC1.1 0x007DD7B0 PC1.0 0x007DD740 XB1.0 ?.
NiObject* NiShadeProperty::CreateClone(NiCloningProcess& kCloning)
{
    NiShadeProperty* pDest = new NiShadeProperty;
    CopyMembers(pDest, kCloning);
    return pDest;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0073DB40 XB1.2.1 0x82632B10 PC1.2 0x008FE740 PC1.1 0x007DD840 PC1.0 0x007DD7D0 XB1.0 ?.
NiObject* NiShadeProperty::CreateObject()
{
    return new NiShadeProperty;
}

// Name src: EXE. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x0073DCA0 XB1.2.1 0x82632C80 PC1.2 0x008FE900 PC1.1 0x007DD9F0 PC1.0 0x007DD9C0 XB1.0 ?.
void NiShadeProperty::GetViewerStrings(NiViewerStringsArray* pkStrings)
{
    NiProperty::GetViewerStrings(pkStrings);

    pkStrings->Add(NiGetViewerString(NiShadeProperty::ms_RTTI.GetName()));

    pkStrings->Add(NiGetViewerString("m_bSmooth",GetSmooth()));
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0073DA70 XB1.2.1 0x82632A40 PC1.2 0x008FE680 PC1.1 0x007DD770 PC1.0 0x007DD700 XB1.0 ?.
void NiShadeProperty::CopyMembers(NiShadeProperty* pDest, NiCloningProcess& kCloning)
{
    NiProperty::CopyMembers(pDest, kCloning);
    pDest->m_uFlags = m_uFlags;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0073DBB0 XB1.2.1 0x82632B80 PC1.2 0x008FE7B0 PC1.1 0x007DD8A0 PC1.0 0x007DD830 XB1.0 ?.
void NiShadeProperty::_SDMInit()
{
    ms_spDefault = new NiShadeProperty;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0073DC60 XB1.2.1 ? PC1.2 0x008FE860 PC1.1 0x007DD950 PC1.0 0x007DD8E0 XB1.0 ?.
void NiShadeProperty::_SDMShutdown()
{
    assert(ms_spDefault->GetRefCount() == 1);
    ms_spDefault = NULL;
}

// Name & args src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 F0x007414A0 XB1.2.1 ? PC1.2 0x008FE8A0 PC1.1 0x007DD990 PC1.0 F0x007DD920 XB1.0 ?.
void NiShadeProperty::LoadBinary(NiStream& kStream)
{
    NiProperty::LoadBinary(kStream);
    if (kStream.GetFileVersion() < 0x0A000102)
        m_uFlags = kStream.GetLastNiPropertyFlags() & SMOOTH_MASK;
    else
        NiStreamLoadBinary(kStream, m_uFlags);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x00741500 XB1.2.1 ? PC1.2 F0x0090D690 PC1.1 F0x006FC5E0 PC1.0 F0x007DD980 XB1.0 ?.
void NiShadeProperty::SaveBinary(NiStream& kStream)
{
    NiProperty::SaveBinary(kStream);
    NiStreamSaveBinary(kStream, m_uFlags);
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x00706900 XB1.2.1 ? PC1.2 F0x0090D540 PC1.1 F0x007E4380 PC1.0 F0x007E6A10 XB1.0 ?.
bool NiShadeProperty::IsEqual(NiObject* pkObject)
{
    if (!NiProperty::IsEqual(pkObject))
        return false;

    NiShadeProperty* pkShade = (NiShadeProperty*) pkObject;

    if (GetSmooth() != pkShade->GetSmooth())
        return false;

    return true;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x00741340 XB1.2.1 ? PC1.2 0x008FE6A0 PC1.1 F0x007E4360 PC1.0 F0x006FFFB0 XB1.0 ?.
void NiShadeProperty::LinkObject(NiStream& kStream)
{
    NiProperty::LinkObject(kStream);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x00709780 XB1.2.1 ? PC1.2 F0x0090AE10 PC1.1 F0x007E4370 PC1.0 F0x006FFFC0 XB1.0 ?.
bool NiShadeProperty::RegisterStreamables(NiStream& kStream)
{
    return NiProperty::RegisterStreamables(kStream);
}

