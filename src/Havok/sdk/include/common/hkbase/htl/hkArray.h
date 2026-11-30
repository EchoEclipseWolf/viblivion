// File src: OR PDB (W:/Altar/Oblivion/Sources/Havok/sdk/include/common/hkbase/htl/hkArray.h).
// x86: m_data, m_size, m_capacityAndFlags.
#ifndef HK_ARRAY_H
#define HK_ARRAY_H

#include <hkbase/memory/hkThreadMemory.h>
#include <hkbase/types/hkBaseTypes.h>

// Type location src: inferred.
struct hkArrayUtil
{
	// Name src: OR PDB. Args src: FNV PDB.
	// FUNCTION PC1.2.1 0x008A6E40 XB1.2.1 0x827B1AB0 PC1.2 0x006FF1D0 PC1.1 0x00749550 PC1.0 0x007495F0 XB1.0 ?.
	static void HK_CALL _reserve(void* array, int numElem, int sizeElem);
	// Name src: OR PDB. Args src: FNV PDB.
	// FUNCTION PC1.2.1 0x008A6EE0 XB1.2.1 0x827B1B58 PC1.2 0x006FF270 PC1.1 0x007495F0 PC1.0 0x00749690 XB1.0 ?.
	static void HK_CALL _reserveMore(void* array, int sizeElem);
	// Name src: OR PDB. Args src: FNV PDB.
	// FUNCTION PC1.2.1 0x008A6F90 XB1.2.1 0x827B1C10 PC1.2 0x006FF320 PC1.1 0x007496A0 PC1.0 0x00749740 XB1.0 ?.
	static void HK_CALL _reduce(void* array, int sizeElem, char* inplaceMem, int requestedCapacity);
};

// Type location src: OR PDB.
template <typename T>
class hkArray
{
public:
	static HK_FORCE_INLINE void* operator new(hk_size_t nbytes);
	static HK_FORCE_INLINE void operator delete(void* p);
	static HK_FORCE_INLINE void* operator new(hk_size_t, void* p);
	static HK_FORCE_INLINE void operator delete(void*, void*);
	static HK_FORCE_INLINE void* operator new[](hk_size_t nbytes);
	static HK_FORCE_INLINE void operator delete[](void* p);
	static HK_FORCE_INLINE void* operator new[](hk_size_t, void* p);
	static HK_FORCE_INLINE void operator delete[](void*, void*);

	HK_FORCE_INLINE hkArray();
	HK_FORCE_INLINE explicit hkArray(int size);
	HK_FORCE_INLINE hkArray(int size, const T& fill);
	HK_FORCE_INLINE hkArray(T* buffer, int size, int capacity);
	HK_FORCE_INLINE hkArray(const hkArray& a);
	HK_FORCE_INLINE hkArray(hkFinishLoadedObjectFlag);
	HK_FORCE_INLINE hkArray& operator=(const hkArray& a);
	HK_FORCE_INLINE ~hkArray();

	HK_FORCE_INLINE T& operator[](int i);
	HK_FORCE_INLINE const T& operator[](int i) const;
	HK_FORCE_INLINE T& back();
	HK_FORCE_INLINE const T& back() const;
	HK_FORCE_INLINE int getSize() const;
	HK_FORCE_INLINE int getCapacity() const;
	HK_FORCE_INLINE hkBool isEmpty() const;
	HK_FORCE_INLINE void clear();
	HK_FORCE_INLINE void clearAndDeallocate();
	HK_FORCE_INLINE void optimizeCapacity(int numFreeElemsLeft);
	HK_FORCE_INLINE void removeAt(int index);
	HK_FORCE_INLINE void removeAtAndCopy(int index);
	HK_FORCE_INLINE int indexOf(const T& t) const;
	HK_FORCE_INLINE int lastIndexOf(const T& t) const;
	HK_FORCE_INLINE void popBack(int numElemsToRemove = 1);
	HK_FORCE_INLINE hkArray getSubarray(int startIndex, int numElems);
	HK_FORCE_INLINE void pushBack(const T& e);
	HK_FORCE_INLINE void pushBackUnchecked(const T& e);
	HK_FORCE_INLINE void reserve(int n);
	HK_FORCE_INLINE void reserveExactly(int n);
	HK_FORCE_INLINE void setSize(int n);
	HK_FORCE_INLINE void setSize(int n, const T& fill);
	// Name src: TDU PDB.
	// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
	void setSizeUnchecked(int n);
	HK_FORCE_INLINE hkBool isLocked();
	HK_FORCE_INLINE T& expandOne();
	HK_FORCE_INLINE T* expandBy(int n);
	HK_FORCE_INLINE T* expandByUnchecked(int n);
	HK_FORCE_INLINE T* expandAt(int index, int numToInsert);
	void insertAt(int index, const T& t);
	void insertAt(int index, const hkArray& source);
	HK_FORCE_INLINE void swap(hkArray& a);
	typedef T* iterator;
	typedef const T* const_iterator;
	HK_FORCE_INLINE T* begin();
	HK_FORCE_INLINE const T* begin() const;
	HK_FORCE_INLINE T* end();
	HK_FORCE_INLINE const T* end() const;
	static HK_FORCE_INLINE void HK_CALL copy(T* dst, const T* src, int n);
	static HK_FORCE_INLINE void copyBackwards(T* dst, const T* src, int n);
	enum
	{
		CAPACITY_MASK = 0x3fffffff,
		DONT_DEALLOCATE_FLAG = 0x80000000,
		LOCKED_FLAG = 0x40000000
	};
	HK_FORCE_INLINE void releaseMemory();

	T* m_data;  // Name src: OR PDB
	int m_size;  // Name src: OR PDB
	int m_capacityAndFlags;  // Name src: OR PDB
};

// Type location src: FNV PDB.
template <typename T, unsigned N>
class hkInplaceArray : public hkArray<T>
{
public:
	HK_FORCE_INLINE hkInplaceArray();
	HK_FORCE_INLINE ~hkInplaceArray();
	T m_storage[N];  // Name src: OR PDB
};

// Type location src: FNV PDB.
template <typename T, unsigned N>
class hkInplaceArrayAligned16 : public hkArray<T>
{
public:
	HK_FORCE_INLINE hkInplaceArrayAligned16();
	HK_ALIGN16(char m_storage[N * sizeof(T)]);
};

#include <hkbase/htl/hkArray.inl>

#endif
