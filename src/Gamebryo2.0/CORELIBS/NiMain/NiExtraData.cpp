// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiMain/NiExtraData.cpp).
#include <assert.h>
#include "Gamebryo2.0/CORELIBS/NiMain/NiBinaryExtraData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiExtraData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStream.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiViewerStrings.h"
#include "SDK/BSMemory/MemoryHeap.h"
#include <string.h>

// INIT PC1.2.1 0x00A09FC0 XB1.2.1 ? PC1.2 0x00A05FD0 PC1.1 0x009DD660 PC1.0 0x009CC010 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3FD44 XB1.2.1 0x82A85574 PC1.2 0x00BA4C44 PC1.1 0x00B63014 PC1.0 0x00B49394 XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(NiExtraData, NiObject);

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00452A60 XB1.2.1 0x82629EA0 PC1.2 0x0053AEB0 PC1.1 F0x0077DFD0 PC1.0 F0x007FF190 XB1.0 ?.
const char* NiExtraData::GetName() const
{
    return m_pcName;
}

// Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00721410 XB1.2.1 0x82617528 PC1.2 0x008ECD10 PC1.1 0x0073F4A0 PC1.0 0x0073F610 XB1.0 ?.
NiExtraData::~NiExtraData()
{
    delete[] m_pcName;
    m_pcName = NULL;
}

// Name & args src: Gamebryo 1.2.2.6. Locals src: OR PDB.
// FUNCTION PC1.2.1 0x00721440 XB1.2.1 0x826177F8 PC1.2 0x008ECD40 PC1.1 0x0073F4D0 PC1.0 0x0073F640 XB1.0 ?.
void NiExtraData::SetName(const char* pcName)
{
    if (m_pcName)
    {
        delete[] m_pcName;
        m_pcName = NULL;
    }
    if (pcName && pcName[0])
    {
        size_t uiLen = strlen(pcName) + 1;
        m_pcName = (char*)operator new(uiLen);
        NiStrcpy(m_pcName, uiLen, pcName);
    }
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x00733830 XB1.2.1 ? PC1.2 F0x004B20C0 PC1.1 F0x007B7140 PC1.0 F0x007B7090 XB1.0 ?.
void NiExtraData::ClearName()
{
    m_pcName = NULL;
}

// Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00721350 XB1.2.1 0x826174E0 PC1.2 0x008ECC50 PC1.1 0x0073F3F0 PC1.0 0x0073F560 XB1.0 ?.
NiExtraData::NiExtraData()
{
    m_pcName = NULL;
}

// Args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00721370 XB1.2.1 0x82617750 PC1.2 0x008ECC70 PC1.1 0x0073F410 PC1.0 0x0073F580 XB1.0 ?.
NiExtraData::NiExtraData(const char* pcName)
{
    assert(pcName && (strlen(pcName) > 0));
    // Retail does not zero m_pcName here when name is null or empty.
    if (pcName && (strlen(pcName) > 0))
    {
        size_t uiLen = strlen(pcName) + 1;
        m_pcName = (char*)operator new(uiLen);
        NiStrcpy(m_pcName, uiLen, pcName);
    }
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x007214A0 XB1.2.1 0x82617880 PC1.2 0x008ECDB0 PC1.1 0x0073F530 PC1.0 0x0073F6A0 XB1.0 ?.
void NiExtraData::CopyMembers(NiExtraData* pDest, NiCloningProcess& kCloning)
{
    NiObject::CopyMembers(pDest, kCloning);

    pDest->SetName(m_pcName);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x007214D0 XB1.2.1 ? PC1.2 0x008ECDE0 PC1.1 0x0073F560 PC1.0 0x0073F6D0 XB1.0 ?.
NiObject* NiExtraData::CreateObject()
{
    return new NiExtraData;
}

// Name & args src: Gamebryo 1.2.2.6. Locals src: OR PDB.
// FUNCTION PC1.2.1 0x00721610 XB1.2.1 0x82617910 PC1.2 0x008ECF40 PC1.1 0x0073F680 PC1.0 0x0073F810 XB1.0 ?.
void NiExtraData::LoadBinary(NiStream& kStream)
{
    NiObject::LoadBinary(kStream);
    if (kStream.GetFileVersion() < 0x0500000B)
    {
        kStream.ReadLinkID();
        UInt32 uiSize;
        NiStreamLoadBinary(kStream, uiSize);
        if (uiSize > 0 && IsExactKindOf(&ms_RTTI, this))
        {
            char* pcChunk = new char[uiSize];
            NiStreamLoadBinary(kStream, pcChunk, uiSize);
            NiBinaryExtraData* pkBinaryExtraData = new NiBinaryExtraData(uiSize, pcChunk);
            if (pkBinaryExtraData)
                kStream.ChangeObject(pkBinaryExtraData);
        }
    }
    else
        kStream.LoadCString(m_pcName);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00721550 XB1.2.1 0x826178C8 PC1.2 0x008ECE60 PC1.1 0x0073F5D0 PC1.0 0x0073F740 XB1.0 ?.
void NiExtraData::LinkObject(NiStream& kStream)
{
    if (kStream.GetFileVersion() < NiStream::GetVersion(5, 0, 0, 11))
    {
        //m_spNext = (NiExtraData*) kStream.GetObjectFromLinkID();
        m_pcName = (char*)(kStream.GetObjectFromLinkID());
    }
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00731E60 XB1.2.1 0x826175E8 PC1.2 F0x008FAA10 PC1.1 0x007728D0 PC1.0 0x00772B50 XB1.0 ?.
bool NiExtraData::RegisterStreamables(NiStream& kStream)
{
    if ( !NiObject::RegisterStreamables(kStream) )
        return false;

    //if ( m_spNext )
        //m_spNext->RegisterStreamables(kStream);

    return true;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006FE000 XB1.2.1 0x82617618 PC1.2 0x008ECE80 PC1.1 F0x0079F6F0 PC1.0 0x0073F760 XB1.0 ?.
void NiExtraData::SaveBinary(NiStream& kStream)
{
    NiObject::SaveBinary(kStream);
    
    //kStream.SaveLinkID(m_spNext);
    
    //NiStreamSaveBinary(kStream,m_uiSize);
    //if ( m_uiSize > 0 && NiExtraData::IsExactKindOf(&NiExtraData::ms_RTTI,this) )
        //NiStreamSaveBinary(kStream,m_pChunk,m_uiSize);

    kStream.SaveCString(m_pcName); // new member data, as of 5.0.0.11
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00721570 XB1.2.1 0x82617660 PC1.2 0x008ECEA0 PC1.1 0x0073F5F0 PC1.0 0x0073F780 XB1.0 ?.
bool NiExtraData::IsEqual(NiObject* pObject)
{
    if (!NiObject::IsEqual(pObject))
    {
        return false;
    }

    // assert:  pVoid is NiExtraData-derived
    NiExtraData* pkExtra = (NiExtraData*) pObject;

    if (strcmp(m_pcName, pkExtra->m_pcName) != 0)
    {
        return false;
    }

    return true;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x00977C50 XB1.2.1 ? PC1.2 F0x004B20C0 PC1.1 F0x004A0610 PC1.0 F0x00775F20 XB1.0 ?.
bool NiExtraData::IsStreamable() const
{
    return true;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x00977C50 XB1.2.1 ? PC1.2 F0x004B20C0 PC1.1 F0x004A0610 PC1.0 F0x00775F20 XB1.0 ?.
bool NiExtraData::IsCloneable() const
{
    return true;
}

// Name src: EXE. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x00721730 XB1.2.1 0x82617A38 PC1.2 0x008ED060 PC1.1 0x0073F7B0 PC1.0 0x0073F940 XB1.0 ?.
void NiExtraData::GetViewerStrings(NiViewerStringsArray* pkStrings)
{
    pkStrings->Add(NiGetViewerString(NiExtraData::ms_RTTI.GetName()));

    pkStrings->Add(NiGetViewerString("m_pcName", GetName()));
}
// FUNCTION PC1.2.1 0x007215D0 XB1.2.1 ? PC1.2 0x008ECF00 PC1.1 0x0073F660 PC1.0 0x0073F7F0 XB1.0 ?.
