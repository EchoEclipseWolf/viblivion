// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiAnimation/NiTextKeyExtraData.cpp).
#include <assert.h>
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiAnimationPCH.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiTextKeyExtraData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStream.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiViewerStrings.h"
#include "Gamebryo2.0/CORELIBS/NiSystem/NiSystem.h"
#include "SDK/BSMemory/MemoryHeap.h"
#include <string.h>

// INIT PC1.2.1 0x00A044A0 XB1.2.1 ? PC1.2 0x00A11520 PC1.1 0x009E0120 PC1.0 0x009CEAF0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3DA08 XB1.2.1 0x82A86CB4 PC1.2 0x00BA87F0 PC1.1 0x00B64550 PC1.0 0x00B4A8D8 XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(NiTextKeyExtraData, NiExtraData);

// Keeping this definition here lets IsEqual retain key-array values across calls.
// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x006D73F0 XB1.2.1 ? PC1.2 0x00973A90 PC1.1 0x00777570 PC1.0 0x00777800 XB1.0 ?.
bool NiTextKey::operator!=(const NiTextKey& other)
{
    return m_fTime != other.m_fTime || strcmp(m_pText, other.m_pText) != 0;
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (NiIsExactKindOf -> NiTextKeyExtraData::IsExactKindOf; +&; +::ms_RTTI).
// FUNCTION PC1.2.1 0x006D75C0 XB1.2.1 0x8267ED00 PC1.2 0x00973C60 PC1.1 0x007776D0 PC1.0 0x00777960 XB1.0 ?.
void NiTextKeyExtraData::CopyMembers(NiTextKeyExtraData* pDest, NiCloningProcess& kCloning)
{
    NiExtraData::CopyMembers(pDest, kCloning);

    pDest->m_uiNumKeys = m_uiNumKeys;

    if ( m_uiNumKeys > 0 && NiTextKeyExtraData::IsExactKindOf(&NiTextKeyExtraData::ms_RTTI,this) )
    {
        pDest->m_pKeys = new NiTextKey[m_uiNumKeys];
        for (unsigned int uiI = 0; uiI < m_uiNumKeys; uiI++)
        {
            pDest->m_pKeys[uiI].SetTime(m_pKeys[uiI].GetTime());
            pDest->m_pKeys[uiI].SetText(m_pKeys[uiI].GetText());
        }
    }
    else
    {
        pDest->m_pKeys = 0;
    }
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006D76F0 XB1.2.1 0x8267EF28 PC1.2 0x00973D90 PC1.1 0x00777860 PC1.0 0x00777AF0 XB1.0 ?.
NiObject* NiTextKeyExtraData::CreateClone(NiCloningProcess& kCloning)
{
    NiTextKeyExtraData* pExtra = new NiTextKeyExtraData;
    CopyMembers(pExtra, kCloning);
    return pExtra;
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006D7780 XB1.2.1 0x8267EF90 PC1.2 0x00973E20 PC1.1 0x007778E0 PC1.0 0x00777B70 XB1.0 ?.
void NiTextKeyExtraData::LoadBinary(NiStream& stream)
{
    NiExtraData::LoadBinary(stream);

    unsigned int uiCount;
    NiStreamLoadBinary(stream, uiCount);
    if ( uiCount > 0 )
    {
        NiTextKey* pTextKeys = new NiTextKey[uiCount];
        assert(pTextKeys);

        for (unsigned int uiI = 0; uiI < uiCount; uiI++)
            pTextKeys[uiI].LoadBinary(stream);

        SetKeys(pTextKeys,uiCount);
    }
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x006FAEC0 XB1.2.1 ? PC1.2 F0x0090E1A0 PC1.1 F0x007DE810 PC1.0 F0x007E7370 XB1.0 ?.
void NiTextKeyExtraData::LinkObject(NiStream& stream)
{
    NiExtraData::LinkObject(stream);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x00716BC0 XB1.2.1 ? PC1.2 F0x008FB5E0 PC1.1 F0x007DE820 PC1.0 F0x00728DD0 XB1.0 ?.
bool NiTextKeyExtraData::RegisterStreamables(NiStream& stream)
{
    return NiExtraData::RegisterStreamables(stream);
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006D7890 XB1.2.1 0x8267EE28 PC1.2 0x00973F30 PC1.1 0x007779C0 PC1.0 0x00777C50 XB1.0 ?.
void NiTextKeyExtraData::SaveBinary(NiStream& stream)
{
    NiExtraData::SaveBinary(stream);

    NiStreamSaveBinary(stream,m_uiNumKeys);
    for (unsigned int uiI = 0; uiI < m_uiNumKeys; uiI++)
        m_pKeys[uiI].SaveBinary(stream);
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006D74D0 XB1.2.1 0x8267EC00 PC1.2 0x00973B70 PC1.1 0x00777660 PC1.0 0x007778F0 XB1.0 ?.
bool NiTextKeyExtraData::IsEqual(NiObject* pObject)
{
    if (!pObject)
        return false;

    NiTextKeyExtraData* pExtra = (NiTextKeyExtraData*) pObject;

    // Don't go through NiExtraData::IsEqual because memcmp assumes non-null
    //   pointers, and this class does not use those pointers
    if (!NiObject::IsEqual(pObject))
        return false;

    if ( m_uiNumKeys != pExtra->m_uiNumKeys )
        return false;

    for (unsigned int uiI = 0; uiI < m_uiNumKeys; uiI++)
    {
        if ( m_pKeys[uiI] != pExtra->m_pKeys[uiI] )
            return false;
    }

    return true;
}

// Name src: EXE. Args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x006D78F0 XB1.2.1 0x8267F090 PC1.2 0x00973F90 PC1.1 0x00777A20 PC1.0 0x00777CB0 XB1.0 ?.
void NiTextKeyExtraData::GetViewerStrings(NiViewerStringsArray* pStrings)
{
    NiExtraData::GetViewerStrings(pStrings);

    pStrings->Add(NiGetViewerString(NiTextKeyExtraData::ms_RTTI.GetName()));

    pStrings->Add(NiGetViewerString("m_uiNumKeys", m_uiNumKeys));

    for(unsigned int uiLoop = 0; uiLoop < m_uiNumKeys; uiLoop++)
    {
        // Create the intermediate strings
        char* pcTime = NiGetViewerString("Time", m_pKeys[uiLoop].GetTime());
        char* pcText = NiGetViewerString("Text", m_pKeys[uiLoop].GetText());

        unsigned int uiLen = strlen(pcTime) + strlen(pcText) + 4;
        char* pcTextString = NiAlloc(char, uiLen);
        NiSprintf(pcTextString, uiLen, "%s : %s", pcTime, pcText);

        pStrings->Add(NiGetViewerString("TextKey", pcTextString));

        // free the intermediate strings
        NiFree(pcTime);
        NiFree(pcText);
        NiFree(pcTextString);
    }

}

// FUNCTION PC1.2.1 0x006D76D0 XB1.2.1 0x8267F2D8 PC1.2 0x00973D70 PC1.1 0x007777D0 PC1.0 0x00777A60 XB1.0 ?.

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006D7450 XB1.2.1 0x8267EB90 PC1.2 0x00973AF0 PC1.1 0x007775E0 PC1.0 0x00777870 XB1.0 ?.
NiObject* NiTextKeyExtraData::CreateObject()
{
    return new NiTextKeyExtraData;
}
