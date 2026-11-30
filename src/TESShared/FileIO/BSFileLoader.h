// File src: inferred.
#ifndef TESSHARED_BSFILELOADER_H
#define TESSHARED_BSFILELOADER_H

#include "OblivionVersion.h"

#if OBLIVION_VERSION < OBLIVION_1_2_0214
#include "Gamebryo2.0/CORELIBS/NiSystem/NiCriticalSection.h"
#include "Gamebryo2.0/CORELIBS/NiSystem/NiThread.h"
#include "Gamebryo2.0/CORELIBS/NiSystem/NiThreadProcedure.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTList.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTPointerMap.h"
#include "BSShared/BSArchive.h"

class NiFile;

// Type location src: inferred.
// CLASS BSFileLoader. Name src: EXE
class BSFileLoader
{
public:
    typedef void (*LoadCallback)(ARCHIVE_TYPE_INDEX aeType, BSFileEntry* apEntry, NiFile** appFile,
        UInt32 auiTotalFiles, UInt32 auiLoadedFiles);

    // Type location src: inferred.
    // CLASS BSFileLoader::ArchiveMap. Name src: EXE
    class ArchiveMap
    {
    public:
        // Name & args src: inferred.
        // FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x004309A0 PC1.0 0x00430A50 XB1.0 ?.
        ArchiveMap(ARCHIVE_TYPE_INDEX aeType);
        // Name & args src: EXE.
        // FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x00430380 PC1.0 0x00430430 XB1.0 ?.
        virtual ~ArchiveMap();

        // Name & args src: inferred.
        // FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x0042F750 PC1.0 0x0042F840 XB1.0 ?.
        void SetFile(BSFileEntry* apEntry, NiFile* apFile);
        // Name & args src: inferred.
        // FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x0042F7B0 PC1.0 0x0042F8A0 XB1.0 ?.
        void RemoveFile(BSFileEntry* apEntry);
        // Name & args src: inferred.
        // FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x0042F800 PC1.0 0x0042F8F0 XB1.0 ?.
        bool GetFile(BSFileEntry* apEntry, NiFile*& arpFile);
        // Name & args src: inferred.
        // FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x0042F860 PC1.0 0x0042F950 XB1.0 ?.
        void DeleteFiles();
        // Name & args src: inferred.
        // FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x0042F920 PC1.0 0x0042FA10 XB1.0 ?.
        void WaitForFile(BSFileLoader* apLoader, BSFileEntry* apEntry, NiFile*& arpFile, bool abWait);
        // Name & args src: inferred.
        // FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x0042F9D0 PC1.0 0x0042FAC0 XB1.0 ?.
        NiFile* OpenFile(BSFileLoader* apLoader, const char* apPath, bool abWait);
        // Name & args src: inferred.
        // FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x0042FA50 PC1.0 0x0042FB40 XB1.0 ?.
        void LoadFiles(BSFileLoader* apLoader);
        // Name & args src: inferred.
        // FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x00430300 PC1.0 0x004303B0 XB1.0 ?.
        void AddPending(BSFileEntry* apEntry);
        // Name & args src: inferred.
        // FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x00430480 PC1.0 0x00430530 XB1.0 ?.
        bool QueueEntry(BSFileEntry* apEntry);
        // Name & args src: inferred.
        // FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x004304C0 PC1.0 0x00430570 XB1.0 ?.
        void SortPending();

        ARCHIVE_TYPE_INDEX eType;                       // 080. Name src: inferred
        NiTList<BSFileEntry*> kPending;                 // 084. Name src: inferred
        NiTList<BSFileEntry*> kSorted;                  // 094. Name src: inferred
        NiTPointerMap<BSFileEntry*, NiFile*> kFiles;    // 0A4. Name src: inferred
        UInt32 uiOrder;                                 // 0B4 (init -1). Name src: inferred
        NiCriticalSection kFilesLock;                   // 100. Name src: inferred
        NiCriticalSection kPendingLock;                 // 180. Name src: inferred
    };

    // Type location src: inferred.
    // CLASS BSFileLoader::BackgroundProcedure. Name src: EXE
    class BackgroundProcedure : public NiThreadProcedure
    {
    public:
        // Name & args src: inferred.
        // FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        BackgroundProcedure(BSFileLoader* apLoader) : pLoader(apLoader) {}
        // Name & args src: Gamebryo 1.2.2.6.
        // FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x00431130 PC1.0 0x004311E0 XB1.0 ?.
        virtual UInt32 ThreadProcedure(void* pvArg);

        BSFileLoader* pLoader;                          // 04. Name src: inferred
    };
    // Name & args src: EXE.
    // FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x0042F720 PC1.0 0x0042F810 XB1.0 ?.

    // Name & args src: inferred.
    // FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x00430AD0 PC1.0 0x00430B80 XB1.0 ?.
    BSFileLoader(NiProcessorAffinity kAffinity);
    // Name & args src: EXE.
    // FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x00430660 PC1.0 0x00430710 XB1.0 ?.
    virtual ~BSFileLoader();

    // Name src: inferred.
    // FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool IsLocked() const { return kLock.GetCurrentLockCount() != 0; }
    // Name & args src: inferred.
    // FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x0042FF70 PC1.0 0x00430060 XB1.0 ?.
    NiFile* OpenArchiveFile(const char* apPath, UInt32 aiArchiveType, bool abWait);
    // Name & args src: inferred.
    // FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x00430D50 PC1.0 0x00430E00 XB1.0 ?.
    bool RequestEntry(UInt32 auiArchiveType, BSFileEntry* apEntry);
    // Name & args src: inferred.
    void SetRequestsEnabled(bool abValue);
    // Name src: inferred.
    // FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x00430C80 PC1.0 0x00430D30 XB1.0 ?.
    bool GetArchiveMap(UInt32 auiArchiveType, ArchiveMap*& arpMap, bool abCreate);
    // Name & args src: inferred.
    // FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x0042F560 PC1.0 0x0042F630 XB1.0 ?.
    bool IsLoading();
    // Name & args src: inferred.
    // FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x0042F570 PC1.0 0x0042F640 XB1.0 ?.
    bool IsLoaded();
    // Name src: inferred.
    // FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x0042F580 PC1.0 0x0042F650 XB1.0 ?.
    void EndPause();
    // Name & args src: inferred.
    // FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x0042FCA0 PC1.0 0x0042FD90 XB1.0 ?.
    void ClearArchiveMaps();
    // Name & args src: inferred.
    // FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x0042FD60 PC1.0 0x0042FE50 XB1.0 ?.
    bool AllPendingEmpty();
    // Name & args src: inferred.
    // FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x0042FE70 PC1.0 0x0042FF60 XB1.0 ?.
    void StartLoading();
    // Name & args src: inferred.
    // FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x0042FEF0 PC1.0 0x0042FFE0 XB1.0 ?.
    void CancelLoading();
    // Name & args src: inferred.
    // FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x00430700 PC1.0 0x004307B0 XB1.0 ?.
    void Stop();
    // Name & args src: inferred.
    // FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x00430790 PC1.0 0x00430840 XB1.0 ?.
    void SortAllPending();
    // Name & args src: inferred.
    // FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x00430E30 PC1.0 0x00430EE0 XB1.0 ?.
    void LoadAll();
    // Name & args src: inferred.
    // FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x00431070 PC1.0 0x00431120 XB1.0 ?.
    void Run();

    NiCriticalSection kLock;                                // 080 (128-byte aligned). Name src: inferred
    NiTPointerMap<ARCHIVE_TYPE_INDEX, ArchiveMap*> kArchiveMaps; // 100. Name src: inferred
    NiThread* pThread;                                      // 110. Name src: inferred
    // 0 idle, 1 sorting, 2 sorted, 3 load, 4 loaded, 5 cancel, 6/7 preload pause. Name src: inferred
    SInt32 iState;                                 // 114.
    BackgroundProcedure* pProcedure;                        // 118. Name src: inferred
    bool bRequestsEnabled;                                  // 11C. Name src: inferred
    LoadCallback pfnLoadBegin;                              // 120. Name src: inferred
    LoadCallback pfnLoadEnd;                                // 124. Name src: inferred
    UInt32 uiTotalFiles;                                    // 128. Name src: inferred
    UInt32 uiLoadedFiles;                                   // 12C. Name src: inferred
    bool bPreloadTextures;                                  // 130. Name src: inferred
    NiCriticalSection kLock180;                             // 180. Name src: inferred
    NiCriticalSection kMapLock;                             // 200. Name src: inferred
};
#endif

#endif
