// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiMain/NiWireframeProperty.cpp).
#include <assert.h>
#include "Gamebryo2.0/CORELIBS/NiMain/NiStream.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiViewerStrings.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiWireframeProperty.h"

// INIT PC1.2.1 0x00A09B30 XB1.2.1 ? PC1.2 0x00A05B40 PC1.1 0x009DB960 PC1.0 0x009CA310 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3F988 XB1.2.1 0x82A850A0 PC1.2 0x00BA4888 PC1.1 0x00B61F34 PC1.0 0x00B482B0 XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(NiWireframeProperty, NiProperty);

// INIT PC1.2.1 0x00A09B50 XB1.2.1 ? PC1.2 0x00A05B60 PC1.1 0x009DB980 PC1.0 0x009CA330 XB1.0 ?.
// DEST PC1.2.1 0x00A269E0 XB1.2.1 ? PC1.2 0x00A27260 PC1.1 0x009FA5A0 PC1.0 0x009E8F30 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3F984 XB1.2.1 ? PC1.2 0x00BA4884 PC1.1 0x00B61F30 PC1.0 0x00B482AC XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiPointer<NiWireframeProperty> NiWireframeProperty::ms_spDefault;


// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00706930 XB1.2.1 0x825F48B0 PC1.2 0x008D1FA0 PC1.1 0x006FC3F0 PC1.0 0x006FC5E0 XB1.0 ?.
NiObject* NiWireframeProperty::CreateClone(NiCloningProcess& kCloning)
{
    NiWireframeProperty* pkDest = new NiWireframeProperty;
    CopyMembers(pkDest, kCloning);
    return pkDest;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x007069C0 XB1.2.1 0x825F4920 PC1.2 0x008D2030 PC1.1 0x006FC480 PC1.0 0x006FC670 XB1.0 ?.
NiObject* NiWireframeProperty::CreateObject()
{
    return new NiWireframeProperty;
}

// Name & args src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 F0x007414A0 XB1.2.1 ? PC1.2 F0x008FE8A0 PC1.1 F0x007DD990 PC1.0 F0x007DD920 XB1.0 ?.
void NiWireframeProperty::LoadBinary(NiStream& kStream)
{
    NiProperty::LoadBinary(kStream);
    if (kStream.GetFileVersion() < 0x0A000102)
        m_uFlags = kStream.GetLastNiPropertyFlags() & WIREFRAME_MASK;
    else
        NiStreamLoadBinary(kStream, m_uFlags);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x00741500 XB1.2.1 ? PC1.2 F0x0090D690 PC1.1 0x006FC5E0 PC1.0 F0x007DD980 XB1.0 ?.
void NiWireframeProperty::SaveBinary(NiStream& kStream)
{
    NiProperty::SaveBinary(kStream);
    NiStreamSaveBinary(kStream, m_uFlags);
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x00706900 XB1.2.1 ? PC1.2 F0x0090D540 PC1.1 F0x007E4380 PC1.0 F0x007E6A10 XB1.0 ?.
bool NiWireframeProperty::IsEqual(NiObject* pkObject)
{
    if (!NiProperty::IsEqual(pkObject))
        return false;

    NiWireframeProperty* pkWire = (NiWireframeProperty*) pkObject;

    if (GetWireframe() != pkWire->GetWireframe())
        return false;

    return true;
}

// Name src: EXE. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x00706B30 XB1.2.1 0x825F4A68 PC1.2 0x008D21A0 PC1.1 0x006FC620 PC1.0 0x006FC7D0 XB1.0 ?.
void NiWireframeProperty::GetViewerStrings(NiViewerStringsArray* pkStrings)
{
    NiProperty::GetViewerStrings(pkStrings);

    pkStrings->Add(NiGetViewerString(NiWireframeProperty::ms_RTTI.GetName()));

    pkStrings->Add(NiGetViewerString("m_bWireframe", GetWireframe() ));
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00706A40 XB1.2.1 0x825F4990 PC1.2 0x008D20B0 PC1.1 0x006FC4F0 PC1.0 0x006FC6E0 XB1.0 ?.
void NiWireframeProperty::_SDMInit()
{
    ms_spDefault = new NiWireframeProperty;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00706AF0 XB1.2.1 ? PC1.2 0x008D2160 PC1.1 0x006FC5A0 PC1.0 0x006FC790 XB1.0 ?.
void NiWireframeProperty::_SDMShutdown()
{
    assert(ms_spDefault->GetRefCount() == 1);
    ms_spDefault = NULL;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x00741340 XB1.2.1 ? PC1.2 F0x008FE6A0 PC1.1 F0x007E4360 PC1.0 F0x006FFFB0 XB1.0 ?.
void NiWireframeProperty::LinkObject(NiStream& kStream)
{
    NiProperty::LinkObject(kStream);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x00709780 XB1.2.1 ? PC1.2 F0x0090AE10 PC1.1 F0x007E4370 PC1.0 F0x006FFFC0 XB1.0 ?.
bool NiWireframeProperty::RegisterStreamables(NiStream& kStream)
{
    return NiProperty::RegisterStreamables(kStream);
}
