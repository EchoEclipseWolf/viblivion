// File src: OR PDB (W:/Altar/Oblivion/Sources/Oblivion/Misc/XFileCache.h).
// Class names src: inferred
#ifndef OBLIVION_XFILECACHE_H
#define OBLIVION_XFILECACHE_H

#include "Types.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTArray.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTStringMap.h"

class TESFile;

#ifdef XENON
// One cached file. Name src: inferred
// Type location src: inferred.
struct XFileCacheEntry
{
    // Name src: inferred.
    // FUNCTION PC1.2.1 - XB1.2.1 0x82122328 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    XFileCacheEntry(const char* apName, const char* apAltName, UInt32 auiSize, FILETIME akTime, UInt32 auiPriority);

    char* pName;                      // 00 path on the disc ("D:\\..."). Name src: inferred
    char* pAltName;                   // 04 same-size copy read while a dialogue runs. Name src: inferred
    UInt32 uiSize;                    // 08. Name src: inferred
    SInt32 eState;                    // 0C 1 = partly copied, 2 = copied to the cache partition. Name src: inferred
    FILETIME kTime;                   // 10 disc file time. Name src: inferred
    UInt16 usPriority;                // 18 caching order. Name src: inferred
};

// Background file cache. Only the state the ported callers touch is named.
// Type location src: inferred.
class XFileCache
{
public:
    // Type location src: inferred.
    enum State
    {
        eRunning = 1,  // Name src: inferred
        ePaused = 2,   // Name src: inferred
        eStopped = 4,  // Name src: inferred
    };

    UInt32 uiEntryCount;              // 00. Name src: inferred
    NiTArray<XFileCacheEntry*>* pEntries; // 04. Name src: inferred
    SInt32 eState;              // 08 1 running, 2/3 paused, 4 finished. Name src: inferred
    HANDLE hThread;                   // 0C caching thread. Name src: inferred
    XFileCacheEntry* pCurrentEntry;             // 10. Name src: inferred
    UInt32 uiCurrentWritten;               // 14. Name src: inferred
    UInt32 uiCurrentFileSize;               // 18. Name src: inferred
    UInt32 uiTotalWritten;               // 1C. Name src: inferred
    UInt32 uiTotalBytes;              // 20 cache partition size. Name src: inferred
    UInt32 uiFreeBytes;               // 24 cache partition free space. Name src: inferred
    UInt32 uiCachedBytes;             // 28 bytes already on the cache partition. Name src: inferred
    UInt32 uiNeededBytes;             // 2C bytes of every listed file. Name src: inferred
    SInt32 iPriority;                 // 30 caching thread priority. Name src: inferred
    UInt32 uiThreadTime;               // 34. Name src: inferred
    SInt32 iCurrentPriority;                // 38. Name src: inferred
    UInt32 uiEssentialCount;          // 3C. Name src: inferred
    UInt32 uiUnessentialCount;        // 40. Name src: inferred
    SInt32 iUseAltSource;             // 44 1 while a dialogue runs: read from the entry pAltName. Name src: inferred
    bool bSorted;                     // 48 entries sorted by name (binary search). Name src: inferred
    bool bMounted;                    // 49 the cache partition is mounted. Name src: inferred
    bool bReadOnlyDisc;               // 4A D:\\temp cannot be created. Name src: inferred
    bool bInPauseLoop;                  // 4B. Name src: inferred
    NiTStringMap<TESFile*>* pOpenFiles; // 4C. Name src: inferred

    // Name src: inferred.
    // FUNCTION PC1.2.1 - XB1.2.1 0x82120A50 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    XFileCache(bool abMounted);
    // Name src: inferred.
    // FUNCTION PC1.2.1 - XB1.2.1 0x82120E18 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    ~XFileCache();
    // Adds the files of a comma-separated list setting.
    // Name src: inferred.
    // FUNCTION PC1.2.1 - XB1.2.1 0x82121118 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    UInt32 ParseCachedFileList(const char* apList, UInt32 auiCount);

    // Name src: inferred.
    // FUNCTION PC1.2.1 - XB1.2.1 0x821216B0 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    SInt32 FindEntry(const char* apName);
    // Starts the caching thread.
    // Name src: inferred.
    // FUNCTION PC1.2.1 - XB1.2.1 0x82121548 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    void StartThread();
    // Name src: inferred.
    // FUNCTION PC1.2.1 - XB1.2.1 0x82121628 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    bool IsEntryCached(const char* apName);
    // Bytes written per WriteFile call for the thread priority.
    // Name src: inferred.
    // FUNCTION PC1.2.1 - XB1.2.1 0x821209D0 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    UInt32 GetWriteSize();
    // Copies one file to the cache partition, handing finished archive files over to the cached archive.
    // Name src: inferred.
    // FUNCTION PC1.2.1 - XB1.2.1 0x821217A0 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    bool CacheEntry(XFileCacheEntry* apEntry);
    // Parks the caching thread while the audio streams or the cache is paused.
    // Name src: inferred.
    // FUNCTION PC1.2.1 - XB1.2.1 0x821220D0 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    void WaitWhilePaused();
    // Runs the caching thread in the foreground for up to auiTime ms (0 = until done), driving the loading bar.
    // Name src: inferred.
    // FUNCTION PC1.2.1 - XB1.2.1 0x82121F38 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    void RunInForeground(UInt32 auiTime, SInt32 aiSection, bool abUpdateBar, bool abAllFiles);
    // Name src: inferred.
    // FUNCTION PC1.2.1 - XB1.2.1 ? PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    bool HasEntry(const char* apName) { return FindEntry(apName) != -1; }

    // Name src: inferred.
    // FUNCTION PC1.2.1 - XB1.2.1 ? PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    bool IsStopped() { return eState == eStopped; }
    // Name src: inferred.
    // FUNCTION PC1.2.1 - XB1.2.1 ? PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    bool IsPaused() { return eState == ePaused || eState == 3; }
    // Pauses the caching thread and waits until it parks.
    // Name src: inferred.
    // FUNCTION PC1.2.1 - XB1.2.1 0x82122168 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    void PauseAndWait();
};

// GLOBAL PC1.2.1 ? XB1.2.1 0x82AF1164 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?. Name src: inferred
extern XFileCache* pXFileCache;
template <class T> class SettingT;
class INISettingCollection;
// GLOBAL PC1.2.1 - XB1.2.1 0x82A6FDBC PC1.2 - PC1.1 - PC1.0 - XB1.0 ?. Name src: EXE
extern SettingT<INISettingCollection> iFileCacheLoadScreenEssentialTime;

// Pauses the file cache for a scope (save-list scans read the storage device) and resumes it afterwards unless
// it was already paused.
// Type location src: inferred.
class XFileCachePause
{
public:
    // Name src: inferred.
    // FUNCTION PC1.2.1 - XB1.2.1 ? PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    XFileCachePause()
    {
        if (pXFileCache)
            Begin();
    }
    // Name src: inferred.
    // FUNCTION PC1.2.1 - XB1.2.1 0x82122250 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    ~XFileCachePause()
    {
        if (pXFileCache && !pXFileCache->IsStopped() && !bWasPaused
            && pXFileCache->eState == XFileCache::ePaused)
            pXFileCache->eState = XFileCache::eRunning;
    }
    // Name src: inferred.
    // FUNCTION PC1.2.1 - XB1.2.1 0x821221F8 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    void Begin()
    {
        if (pXFileCache->IsStopped())
            return;
        bWasPaused = pXFileCache->eState == XFileCache::ePaused || pXFileCache->eState == 3;
        if (pXFileCache->eState == XFileCache::eRunning)
            pXFileCache->eState = XFileCache::ePaused;
    }

    bool bWasPaused;            // 00. Name src: inferred
};
#endif

#endif
