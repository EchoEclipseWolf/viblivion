// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiMain/NiStringExtraData.cpp).
#include "Gamebryo2.0/CORELIBS/NiMain/NiStream.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStringExtraData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiViewerStrings.h"
#include <string.h>

// INIT PC1.2.1 0x00A09DF0 XB1.2.1 ? PC1.2 0x00A05E00 PC1.1 0x009DCC70 PC1.0 0x009CB620 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3FCC0 XB1.2.1 0x82A854F4 PC1.2 0x00BA4BC0 PC1.1 0x00B62824 PC1.0 0x00B48BBC XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(NiStringExtraData, NiExtraData);

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x00716AC0 XB1.2.1 0x8260AB38 PC1.2 0x008E2440 PC1.1 0x00729CB0 PC1.0 0x00729EF0 XB1.0 ?.
void NiStringExtraData::CopyMembers(NiStringExtraData* dest, NiCloningProcess& kCloning)
{
    NiExtraData::CopyMembers(dest, kCloning);
    if (m_pString)
    {
        size_t length = strlen(m_pString) + 1;
        dest->m_pString = (char*)operator new(length);
        NiStrcpy(dest->m_pString, length, m_pString);
    }
    else
        dest->m_pString = 0;
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00716C90 XB1.2.1 0x8260AC90 PC1.2 0x008E2600 PC1.1 0x00729EA0 PC1.0 0x0072A0E0 XB1.0 ?.
NiObject* NiStringExtraData::CreateClone(NiCloningProcess& kCloning)
{
    NiStringExtraData* pExtra = new NiStringExtraData;
    CopyMembers(pExtra, kCloning);
    return pExtra;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00716BA0 XB1.2.1 0x8260AA18 PC1.2 0x008E2520 PC1.1 0x00729DA0 PC1.0 0x00729FE0 XB1.0 ?.
void NiStringExtraData::LoadBinary(NiStream& stream)
{
    NiExtraData::LoadBinary(stream);
    stream.LoadCString(m_pString);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00716BD0 XB1.2.1 0x8260AA60 PC1.2 0x008E2540 PC1.1 0x00729DC0 PC1.0 0x0072A000 XB1.0 ?.
void NiStringExtraData::SaveBinary(NiStream& stream)
{
    NiExtraData::SaveBinary(stream);
    stream.SaveCString(m_pString);
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00716BF0 XB1.2.1 ? PC1.2 0x008E2560 PC1.1 0x00729DE0 PC1.0 0x0072A020 XB1.0 ?.
bool NiStringExtraData::IsEqual(NiObject* pObject)
{
    if ( !pObject )
        return false;

    NiStringExtraData* pExtra = (NiStringExtraData*) pObject;

    if ( (m_pString && !pExtra->m_pString)
    ||   (!m_pString && pExtra->m_pString) )
    {
        return false;
    }

    if ( m_pString )
    {
        if ( strcmp(m_pString,pExtra->m_pString) != 0 )
            return false;
    }

    return true;
}

// Name src: EXE. Args src: OR PDB. Body src: Gamebryo 2.3.0.1 ("m_kString" -> "m_pString"; m_kString -> m_pString).
// FUNCTION PC1.2.1 0x00716D20 XB1.2.1 0x8260ACF8 PC1.2 0x008E2690 PC1.1 0x00729F20 PC1.0 0x0072A160 XB1.0 ?.
void NiStringExtraData::GetViewerStrings(NiViewerStringsArray* pStrings)
{
    NiExtraData::GetViewerStrings(pStrings);

    pStrings->Add(NiGetViewerString(NiStringExtraData::ms_RTTI.GetName()));

    pStrings->Add(NiGetViewerString("m_pString", (const char*) m_pString));
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x006FAEC0 XB1.2.1 ? PC1.2 F0x0090E1A0 PC1.1 F0x007DE810 PC1.0 F0x007E7370 XB1.0 ?.
void NiStringExtraData::LinkObject(NiStream& stream)
{
    NiExtraData::LinkObject(stream);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00716BC0 XB1.2.1 ? PC1.2 F0x008FB5E0 PC1.1 F0x007DE820 PC1.0 F0x00728DD0 XB1.0 ?.
bool NiStringExtraData::RegisterStreamables(NiStream& stream)
{
    return NiExtraData::RegisterStreamables(stream);
}

// FUNCTION PC1.2.1 0x00716C50 XB1.2.1 0x8260AC20 PC1.2 0x008E25C0 PC1.1 0x00729E50 PC1.0 0x0072A090 XB1.0 ?.

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00716B20 XB1.2.1 0x8260ABB0 PC1.2 0x008E24A0 PC1.1 0x00729D30 PC1.0 0x00729F70 XB1.0 ?.
NiObject* NiStringExtraData::CreateObject()
{
    return new NiStringExtraData;
}
