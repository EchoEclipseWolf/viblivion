// File src: inferred.
#include "TESShared/FileIO/BSFileLoader.h"

#if OBLIVION_VERSION < OBLIVION_1_2_0214
#include "TESShared/FileIO/Archive.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSourceTexture.h"

// Name & args src: EXE.
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 F0x004300B0 PC1.0 0x004301A0 XB1.0 ?.
// Name & args src: EXE.
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x00430260 PC1.0 0x00430310 XB1.0 ?.
// Name & args src: EXE.
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x004300D0 PC1.0 0x004301C0 XB1.0 ?.
// Name & args src: EXE.
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x00430840 PC1.0 0x004308F0 XB1.0 ?.
template class NiTPointerMap<BSFileEntry*, NiFile*>;
// Name & args src: EXE.
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x00430180 PC1.0 0x00430230 XB1.0 ?.
// Name & args src: EXE.
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x004302A0 PC1.0 0x00430350 XB1.0 ?.
// Name & args src: EXE.
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x004301A0 PC1.0 0x00430250 XB1.0 ?.
// Name & args src: EXE.
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x00430860 PC1.0 0x00430910 XB1.0 ?.
template class NiTPointerMap<ARCHIVE_TYPE_INDEX, BSFileLoader::ArchiveMap*>;
// Name & args src: EXE.
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x004302E0 PC1.0 0x00430390 XB1.0 ?.
template class NiTList<BSFileEntry*>;
// Name & args src: EXE.
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x00430210 PC1.0 0x004302C0 XB1.0 ?.
// Name & args src: EXE.
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x00430820 PC1.0 0x004308D0 XB1.0 ? NiTList<BSFileLoader::ArchiveMap *>::`scalar deleting destructor'.
template class NiTList<BSFileLoader::ArchiveMap*>;

// Name & args src: inferred.
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x0042F750 PC1.0 0x0042F840 XB1.0 ?.
void BSFileLoader::ArchiveMap::SetFile(BSFileEntry* apEntry, NiFile* apFile)
{
    kFilesLock.Lock();
    if (apEntry)
        kFiles.SetAt(apEntry, apFile);
    kFilesLock.Unlock();
}

// Name & args src: inferred.
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x0042F7B0 PC1.0 0x0042F8A0 XB1.0 ?.
void BSFileLoader::ArchiveMap::RemoveFile(BSFileEntry* apEntry)
{
    kFilesLock.Lock();
    if (apEntry)
        kFiles.RemoveAt(apEntry);
    kFilesLock.Unlock();
}

// Name & args src: inferred.
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x0042F800 PC1.0 0x0042F8F0 XB1.0 ?.
bool BSFileLoader::ArchiveMap::GetFile(BSFileEntry* apEntry, NiFile*& arpFile)
{
    if (!apEntry)
        return false;
    kFilesLock.Lock();
    bool bFound = kFiles.GetAt(apEntry, arpFile);
    kFilesLock.Unlock();
    return bFound;
}

// Name & args src: inferred.
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x0042F860 PC1.0 0x0042F950 XB1.0 ?.
void BSFileLoader::ArchiveMap::DeleteFiles()
{
    kFilesLock.Lock();
    NiTMapIterator kPos = kFiles.GetFirstPos();
    while (kPos)
    {
        BSFileEntry* pEntry;
        NiFile* pFile;
        kFiles.GetNext(kPos, pEntry, pFile);
        delete pFile;
    }
    kFiles.RemoveAll();
    kFilesLock.Unlock();
}

// Name & args src: inferred.
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x0042F920 PC1.0 0x0042FA10 XB1.0 ?.
void BSFileLoader::ArchiveMap::WaitForFile(BSFileLoader* apLoader, BSFileEntry* apEntry, NiFile*& arpFile, bool abWait)
{
    if (GetFile(apEntry, arpFile) && abWait && !arpFile)
    {
        while (apLoader->iState == 3 || apLoader->iState == 4)
        {
            Sleep(0);
            if (!GetFile(apEntry, arpFile) || arpFile)
                break;
        }
    }
}

// Name & args src: inferred.
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x0042F9D0 PC1.0 0x0042FAC0 XB1.0 ?.
NiFile* BSFileLoader::ArchiveMap::OpenFile(BSFileLoader* apLoader, const char* apPath, bool abWait)
{
    NiFile* pFile = 0;
    BSFileEntry* pEntry = ArchiveManager::GetFileEntryForFile(eType, BSHash(apPath, BSHash::HASH_DIRECTORY),
        BSHash(apPath, BSHash::HASH_FILENAME), apPath);
    if (!pEntry)
        return 0;
    WaitForFile(apLoader, pEntry, pFile, abWait);
    if (pFile)
        RemoveFile(pEntry);
    return pFile;
}

// Name & args src: inferred.
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x0042FA50 PC1.0 0x0042FB40 XB1.0 ?.
void BSFileLoader::ArchiveMap::LoadFiles(BSFileLoader* apLoader)
{
    NiFile* pFile = 0;
    if (kSorted.IsEmpty())
        return;
    NiTListIterator kPos = kSorted.GetHeadPos();
    while (kPos)
    {
        if (apLoader->iState == 5)
            break;
        if (apLoader->iState == 6)
            apLoader->iState = 7;
        BSFileEntry* pEntry = kSorted.Get(kPos);
        if (pEntry && GetFile(pEntry, pFile) && pFile)
            continue;
        if (apLoader->pfnLoadBegin)
            apLoader->pfnLoadBegin(eType, pEntry, &pFile, apLoader->uiTotalFiles, apLoader->uiLoadedFiles);
        pFile = ArchiveManager::GetFileByFileEntry(eType, pEntry, (UInt32)-1, 0);
        bool bKeep = true;
        if (apLoader->bPreloadTextures && pFile && eType == ARCHIVE_TYPE_INDEX_TEXTURES)
        {
            NiPointer<NiSourceTexture> spTexture = NiSourceTexture::Create(pFile);
            RemoveFile(pEntry);
            bKeep = false;
        }
        if (pFile)
        {
            if (bKeep)
                SetFile(pEntry, pFile);
            ++apLoader->uiLoadedFiles;
        }
        else
        {
            RemoveFile(pEntry);
        }
        if (apLoader->pfnLoadEnd)
            apLoader->pfnLoadEnd(eType, pEntry, &pFile, apLoader->uiTotalFiles, apLoader->uiLoadedFiles);
        kPos = kSorted.GetNextPos(kPos);
    }
}

// Name & args src: inferred.
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x00430300 PC1.0 0x004303B0 XB1.0 ?.
void BSFileLoader::ArchiveMap::AddPending(BSFileEntry* apEntry)
{
    kPendingLock.Lock();
    kPending.AddTail(apEntry);
    kPendingLock.Unlock();
}

// Name & args src: EXE.
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x00430380 PC1.0 0x00430430 XB1.0 ?.
BSFileLoader::ArchiveMap::~ArchiveMap()
{
    kSorted.RemoveAll();
    kPendingLock.Lock();
    kPending.RemoveAll();
    kPendingLock.Unlock();
    DeleteFiles();
}

// Name & args src: inferred.
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x00430480 PC1.0 0x00430530 XB1.0 ?.
bool BSFileLoader::ArchiveMap::QueueEntry(BSFileEntry* apEntry)
{
    if (!apEntry)
        return false;
    NiFile* pFile;
    if (!GetFile(apEntry, pFile))
    {
        SetFile(apEntry, 0);
        AddPending(apEntry);
        return true;
    }
    return false;
}

// Name & args src: inferred.
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x004304C0 PC1.0 0x00430570 XB1.0 ?.
void BSFileLoader::ArchiveMap::SortPending()
{
    kPendingLock.Lock();
    NiTListIterator kPos = kPending.GetHeadPos();
    kPendingLock.Unlock();
    while (kPos)
    {
        kPendingLock.Lock();
        BSFileEntry* pEntry = kPending.Get(kPos);
        kPendingLock.Unlock();
        NiTListItem<BSFileEntry*>* pItem = kSorted.GetHeadPos();
        while (pItem && pEntry->Offset() >= pItem->m_element->Offset())
            pItem = pItem->m_pkNext;
        if (pItem)
            kSorted.InsertBefore(pItem, pEntry);
        else
            kSorted.AddTail(pEntry);
        kPendingLock.Lock();
        NiTListIterator kOldPos = kPos;
        kPos = kPending.GetNextPos(kPos);
        kPendingLock.Unlock();
        kPendingLock.Lock();
        if (kOldPos)
            kPending.RemovePos(kOldPos);
        kPendingLock.Unlock();
    }
}

// Name & args src: inferred.
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x004309A0 PC1.0 0x00430A50 XB1.0 ?.
BSFileLoader::ArchiveMap::ArchiveMap(ARCHIVE_TYPE_INDEX aeType) : eType(aeType), uiOrder((UInt32)-1)
{
}

// Name & args src: inferred.
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x0042F560 PC1.0 0x0042F630 XB1.0 ?.
bool BSFileLoader::IsLoading()
{
    return iState == 3;
}

// Name & args src: inferred.
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x0042F570 PC1.0 0x0042F640 XB1.0 ?.
bool BSFileLoader::IsLoaded()
{
    return iState == 4;
}

// Name & args src: EXE.
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x00430AB0 PC1.0 0x00430B60 XB1.0 ? BSFileLoader::ArchiveMap::`scalar deleting destructor'.

// Name src: inferred.
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x0042F580 PC1.0 0x0042F650 XB1.0 ?.
void BSFileLoader::EndPause()
{
    kLock.Lock();
    if (iState == 6 || iState == 7)
    {
        while (iState == 6)
            Sleep(0);
        iState = 3;
    }
    kLock.Unlock();
}

// Name & args src: inferred.
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x0042FCA0 PC1.0 0x0042FD90 XB1.0 ?.
void BSFileLoader::ClearArchiveMaps()
{
    kMapLock.Lock();
    NiTMapIterator kPos = kArchiveMaps.GetFirstPos();
    while (kPos)
    {
        ARCHIVE_TYPE_INDEX eType;
        ArchiveMap* pMap;
        kArchiveMaps.GetNext(kPos, eType, pMap);
        delete pMap;
    }
    kArchiveMaps.RemoveAll();
    kMapLock.Unlock();
}

// Name & args src: inferred.
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x0042FD60 PC1.0 0x0042FE50 XB1.0 ?.
bool BSFileLoader::AllPendingEmpty()
{
    bool bEmpty = true;
    kLock180.Lock();
    NiTMapIterator kPos = kArchiveMaps.GetFirstPos();
    while (kPos)
    {
        ARCHIVE_TYPE_INDEX eType;
        ArchiveMap* pMap;
        kArchiveMaps.GetNext(kPos, eType, pMap);
        pMap->kPendingLock.Lock();
        UInt32 uiCount = pMap->kPending.GetSize();
        pMap->kPendingLock.Unlock();
        if (uiCount > 0)
        {
            bEmpty = false;
            break;
        }
    }
    kLock180.Unlock();
    return bEmpty;
}

// Name & args src: inferred.
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x0042FE70 PC1.0 0x0042FF60 XB1.0 ?.
void BSFileLoader::StartLoading()
{
    kLock.Lock();
    if (iState == 1 || iState == 2)
    {
        while (iState != 2 || !AllPendingEmpty())
            Sleep(0);
        iState = 3;
    }
    kLock.Unlock();
}

// Name & args src: inferred.
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x0042FEF0 PC1.0 0x0042FFE0 XB1.0 ?.
void BSFileLoader::CancelLoading()
{
    kLock.Lock();
    if (iState == 1 || iState == 2)
    {
        ClearArchiveMaps();
        iState = 0;
    }
    else
    {
        if (iState == 6 || iState == 7)
            EndPause();
        if (iState == 3)
            iState = 5;
    }
    kLock.Unlock();
}

// Name & args src: inferred.
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x0042FF70 PC1.0 0x00430060 XB1.0 ?.
NiFile* BSFileLoader::OpenArchiveFile(const char* apPath, UInt32 aiArchiveType, bool abWait)
{
    NiFile* pResult = 0;
    kLock.Lock();
    if (iState == 3 || iState == 4)
    {
        kMapLock.Lock();
        NiTMapIterator kPos = kArchiveMaps.GetFirstPos();
        while (kPos && !pResult)
        {
            ARCHIVE_TYPE_INDEX eType;
            ArchiveMap* pMap;
            kArchiveMaps.GetNext(kPos, eType, pMap);
            if (aiArchiveType == ARCHIVE_TYPE_ALL || aiArchiveType == (UInt32)(1 << eType))
                pResult = pMap->OpenFile(this, apPath, abWait);
        }
        kMapLock.Unlock();
    }
    kLock.Unlock();
    return pResult;
}

// Name & args src: EXE.
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x00430660 PC1.0 0x00430710 XB1.0 ?.
BSFileLoader::~BSFileLoader()
{
    if (pThread)
    {
        delete pThread;
        pThread = 0;
    }
    if (pProcedure)
        delete pProcedure;
    ClearArchiveMaps();
}

// Name & args src: inferred.
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x00430700 PC1.0 0x004307B0 XB1.0 ?.
void BSFileLoader::Stop()
{
    CancelLoading();
    if (iState == 5 || iState == 4)
    {
        if (iState == 5)
        {
            while (iState == 5)
                Sleep(0);
        }
        ClearArchiveMaps();
        kLock.Lock();
        iState = 0;
        kLock.Unlock();
    }
    if (pThread->GetStatus() == NiThread::RUNNING)
        pThread->Suspend();
}

// Name & args src: inferred.
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x00430790 PC1.0 0x00430840 XB1.0 ?.
void BSFileLoader::SortAllPending()
{
    NiTMapIterator kPos = kArchiveMaps.GetFirstPos();
    while (kPos)
    {
        ARCHIVE_TYPE_INDEX eType;
        ArchiveMap* pMap;
        kArchiveMaps.GetNext(kPos, eType, pMap);
        if (pMap)
            pMap->SortPending();
    }
}

// Name & args src: inferred.
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x00430AD0 PC1.0 0x00430B80 XB1.0 ?.
BSFileLoader::BSFileLoader(NiProcessorAffinity kAffinity)
    : pThread(0), iState(0), pProcedure(0), bRequestsEnabled(false), pfnLoadBegin(0), pfnLoadEnd(0),
      uiTotalFiles(0), uiLoadedFiles(0), bPreloadTextures(false)
{
    pProcedure = new BackgroundProcedure(this);
    pThread = NiThread::Create(pProcedure, (unsigned int)-1);
    pThread->SetThreadAffinity(kAffinity);
    pThread->SetName("BSFileLoader");
    pThread->SetPriority(NiThread::NORMAL);
}

// Name & args src: EXE.
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x00430C60 PC1.0 0x00430D10 XB1.0 ? BSFileLoader::`scalar deleting destructor'.

// Name src: inferred.
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x00430C80 PC1.0 0x00430D30 XB1.0 ?.
bool BSFileLoader::GetArchiveMap(UInt32 auiArchiveType, ArchiveMap*& arpMap, bool abCreate)
{
    kMapLock.Lock();
    bool bFound = kArchiveMaps.GetAt((ARCHIVE_TYPE_INDEX)auiArchiveType, arpMap);
    if (!bFound)
    {
        arpMap = new ArchiveMap((ARCHIVE_TYPE_INDEX)auiArchiveType);
        kArchiveMaps.SetAt((ARCHIVE_TYPE_INDEX)auiArchiveType, arpMap);
        bFound = true;
    }
    kMapLock.Unlock();
    return bFound;
}

// Name & args src: inferred.
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x00430D50 PC1.0 0x00430E00 XB1.0 ?.
bool BSFileLoader::RequestEntry(UInt32 auiArchiveType, BSFileEntry* apEntry)
{
    ArchiveMap* pMap = 0;
    if (!apEntry || !bRequestsEnabled)
        return false;
    kLock180.Lock();
    if (iState < 0 || iState > 2)
    {
        kLock180.Unlock();
        return false;
    }
    GetArchiveMap(auiArchiveType, pMap, true);
    bool bResult = pMap->QueueEntry(apEntry);
    kLock180.Unlock();
    if (bResult)
    {
        switch (iState)
        {
        case 0:
        case 2:
            iState = 1;
            break;
        }
    }
    if (pThread->GetStatus() == NiThread::SUSPENDED)
        pThread->Resume();
    return bResult;
}

// Name & args src: inferred.
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x00430E30 PC1.0 0x00430EE0 XB1.0 ?.
void BSFileLoader::LoadAll()
{
    NiTList<ArchiveMap*> kMaps;
    uiLoadedFiles = 0;
    uiTotalFiles = 0;
    NiTMapIterator kPos = kArchiveMaps.GetFirstPos();
    while (kPos && iState != 5)
    {
        ARCHIVE_TYPE_INDEX eType;
        ArchiveMap* pMap;
        kArchiveMaps.GetNext(kPos, eType, pMap);
        if (!pMap)
            continue;
        pMap->kFilesLock.Lock();
        UInt32 uiCount = pMap->kFiles.GetCount();
        pMap->kFilesLock.Unlock();
        uiTotalFiles += uiCount;
        NiTListItem<ArchiveMap*>* pItem = kMaps.GetHeadPos();
        while (pItem && pMap->uiOrder >= pItem->m_element->uiOrder)
            pItem = pItem->m_pkNext;
        if (pItem)
            kMaps.InsertBefore(pItem, pMap);
        else
            kMaps.AddTail(pMap);
    }
    for (NiTListIterator kMapPos = kMaps.GetHeadPos(); kMapPos && iState != 5; kMapPos = kMaps.GetNextPos(kMapPos))
        kMaps.Get(kMapPos)->LoadFiles(this);
    if (iState == 5)
        ClearArchiveMaps();
}

// Name & args src: inferred.
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x00431070 PC1.0 0x00431120 XB1.0 ?.
void BSFileLoader::Run()
{
    for (;;)
    {
        switch (iState)
        {
        case 1:
            SortAllPending();
            kLock180.Lock();
            if (AllPendingEmpty())
                iState = 2;
            kLock180.Unlock();
            break;
        case 3:
        case 5:
            LoadAll();
            kLock.Lock();
            iState = 4;
            kLock.Unlock();
            break;
        default:
            Sleep(0);
            break;
        }
    }
}

// Name & args src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x00431130 PC1.0 0x004311E0 XB1.0 ?.
UInt32 BSFileLoader::BackgroundProcedure::ThreadProcedure(void* pvArg)
{
    pLoader->Run();
    return 0;
}
#endif

// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x0042F720 PC1.0 0x0042F810 XB1.0 ?.
