// File src: OR PDB (W:/Altar/Oblivion/Sources/BSShared/BSStream.cpp).
#include "BSShared/BSBound.h"
#include "BSShared/BSFurnitureMarker.h"
#include "BSShared/BSParentVelocityModifier.h"
#include "BSShared/BSPSysArrayEmitter.h"
#include "BSShared/BSReference.h"
#include "BSShared/BSStream.h"
#include "BSShared/BSWindModifier.h"
#include "BSShared/BSXFlags.h"
#include "BSShared/NiBSBoneLODController.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiObjectNET.h"
#include "Gamebryo2.0/CORELIBS/NiSystem/NiSearchPath.h"
#include <intrin.h>
#include <string.h>
#include "TESShared/FileIO/BSFile.h"

// Name src: Gamebryo 1.2.2.6. Args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x006F99F0 XB1.2.1 0x825A43E8 PC1.2 0x007B2680 PC1.1 0x00705F90 PC1.0 0x00706220 XB1.0 ?.
bool BSStream::Save(const char* apFileName)
{
    NiFile* pfile = NiFile::GetFile(apFileName, NiFile::WRITE_ONLY, 0x2800);
    bool bres = false;
    if (pfile)
    {
        bres = NiStream::Save(static_cast<NiBinaryStream*>(pfile));
        delete pfile;
    }
    return bres;
}

// Name src: Gamebryo 1.2.2.6. Locals src: OR PDB.
// FUNCTION PC1.2.1 0x006F9B20 XB1.2.1 0x825A47D0 PC1.2 0x007B27B0 PC1.1 0x007060C0 PC1.0 0x00706350 XB1.0 ?.
bool BSStream::LoadStream()
{
    if (pObjectRefMap)
    {

    if (!LoadHeader())
        return false;

    m_uiLoad = m_uiLink = m_uiPostLink = 0;
    RemoveAllObjects();

    const bool bNew = GetFileVersion() >= GetVersionFromString("5.0.0.1");
    if (bNew && !LoadRTTI())
        return false;
    if (GetFileVersion() >= GetVersionFromString("5.0.0.6"))
        LoadObjectGroups();

    const UInt32 uiObjects = m_kObjects.GetAllocatedSize();
    for (; m_uiLoad < uiObjects; ++m_uiLoad)
    {
        if (m_eBackgroundLoadStatus == CANCELLING)
            return false;
        if (bNew)
            m_kObjects.GetAt(m_uiLoad)->LoadBinary(*this);
        else if (!LoadObject())
            return false;
    }

    LoadTopLevelObjects();
    for (; m_uiLink < uiObjects; ++m_uiLink)
    {
        if (m_eBackgroundLoadStatus == CANCELLING)
            return false;
        NiObject* pObject = m_kObjects.GetAt(m_uiLink);
        NiObjectNET* pn = 0;
        if (pObject)
            pn = pObject->IsKindOf(&NiObjectNET::ms_RTTI) ? static_cast<NiObjectNET*>(pObject) : 0;
        if (!(pn && GetObjectReference(pn->GetName())))
            pObject->LinkObject(*this);
    }

    for (; m_uiPostLink < uiObjects; ++m_uiPostLink)
    {
        if (m_eBackgroundLoadStatus == CANCELLING)
            return false;
        NiObject* pObject = m_kObjects.GetAt(m_uiPostLink);
        NiObjectNET* pn = 0;
        if (pObject)
            pn = pObject->IsKindOf(&NiObjectNET::ms_RTTI) ? static_cast<NiObjectNET*>(pObject) : 0;
        if (!(pn && GetObjectReference(pn->GetName())))
            pObject->PostLinkObject(*this);
    }

    SetSelectiveUpdateFlagsForOldVersions();
    FreeLoadData();
    return true;
    }
    return NiStream::LoadStream();
}

// Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
// FUNCTION PC1.2.1 0x006F9E90 XB1.2.1 0x825A4DE0 PC1.2 0x007B2B20 PC1.1 0x007066F0 PC1.0 0x007068E0 XB1.0 ?.
bool BSStream::RegisterSaveObject(NiObject* apObject)
{
    if (pObjectRefMap)
    {
        NiObject* obj2 = apObject;
        {
            unsigned int uiLinkID;
            if (m_kRegisterMap.GetAt(apObject, uiLinkID))
                return false;
        }
        NiPointer<BSReference> spref;
        NiObjectNET* pn = (NiObjectNET*)NiObject::DynamicCast(&NiObjectNET::ms_RTTI, apObject);
        if (pn && GetObjectReference(pn->GetName()))
        {
            spref = new BSReference(pn->GetName());
            obj2 = spref;
        }
        else
        {
            spNodeReferences->AddParentRef(*this, apObject);
        }
        m_kRegisterMap.SetAt(apObject, m_kObjects.GetSize());
        m_kObjects.Add(obj2);
        return true;
    }
    return NiStream::RegisterSaveObject(apObject);
}

// Name src: Gamebryo 1.2.2.6. Locals src: OR PDB.
// FUNCTION PC1.2.1 0x006F9D90 XB1.2.1 0x825A4AA0 PC1.2 0x007B2A20 PC1.1 0x00706330 PC1.0 0x007065C0 XB1.0 ?.
bool BSStream::SaveStream()
{
    if (pObjectRefMap)
    {
        spNodeReferences = new BSNodeReferences;
        InsertObject(this->spNodeReferences);
    }
    bool bres = NiStream::SaveStream();
    spNodeReferences = static_cast<BSNodeReferences*>(0);
    return bres;
}

// Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
// FUNCTION PC1.2.1 0x006F9A30 XB1.2.1 0x825A4468 PC1.2 0x007B26C0 PC1.1 0x00705FD0 PC1.0 0x00706260 XB1.0 ?.
void BSStream::SetTexture(char* pcURL, NiTexture* pkTexture)
{
    NiStream::SetTexture(pcURL, pkTexture);
}

#if OBLIVION_VERSION >= OBLIVION_1_2_0214
// Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
// FUNCTION PC1.2.1 0x006F9980 XB1.2.1 0x825A4548 PC1.2 0x007B2610 PC1.1 - PC1.0 - XB1.0 -.
bool BSStream::Load(const char* apFileName, NiFile* apFile)
{
    NiFile* stream = apFile;
    if (!stream)
        stream = NiFile::GetFile(apFileName, NiFile::READ_ONLY, 0x2800);
    bool bres = false;
    if (stream)
    {
        NiStrcpy(m_acFileName, sizeof(m_acFileName), apFileName);
        NiStandardizeFilePath(m_acFileName);
        m_pkSearchPath->SetReferencePath(m_acFileName);
        bres = NiStream::Load(stream);
        delete stream;
    }
    return bres;
}
#else
// Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x00705F00 PC1.0 0x00706190 XB1.0 ?.
bool BSStream::Load(const char* apFileName)
{
    NiFile* pFile = NiFile::GetFile(apFileName, NiFile::READ_ONLY, 0x2800);
    bool bres = false;
    if (pFile)
    {
        NiStrcpy(m_acFileName, sizeof(m_acFileName), apFileName);
        NiStandardizeFilePath(m_acFileName);
        m_pkSearchPath->SetReferencePath(m_acFileName);
        bres = NiStream::Load(pFile);
        delete pFile;
    }
    return bres;
}
#endif

// FUNCTION PC1.2.1 0x004364C0 XB1.2.1 0x82159E78 PC1.2 0x00436250 PC1.1 0x00432B00 PC1.0 0x00432BB0 XB1.0 ?.

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x006F9E60 XB1.2.1 0x825A45E8 PC1.2 0x007B2AF0 PC1.1 0x00706420 PC1.0 0x007066B0 XB1.0 ?.
void BSStream::FreeAllObjects()
{
    RemoveAllObjects();
    m_kLinkIDs.RemoveAll();
    m_kLinkIDBlocks.RemoveAll();
    m_uiLinkIndex = 0;
    m_uiLinkBlockIndex = 0;
    FreeLoadData();
}

// Name & args & locals src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 F0x008BCA30 XB1.2.1 ? PC1.2 F0x00714DF0 PC1.1 0x00706450 PC1.0 0x007066E0 XB1.0 ?.
void NiTLargeArray<NiPointer<NiObject> >::SetSize(UInt32 uiMaxSize)
{
    typedef NiPointer<NiObject> T;
    if (uiMaxSize == m_uiMaxSize)
        return;

    // If the number of slots gets smaller, the elements in the unwanted
    // slots must be zeroed in case class T has side effects that must occur.
    UInt32 i;
    if (uiMaxSize < m_uiSize)
    {
        for (i = uiMaxSize; i < m_uiSize; i++)
        {
            if (m_pBase[i] != T(0))
            {
                m_pBase[i] = T(0);
                m_uiESize--;
            }
        }
        m_uiSize = uiMaxSize;
    }

    T* pSaveBase = m_pBase;
    m_uiMaxSize = uiMaxSize;
    if (uiMaxSize > 0)
    {
        m_pBase = new T[m_uiMaxSize];
        for (i = 0; i < m_uiSize; i++)
            m_pBase[i] = pSaveBase[i];
        for (i = m_uiSize; i < m_uiMaxSize; i++)
            m_pBase[i] = T(0);
    }
    else
    {
        m_pBase = 0;
    }

    delete[] pSaveBase;
}

// Name & locals src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 F0x008BCC50 XB1.2.1 ? PC1.2 F0x00715010 PC1.1 ? PC1.0 ? XB1.0 ?.
void NiTLargeArray<NiPointer<NiObject> >::RemoveAll()
{
    for (UInt32 i = 0; i < m_uiSize; ++i)
        m_pBase[i] = NiPointer<NiObject>(0);
    m_uiSize = 0;
    m_uiESize = 0;
}



// Name src: OR PDB.
// FUNCTION PC1.2.1 0x006F98F0 XB1.2.1 0x825A4318 PC1.2 0x007B2580 PC1.1 0x00705E70 PC1.0 0x00706100 XB1.0 ?.
void BSStream::InitLoaders()
{
    NiStream::RegisterLoader("BSReference", BSReference::CreateObject);
    NiStream::RegisterLoader("BSNodeReferences", BSNodeReferences::CreateObject);
    NiStream::RegisterLoader("NiBSBoneLODController", NiBSBoneLODController::CreateObject);
    NiStream::RegisterLoader("BSBound", BSBound::CreateObject);
    NiStream::RegisterLoader("BSXFlags", BSXFlags::CreateObject);
    NiStream::RegisterLoader("BSWindModifier", BSWindModifier::CreateObject);
    NiStream::RegisterLoader("BSParentVelocityModifier", BSParentVelocityModifier::CreateObject);
    NiStream::RegisterLoader("BSFurnitureMarker", BSFurnitureMarker::CreateObject);
    NiStream::RegisterLoader("BSPSysArrayEmitter", BSPSysArrayEmitter::CreateObject);
}


// Args src: FNV PDB.
// FUNCTION PC1.2.1 0x006F9800 XB1.2.1 0x825A4470 PC1.2 0x007B2490 PC1.1 0x00705D80 PC1.0 0x00706010 XB1.0 ?.
BSReference::BSReference(const char* apName)
    : pName(0)
{
    SetName(apName);
}

// FUNCTION PC1.2.1 0x006F9870 XB1.2.1 ? PC1.2 0x007B2500 PC1.1 0x00705E10 PC1.0 0x007060A0 XB1.0 ?.
BSReference::~BSReference()
{
    SetName(0);
}

// FUNCTION PC1.2.1 0x006F98D0 XB1.2.1 0x825A44E0 PC1.2 0x007B2560 PC1.1 0x0070E030 PC1.0 0x00706080 XB1.0 ?.

// FUNCTION PC1.2.1 0x006F9A40 XB1.2.1 0x825A4670 PC1.2 0x007B26D0 PC1.1 0x00705FE0 PC1.0 0x00706270 XB1.0 ?.
BSNodeReferences::BSNodeReferences()
    : RefNodeA(0, 1)
{
}

// FUNCTION PC1.2.1 0x006F9AB0 XB1.2.1 0x825A46E8 PC1.2 0x007B2740 PC1.1 0x00706070 PC1.0 0x00706300 XB1.0 ?.
BSNodeReferences::~BSNodeReferences()
{
    RefNodeA.RemoveAll();
}

// FUNCTION PC1.2.1 0x006F9B00 XB1.2.1 0x825A4780 PC1.2 0x007B2790 PC1.1 0x0070E050 PC1.0 0x007062E0 XB1.0 ?.
