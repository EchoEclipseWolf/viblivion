// File src: OR PDB (W:/Altar/Oblivion/Sources/Havok/sdk/include/common/hkbase/htl/hkObjectArray.h).
// Arrays of non-POD elements: growth copy-constructs into the new block, shrink destroys the tail, ctor/dtor per
// element.
#ifndef HK_OBJECT_ARRAY_H
#define HK_OBJECT_ARRAY_H

#include <hkbase/htl/hkArray.h>
#include <new>

// Type location src: TDU PDB.
template <typename T>
class hkObjectArray
{
public:
	typedef T* iterator;
	typedef const T* const_iterator;

	// Name src: TDU PDB.
	// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
	HK_FORCE_INLINE hkObjectArray() {}
	// Name src: TDU PDB.
	// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
	HK_FORCE_INLINE ~hkObjectArray()
	{
		int i = 0;
		for (int n = m_array.getSize(); n > 0; n--, i++)
		{
			T* e = m_array.begin() + i;
			e->~T();
		}
	}

	// Name src: TDU PDB.
	// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
	HK_FORCE_INLINE T& operator[](int i) { return m_array[i]; }
	// Name src: TDU PDB.
	// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
	HK_FORCE_INLINE const T& operator[](int i) const { return m_array[i]; }
	// Name src: TDU PDB.
	// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
	HK_FORCE_INLINE int getSize() const { return m_array.getSize(); }
	// Name src: Godfather PDB.
	// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
	HK_FORCE_INLINE int getCapacity() const { return m_array.getCapacity(); }
	// Name src: OR PDB.
	// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
	HK_FORCE_INLINE T* begin() { return m_array.begin(); }
	// Name src: OR PDB.
	// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
	HK_FORCE_INLINE const T* begin() const { return m_array.begin(); }

	// Name src: TDU PDB.
	// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
	HK_FORCE_INLINE void swap(hkObjectArray& a)
	{
		m_array.swap(a.m_array);
	}

	// Swap the contents into a temporary, grow through the hkArray reserve, copy-construct the old elements back; the
	// temporary's destructor releases the old block.
	// Name src: TDU PDB.
	// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
	HK_FORCE_INLINE void reserve(int n)
	{
		if (n > m_array.getCapacity())
		{
			const int cap2 = 2 * m_array.getCapacity();
			const int newCapacity = (n < cap2) ? cap2 : n;
			const int oldSize = m_array.getSize();
			hkObjectArray old;
			old.swap(*this);
			m_array.reserve(newCapacity);
			T* p = m_array.begin();
			for (int i = 0; i < oldSize; ++i)
			{
				new (p + i) T(old.m_array[i]);
			}
			m_array.setSizeUnchecked(oldSize);
		}
	}

	// Name src: TDU PDB.
	// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
	HK_FORCE_INLINE void setSize(int n)
	{
		int mysize = m_array.getSize();
		if (n < mysize)
		{
			for (int i = n; i < mysize; ++i)
			{
				m_array[i].~T();
			}
		}
		else
		{
			reserve(n);
			T* p = m_array.begin();
			for (int i = mysize; i < n; ++i)
			{
				new (p + i) T;
			}
		}
		m_array.setSizeUnchecked(n);
	}

public:
	hkArray<T> m_array;  // +0x0. Name src: inferred
};

#endif
