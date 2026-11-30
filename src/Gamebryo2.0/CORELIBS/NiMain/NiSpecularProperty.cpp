// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiMain/NiSpecularProperty.cpp).
#include "Gamebryo2.0/CORELIBS/NiMain/NiSpecularProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStream.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiViewerStrings.h"

// INIT PC1.2.1 0x00A0A600 XB1.2.1 ? PC1.2 0x00A06720 PC1.1 0x009EA7E0 PC1.0 0x009D9190 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B40198 XB1.2.1 0x82A85A3C PC1.2 0x00BA50DC PC1.1 0x00B67190 PC1.0 0x00B4D508 XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(NiSpecularProperty, NiProperty);

// INIT PC1.2.1 0x00A0A620 XB1.2.1 ? PC1.2 0x00A06740 PC1.1 0x009EA800 PC1.0 0x009D91B0 XB1.0 ?.
// DEST PC1.2.1 0x00A26BC0 XB1.2.1 ? PC1.2 0x00A274D0 PC1.1 0x009FAAC0 PC1.0 0x009E9450 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B401A0 XB1.2.1 ? PC1.2 0x00BA50E4 PC1.1 0x00B67198 PC1.0 0x00B4D510 XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiPointer<NiSpecularProperty> NiSpecularProperty::ms_spDefault;


// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0073D5E0 XB1.2.1 0x82639450 PC1.2 0x0090AE40 PC1.1 0x007E43C0 PC1.0 0x007E4230 XB1.0 ?.
NiObject* NiSpecularProperty::CreateClone(NiCloningProcess& kCloning)
{
    NiSpecularProperty* pkDest = new NiSpecularProperty;
    CopyMembers(pkDest, kCloning);
    return pkDest;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0073D670 XB1.2.1 0x826394C0 PC1.2 0x0090AED0 PC1.1 0x007E4450 PC1.0 0x007E42C0 XB1.0 ?.
NiObject* NiSpecularProperty::CreateObject()
{
    return new NiSpecularProperty;
}

// Name src: EXE. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x0073D6F0 XB1.2.1 0x82639530 PC1.2 0x0090AF50 PC1.1 0x007E44C0 PC1.0 0x007E4330 XB1.0 ?.
void NiSpecularProperty::GetViewerStrings(NiViewerStringsArray* pkStrings)
{
    NiProperty::GetViewerStrings(pkStrings);

    pkStrings->Add(NiGetViewerString(NiSpecularProperty::ms_RTTI.GetName()));

    pkStrings->Add(NiGetViewerString("m_bSpec", GetSpecular()));
}

// Name & args src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 F0x007414A0 XB1.2.1 ? PC1.2 F0x008FE8A0 PC1.1 F0x007DD990 PC1.0 F0x007DD920 XB1.0 ?.
void NiSpecularProperty::LoadBinary(NiStream& kStream)
{
    NiProperty::LoadBinary(kStream);
    if (kStream.GetFileVersion() < 0x0A000102)
        m_uFlags = kStream.GetLastNiPropertyFlags() & SPECULAR_MASK;
    else
        NiStreamLoadBinary(kStream, m_uFlags);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x00741500 XB1.2.1 ? PC1.2 F0x0090D690 PC1.1 F0x006FC5E0 PC1.0 F0x007DD980 XB1.0 ?.
void NiSpecularProperty::SaveBinary(NiStream& kStream)
{
    NiProperty::SaveBinary(kStream);
    NiStreamSaveBinary(kStream, m_uFlags);
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x00706900 XB1.2.1 ? PC1.2 F0x0090D540 PC1.1 F0x007E4380 PC1.0 F0x007E6A10 XB1.0 ?.
bool NiSpecularProperty::IsEqual(NiObject* pkObject)
{
    if (!NiProperty::IsEqual(pkObject))
        return false;

    NiSpecularProperty* pkSpecular = (NiSpecularProperty*) pkObject;

    if (GetSpecular() != pkSpecular->GetSpecular())
        return false;

    return true;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x00741340 XB1.2.1 ? PC1.2 F0x008FE6A0 PC1.1 F0x007E4360 PC1.0 F0x006FFFB0 XB1.0 ?.
void NiSpecularProperty::LinkObject(NiStream& kStream)
{
    NiProperty::LinkObject(kStream);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x00709780 XB1.2.1 ? PC1.2 F0x0090AE10 PC1.1 F0x007E4370 PC1.0 F0x006FFFC0 XB1.0 ?.
bool NiSpecularProperty::RegisterStreamables(NiStream& kStream)
{
    return NiProperty::RegisterStreamables(kStream);
}
