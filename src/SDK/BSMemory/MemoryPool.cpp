// File src: FNV PDB (d:/_fallout3/platforms/common/code/bscore/memorypool.cpp).
#include "OblivionVersion.h"
#include "SDK/BSMemory/CriticalSection.h"
#include "SDK/BSMemory/MemoryHeap.h"
#include "SDK/BSMemory/MemoryPool.h"
#include <string.h>
#include "Types.h"
#include <windows.h>

extern BSCriticalSection g_kHeapLock;
extern BSCriticalSection g_kMemoryProblemLock;
extern MemoryPool* g_apPoolsByAddress[256];

#ifdef XENON
// Xbox pools use 64 KB pages of large-page memory reserved from 0x40000000.
#define POOL_PAGE_SHIFT 16
#define POOL_FIRST_SEGMENT 0x40
#define POOL_ALLOC_FLAGS (MEM_LARGE_PAGES | MEM_NOZERO)
#else
#define POOL_PAGE_SHIFT 12
#define POOL_FIRST_SEGMENT 1
#define POOL_ALLOC_FLAGS 0
#endif
#define POOL_PAGE_SIZE (1 << POOL_PAGE_SHIFT)

// Name src: EXE.
// FUNCTION PC1.2.1 0x00402740 XB1.2.1 ? PC1.2 0x00402750 PC1.1 0x004027F0 PC1.0 0x00402750 XB1.0 ?.
void MemoryPool::FreeUnusedPagesForAllPools()
{
#if OBLIVION_VERSION >= OBLIVION_1_1_425
    g_kHeapLock.Enter("MemoryPool::FreeUnusedPagesForAllPools()");
#endif
    for (UInt32 i = 0; i < 0x81; ++i)
    {
        if (MemoryPool::pMemoryPoolsBySize[i])
        {
            g_kHeapLock.Enter("FreeUnusedPagesForAllPools()");
            MemoryPool::pMemoryPoolsBySize[i]->FreeUnusedPages();
            g_kHeapLock.Leave();
        }
    }
#if OBLIVION_VERSION >= OBLIVION_1_1_425
    g_kHeapLock.Leave();
#endif
}

// Name & args src: FNV PDB.
// FUNCTION PC1.2.1 0x00402190 XB1.2.1 0x821122A0 PC1.2 0x004021A0 PC1.1 0x00402250 PC1.0 0x004021D0 XB1.0 ?.
MemoryPool::FreePoolBlock* MemoryPool::MergeSortList(FreePoolBlock* apList)
{
    if (!apList)
        return 0;
    UInt32 insize = 1;
    UInt32 nmerges;
    do
    {
        FreePoolBlock* p = apList;
        apList = 0;
        FreePoolBlock* tail = 0;
        nmerges = 0;
        while (p)
        {
            nmerges++;
            FreePoolBlock* q = p;
            SInt32 psize = 0;
            for (UInt32 i = 0; i < insize; i++)
            {
                psize++;
                q = q->pNext;
                if (!q)
                    break;
            }
            SInt32 qsize = insize;
            while (psize > 0 || (qsize > 0 && q))
            {
                FreePoolBlock* e;
                if (psize == 0)
                {
                    e = q;
                    q = q->pNext;
                    qsize--;
                }
                else if (qsize == 0 || !q)
                {
                    e = p;
                    p = p->pNext;
                    psize--;
                }
                else if (q >= p)
                {
                    e = p;
                    p = p->pNext;
                    psize--;
                }
                else
                {
                    e = q;
                    q = q->pNext;
                    qsize--;
                }
                if (tail)
                    tail->pNext = e;
                else
                    apList = e;
                e->pPrevious = tail;
                tail = e;
            }
            p = q;
        }
        tail->pNext = 0;
        insize *= 2;
    }
    while (nmerges != 1);
    return apList;
}

// Args src: FNV PDB.
// FUNCTION PC1.2.1 0x00402280 XB1.2.1 0x82111DD8 PC1.2 0x00402290 PC1.1 0x00402320 PC1.0 0x004022A0 XB1.0 ?.
MemoryPool::MemoryPool(UInt32 aiBlockSize, UInt32 aiPoolSize, const char* apDesc)
{
    UInt32 pages = aiPoolSize >> POOL_PAGE_SHIFT;
    iPoolSize = aiPoolSize;
    pFreeHead = 0;
    iNumFreeBlocks = 0;
    iNumCommittedPages = 0;
    iHighCommitedPages = 0;
    iNumPages = pages;
    this->iAlignedBlockSize = aiBlockSize;
    if (aiBlockSize)
        this->iAlignedBlockSize = (aiBlockSize + 3) & ~3;
    pHeap = 0;
    // Reserve the range at the first free 16 MB boundary, so the top address byte
    // identifies the pool.
    for (UInt32 i = POOL_FIRST_SEGMENT; !pHeap; i++)
    {
        pHeap = (uintptr_t)VirtualAlloc((void*)(uintptr_t)(i << 24), iPoolSize, MEM_RESERVE | POOL_ALLOC_FLAGS, PAGE_READWRITE);
        if (i >= 0xFF)
            break;
    }
    if (pHeap)
    {
        pPageRefCount = new UInt16[pages];
        for (UInt32 j = 0; j < iNumPages; j++)
            pPageRefCount[j] = 0xFFFF;
        MemoryPool::pMemoryPoolsBySize[this->iAlignedBlockSize >> 2] = this;
        UInt32 count = iPoolSize >> 24;
        if (iPoolSize & 0xFFFFFF) ++count;
        UInt32 start = pHeap >> 24;
        for (UInt32 k = 0; k < count; ++k) g_apPoolsByAddress[start + k] = this;
        if (apDesc) strncpy(this->pDescription, apDesc, 0x40);
        else strncpy(this->pDescription, "Unknown Memory Pool", 0x40);
    }
}

// FUNCTION PC1.2.1 0x00402400 XB1.2.1 0x821117D8 PC1.2 0x00402410 PC1.1 0x00402480 PC1.0 0x00402400 XB1.0 ?.
MemoryPool::~MemoryPool()
{
    if (pHeap)
    {
        VirtualFree((void*)pHeap, 0, MEM_RELEASE);
        MemoryPool::pMemoryPoolsBySize[iAlignedBlockSize >> 2] = 0;
        UInt32 count = iPoolSize >> 24;
        if (iPoolSize & 0xFFFFFF) ++count;
        UInt32 start = pHeap >> 24;
        for (UInt32 i = 0; i < count; ++i) g_apPoolsByAddress[start + i] = 0;
    }
    delete[] pPageRefCount;
}

// Takes a block from the pool, committing a new page when none is free.
// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x00402480 XB1.2.1 0x82111F70 PC1.2 0x00402490 PC1.1 0x004024F0 PC1.0 0x00402470 XB1.0 ?.
void* MemoryPool::Allocate()
{
    if (!pFreeHead)
    {
        UInt32 page = (UInt32)-1;
        for (UInt32 i = 0; i < iNumPages; i++)
        {
            if (pPageRefCount[i] == 0xFFFF)
            {
                page = i;
                break;
            }
        }
        if (page == (UInt32)-1)
            return 0;
        UInt8* memory = (UInt8*)(pHeap + (page << POOL_PAGE_SHIFT));
        UInt32 perPage = POOL_PAGE_SIZE / iAlignedBlockSize;
        MEMORYSTATUS status;
        GlobalMemoryStatus(&status);
#if OBLIVION_VERSION >= OBLIVION_1_1_425
        if (status.dwAvailPhys < 4 * POOL_PAGE_SIZE)
#else
        if (status.dwAvailPhys < 0x1000) // 1.0 warns below one page (cmp 0x1000); 1.1 and 1.2 below four
#endif
        {
            g_kMemoryProblemLock.Enter("MemoryHeap::MemoryProblem");
#ifdef XENON  // Xbox keeps the callback in the form heap
            if (g_formHeap.pfnCallback)
                ((MemoryHeapCallback)g_formHeap.pfnCallback)(0, 4 * POOL_PAGE_SIZE, g_uiMemoryProblemResult);
#elif OBLIVION_VERSION >= OBLIVION_1_2_0214
            if (g_memoryHeapCallback)
                g_memoryHeapCallback(0, 4 * POOL_PAGE_SIZE, g_uiMemoryProblemResult);
#else
            if (g_formHeap.pfnCallback)
#if OBLIVION_VERSION >= OBLIVION_1_1_425
                ((MemoryHeapCallback)g_formHeap.pfnCallback)(0, 0x4000, g_formHeap.uiProblemResult);
#else
                ((MemoryHeapCallback)g_formHeap.pfnCallback)(0, 0x1000, g_formHeap.uiProblemResult);
#endif
#endif
            g_kMemoryProblemLock.Leave();
        }
        if (!VirtualAlloc(memory, POOL_PAGE_SIZE, MEM_COMMIT | POOL_ALLOC_FLAGS, PAGE_READWRITE))
            return 0;
        pPageRefCount[page] = 0;
        for (UInt32 j = 0; j < perPage; j++)
        {
            FreePoolBlock* node = (FreePoolBlock*)(memory + iAlignedBlockSize * j);
            node->pPrevious = 0;
            node->pNext = pFreeHead;
            if (pFreeHead)
                pFreeHead->pPrevious = node;
            pFreeHead = node;
            iNumFreeBlocks++;
        }
        iNumCommittedPages++;
        if (iNumCommittedPages > iHighCommitedPages)
            iHighCommitedPages = iNumCommittedPages;
    }
    FreePoolBlock* result = 0;
    if (pFreeHead)
    {
        result = pFreeHead;
        FreePoolBlock* pBlock = pFreeHead;
        pFreeHead = pFreeHead->pNext;
        {
            if (pBlock->pPrevious)
                pBlock->pPrevious->pNext = pBlock->pNext;
            if (pBlock->pNext)
                pBlock->pNext->pPrevious = pBlock->pPrevious;
            iNumFreeBlocks--;
        }
        UInt32 uiPage = ((uintptr_t)result - pHeap) >> POOL_PAGE_SHIFT;
        pPageRefCount[uiPage]++;
    }
    return result;
}

// Returns a block to the pool.
// Name & args src: FNV PDB.
// FUNCTION PC1.2.1 0x00402600 XB1.2.1 ? PC1.2 0x00402610 PC1.1 0x00402690 PC1.0 0x00402610 XB1.0 ?.
void MemoryPool::Free(void* apPointer)
{
    if (apPointer)
    {
        FreePoolBlock* node = (FreePoolBlock*)apPointer;
        node->pPrevious = 0;
        node->pNext = pFreeHead;
        if (pFreeHead)
            pFreeHead->pPrevious = node;
        pFreeHead = node;
        iNumFreeBlocks++;
        pPageRefCount[((uintptr_t)node - pHeap) >> POOL_PAGE_SHIFT]--;
    }
}

// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x00402640 XB1.2.1 0x82112170 PC1.2 0x00402650 PC1.1 0x004026E0 PC1.0 0x00402660 XB1.0 ?.
void MemoryPool::FreeUnusedPages()
{
#if OBLIVION_VERSION >= OBLIVION_1_1_425
    g_kHeapLock.Enter("MemoryPool::FreeUnusedPagesForAllPools()");
#endif
    bool sorted = false;
    for (UInt32 i = 0; i < iNumPages; i++)
    {
        if (pPageRefCount[i] == 0)
        {
            if (!sorted)
            {
                if (iNumFreeBlocks >= 2)
                    pFreeHead = MergeSortList(pFreeHead);
                sorted = true;
            }
            FreePoolBlock* first = (FreePoolBlock*)(pHeap + (i << POOL_PAGE_SHIFT));
            UInt32 perPage = POOL_PAGE_SIZE / iAlignedBlockSize;
            FreePoolBlock* last = (FreePoolBlock*)((UInt8*)first + (perPage - 1) * iAlignedBlockSize);
            if (first->pPrevious)
                first->pPrevious->pNext = last->pNext;
            else
                pFreeHead = last->pNext;
            if (last->pNext)
                last->pNext->pPrevious = first->pPrevious;
            iNumFreeBlocks -= perPage;
            VirtualFree(first, POOL_PAGE_SIZE, MEM_DECOMMIT);
            pPageRefCount[i] = 0xFFFF;
            iNumCommittedPages--;
        }
    }
#if OBLIVION_VERSION >= OBLIVION_1_1_425
    g_kHeapLock.Leave();
#endif
}

// Clears the memory pool tables.
// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x00402170 XB1.2.1 ? PC1.2 0x00402180 PC1.1 0x00402230 PC1.0 0x004021B0 XB1.0 ?.
void MemoryPool::InitPools()
{
    for (UInt32 i = 0; i < 0x81; ++i)
        MemoryPool::pMemoryPoolsBySize[i] = 0;
    for (UInt32 i = 0; i < 0x100; ++i)
        g_apPoolsByAddress[i] = 0;
}

// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x004027A0 XB1.2.1 ? PC1.2 0x004027B0 PC1.1 0x00402850 PC1.0 0x00402790 XB1.0 ?.
void MemoryPool::DeletePools()
{
    for (UInt32 i = 0; i < 0x81; i++)
        delete MemoryPool::pMemoryPoolsBySize[i];
}
