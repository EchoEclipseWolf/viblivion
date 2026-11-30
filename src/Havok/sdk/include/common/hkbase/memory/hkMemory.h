// File src: OR PDB (W:/Altar/Oblivion/Sources/Havok/sdk/include/common/hkbase/memory/hkMemory.h).
#ifndef HK_SDK_COMMON_HKBASE_MEMORY_HKMEMORY_H
#define HK_SDK_COMMON_HKBASE_MEMORY_HKMEMORY_H
#include <hkbase/types/hkBaseTypes.h>
#include <hkbase/memoryclasses/hkMemoryClasses.h>
class hkOstream;

// Type location src: inferred.
struct hkMemoryStatistics
{
    // Name src: TDU PDB; the sum hkMemory::getAvailableMemory and the world watchdog test use.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE int getMemoryUsed() { return m_sysAllocsSize + m_pageMemoryUsed; }
    int m_numSysAllocs;  // +0x0. Name src: OR PDB
    int m_sysAllocsSize;  // +0x4. Name src: OR PDB
    int m_sysAllocsHighMark;  // +0x8. Name src: OR PDB
    int m_numPages;  // +0xC. Name src: OR PDB
    int m_sizeOfPage;  // +0x10. Name src: OR PDB
    int m_pageOverhead;  // +0x14. Name src: OR PDB
    int m_pageMemoryUsed;  // +0x18. Name src: OR PDB
};


// Type location src: OR PDB.
// CLASS hkMemory. Name src: TDU PDB
class hkMemory
{
public:
    // Type location src: inferred.
    enum MemoryState 
    {
        MEMORY_STATE_OK = 0, MEMORY_STATE_OUT_OF_MEMORY = 1
    };
    // Type location src: inferred.
    enum MemoryFill 
    {
        MEMORY_FILL_GUARD_AREA = 253, MEMORY_FILL_FREE_SPACE = 221, MEMORY_FILL_UNINITIALIZED = 205
    };
    hkMemory(const hkMemory&);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008A7060 XB1.2.1 ? PC1.2 0x006FF3F0 PC1.1 0x00744CC0 PC1.0 0x00744DB0 XB1.0 ?.
    hkMemory();
    virtual void* allocate(int, HK_MEMORY_CLASS) = 0;
    virtual void deallocate(void*) = 0;
    virtual void* alignedAllocate(int, int, HK_MEMORY_CLASS) = 0;
    virtual void alignedDeallocate(void*) = 0;
    virtual void* allocateChunk(int, HK_MEMORY_CLASS) = 0;
    virtual void deallocateChunk(void*, int, HK_MEMORY_CLASS) = 0;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008A7130 XB1.2.1 ? PC1.2 0x006FF4C0 PC1.1 0x00744D80 PC1.0 0x00744E70 XB1.0 ?.
    virtual void* allocateChunkByRow(int, HK_MEMORY_CLASS);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008A7170 XB1.2.1 0x827B13E0 PC1.2 0x006FF500 PC1.1 0x00744DC0 PC1.0 0x00744EB0 XB1.0 ?.
    virtual void deallocateChunkByRow(void*, int, HK_MEMORY_CLASS);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008A70E0 XB1.2.1 ? PC1.2 0x006FF470 PC1.1 F0x0055F310 PC1.0 F0x006E2710 XB1.0 ?.
    virtual bool isAllocateChunkByRowSupported();
    virtual void printStatistics(hkOstream*) = 0;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008A70C0 XB1.2.1 0x827B12F0 PC1.2 0x006FF450 PC1.1 0x00744D20 PC1.0 0x00744E10 XB1.0 ?.
    virtual int getAllocatedSize(int);
    virtual void getStatSynopsis(hkMemoryStatistics*) = 0;
    // Name src: TDU PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE hkMemoryStatistics& getMemoryStatistics() { return m_memoryStatistics; }
    /* same value, inverted test: the step functions' copies branch to the zero case */
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE int getAvailableMemory() { int used = m_memoryStatistics.m_sysAllocsSize + m_memoryStatistics.m_pageMemoryUsed; return (m_criticalMemoryLimit <= used) ? 0 : m_criticalMemoryLimit - used; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x008BC090 XB1.2.1 ? PC1.2 F0x00713740 PC1.1 F0x008460D0 PC1.0 F0x008059D0 XB1.0 ?.
    virtual hkBool isOk() const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static HK_FORCE_INLINE hkMemory& getInstance() { return *s_instance; }
protected:
    static hkMemory* s_instance;
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008A70F0 XB1.2.1 0x827B1310 PC1.2 0x006FF480 PC1.1 0x00744D40 PC1.0 0x00744E30 XB1.0 ?.
    static void HK_CALL replaceInstance(hkMemory* m);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE void addReference() { ++m_referenceCount; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE void removeReference() { if (--m_referenceCount == 0) delete this; }
protected:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    virtual ~hkMemory() {}
public:
    hkMemory::MemoryState m_memoryState;  // +0x4. Name src: OR PDB
    int m_criticalMemoryLimit;  // +0x8. Name src: OR PDB
protected:
    int m_referenceCount;  // +0xC. Name src: OR PDB
    hkMemoryStatistics m_memoryStatistics;  // +0x10. Name src: OR PDB
};


// Name src: FNV PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
template <typename TYPE>
HK_FORCE_INLINE TYPE* HK_CALL hkAllocateChunk(int numObjects, HK_MEMORY_CLASS memoryClass)
{
	return static_cast<TYPE*>(hkMemory::getInstance().allocateChunk(numObjects * sizeof(TYPE), memoryClass));
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00533E60 XB1.2.1 0x827B1398 PC1.2 0x00713740 PC1.1 0x008460D0 PC1.0 0x008059D0 XB1.0 ?.

template <typename TYPE>
HK_FORCE_INLINE void HK_CALL hkDeallocate(TYPE* p)
{
	hkMemory::getInstance().deallocate(static_cast<void*>(p));
}

#endif
