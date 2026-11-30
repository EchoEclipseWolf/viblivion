// File src: OR PDB (W:/Altar/Oblivion/Sources/SDK/BSMemory/MemoryPool.h).
#ifndef SDK_BSMEMORY_MEMORYPOOL_H
#define SDK_BSMEMORY_MEMORYPOOL_H

#include "SDK/BSMemory/CriticalSection.h"
#include "Types.h"

// Fixed-size block pool. Only the members used so far are declared.
// Type location src: FNV PDB.
// CLASS MemoryPool. Name src: EXE
struct MemoryPool
{
    // GLOBAL PC1.2.1 0x00B33080 XB1.2.1 ? PC1.2 0x00B33080 PC1.1 0x00AEA168 PC1.0 0x00AD4A10 XB1.0 ?. Name src: FNV PDB
    static MemoryPool* pMemoryPoolsBySize[0x81];
    // Free block, linked through the block's first two dwords.
    // Type location src: inferred.
    // CLASS MemoryPool::FreePoolBlock. Name src: FNV PDB
    struct FreePoolBlock
    {
        FreePoolBlock* pPrevious;         // 00. Name src: FNV PDB
        FreePoolBlock* pNext;         // 04. Name src: FNV PDB
    };

    char pDescription[0x40];        // 00. Name src: FNV PDB
    uintptr_t pHeap;            // 40 reserved address range. Name src: FNV PDB
    FreePoolBlock* pFreeHead;         // 44. Name src: FNV PDB
    UInt8 pad48[0x80 - 0x48];  // Name src: inferred
    BSCriticalSection CriticalSectionO;   // 80. Name src: FNV PDB
    UInt32 iAlignedBlockSize;       // 100. Name src: FNV PDB
    UInt32 iHighCommitedPages;   // 104. Name src: FNV PDB
    UInt16* pPageRefCount;        // 108 used blocks per page, 0xFFFF when not committed. Name src: FNV PDB
    UInt32 iNumPages;        // 10C. Name src: FNV PDB
    size_t iPoolSize;            // 110. Name src: FNV PDB
    UInt32 iNumFreeBlocks;       // 114. Name src: FNV PDB
    UInt32 iNumCommittedPages;       // 118 committed pages. Name src: FNV PDB
    UInt8 pad11C[0x180 - 0x11C];  // Name src: inferred

    // Sorts a free list by address (linked list merge sort).
    // Name & args src: FNV PDB.
    // FUNCTION PC1.2.1 0x00402190 XB1.2.1 ? PC1.2 0x004021A0 PC1.1 0x00402250 PC1.0 0x004021D0 XB1.0 ?.
    FreePoolBlock* MergeSortList(FreePoolBlock* list);

    // Whether the block belongs to the pool.
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x004011B0 XB1.2.1 ? PC1.2 0x004011B0 PC1.1 0x004011E0 PC1.0 0x00401030 XB1.0 ?.
    bool PointerInPool(void* ptr);
    // Returns a block to the pool.
    // Name & args src: FNV PDB.
    // FUNCTION PC1.2.1 0x00402600 XB1.2.1 ? PC1.2 0x00402610 PC1.1 0x00402690 PC1.0 0x00402610 XB1.0 ?.
    void Free(void* ptr);
    // Takes a block from the pool.
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x00402480 XB1.2.1 0x82111F70 PC1.2 0x00402490 PC1.1 0x004024F0 PC1.0 0x00402470 XB1.0 ?.
    void* Allocate();
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x00402640 XB1.2.1 0x82112170 PC1.2 0x00402650 PC1.1 0x004026E0 PC1.0 0x00402660 XB1.0 ?.
    void FreeUnusedPages();
    // Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x00402280 XB1.2.1 0x82111DD8 PC1.2 0x00402290 PC1.1 0x00402320 PC1.0 0x004022A0 XB1.0 ?.
    MemoryPool(UInt32 blockSize, UInt32 poolSize, const char* name);
    // FUNCTION PC1.2.1 0x00402400 XB1.2.1 0x821117D8 PC1.2 0x00402410 PC1.1 0x00402480 PC1.0 0x00402400 XB1.0 ?.
    ~MemoryPool();
    // Name src: EXE.
    // FUNCTION PC1.2.1 0x00402740 XB1.2.1 ? PC1.2 0x00402750 PC1.1 0x004027F0 PC1.0 0x00402750 XB1.0 ?.
    static void FreeUnusedPagesForAllPools();
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x00402170 XB1.2.1 ? PC1.2 0x00402180 PC1.1 0x00402230 PC1.0 0x004021B0 XB1.0 ?.
    static void InitPools();
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x004027A0 XB1.2.1 ? PC1.2 0x004027B0 PC1.1 0x00402850 PC1.0 0x00402790 XB1.0 ?.
    static void DeletePools();
};

#endif
