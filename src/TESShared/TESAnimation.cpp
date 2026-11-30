// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/TESAnimation.cpp).
#include <string.h>
#include "TESShared/TESAnimation.h"
#include "TESShared/TESFile.h"

// FUNCTION PC1.2.1 0x00468720 XB1.2.1 ? PC1.2 0x004685D0 PC1.1 0x00462330 PC1.0 0x00462370 XB1.0 ?.
TESAnimation::TESAnimation()
{
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00468740 XB1.2.1 0x8218F540 PC1.2 0x004685F0 PC1.1 0x00462350 PC1.0 0x00462390 XB1.0 ?.
void TESAnimation::ClearDataComponent()
{
    while (!kfFilenames.IsEmpty())
    {
        const char* pkfFilename = this->kfFilenames.m_item;
        kfFilenames.RemoveHead();
        delete pkfFilename;
    }
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004688D0 XB1.2.1 0x8218F5D8 PC1.2 0x00468780 PC1.1 0x004624E0 PC1.0 0x00462520 XB1.0 ?.
void TESAnimation::LoadAnimationChunk(TESAnimation* apAnimation, TESFile* apFile)
{
    if (!apFile || !apAnimation)
        return;
    CHUNK_ID chunk = apFile->GetTESChunk();
    if (chunk != 'ZFFK')
        return;
    char* pmessage = new char[apFile->GetChunkSize()];
    char* pcurrentFile = pmessage;
    apFile->GetChunkData(pmessage, 0);
    while (*pcurrentFile)
    {
        AddKFFile(pcurrentFile);
        pcurrentFile += strlen(pcurrentFile) + 1;
    }
    delete pmessage;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00468950 XB1.2.1 0x8218F6A8 PC1.2 0x00468800 PC1.1 0x00462560 PC1.0 0x004625A0 XB1.0 ?.
void TESAnimation::CopyComponent(BaseFormComponent* apCopyFC)
{
    TESAnimation* pcopy = dynamic_cast<TESAnimation*>(apCopyFC);
    if (pcopy)
    {
        ClearDataComponent();
        BSSimpleList<const char*>* pkfFileList = &pcopy->kfFilenames;
        while (pkfFileList)
        {
            const char* pkfFilename = pkfFileList->m_item;
            if (pkfFilename)
                AddKFFile(pkfFilename);
            pkfFileList = pkfFileList->m_pkNext;
        }
    }
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00468790 XB1.2.1 0x8218F748 PC1.2 0x00468640 PC1.1 0x004623A0 PC1.0 0x004623E0 XB1.0 ?.
bool TESAnimation::CompareComponent(BaseFormComponent* apCompareFC)
{
    TESAnimation* pcompare = dynamic_cast<TESAnimation*>(apCompareFC);
    if (!pcompare)
        return true;
    BSSimpleList<const char*>* pkfFileList = &kfFilenames;
    BSSimpleList<const char*>* pkfFileListCompare = &pcompare->kfFilenames;
    while (pkfFileList && pkfFileListCompare)
    {
        const char* pkfFilename = pkfFileList->m_item;
        const char* pkfFilenameCompare = pkfFileListCompare->m_item;
        if (pkfFilename || pkfFilenameCompare)
        {
            if (!pkfFilename || !pkfFilenameCompare || _stricmp(pkfFilename, pkfFilenameCompare))
                return true;
        }
        pkfFileList = pkfFileList->m_pkNext;
        pkfFileListCompare = pkfFileListCompare->m_pkNext;
    }
    return (pkfFileList || pkfFileListCompare) ? true : false;
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x00468810 XB1.2.1 ? PC1.2 0x004686C0 PC1.1 0x00462420 PC1.0 0x00462460 XB1.0 ?.
bool TESAnimation::IsKFFileInList(const char* apFilename)
{
    BSSimpleList<const char*>* pkfFileList = &kfFilenames;
    if (!this->kfFilenames.m_pkNext && !pkfFileList->m_item)
        return false;
    for (; pkfFileList; pkfFileList = pkfFileList->m_pkNext)
    {
        if (!_stricmp(pkfFileList->m_item, apFilename))
            return true;
    }
    return false;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00468860 XB1.2.1 0x8218F810 PC1.2 0x00468710 PC1.1 0x00462470 PC1.0 0x004624B0 XB1.0 ?.
void TESAnimation::AddKFFile(const char* apFilename)
{
    if (IsKFFileInList(apFilename))
        return;
    char* copy = new char[strlen(apFilename) + 1];
    strcpy(copy, apFilename);
    kfFilenames.Append(copy);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004688B0 XB1.2.1 ? PC1.2 0x00468760 PC1.1 0x004624C0 PC1.0 0x00462500 XB1.0 ?.
bool TESAnimation::HasKFFiles()
{
    if (kfFilenames.IsEmpty())
        return false;
    return true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x0060D0A0 XB1.2.1 ? PC1.2 F0x009569D0 PC1.1 F0x005287E0 PC1.0 F0x00463110 XB1.0 ?.
void TESAnimation::InitializeDataComponent(void)
{
}
