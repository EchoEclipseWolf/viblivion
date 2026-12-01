// File src: OR PDB (W:/Altar/Oblivion/Sources/SDK/BSMemory/MemoryHeap.h).
#ifndef GAME_MEMORYHEAP_H
#define GAME_MEMORYHEAP_H

#include "Types.h"
#include <stdint.h>

// The game's allocator. Global operator new/delete are replaced to use it.
// Type location src: FNV PDB.
// CLASS MemoryHeap. Name src: EXE
class MemoryHeap
{
public:
    // Tracks the outstanding byte count, allocation count and peak usage.
    // Name src: inferred.
    // FUNCTION PC1.2.1 0x00401540 XB1.2.1 0x82110F50 PC1.2 0x00401550 PC1.1 0x00401580 PC1.0 0x00401430 XB1.0 ?.
    virtual void UpdateAllocStats(UInt32 size);
    // Name src: inferred.
    // FUNCTION PC1.2.1 0x00401170 XB1.2.1 0x82110798 PC1.2 0x00401170 PC1.1 0x00401440 PC1.0 0x004012E0 XB1.0 ?.
    virtual void* DoHeapAllocation(size_t size);
    // Name src: inferred.
    // FUNCTION PC1.2.1 0x00401480 XB1.2.1 0x821107B0 PC1.2 0x00401490 PC1.1 0x00401460 PC1.0 0x00401300 XB1.0 ?.
    virtual void* DoSystemAllocation(size_t size);
    // Name src: inferred.
    // FUNCTION PC1.2.1 0x00401720 XB1.2.1 ? PC1.2 0x00401730 PC1.1 F0x0047AA40 PC1.0 0x004015F0 XB1.0 ?.
    virtual void* DoInternalAllocation(size_t size);
    // Name src: inferred.
    // FUNCTION PC1.2.1 0x00401190 XB1.2.1 0x821107B8 PC1.2 0x00401190 PC1.1 0x00401470 PC1.0 0x00401310 XB1.0 ?.
    virtual void DoHeapFree(void* ptr);
    // Name src: inferred.
    // FUNCTION PC1.2.1 0x00401490 XB1.2.1 0x821129F8 PC1.2 0x004014A0 PC1.1 0x00401490 PC1.0 0x00401330 XB1.0 ?.
    virtual void DoSystemFree(void* ptr);
    // Name src: inferred.
    // FUNCTION PC1.2.1 0x00401730 XB1.2.1 ? PC1.2 0x00401740 PC1.1 0x006542A0 PC1.0 0x00401600 XB1.0 ?.
    virtual void DoInternalFree(void* ptr);
    // Name src: inferred.
    // FUNCTION PC1.2.1 0x00401740 XB1.2.1 0x82111BD0 PC1.2 0x00401750 PC1.1 0x00401680 PC1.0 0x00401610 XB1.0 ?.
    virtual UInt32 GetSystemSize(void* ptr);
    struct Block;
    // Free list head.
    // Type location src: inferred.
    // CLASS FreeHeapBlockList. Name src: FNV PDB
    struct FreeHeapBlockList
    {
        Block* pHead;           // 00 first free block. Name src: FNV PDB
        Block* pTail;           // 04 last free block. Name src: FNV PDB
    };
    // Free block counter of one 256-byte size class.
    // Type location src: inferred.
    // CLASS HeapFreeSubBucket. Name src: FNV PDB
    struct HeapFreeSubBucket
    {
        SInt32 iCount;           // 00. Name src: FNV PDB
        FreeHeapBlockList* pFirst;         // 04 first free list of the class. Name src: FNV PDB
    };
    // A page of block headers, chained through its last field.
    // Type location src: inferred.
    // CLASS HeapBlockPage. Name src: inferred
    struct HeapBlockPage
    {
        UInt8 aucData[0x140];    // 000. Name src: inferred
        HeapBlockPage* pNext;    // 140. Name src: inferred
    };
    // A page of bucket headers, chained through its last field.
    // Type location src: inferred.
    // CLASS HeapBucketPage. Name src: inferred
    struct HeapBucketPage
    {
        UInt8 aucData[0x208];    // 000. Name src: inferred
        HeapBucketPage* pNext;   // 208. Name src: inferred
    };

    SInt32 iDefaultAlignment; // 04. Name src: FNV PDB
    UInt32 MinFreeBlockSize; // 08. Name src: FNV PDB
    size_t uiHeapSize;      // 0C. Name src: inferred
    size_t iCurrentSize;  // 10 bump offset of the grown part. Name src: FNV PDB
    size_t iMaxCurrentSize;         // 14. Name src: inferred
    uintptr_t pMemHeap;      // 18 address of the main heap block. Name src: FNV PDB
    UInt32 iNumBlocks;     // 1C. Name src: FNV PDB
    void* pBlockHead;     // 20. Name src: FNV PDB
    void* pBlockTail;      // 24. Name src: FNV PDB
    UInt32 iNumFreeBlocks;     // 28. Name src: FNV PDB
    UInt32 iMaxNumFreeBlocks;         // 2C. Name src: inferred
    SInt32 iNumSmallFreeLists;         // 30 free list count. Name src: inferred
    FreeHeapBlockList* pSmallFreeList;      // 34. Name src: FNV PDB
    FreeHeapBlockList* pLastSmallList;      // 38 last free list. Name src: FNV PDB
    FreeHeapBlockList LargeFreeList;       // 3C. Name src: FNV PDB
    HeapFreeSubBucket* pSubBuckets;     // 44 16 entries. Name src: FNV PDB
    SInt32 iAllocCount;    // 48. Name src: inferred
    SInt32 iAllocatedSize; // 4C. Name src: inferred
    SInt32 iPeakSize;      // 50. Name src: inferred
    UInt32 uiMinFreePhys;   // 54 lowest free physical memory seen. Name src: inferred
    UInt32 uiReserved58;         // 58. Name src: inferred
    HeapBlockPage* pBlockPageList;  // 5C. Name src: inferred
    HeapBucketPage* pBucketPageList; // 60. Name src: inferred
    UInt8 ucReserved64;          // 64. Name src: inferred
    UInt8 aucReserved65[0x164 - 0x65];  // Name src: inferred
    void* pfnCallback;        // 164 memory problem callback. Name src: inferred
#if OBLIVION_VERSION < OBLIVION_1_2_0214  // 1.2 moved the memory-problem state to globals
#if OBLIVION_VERSION >= OBLIVION_1_1_425  // 1.0 has only the result dword (at 168)
    bool bInMemoryProblem;    // 168. Name src: inferred
    bool bFirstMemoryProblem; // 169. Name src: inferred
    UInt8 pad16A[2];          // 16A. Name src: inferred
#endif
    UInt32 uiProblemResult;   // 16C last callback result. Name src: inferred
#endif
    UInt32 uiStartupUsedPhys;        // 168 physical memory in use at startup. Name src: inferred
    UInt8 bNoPools;        // 16C pools are not used when set. Name src: inferred
    UInt8 bDeleted;         // 16D. Name src: inferred
    // Usage statistics filled by GetStats.
    // Type location src: inferred.
    // CLASS Stats. Name src: Gamebryo 1.2.2.6
    struct Stats
    {
        UInt32 uiHeapSize;        // 00. Name src: inferred
        UInt32 uiCurrentSize;           // 04. Name src: inferred
        UInt32 uiMaxCurrentSize;           // 08. Name src: inferred
        UInt32 uiBlockCount;       // 0C. Name src: inferred
        UInt32 uiFreeCount;       // 10. Name src: inferred
        UInt32 uiMaxFreeCount;           // 14. Name src: inferred
        SInt32 iAllocCount;      // 18. Name src: inferred
        SInt32 iAllocatedSize;   // 1C. Name src: inferred
        SInt32 iPeakSize;        // 20. Name src: inferred
        UInt32 uiFreeBytes;       // 24. Name src: inferred
        UInt32 uiUsedBytes;       // 28. Name src: inferred
        SInt32 iLargestFree;     // 2C. Name src: inferred
        SInt32 iLargestUsed;     // 30. Name src: inferred
        UInt32 uiHeaderBytes;           // 34. Name src: inferred
        UInt32 uiFreeListBytes;           // 38. Name src: inferred
        UInt32 uiReserved3C;           // 3C. Name src: inferred
        UInt32 uiUsedPhys;        // 40. Name src: inferred
        UInt32 uiTotalPhys;       // 44. Name src: inferred
        UInt32 uiPeakUsedPhys;           // 48. Name src: inferred
        UInt32 uiPoolBytes;       // 4C. Name src: inferred
        UInt32 uiReserved50;           // 50. Name src: inferred
    };

    // Heap block header.
    // Type location src: inferred.
    // CLASS Block. Name src: inferred
    struct Block
    {
        Block* pPrevious;           // 00. Name src: FNV PDB
        UInt32 size : 28;       // 04. Name src: inferred
        UInt32 uiFlags : 2;       // 04. Name src: inferred
        UInt32 state : 2;       // 04 bit 0 set while on the free list. Name src: inferred
        Block* pPrevFree;           // 08 free blocks only. Name src: FNV PDB
        Block* pNextFree;           // 0C next free block of the same size class. Name src: FNV PDB


        // Name src: FNV PDB.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        Block* Prev() const { return pPrevious; }
        // Name src: FNV PDB.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        UInt32 GetSize() const { return size; }
        // Name src: FNV PDB.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        void* GetMem(UInt32 uiOffset) const { return (char*)this + BLOCK_HEADER_SIZE + uiOffset; }
        // Name src: FNV PDB.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        Block* Next() const { return (Block*)GetMem(GetSize()); }
        // Name src: FNV PDB.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        bool IsFree() const { return (state & 1) != 0; }
    };
    // Free block header, written as a whole.
    // Type location src: inferred.
    // CLASS FreeHeapBlock. Name src: FNV PDB
    struct FreeHeapBlock
    {
        void* pPrevious;            // 00 previous block. Name src: FNV PDB
        UInt32 iMemSize;           // 04 size and flags. Name src: FNV PDB
        void* pPrevFree;            // 08. Name src: FNV PDB
        void* pNextFree;            // 0C. Name src: FNV PDB
    };
    // Bytes of block header ahead of each allocation (the previous link and the size word).
    // Name src: inferred.
    enum { BLOCK_HEADER_SIZE = offsetof(FreeHeapBlock, pPrevFree) };

#ifdef XENON  // Xbox derived heaps run InitHeap themselves
    // FUNCTION PC1.2.1 - XB1.2.1 ? PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    MemoryHeap() {}
#endif
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    MemoryHeap(size_t size, bool abNoPools) { InitHeap(size, abNoPools); }
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    ~MemoryHeap() { DeleteHeap(); }

    // Sets up the heap.
    // Name src: inferred.
    // FUNCTION PC1.2.1 0x00401260 XB1.2.1 0x821102D0 PC1.2 0x00401270 PC1.1 0x00401210 PC1.0 0x004010B0 XB1.0 ?.
    void InitHeap(size_t size, bool abNoPools);
    Stats* GetStats(Stats* out, bool walkBlocks);
    // Name src: EXE. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x00401AA0 XB1.2.1 0x821107D8 PC1.2 0x00401AB0 PC1.1 0x00401B30 PC1.0 0x00401A10 XB1.0 ?.
    void* Allocate(size_t size, bool abRetry);
    // Name src: EXE.
    // FUNCTION PC1.2.1 0x00401D40 XB1.2.1 0x82110FC8 PC1.2 0x00401D50 PC1.1 0x00401DE0 PC1.0 0x00401CC0 XB1.0 ?.
    void Free(void* ptr);
    // Forwards to Allocate.
    // Name src: inferred.
    // FUNCTION PC1.2.1 0x00401E20 XB1.2.1 ? PC1.2 0x00401E30 PC1.1 0x00401EB0 PC1.0 0x00401DB0 XB1.0 ?.
    void* AllocateMemory(size_t size, bool abRetry);
    // Name src: inferred.
    // FUNCTION PC1.2.1 0x00401E30 XB1.2.1 ? PC1.2 0x00401E40 PC1.1 0x00401EC0 PC1.0 0x00401DC0 XB1.0 ?.
    void* AllocateNoRetry(size_t size);
    // Name src: inferred.
    // FUNCTION PC1.2.1 0x00401E40 XB1.2.1 0x82110FB8 PC1.2 0x00401E50 PC1.1 0x00401ED0 PC1.0 0x00401DD0 XB1.0 ?.
    void FreeIfNotNull(void* ptr);
    // Name src: inferred.
    // FUNCTION PC1.2.1 0x00401E60 XB1.2.1 0x82111180 PC1.2 0x00401E70 PC1.1 0x00401EF0 PC1.0 0x00401DF0 XB1.0 ?.
    void* Reallocate(void* ptr, size_t size);
    // Marks a heap block as free and merges it with its neighbours. Names unknown.
    // Name src: inferred.
    // FUNCTION PC1.2.1 0x004015F0 XB1.2.1 ? PC1.2 0x00401600 PC1.1 0x00401750 PC1.0 0x00401620 XB1.0 ?.
    void AddBlockToFreeList(Block* block);
    // Available physical memory in bytes; ignores the heap.
    // Name src: inferred.
    // FUNCTION PC1.2.1 0x00401210 XB1.2.1 ? PC1.2 0x00401210 PC1.1 0x00401630 PC1.0 0x004014E0 XB1.0 ?.
    UInt32 GetAvailablePhysicalMemory();
    // Size class of a free block size.
    // Name src: inferred.
    // FUNCTION PC1.2.1 0x00401230 XB1.2.1 ? PC1.2 0x00401240 PC1.1 0x00401650 PC1.0 0x00401510 XB1.0 ?.
    SInt32 GetSubBucketIndex(UInt32 size);
    // Name src: inferred.
    // FUNCTION PC1.2.1 0x00401690 XB1.2.1 ? PC1.2 0x004016A0 PC1.1 0x00401800 PC1.0 0x004016D0 XB1.0 ?.
    void RemoveBlockFromFreeList(FreeHeapBlockList* list, Block* block);
    // Allocation fallback once the heap is full.
    // Name src: inferred.
    // FUNCTION PC1.2.1 0x00401830 XB1.2.1 0x82110B88 PC1.2 0x00401840 PC1.1 0x00401690 PC1.0 - XB1.0 ?.
    void* AllocateOverflow(size_t size, UInt32 auiUnused, bool abRetry);
    // Name src: inferred.
    // FUNCTION PC1.2.1 0x00401A30 XB1.2.1 0x82111510 PC1.2 0x00401A40 PC1.1 0x00401AC0 PC1.0 0x004019A0 XB1.0 ?.
    void TryAndDefragment(Block* block);
    // Joins block b, which follows block a, into a.
    // Name src: inferred.
    // FUNCTION PC1.2.1 0x004018F0 XB1.2.1 0x82111320 PC1.2 0x00401900 PC1.1 0x00401960 PC1.0 0x00401840 XB1.0 ?.
    void MergeFreeBlocks(Block* a, Block* b);
    // Gives the free blocks at the top of the heap back to unused space.
    // Name src: inferred.
    // FUNCTION PC1.2.1 0x004019A0 XB1.2.1 0x82111420 PC1.2 0x004019B0 PC1.1 0x00401A20 PC1.0 0x00401900 XB1.0 ?.
    void CleanEnd();
    // Releases the pools, the free lists and the heap block.
    // Name src: inferred.
    // FUNCTION PC1.2.1 0x00401750 XB1.2.1 0x821105F8 PC1.2 0x00401760 PC1.1 0x00401880 PC1.0 0x00401760 XB1.0 ?.
    void DeleteHeap();
    // Name src: inferred.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    inline FreeHeapBlockList* GetFreeList(UInt32 size)
    {
        SInt32 index = size / iDefaultAlignment - 1;
        return index >= iNumSmallFreeLists ? &LargeFreeList : &pSmallFreeList[index];
    }
    // Usable size of an allocated block.
    // Name & args src: FNV PDB.
    // FUNCTION PC1.2.1 0x00401580 XB1.2.1 ? PC1.2 0x00401590 PC1.1 0x004015C0 PC1.0 0x00401470 XB1.0 ?.
    size_t Size(void* apPointer);
    // Out-of-memory handler: records the failed size and asks the callback to free memory.
    // Both are static from 1.2, which moved the memory-problem state out of the heap.
#if OBLIVION_VERSION >= OBLIVION_1_2_0214
    static
#endif
    // Name src: EXE.
    // FUNCTION PC1.2.1 0x004014A0 XB1.2.1 0x82110D40 PC1.2 0x004014B0 PC1.1 0x004014A0 PC1.0 0x00401340 XB1.0 ?.
    bool MemoryProblem(UInt32 size);
    // Ends the memory problem started by MemoryProblem.
#if OBLIVION_VERSION >= OBLIVION_1_2_0214
    static
#endif
    // Name src: inferred.
    // FUNCTION PC1.2.1 0x004011E0 XB1.2.1 0x82110E98 PC1.2 0x004011E0 PC1.1 0x00401550 PC1.0 - XB1.0 ?.
    void EndMemoryProblem(bool abRetry);
    // Creates the fixed-size block pool for one block size.
    // Name src: inferred.
    // FUNCTION PC1.2.1 0x00401F40 XB1.2.1 0x82111748 PC1.2 0x00401F50 PC1.1 0x00401FE0 PC1.0 0x00401F60 XB1.0 ?.
    void CreatePool(UInt32 blockSize, UInt32 poolSize, const char* name);
    // Name src: inferred.
    // FUNCTION PC1.2.1 F0x006FE080 XB1.2.1 ? PC1.2 F0x00401230 PC1.1 F0x006D2060 PC1.0 F0x00401500 XB1.0 ?.
    UInt8 IsMemoryLow(UInt32 auiUnused);
};

// GLOBAL PC1.2.1 0x00B02020 XB1.2.1 ? PC1.2 0x00B02020 PC1.1 0x00AC3EC0 PC1.0 0x00AAE940 XB1.0 ?. Name src: inferred
extern MemoryHeap g_formHeap;

// Name src: inferred.
// FUNCTION PC1.2.1 0x00401F00 XB1.2.1 ? PC1.2 0x00401F10 PC1.1 0x00401FA0 PC1.0 0x00401EA0 XB1.0 ?.
void* FormHeap_Allocate(size_t size);

// AlarmPackage::AlarmPackage), which a throw() declaration removes.
void* operator new(size_t size);

// Name src: inferred.
// FUNCTION PC1.2.1 F0x00401F20 XB1.2.1 ? PC1.2 F0x00401F30 PC1.1 F0x00401FC0 PC1.0 F0x00401EC0 XB1.0 ?.
void FormHeap_Free(void* ptr);
void operator delete(void* ptr) throw();

// Name src: EXE. Args src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 F0x00401F00 XB1.2.1 ? PC1.2 F0x00401F10 PC1.1 F0x00401FA0 PC1.0 F0x00401EA0 XB1.0 ?.
void* operator new[](size_t size);
void operator delete[](void* ptr) throw();

// Over-allocates by the alignment and stores the pad from the block start in the byte just in front of the result.
// Name src: FNV PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void* ourMemalign(UInt8 acAlignment, size_t aSize)
{
    char* pRaw = (char*)g_formHeap.AllocateMemory(aSize + acAlignment, 1);
    UInt8 ucPad = acAlignment - ((UInt8)(uintptr_t)pRaw & (acAlignment - 1));
    pRaw += ucPad;
    pRaw[-1] = ucPad;
    return pRaw;
}

// Frees a block returned by ourMemalign.
// Name src: FNV PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void ourMemalignFree(void* apMem)
{
    if (apMem)
        g_formHeap.FreeIfNotNull((UInt8*)apMem - ((UInt8*)apMem)[-1]);
}

extern UInt32 g_uiMemoryProblemResult;

typedef void (*MemoryHeapCallback)(UInt32 auiType, UInt32 auiSize, UInt32 auiExtra);
extern MemoryHeapCallback g_memoryHeapCallback;

#endif
