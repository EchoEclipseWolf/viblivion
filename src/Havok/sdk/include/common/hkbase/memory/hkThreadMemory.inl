// File src: OR PDB (W:/Altar/Oblivion/Sources/Havok/sdk/include/common/hkbase/memory/hkThreadmemory.inl).
/* constant-size chunk allocation through the per-thread free lists (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR users) */
#include <hkbase/memory/hkMemory.h>

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
HK_FORCE_INLINE void* hkThreadMemory::allocateChunkConstSize(int nbytes, HK_MEMORY_CLASS cl)
{
	const int row = constSizeToRow(nbytes);
	MemoryElem* elem = m_free_list[row];
	if (elem)
	{
		m_num_free_blocks[row]--;
		m_free_list[row] = elem->m_next;
		return elem;
	}
	return hkMemory::getInstance().allocateChunkByRow(row, cl);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
HK_FORCE_INLINE void hkThreadMemory::deallocateChunkConstSize(void* p, int nbytes, HK_MEMORY_CLASS cl)
{
	const int row = constSizeToRow(nbytes);
	if (m_num_free_blocks[row] < m_maxNumElemsOnFreeList)
	{
		m_num_free_blocks[row]++;
		MemoryElem* elem = static_cast<MemoryElem*>(p);
		elem->m_next = m_free_list[row];
		m_free_list[row] = elem;
	}
	else
	{
		hkMemory::getInstance().deallocateChunkByRow(p, row, cl);
	}
}

// hkThreadMemory.inl: bump allocator over m_stack.
// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
HK_FORCE_INLINE void* hkThreadMemory::allocateStack(int size)
{
    size = (size + 16) & ~15;
    char* cur = m_stack.m_current;
    char* next = cur + size;
    if (next <= m_stack.m_end)
    {
        m_stack.m_current = next;
        return cur;
    }
    return onStackOverflow(size);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
HK_FORCE_INLINE void hkThreadMemory::deallocateStack(void* p)
{
    m_stack.m_current = static_cast<char*>(p);
    if (p == m_stack.m_base)
    {
        onStackUnderflow(p);
    }
}

/* typed stack helpers */
// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
template <typename TYPE>
HK_FORCE_INLINE TYPE* HK_CALL hkAllocateStack(int n)
{
    return static_cast<TYPE*>(hkThreadMemory::getInstance().allocateStack(n * sizeof(TYPE)));
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
template <typename TYPE>
HK_FORCE_INLINE void HK_CALL hkDeallocateStack(TYPE* p)
{
    hkThreadMemory::getInstance().deallocateStack(p);
}
