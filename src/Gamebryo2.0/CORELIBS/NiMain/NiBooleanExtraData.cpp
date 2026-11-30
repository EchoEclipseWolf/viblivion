// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiMain/NiBooleanExtraData.cpp).
#include "Gamebryo2.0/CORELIBS/NiMain/NiBooleanExtraData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStream.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiViewerStrings.h"

// INIT PC1.2.1 0x00A0A7F0 XB1.2.1 ? PC1.2 0x00A068A0 PC1.1 0x009EA950 PC1.0 0x009D9300 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B40214 XB1.2.1 0x82A85AA8 PC1.2 0x00BA513C PC1.1 0x00B671EC PC1.0 0x00B4D564 XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(NiBooleanExtraData, NiExtraData);

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00741DD0 XB1.2.1 0x8263D648 PC1.2 0x0090E200 PC1.1 0x007E7530 PC1.0 0x007E73D0 XB1.0 ?.
NiObject* NiBooleanExtraData::CreateClone(NiCloningProcess& kCloning)
{
    NiBooleanExtraData* pExtra = new NiBooleanExtraData;
    CopyMembers(pExtra, kCloning);
    return pExtra;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void NiBooleanExtraData::CopyMembers(NiBooleanExtraData* dest,
    NiCloningProcess& cloning)
{
    NiExtraData::CopyMembers(dest, cloning);
    dest->m_bValue = m_bValue;
    
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00741E60 XB1.2.1 0x8263D788 PC1.2 0x0090E290 PC1.1 0x007E75B0 PC1.0 0x007E7450 XB1.0 ?.
void NiBooleanExtraData::LoadBinary(NiStream& kStream)
{
    NiExtraData::LoadBinary(kStream);
    NiBool bValue;
    NiStreamLoadBinary(kStream, bValue);
    m_bValue = bValue ? true : false;
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00741EB0 XB1.2.1 0x8263D800 PC1.2 0x0090E2E0 PC1.1 0x007E7600 PC1.0 0x007E74A0 XB1.0 ?.
void NiBooleanExtraData::SaveBinary(NiStream& kStream)
{
    NiExtraData::SaveBinary(kStream);
    NiBool bValue = m_bValue;
    NiStreamSaveBinary(kStream, bValue);
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00741D80 XB1.2.1 ? PC1.2 0x0090E1B0 PC1.1 0x007E74E0 PC1.0 0x007E7380 XB1.0 ?.
bool NiBooleanExtraData::IsEqual(NiObject* pObject)
{
    if ( !pObject )
        return false;

    NiBooleanExtraData* pExtra = (NiBooleanExtraData*) pObject;

    if (m_bValue != pExtra->m_bValue)
    {
        return false;
    }

    return true;
}

// Name src: EXE. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x00741F00 XB1.2.1 0x8263D868 PC1.2 0x0090E330 PC1.1 0x007E7640 PC1.0 0x007E74E0 XB1.0 ?.
void NiBooleanExtraData::GetViewerStrings(NiViewerStringsArray* pStrings)
{
    NiExtraData::GetViewerStrings(pStrings);

    pStrings->Add(NiGetViewerString(NiBooleanExtraData::ms_RTTI.GetName()));

    pStrings->Add(NiGetViewerString("m_bValue", m_bValue));
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x006FAEC0 XB1.2.1 ? PC1.2 0x0090E1A0 PC1.1 F0x007DE810 PC1.0 0x007E7370 XB1.0 ?.
void NiBooleanExtraData::LinkObject(NiStream& kStream)
{
    NiExtraData::LinkObject(kStream);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x00716BC0 XB1.2.1 ? PC1.2 F0x008FB5E0 PC1.1 F0x007DE820 PC1.0 F0x00728DD0 XB1.0 ?.
bool NiBooleanExtraData::RegisterStreamables(NiStream& kStream)
{
    return NiExtraData::RegisterStreamables(kStream);
}

// FUNCTION PC1.2.1 0x00741DA0 XB1.2.1 0x8263D728 PC1.2 0x0090E1D0 PC1.1 0x007E7500 PC1.0 0x007E73A0 XB1.0 ?.

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00741D00 XB1.2.1 0x8263D6B8 PC1.2 0x0090E120 PC1.1 0x007E7470 PC1.0 0x007E7300 XB1.0 ?.
NiObject* NiBooleanExtraData::CreateObject()
{
    return new NiBooleanExtraData;
}
