// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiMain/NiColorExtraData.cpp).
#include "Gamebryo2.0/CORELIBS/NiMain/NiColor.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiColorExtraData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStream.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiViewerStrings.h"

// INIT PC1.2.1 0x00A0A320 XB1.2.1 ? PC1.2 0x00A06860 PC1.1 0x009EA3A0 PC1.0 0x009D8D50 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3FF98 XB1.2.1 0x82A85A98 PC1.2 0x00BA512C PC1.1 0x00B6706C PC1.0 0x00B4D3E4 XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(NiColorExtraData, NiExtraData);

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00730540 XB1.2.1 ? PC1.2 0x0090D780 PC1.1 0x007DEAB0 PC1.0 0x007DEA30 XB1.0 ?.
void NiColorExtraData::SetValue(NiColorA kColorA)
{
    m_kColorA = kColorA;
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x007306B0 XB1.2.1 0x8263CB38 PC1.2 0x0090D8F0 PC1.1 0x007DEC50 PC1.0 0x007DEBD0 XB1.0 ?.
NiObject* NiColorExtraData::CreateClone(NiCloningProcess& kCloning)
{
    NiColorExtraData* pExtra = new NiColorExtraData;
    CopyMembers(pExtra, kCloning);
    return pExtra;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void NiColorExtraData::CopyMembers(NiColorExtraData* dest,
    NiCloningProcess& cloning)
{
    NiExtraData::CopyMembers(dest, cloning);
    dest->m_kColorA = m_kColorA;
    
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x007305F0 XB1.2.1 0x8263CBF8 PC1.2 0x0090D830 PC1.1 0x007DEB80 PC1.0 0x007DEB00 XB1.0 ?.
void NiColorExtraData::LoadBinary(NiStream& kStream)
{
    NiExtraData::LoadBinary(kStream);

    if (kStream.GetFileVersion() < NiStream::GetVersion(5, 0, 0, 14))
    {
        NiColor kTmpColor;
        kTmpColor.LoadBinary(kStream);

        m_kColorA.r = kTmpColor.r;
        m_kColorA.g = kTmpColor.g;
        m_kColorA.b = kTmpColor.b;
        m_kColorA.a = 1.0f;
    }
    else
    {
        m_kColorA.LoadBinary(kStream);
    }
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00730660 XB1.2.1 0x8263CA60 PC1.2 0x0090D8A0 PC1.1 0x007DEC00 PC1.0 0x007DEB80 XB1.0 ?.
void NiColorExtraData::SaveBinary(NiStream& kStream)
{
    NiExtraData::SaveBinary(kStream);
    m_kColorA.SaveBinary(kStream);
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00730780 XB1.2.1 ? PC1.2 0x0090D9C0 PC1.1 0x007DED10 PC1.0 0x007DEC90 XB1.0 ?.
bool NiColorExtraData::IsEqual(NiObject* pObject)
{
    if (!pObject)
    {
        return false;
    }

    NiColorExtraData* pExtra = (NiColorExtraData*) pObject;

    if (m_kColorA != pExtra->m_kColorA)
    {
        return false;
    }

    return true;
}

// Name src: EXE. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x007307B0 XB1.2.1 0x8263CD68 PC1.2 0x0090D9F0 PC1.1 0x007DED40 PC1.0 0x007DECC0 XB1.0 ?.
void NiColorExtraData::GetViewerStrings(NiViewerStringsArray* pStrings)
{
    NiExtraData::GetViewerStrings(pStrings);

    pStrings->Add(NiGetViewerString(NiColorExtraData::ms_RTTI.GetName()));
    pStrings->Add(m_kColorA.GetViewerString("Color = "));
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x006FAEC0 XB1.2.1 ? PC1.2 F0x0090E1A0 PC1.1 F0x007DE810 PC1.0 F0x007E7370 XB1.0 ?.
void NiColorExtraData::LinkObject(NiStream& kStream)
{
    NiExtraData::LinkObject(kStream);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x00716BC0 XB1.2.1 ? PC1.2 F0x008FB5E0 PC1.1 F0x007DE820 PC1.0 F0x00728DD0 XB1.0 ?.
bool NiColorExtraData::RegisterStreamables(NiStream& kStream)
{
    return NiExtraData::RegisterStreamables(kStream);
}

// FUNCTION PC1.2.1 0x00730680 XB1.2.1 0x8263CC98 PC1.2 0x0090D8C0 PC1.1 0x007DEC20 PC1.0 0x007DEBA0 XB1.0 ?.

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00730560 XB1.2.1 0x8263CBB0 PC1.2 0x0090D7A0 PC1.1 0x007DEAE0 PC1.0 0x007DEA60 XB1.0 ?.
NiObject* NiColorExtraData::CreateObject()
{
    return new NiColorExtraData;
}
