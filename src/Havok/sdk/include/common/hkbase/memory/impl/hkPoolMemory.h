// File src: OR PDB (W:/Altar/Oblivion/Sources/Havok/sdk/include/common/hkbase/memory/impl/hkPoolMemory.h).
#ifndef HK_SDK_COMMON_HKBASE_MEMORY_IMPL_HKPOOLMEMORY_H
#define HK_SDK_COMMON_HKBASE_MEMORY_IMPL_HKPOOLMEMORY_H
#include <hkbase/hkBase.h>
#include <hkmath/hkMath.h>
#include <hkbase/multithreaded/hkCriticalSection.h>
#include <hkbase/memory/hkMemory.h>
#include <hkbase/memoryclasses/hkMemoryClasses.h>
struct hkMemoryClassInfo;
struct hkMemoryStatistics;
class hkOstream;

// Type location src: TDU PDB.
// CLASS hkPoolMemory. Name src: TDU PDB
class hkPoolMemory : public hkMemory
{
public:
    // Type location src: inferred.
    struct MemoryElem
    {
    public:
        hkPoolMemory::MemoryElem* m_next;  // +0x0. Name src: OR PDB
    };
    // Type location src: inferred.
    struct hkMemoryPage
    {
    public:
        hkPoolMemory::hkMemoryPage* m_next;  // +0x0. Name src: OR PDB
        int m_pad[15];  // +0x4. Name src: inferred
    };
    virtual ~hkPoolMemory();
    virtual void* allocate(int, HK_MEMORY_CLASS);
    virtual void deallocate(void*);
    virtual void* alignedAllocate(int, int, HK_MEMORY_CLASS);
    virtual void alignedDeallocate(void*);
    virtual void* allocateChunk(int, HK_MEMORY_CLASS);
    virtual void deallocateChunk(void*, int, HK_MEMORY_CLASS);
    virtual void printStatistics(hkOstream*);
    virtual int getAllocatedSize(int);
    virtual void* allocateChunkByRow(int, HK_MEMORY_CLASS);
    virtual void deallocateChunkByRow(void*, int, HK_MEMORY_CLASS);
    virtual bool isAllocateChunkByRowSupported();
    virtual void getStatSynopsis(hkMemoryStatistics*);
protected:
public:
protected:
    hkPoolMemory::hkMemoryPage* m_allocated_memory_pages;  // +0x2C. Name src: OR PDB
    char* m_current_page_start;  // +0x30. Name src: OR PDB
    char* m_current_page_end;  // +0x34. Name src: OR PDB
    char* m_current_page_space;  // +0x38. Name src: OR PDB
    hkCriticalSection m_criticalSection;  // +0x3C. Name src: OR PDB
    hkPoolMemory::MemoryElem* m_free_list[17];  // +0x58. Name src: OR PDB
    int m_row_to_size_lut[17];  // +0x9C. Name src: OR PDB
    char m_small_size_to_row_lut[513];  // +0xE0. Name src: OR PDB
    int m_large_size_to_row_lut[8];  // +0x2E4. Name src: OR PDB
    int m_blocks_in_use[17];  // +0x304. Name src: OR PDB
};


#endif
