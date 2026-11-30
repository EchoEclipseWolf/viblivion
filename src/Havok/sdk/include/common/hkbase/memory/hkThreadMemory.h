// File src: OR PDB (W:/Altar/Oblivion/Sources/Havok/sdk/include/common/hkbase/memory/hkThreadMemory.h).
#ifndef HK_SDK_COMMON_HKBASE_MEMORY_HKTHREADMEMORY_H
#define HK_SDK_COMMON_HKBASE_MEMORY_HKTHREADMEMORY_H
#include <hkbase/types/hkBaseTypes.h>
#include <hkbase/memoryclasses/hkMemoryClasses.h>
class hkMemory;

// Type location src: FNV PDB.
// CLASS hkThreadMemory. Name src: TDU PDB
class hkThreadMemory
{
public:
    enum 
    {
        PAGE_ALIGN = 64, MEMORY_MAX_SMALL_ROW = 13, MEMORY_MAX_ALL_ROW = 17, MEMORY_MAX_SIZE_SMALL_BLOCK = 512, MEMORY_MAX_SIZE_LARGE_BLOCK = 8192, MEMORY_LARGE_BLOCK_RSHIFT_BITS = 10, MEMORY_SYSTEM_PAGE_SIZE = 8192, MEMORY_MAGIC_NUMBER = 54678068
    };
    // Type location src: inferred.
    struct MemoryElem
    {
    public:
        hkThreadMemory::MemoryElem* m_next;  // +0x0. Name src: OR PDB
    };
    // Type location src: inferred.
    struct Stack
    {
    public:
        // Name src: TDU PDB.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        HK_FORCE_INLINE Stack() : m_current(HK_NULL), m_prev(HK_NULL), m_base(reinterpret_cast<char*>(-1)), m_end(HK_NULL) {}
        int getFreeBytes();
        char* m_current;  // +0x0. Name src: OR PDB
        hkThreadMemory::Stack* m_prev;  // +0x4. Name src: OR PDB
        char* m_base;  // +0x8. Name src: OR PDB
        char* m_end;  // +0xC. Name src: OR PDB
    };
    hkThreadMemory(const hkThreadMemory&);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008A72A0 XB1.2.1 0x827B1560 PC1.2 0x006FF630 PC1.1 0x00744EF0 PC1.0 0x00744FE0 XB1.0 ?.
    __declspec(nothrow) hkThreadMemory(hkMemory*, int);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008A7560 XB1.2.1 0x827B18B8 PC1.2 0x006FF8F0 PC1.1 0x007451B0 PC1.0 0x007452A0 XB1.0 ?.
    void* allocateChunk(int, HK_MEMORY_CLASS);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008A75D0 XB1.2.1 0x827B1958 PC1.2 0x006FF960 PC1.1 0x00745220 PC1.0 0x00745310 XB1.0 ?.
    void deallocateChunk(void*, int, HK_MEMORY_CLASS);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE void* allocateChunkConstSize(int nbytes, HK_MEMORY_CLASS cl);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE void deallocateChunkConstSize(void* p, int nbytes, HK_MEMORY_CLASS cl);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE void* allocateStack(int size);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE void deallocateStack(void* p);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008A7220 XB1.2.1 ? PC1.2 0x006FF5B0 PC1.1 0x00744E70 PC1.0 0x00744F60 XB1.0 ?.
    virtual void setStackArea(void*, int);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static inline hkThreadMemory& getInstance()
    {
#if defined(HK_THREAD_MEMORY_NO_FALLBACK)
        // hkinternal and hkserialize configuration.
        return *s_instance;
#else
        hkThreadMemory* instance = s_instance;
        return instance ? *instance : *s_generalInstance;
#endif
    }
    __declspec(thread) static hkThreadMemory* s_instance;
    static hkThreadMemory* s_generalInstance;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008A7260 XB1.2.1 0x827B14F8 PC1.2 0x006FF5F0 PC1.1 0x00744EB0 PC1.0 0x00744FA0 XB1.0 ?.
    static void replaceInstance(hkThreadMemory*);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void addReference();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008A7210 XB1.2.1 ? PC1.2 0x006FF5A0 PC1.1 0x00744E60 PC1.0 0x00744F50 XB1.0 ?.
    void removeReference();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008A71B0 XB1.2.1 0x827B1418 PC1.2 0x006FF540 PC1.1 0x00744E00 PC1.0 0x00744EF0 XB1.0 ?.
    virtual void releaseCachedMemory();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008A7200 XB1.2.1 ? PC1.2 0x006FF590 PC1.1 0x00744E50 PC1.0 0x00744F40 XB1.0 ?.
    virtual ~hkThreadMemory();
protected:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008A7650 XB1.2.1 0x827B19F8 PC1.2 0x006FF9E0 PC1.1 0x007452A0 PC1.0 0x00745390 XB1.0 ?.
    virtual void* onStackOverflow(int);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008A76E0 XB1.2.1 0x827B1A80 PC1.2 0x006FFA70 PC1.1 0x00745330 PC1.0 0x00745420 XB1.0 ?.
    virtual void onStackUnderflow(void*);
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static HK_FORCE_INLINE int constSizeToRow(int size)
    {
        if (size <= 8) return 1;
        else if (size <= 16) return 2;
        else if (size <= 32) return 3;
        else if (size <= 48) return 4;
        else if (size <= 64) return 5;
        else if (size <= 96) return 6;
        else if (size <= 128) return 7;
        else if (size <= 160) return 8;
        else if (size <= 192) return 9;
        else if (size <= 256) return 10;
        else if (size <= 320) return 11;
        else if (size <= 512) return 12;
        else if (size <= 1024) return 13;
        else if (size <= 2048) return 14;
        else if (size <= 4096) return 15;
        else if (size <= 8192) return 16;
        __debugbreak();
        return -1;
    }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE int rowToSize(int row) const { return m_row_to_size_lut[row]; }
protected:
public:
    HK_ALIGN16(hkMemory* m_memory);  // +0x10
    int m_referenceCount;  // +0x14. Name src: OR PDB
    HK_ALIGN16(hkThreadMemory::Stack m_stack);  // +0x20
    int m_maxNumElemsOnFreeList;  // +0x30. Name src: OR PDB
    hkThreadMemory::MemoryElem* m_free_list[17];  // +0x34. Name src: OR PDB
    int m_num_free_blocks[17];  // +0x78. Name src: OR PDB
    int m_row_to_size_lut[17];  // +0xBC. Name src: OR PDB
    char m_small_size_to_row_lut[513];  // +0x100. Name src: OR PDB
    int m_large_size_to_row_lut[8];  // +0x304. Name src: OR PDB
};


#include <hkbase/memory/hkThreadMemory.inl>

#endif
