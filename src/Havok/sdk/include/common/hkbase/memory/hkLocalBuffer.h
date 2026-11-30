// File src: inferred.
// Only the data pointer is evidenced. Name src: TDU PDB.
#ifndef HK_SDK_COMMON_HKBASE_HTL_HKFIXEDARRAY_H
#define HK_SDK_COMMON_HKBASE_HTL_HKFIXEDARRAY_H
#include <hkbase/hkBase.h>
#include <hkbase/memory/hkThreadMemory.h>

// Type location src: FNV PDB.
// CLASS hkFixedArray. Name src: TDU PDB
template <typename T>
class hkFixedArray
{
public:
	// Name src: TDU PDB.
	// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
	HK_FORCE_INLINE T& operator[](int i) { return m_data[i]; }
	// Name src: TDU PDB.
	// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
	HK_FORCE_INLINE const T& operator[](int i) const { return m_data[i]; }
	// Name src: TDU PDB.
	// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
	HK_FORCE_INLINE T* begin() { return m_data; }
	T* m_data;  // Name src: FNV PDB
	int m_debugSize;  // +0x4
};

// A hkFixedArray on the thread-memory stack, freed at scope end. Name src: TH1 PDB.
// Type location src: FNV PDB.
template <typename T>
class hkLocalBuffer : public hkFixedArray<T>
{
public:
	// Name src: TDU PDB.
	// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
	HK_FORCE_INLINE hkLocalBuffer(int n)
	{
		this->m_data = hkAllocateStack<T>(n);
	}
	// Name src: OR PDB.
	// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
	HK_FORCE_INLINE ~hkLocalBuffer()
	{
		hkDeallocateStack(this->m_data);
	}
};

#endif
