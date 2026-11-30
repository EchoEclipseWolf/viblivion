// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiMain/NiStringsExtraData.cpp).
#include "Gamebryo2.0/CORELIBS/NiMain/NiStream.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStringsExtraData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiViewerStrings.h"
#include "SDK/BSMemory/MemoryHeap.h"
#include <string.h>

// INIT PC1.2.1 0x00A0A5C0 XB1.2.1 ? PC1.2 0x00A06700 PC1.1 0x009EA7A0 PC1.0 0x009D9150 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B40188 XB1.2.1 0x82A85A2C PC1.2 0x00BA50D4 PC1.1 0x00B67180 PC1.0 0x00B4D4F8 XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(NiStringsExtraData, NiExtraData);

// Name & args src: Gamebryo 1.2.2.6. Locals src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 0x0073CC70 XB1.2.1 0x82638AD8 PC1.2 0x0090A920 PC1.1 0x007E3A00 PC1.0 0x007E38B0 XB1.0 ?.
void NiStringsExtraData::CopyMembers(NiStringsExtraData* pDest, NiCloningProcess& kCloning)
{
    NiExtraData::CopyMembers(pDest, kCloning);

    if (m_ppcValue && (m_uiSize > 0))
    {
        pDest->m_uiSize = m_uiSize;
        pDest->m_ppcValue = new char*[m_uiSize];
        for (UInt32 i = 0; i < m_uiSize; ++i)
        {
            if (m_ppcValue[i])
            {
                unsigned int uiLen = strlen(m_ppcValue[i]) + 1;
                pDest->m_ppcValue[i] = NiAlloc(char,uiLen);
                NiStrcpy(pDest->m_ppcValue[i], uiLen, m_ppcValue[i]);
            }
            else
            {
                pDest->m_ppcValue[i] = NULL;
            }
        }
    }
    else
    {
        pDest->m_ppcValue = NULL;
        pDest->m_uiSize = 0;
    }
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0073CEA0 XB1.2.1 0x82638CA8 PC1.2 0x0090AB50 PC1.1 0x007E3CA0 PC1.0 0x007E3B50 XB1.0 ?.
NiObject* NiStringsExtraData::CreateClone(NiCloningProcess& kCloning)
{
    NiStringsExtraData* pExtra = new NiStringsExtraData;
    CopyMembers(pExtra, kCloning);
    return pExtra;
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0073CF30 XB1.2.1 0x82638D98 PC1.2 0x0090ABE0 PC1.1 0x007E3D20 PC1.0 0x007E3BD0 XB1.0 ?.
void NiStringsExtraData::LoadBinary(NiStream& kStream)
{
    NiExtraData::LoadBinary(kStream);

    NiStreamLoadBinary(kStream, m_uiSize);

    if (m_uiSize > 0)
    {
        m_ppcValue = new char*[m_uiSize];
        for (unsigned int i=0; i < m_uiSize; i++)
        {
            m_ppcValue[i] = 0;
            kStream.LoadCString(m_ppcValue[i]);
        }
    }
    else
    {
        m_ppcValue = NULL;
    }
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0073CFD0 XB1.2.1 0x82638D10 PC1.2 0x0090AC80 PC1.1 0x007E3DB0 PC1.0 0x007E3C60 XB1.0 ?.
void NiStringsExtraData::SaveBinary(NiStream& kStream)
{
    NiExtraData::SaveBinary(kStream);

    NiStreamSaveBinary(kStream, m_uiSize);

    for (unsigned int i=0; i < m_uiSize; i++)
    {
        kStream.SaveCString(m_ppcValue[i]);
    }
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0073CDB0 XB1.2.1 0x82638958 PC1.2 0x0090AA60 PC1.1 0x007E3B70 PC1.0 0x007E3A20 XB1.0 ?.
bool NiStringsExtraData::IsEqual(NiObject* pObject)
{
    if (!pObject)
    {
        return false;
    }

    NiStringsExtraData* pExtra = (NiStringsExtraData*) pObject;

    if (m_uiSize != pExtra->m_uiSize)
    {
        return false;
    }

    if ((m_ppcValue && !pExtra->m_ppcValue)
     || (!m_ppcValue && pExtra->m_ppcValue))
    {
        return false;
    }

    if (m_ppcValue)
    {
        for (unsigned int i=0; i < m_uiSize; i++)
        {
            if ((m_ppcValue[i] && !pExtra->m_ppcValue[i])
             || (!m_ppcValue[i] && pExtra->m_ppcValue[i]))
            {
                return false;
            }

            if (m_ppcValue[i])
            {
                if (strcmp(m_ppcValue[i], pExtra->m_ppcValue[i]) != 0)
                {
                    return false;
                }
            }
        }
    }

    return true;
}

// Name src: EXE. Args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x0073D030 XB1.2.1 0x82638E68 PC1.2 0x0090ACE0 PC1.1 0x007E3E10 PC1.0 0x007E3CC0 XB1.0 ?.
void NiStringsExtraData::GetViewerStrings(NiViewerStringsArray* pStrings)
{
    NiExtraData::GetViewerStrings(pStrings);

    pStrings->Add(NiGetViewerString(NiStringsExtraData::ms_RTTI.GetName()));

    pStrings->Add(NiGetViewerString("m_uiSize", m_uiSize));

    for (unsigned int i=0; i < m_uiSize; i++)
    {
        pStrings->Add(NiGetViewerString("m_ppcValue[i]", m_ppcValue[i]));
    }
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x006FAEC0 XB1.2.1 ? PC1.2 F0x0090E1A0 PC1.1 F0x007DE810 PC1.0 F0x007E7370 XB1.0 ?.
void NiStringsExtraData::LinkObject(NiStream& kStream)
{
    NiExtraData::LinkObject(kStream);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x00716BC0 XB1.2.1 ? PC1.2 F0x008FB5E0 PC1.1 F0x007DE820 PC1.0 F0x00728DD0 XB1.0 ?.
bool NiStringsExtraData::RegisterStreamables(NiStream& kStream)
{
    return NiExtraData::RegisterStreamables(kStream);
}

// FUNCTION PC1.2.1 0x0073CE80 XB1.2.1 0x82638C58 PC1.2 0x0090AB30 PC1.1 0x007E3C30 PC1.0 0x007E3AE0 XB1.0 ?.

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0073CD30 XB1.2.1 0x82638BE8 PC1.2 0x0090A9E0 PC1.1 0x007E3AF0 PC1.0 0x007E39A0 XB1.0 ?.
NiObject* NiStringsExtraData::CreateObject()
{
    return new NiStringsExtraData;
}
