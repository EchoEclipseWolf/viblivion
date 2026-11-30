// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/TESModelList.cpp).
#include "BSShared/BSArchive.h"
#include "BSShared/BSAssert.h"
#include <malloc.h>
#include "TESShared/MessageHandler.h"
#include "SDK/BSMemory/MemoryHeap.h"
#include <string.h>
#include "TESShared/Havok/XBlendSettings.h"
#include "TESShared/Settings/XRegSetting.h"
#include "TESShared/Settings/XINISetting.h"
#include "TESShared/Settings/Setting.h"
#include "TESShared/TESFile.h"
#include "TESShared/TESForm.h"
#include "TESShared/TESModelList.h"


extern SettingT<INISettingCollection> bWarnOnMissingFileEntry;

// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
BSSimpleList<const char*>* TESModelList::GetNIFFiles()
{
    return &nifFilenames;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x0060D0A0 XB1.2.1 ? PC1.2 F0x009569D0 PC1.1 F0x005287E0 PC1.0 F0x00463110 XB1.0 ?.
void TESModelList::InitializeDataComponent()
{
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0046DF80 XB1.2.1 0x821965D0 PC1.2 0x0046DE70 PC1.1 F0x00462350 PC1.0 F0x00462390 XB1.0 ?.
void TESModelList::ClearDataComponent()
{
    while (!nifFilenames.IsEmpty())
    {
        const char* pnifFilename = this->nifFilenames.m_item;
        nifFilenames.RemoveHead();
        delete pnifFilename;
    }
#if OBLIVION_VERSION >= OBLIVION_1_2_0214  // NIFT texture lists are new in 1.2
    TextureListArray.ClearData();
#endif
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0046DCA0 XB1.2.1 0x82196968 PC1.2 0x0046DB90 PC1.1 0x00467560 PC1.0 0x004675E0 XB1.0 ?.
bool TESModelList::CompareComponent(BaseFormComponent* apCompareFC)
{
    TESModelList* pcompare = dynamic_cast<TESModelList*>(apCompareFC);
    if (!pcompare)
        return true;
    BSSimpleList<const char*>* pnifFileList = &nifFilenames;
    BSSimpleList<const char*>* pnifFileListCompare = &pcompare->nifFilenames;
    while (pnifFileList && pnifFileListCompare)
    {
        const char* pnifFilename = pnifFileList->m_item;
        const char* pnifFilenameCompare = pnifFileListCompare->m_item;
        if (pnifFilename || pnifFilenameCompare)
        {
            if (!pnifFilename || !pnifFilenameCompare || _stricmp(pnifFilename, pnifFilenameCompare))
                return true;
        }
        pnifFileList = pnifFileList->m_pkNext;
        pnifFileListCompare = pnifFileListCompare->m_pkNext;
    }
    return (pnifFileList || pnifFileListCompare) ? true : false;
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x0046DD20 XB1.2.1 ? PC1.2 0x0046DC10 PC1.1 0x004675E0 PC1.0 0x00467660 XB1.0 ?.
bool TESModelList::IsNIFFileInList(const char* apFilename)
{
    if (!nifFilenames.IsEmpty() && apFilename)
    {
        BSSimpleList<const char*>* pnifFileList = &this->nifFilenames;
        while (pnifFileList)
        {
            if (pnifFileList->m_item && !_stricmp(pnifFileList->m_item, apFilename))
                return true;
            pnifFileList = pnifFileList->m_pkNext;
        }
    }
    return false;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0046DD70 XB1.2.1 0x82196A30 PC1.2 0x0046DC60 PC1.1 0x00467630 PC1.0 0x004676B0 XB1.0 ?.
void TESModelList::AddNIFFile(const char* apFilename)
{
    if (IsNIFFileInList(apFilename))
        return;
    char* pnifFilename = new char[strlen(apFilename) + 1];
    strcpy(pnifFilename, apFilename);
    nifFilenames.Append(pnifFilename);
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0046DDC0 XB1.2.1 0x821968C8 PC1.2 0x0046DCB0 PC1.1 0x00467700 PC1.0 0x00467780 XB1.0 ?.
void TESModelList::CopyComponent(BaseFormComponent* apCopyFC)
{
    TESModelList* pcopy = dynamic_cast<TESModelList*>(apCopyFC);
    if (pcopy)
    {
        ClearDataComponent();
        BSSimpleList<const char*>* pnifFileList = &pcopy->nifFilenames;
        while (pnifFileList)
        {
            const char* pnifFilename = pnifFileList->m_item;
            if (pnifFilename)
                AddNIFFile(pnifFilename);
            pnifFileList = pnifFileList->m_pkNext;
        }
    }
}

#if OBLIVION_VERSION >= OBLIVION_1_2_0214  // NIFT texture lists are new in 1.2
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0046DE10 XB1.2.1 0x82196B30 PC1.2 0x0046DD00 PC1.1 - PC1.0 - XB1.0 -.
void TESTextureListArray::ClearData()
{
    if (pTextureLists)
    {
        for (UInt32 i = 0; i < iTextureListCount; i++)
        {
            TESTextureList* entry = this->pTextureLists[i];
            if (entry)
                delete entry;
        }
        delete pTextureLists;
        pTextureLists = 0;
    }
    this->iTextureListCount = 0;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0046DE60 XB1.2.1 0x82196BD8 PC1.2 0x0046DD50 PC1.1 - PC1.0 - XB1.0 -.
void TESTextureListArray::Load(TESModelList* apModelList, TESFile* apFile)
{
    ClearData();
    UInt32 isize = apFile->GetChunkSize();
    UInt8* buffer = (UInt8*)alloca(isize);
    apFile->GetChunkData(buffer, isize);
    iTextureListCount = *(UInt32*)buffer;
    UInt32 idataPos = 4;
    pTextureLists = new TESTextureList*[this->iTextureListCount];
    BSSimpleList<const char*>* pnifFileList = apModelList->GetNIFFileList();
    for (UInt32 i = 0; i < iTextureListCount; i++)
    {
        const char* pnifFilename = 0;
        if (pnifFileList)
            pnifFilename = pnifFileList->m_item;
        pnifFileList = pnifFileList->m_pkNext;
        this->pTextureLists[i] = new TESTextureList;
        UInt8 textureCount = buffer[idataPos];
        idataPos++;
        pTextureLists[i]->LoadFromBuffer((BSHashData*)&buffer[idataPos], textureCount, dynamic_cast<TESForm*>(apModelList), pnifFilename);
        idataPos += textureCount * 24;
    }
}
#endif

// FUNCTION PC1.2.1 0x0046DBC0 XB1.2.1 ? PC1.2 0x0046DAB0 PC1.1 0x00467480 PC1.0 0x00467500 XB1.0 ?.
TESModelList::TESModelList()
{
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0046DBE0 XB1.2.1 0x82196678 PC1.2 0x0046DAD0 PC1.1 0x004674A0 PC1.0 0x00467520 XB1.0 ?.
void TESModelList::Save(CHUNK_ID aeModelListID
#if OBLIVION_VERSION >= OBLIVION_1_2_0214
    , CHUNK_ID aeTextureListID
#endif
    )
{
    if (nifFilenames.IsEmpty())
        return;
    UInt32 idataSize = 1;
    BSSimpleList<const char*>* pnifFileList;
    for (pnifFileList = &this->nifFilenames; pnifFileList; pnifFileList = pnifFileList->m_pkNext)
    {
        if (pnifFileList->m_item)
            idataSize += strlen(pnifFileList->m_item) + 1;
    }
    char* pnifFilenames = (char*)FormHeap_Allocate(idataSize);
    char* pcurrentFile = pnifFilenames;
    for (pnifFileList = &nifFilenames; pnifFileList; pnifFileList = pnifFileList->m_pkNext)
    {
        const char* pnifFilename = pnifFileList->m_item;
        if (pnifFilename)
        {
            strcpy(pcurrentFile, pnifFilename);
            pcurrentFile += strlen(pnifFilename) + 1;
        }
    }
    *pcurrentFile = 0;
    TESForm::AddChunk(aeModelListID, (const void*)pnifFilenames, idataSize);
    delete pnifFilenames;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0046DFE0 XB1.2.1 0x821967C8 PC1.2 0x0046DED0 PC1.1 0x00467680 PC1.0 0x00467700 XB1.0 ?.
void TESModelList::LoadModelListChunk(TESModelList* apModelList, TESFile* apFile)
{
    if (!apFile || !apModelList)
        return;
    CHUNK_ID chunk = apFile->GetTESChunk();
    switch (chunk)
    {
    case 'ZFIN':
    {
        char* pmessage = (char*)FormHeap_Allocate(apFile->GetChunkSize());
        char* pcurrentFile = pmessage;
        apFile->GetChunkData(pmessage, 0);
        if (*pmessage)
        {
            do
            {
                AddNIFFile(pcurrentFile);
                pcurrentFile += strlen(pcurrentFile) + 1;
            } while (*pcurrentFile);
        }
        delete pmessage;
        break;
    }
#if OBLIVION_VERSION >= OBLIVION_1_2_0214  // NIFT texture lists are new in 1.2
    case 'TFIN':
        TextureListArray.Load(apModelList, apFile);
        break;
#endif
    }
}
