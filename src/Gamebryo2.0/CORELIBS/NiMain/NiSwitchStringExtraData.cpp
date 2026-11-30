// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiMain/NiSwitchStringExtraData.cpp).
#include "Gamebryo2.0/CORELIBS/NiMain/NiStream.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSwitchStringExtraData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiViewerStrings.h"
#include "SDK/BSMemory/MemoryHeap.h"
#include <string.h>

// INIT PC1.2.1 0x00A0A5A0 XB1.2.1 ? PC1.2 0x00A066E0 PC1.1 0x009EA780 PC1.0 0x009D9130 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B40180 XB1.2.1 0x82A85A24 PC1.2 0x00BA50CC PC1.1 0x00B67178 PC1.0 0x00B4D4F0 XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(NiSwitchStringExtraData, NiExtraData);

// Name & args src: Gamebryo 1.2.2.6. Locals src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 0x0073C630 XB1.2.1 0x82638340 PC1.2 0x0090A2E0 PC1.1 0x007E33D0 PC1.0 0x007E3280 XB1.0 ?.
void NiSwitchStringExtraData::CopyMembers(NiSwitchStringExtraData* pDest, NiCloningProcess& kCloning)
{
    NiExtraData::CopyMembers(pDest, kCloning);

    if (m_ppcValue && (m_uiSize > 0))
    {
        pDest->m_uiSize = m_uiSize;
        if (m_iIndex > -1 && m_iIndex < (SInt32)m_uiSize)
            pDest->m_iIndex = m_iIndex;
        else
            pDest->m_iIndex = -1;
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
// FUNCTION PC1.2.1 0x0073C890 XB1.2.1 0x82638538 PC1.2 0x0090A540 PC1.1 0x007E3690 PC1.0 0x007E3540 XB1.0 ?.
NiObject* NiSwitchStringExtraData::CreateClone(NiCloningProcess& kCloning)
{
    NiSwitchStringExtraData* pExtra = new NiSwitchStringExtraData;
    CopyMembers(pExtra, kCloning);
    return pExtra;
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0073C930 XB1.2.1 0x826385A8 PC1.2 0x0090A5E0 PC1.1 0x007E3720 PC1.0 0x007E35D0 XB1.0 ?.
void NiSwitchStringExtraData::LoadBinary(NiStream& kStream)
{
    NiExtraData::LoadBinary(kStream);

    NiStreamLoadBinary(kStream, m_uiSize);

    if (m_uiSize > 0)
    {
        m_ppcValue = new char*[m_uiSize];
        for (unsigned int i=0; i < m_uiSize; i++)
        {
            kStream.LoadCString(m_ppcValue[i]);
        }
    }
    else
    {
        m_ppcValue = NULL;
    }

    NiStreamLoadBinary(kStream, m_iIndex);
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0073C9E0 XB1.2.1 0x82638688 PC1.2 0x0090A690 PC1.1 0x007E37C0 PC1.0 0x007E3670 XB1.0 ?.
void NiSwitchStringExtraData::SaveBinary(NiStream& kStream)
{
    NiExtraData::SaveBinary(kStream);

    NiStreamSaveBinary(kStream, m_uiSize);

    for (unsigned int i=0; i < m_uiSize; i++)
    {
        kStream.SaveCString(m_ppcValue[i]);
    }

    NiStreamSaveBinary(kStream, m_iIndex);
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0073C7A0 XB1.2.1 0x826381B0 PC1.2 0x0090A450 PC1.1 0x007E3550 PC1.0 0x007E3400 XB1.0 ?.
bool NiSwitchStringExtraData::IsEqual(NiObject* pObject)
{
    if (!pObject)
    {
        return false;
    }

    NiSwitchStringExtraData* pExtra = (NiSwitchStringExtraData*) pObject;

    if (m_uiSize != pExtra->m_uiSize)
    {
        return false;
    }

    if (m_iIndex != pExtra->m_iIndex)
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
// FUNCTION PC1.2.1 0x0073CA60 XB1.2.1 0x82638730 PC1.2 0x0090A710 PC1.1 0x007E3840 PC1.0 0x007E36F0 XB1.0 ?.
void NiSwitchStringExtraData::GetViewerStrings(NiViewerStringsArray* pStrings)
{
    NiExtraData::GetViewerStrings(pStrings);

    pStrings->Add(NiGetViewerString(
        NiSwitchStringExtraData::ms_RTTI.GetName()));

    pStrings->Add(NiGetViewerString("m_uiSize", m_uiSize));

    for (unsigned int i=0; i < m_uiSize; i++)
    {
        pStrings->Add(NiGetViewerString("m_ppcValue[i]", m_ppcValue[i]));
    }

    pStrings->Add(NiGetViewerString("m_iIndex", m_iIndex));
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x006FAEC0 XB1.2.1 ? PC1.2 F0x0090E1A0 PC1.1 F0x007DE810 PC1.0 F0x007E7370 XB1.0 ?.
void NiSwitchStringExtraData::LinkObject(NiStream& kStream)
{
    NiExtraData::LinkObject(kStream);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x00716BC0 XB1.2.1 ? PC1.2 F0x008FB5E0 PC1.1 F0x007DE820 PC1.0 F0x00728DD0 XB1.0 ?.
bool NiSwitchStringExtraData::RegisterStreamables(NiStream& kStream)
{
    return NiExtraData::RegisterStreamables(kStream);
}

// FUNCTION PC1.2.1 0x0073C870 XB1.2.1 0x826384E8 PC1.2 0x0090A520 PC1.1 0x007E3620 PC1.0 0x007E34D0 XB1.0 ?.

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0073C710 XB1.2.1 0x82638470 PC1.2 0x0090A3C0 PC1.1 0x007E34D0 PC1.0 0x007E3380 XB1.0 ?.
NiObject* NiSwitchStringExtraData::CreateObject()
{
    return new NiSwitchStringExtraData;
}
