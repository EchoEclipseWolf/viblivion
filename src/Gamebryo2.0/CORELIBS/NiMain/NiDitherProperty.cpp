// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiMain/NiDitherProperty.cpp).
#include "Gamebryo2.0/CORELIBS/NiMain/NiDitherProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStream.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiViewerStrings.h"

// INIT PC1.2.1 0x00A0A7A0 XB1.2.1 ? PC1.2 0x00A06830 PC1.1 0x009EA900 PC1.0 0x009D92B0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B40200 XB1.2.1 0x82A85A8C PC1.2 0x00BA5120 PC1.1 0x00B671D8 PC1.0 0x00B4D550 XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(NiDitherProperty, NiProperty);

// INIT PC1.2.1 0x00A0A7C0 XB1.2.1 ? PC1.2 0x00A06850 PC1.1 0x009EA920 PC1.0 0x009D92D0 XB1.0 ?.
// DEST PC1.2.1 0x00A26C80 XB1.2.1 ? PC1.2 0x00A27500 PC1.1 0x009FAB20 PC1.0 0x009E94B0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B40208 XB1.2.1 ? PC1.2 0x00BA5128 PC1.1 0x00B671E0 PC1.0 0x00B4D558 XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiPointer<NiDitherProperty> NiDitherProperty::ms_spDefault;


// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00741390 XB1.2.1 0x8263C8A0 PC1.2 0x0090D580 PC1.1 0x007E6BF0 PC1.0 0x007E6A50 XB1.0 ?.
NiObject* NiDitherProperty::CreateClone(NiCloningProcess& kCloning)
{
    NiDitherProperty* pkDest = new NiDitherProperty;
    CopyMembers(pkDest, kCloning);
    return pkDest;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00741420 XB1.2.1 ? PC1.2 0x0090D610 PC1.1 0x007E6C80 PC1.0 0x007E6AE0 XB1.0 ?.
NiObject* NiDitherProperty::CreateObject()
{
    return new NiDitherProperty;
}

// Name src: EXE. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x00741540 XB1.2.1 0x8263C980 PC1.2 0x0090D6D0 PC1.1 0x007E6CF0 PC1.0 0x007E6B50 XB1.0 ?.
void NiDitherProperty::GetViewerStrings(NiViewerStringsArray* pkStrings)
{
    NiProperty::GetViewerStrings(pkStrings);

    pkStrings->Add(NiGetViewerString(NiDitherProperty::ms_RTTI.GetName()));

    pkStrings->Add(NiGetViewerString("m_bDither", GetDithering()));
}

// Name & args src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x007414A0 XB1.2.1 0x82632BF8 PC1.2 F0x008FE8A0 PC1.1 F0x007DD990 PC1.0 0x007DD920 XB1.0 ?.
void NiDitherProperty::LoadBinary(NiStream& kStream)
{
    NiProperty::LoadBinary(kStream);
    if (kStream.GetFileVersion() < 0x0A000102)
        m_uFlags = kStream.GetLastNiPropertyFlags() & DITHER_MASK;
    else
        NiStreamLoadBinary(kStream, m_uFlags);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00741500 XB1.2.1 0x825F4A08 PC1.2 0x0090D690 PC1.1 F0x006FC5E0 PC1.0 0x007DD980 XB1.0 ?.
void NiDitherProperty::SaveBinary(NiStream& kStream)
{
    NiProperty::SaveBinary(kStream);
    NiStreamSaveBinary(kStream, m_uFlags);
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00706900 XB1.2.1 0x825F4850 PC1.2 0x0090D540 PC1.1 0x007E4380 PC1.0 0x007E6A10 XB1.0 ?.
bool NiDitherProperty::IsEqual(NiObject* pkObject)
{
    if (!NiProperty::IsEqual(pkObject))
        return false;

    NiDitherProperty* pkDither = (NiDitherProperty*) pkObject;

    if (GetDithering() != pkDither->GetDithering())
        return false;

    return true;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00741340 XB1.2.1 0x8263C830 PC1.2 F0x008FE6A0 PC1.1 0x007E4360 PC1.0 0x006FFFB0 XB1.0 ?.
void NiDitherProperty::LinkObject(NiStream& kStream)
{
    NiProperty::LinkObject(kStream);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x00709780 XB1.2.1 0x82639430 PC1.2 0x0090AE10 PC1.1 0x007E4370 PC1.0 0x006FFFC0 XB1.0 ?.
bool NiDitherProperty::RegisterStreamables(NiStream& kStream)
{
    return NiProperty::RegisterStreamables(kStream);
}
