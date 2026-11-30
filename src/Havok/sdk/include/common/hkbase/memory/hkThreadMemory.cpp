// File src: TDU PDB (d:/eden-prog/games/testdrive/dev/libs/xenon/middleware/havok3.1.1/include/common/hkbase/memory/hkthreadmemory.h).

#include <hkbase/debugutil/hkMonitorStream.h>
#include <hkbase/debugutil/hkStatisticsCollector.h>
#include <hkbase/memory/hkMemory.h>
#include <hkbase/memory/hkThreadMemory.h>

// GLOBAL PC1.2.1 0x00BA7D9C XB1.2.1 ? PC1.2 0x00B9C79C PC1.1 0x00B630EC PC1.0 0x00B4946C XB1.0 ?. Name src: OR PDB
hkThreadMemory* hkThreadMemory::s_generalInstance;


// FUNCTION PC1.2.1 0x008A7530 XB1.2.1 0x827B1860 PC1.2 0x006FF8C0 PC1.1 0x00745180 PC1.0 0x00745270 XB1.0 ?.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008A7200 XB1.2.1 ? PC1.2 0x006FF590 PC1.1 0x00744E50 PC1.0 0x00744F40 XB1.0 ?.
hkThreadMemory::~hkThreadMemory()
{
    releaseCachedMemory();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008A7210 XB1.2.1 ? PC1.2 0x006FF5A0 PC1.1 0x00744E60 PC1.0 0x00744F50 XB1.0 ?.
void hkThreadMemory::removeReference()
{
    --m_referenceCount;
    if (m_referenceCount == 0)
        delete this;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void hkThreadMemory::addReference()
{
    ++m_referenceCount;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008A7260 XB1.2.1 0x827B14F8 PC1.2 0x006FF5F0 PC1.1 0x00744EB0 PC1.0 0x00744FA0 XB1.0 ?.
void HK_CALL hkThreadMemory::replaceInstance(hkThreadMemory* memory)
{
    if (memory)
        memory->addReference();

    hkThreadMemory* current = s_instance;
    if (current)
        current->removeReference();

    s_instance = memory;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008A7220 XB1.2.1 ? PC1.2 0x006FF5B0 PC1.1 0x00744E70 PC1.0 0x00744F60 XB1.0 ?.
void hkThreadMemory::setStackArea(void* buffer, int byteCount)
{
    unsigned int alignOffset = reinterpret_cast<unsigned int>(buffer) & 15;
    m_stack.m_base = reinterpret_cast<char*>(-1);
    if (alignOffset != 0)
    {
        m_stack.m_current = static_cast<char*>(buffer) + 16 - alignOffset;
        m_stack.m_end = m_stack.m_current + (byteCount - alignOffset);
    }
    else
    {
        m_stack.m_current = static_cast<char*>(buffer);
        m_stack.m_end = m_stack.m_current + byteCount;
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008A7650 XB1.2.1 0x827B19F8 PC1.2 0x006FF9E0 PC1.1 0x007452A0 PC1.0 0x00745390 XB1.0 ?.
void* hkThreadMemory::onStackOverflow(int nbytes)
{
	int allocationSize = nbytes + 1024;
	if (allocationSize <= 4096)
	{
		allocationSize = 4096;
	}
	Stack* savedStack = static_cast<Stack*>(hkThreadMemory::getInstance().allocateChunk(allocationSize + sizeof(Stack), HK_MEMORY_CLASS_ARRAY));
	*savedStack = m_stack;
	m_stack.m_base = reinterpret_cast<char*>(savedStack + 1);
	m_stack.m_current = m_stack.m_base + nbytes;
	m_stack.m_end = m_stack.m_base + allocationSize;
	m_stack.m_prev = savedStack;
	return m_stack.m_base;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008A76E0 XB1.2.1 0x827B1A80 PC1.2 0x006FFA70 PC1.1 0x00745330 PC1.0 0x00745420 XB1.0 ?.
void hkThreadMemory::onStackUnderflow(void*)
{
    Stack* savedStack = reinterpret_cast<Stack*>(m_stack.m_base) - 1;
    int allocationSize = static_cast<int>(m_stack.m_end - m_stack.m_base) + sizeof(Stack);
    m_stack = *savedStack;
    deallocateChunk(savedStack, allocationSize, HK_MEMORY_CLASS_ARRAY);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008A71B0 XB1.2.1 0x827B1418 PC1.2 0x006FF540 PC1.1 0x00744E00 PC1.0 0x00744EF0 XB1.0 ?.
void hkThreadMemory::releaseCachedMemory()
{
    for (int row = 16; row >= 0; --row)
    {
        while (m_free_list[row])
        {
            hkThreadMemory::MemoryElem* memory = m_free_list[row];
            m_free_list[row] = memory->m_next;
            m_memory->deallocateChunkByRow(memory, row, HK_MEMORY_CLASS_BASE);
        }

        m_free_list[row] = 0;
        m_num_free_blocks[row] = 0;
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008A7560 XB1.2.1 0x827B18B8 PC1.2 0x006FF8F0 PC1.1 0x007451B0 PC1.0 0x007452A0 XB1.0 ?.
void* hkThreadMemory::allocateChunk(int byteCount, HK_MEMORY_CLASS memoryClass)
{
    if (byteCount <= 8192 && m_maxNumElemsOnFreeList != 0)
    {
        int row;
        if (byteCount <= 512)
            row = m_small_size_to_row_lut[byteCount];
        else
            row = m_large_size_to_row_lut[(byteCount - 1) >> 10];

        hkThreadMemory::MemoryElem* memory = m_free_list[row];
        if (memory)
        {
            --m_num_free_blocks[row];
            m_free_list[row] = memory->m_next;
            return memory;
        }

        return m_memory->allocateChunkByRow(row, memoryClass);
    }

    return m_memory->allocateChunk(byteCount, memoryClass);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008A75D0 XB1.2.1 0x827B1958 PC1.2 0x006FF960 PC1.1 0x00745220 PC1.0 0x00745310 XB1.0 ?.
void hkThreadMemory::deallocateChunk(void* memory, int byteCount, HK_MEMORY_CLASS memoryClass)
{
    if (byteCount <= 8192 && m_maxNumElemsOnFreeList != 0)
    {
        int row;
        if (byteCount <= 512)
            row = m_small_size_to_row_lut[byteCount];
        else
            row = m_large_size_to_row_lut[(byteCount - 1) >> 10];

        int count = m_num_free_blocks[row];
        if (count < m_maxNumElemsOnFreeList)
        {
            m_num_free_blocks[row] = count + 1;
            static_cast<MemoryElem*>(memory)->m_next = m_free_list[row];
            m_free_list[row] = static_cast<MemoryElem*>(memory);
            return;
        }

        m_memory->deallocateChunkByRow(memory, row, memoryClass);
        return;
    }

    m_memory->deallocateChunk(memory, byteCount, memoryClass);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008A72A0 XB1.2.1 0x827B1560 PC1.2 0x006FF630 PC1.1 0x00744EF0 PC1.0 0x00744FE0 XB1.0 ?.
__declspec(nothrow) hkThreadMemory::hkThreadMemory(hkMemory* memory, int maxNumElementsOnFreeList)
    : m_referenceCount(1)
{
    m_memory = memory;
    m_maxNumElemsOnFreeList = memory->isAllocateChunkByRowSupported() ? maxNumElementsOnFreeList : 0;

    for (int row = 16; row >= 0; --row)
    {
        m_free_list[row] = 0;
        m_num_free_blocks[row] = 0;
    }

    for (int size = 0; size <= 512; ++size)
    {
        int row = constSizeToRow(size);
        m_small_size_to_row_lut[size] = static_cast<signed char>(row);
        m_row_to_size_lut[row] = size;
    }

    for (int size = 1024, index = 0; size < 9216; size += 1024, ++index)
    {
        int row = constSizeToRow(size);
        m_large_size_to_row_lut[index] = row;
        m_row_to_size_lut[row] = size;
    }
}

__declspec(thread) hkThreadMemory* hkThreadMemory::s_instance;
