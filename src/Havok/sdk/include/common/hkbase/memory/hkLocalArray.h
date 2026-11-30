// File src: inferred.
// hkArray backed by hkThreadMemory stack memory.
#ifndef HK_LOCAL_ARRAY_H
#define HK_LOCAL_ARRAY_H

#include <hkbase/htl/hkArray.h>

// Type location src: FNV PDB.
template <typename T>
class hkLocalArray : public hkArray<T>
{
public:
	// Name src: TDU PDB.
	// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
	HK_FORCE_INLINE hkLocalArray(int size)
	{
		this->m_data = static_cast<T*>(hkThreadMemory::getInstance().allocateStack(size * sizeof(T)));
		this->m_capacityAndFlags = size | hkArray<T>::DONT_DEALLOCATE_FLAG;
		m_localMemory = this->m_data;
	}
	// Name src: TDU PDB.
	// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
	HK_FORCE_INLINE ~hkLocalArray()
	{
		void* memory = m_localMemory;
		hkThreadMemory::getInstance().deallocateStack(memory);
	}
private:
	T* m_localMemory;  // Name src: FNV PDB
};

#endif
