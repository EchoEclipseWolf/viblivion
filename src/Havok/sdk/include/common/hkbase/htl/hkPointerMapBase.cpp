// File src: TDU PDB (d:/eden-prog/games/testdrive/dev/libs/xenon/middleware/havok3.1.1/include/common/hkbase/htl/hkpointermapbase.h).
/* Havok 3.1 hkPointerMapBase<T> (hkbase/htl/hkPointerMapBase.h): open-addressing map, keys in m_elem[0..hashMod],
   values in m_elem[hashMod+1..]; explicitly instantiated for hkUlong. */

#include <hkbase/htl/hkPointerMapBase.h>
#include <hkbase/string/hkString.h>

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008B0D00 XB1.2.1 ? PC1.2 0x00709150 PC1.1 0x00758560 PC1.0 0x00758550 XB1.0 ?.
template <typename T>
Dummy* hkPointerMapBase<T>::getIterator() const
{
	int i = 0;
	while (i <= m_hashMod && m_elem[i] == 0)
	{
		i++;
	}
	return (Dummy*)i;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008B0D20 XB1.2.1 ? PC1.2 0x00709170 PC1.1 0x00758580 PC1.0 0x00758570 XB1.0 ?.
template <typename T>
T hkPointerMapBase<T>::getKey(Dummy* it) const
{
	return m_elem[(hkUlong)it];
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008B0D30 XB1.2.1 ? PC1.2 F0x0079ACF0 PC1.1 F0x008358E0 PC1.0 0x00758580 XB1.0 ?.
// FUNCTION PC1.2.1 0x008B0DD0 XB1.2.1 ? PC1.2 0x007091E0 PC1.1 0x007585F0 PC1.0 0x00758600 XB1.0 ?.
template <typename T>
T hkPointerMapBase<T>::getValue(Dummy* it) const
{
	return m_elem[m_hashMod + (int)it + 1];
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008B0DF0 XB1.2.1 0x827BE068 PC1.2 0x00709200 PC1.1 0x00758610 PC1.0 0x00758620 XB1.0 ?.
template <typename T>
void hkPointerMapBase<T>::setValue(Dummy* it, T val)
{
	m_elem[m_hashMod + (int)it + 1] = val;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008B0D50 XB1.2.1 ? PC1.2 0x00709180 PC1.1 0x00758590 PC1.0 0x007585A0 XB1.0 ?.
template <typename T>
Dummy* hkPointerMapBase<T>::getNext(Dummy* it) const
{
	int i = (int)it + 1;
	while (i <= m_hashMod && m_elem[i] == 0)
	{
		i++;
	}
	return (Dummy*)i;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008B0D80 XB1.2.1 0x8286D170 PC1.2 0x00709220 PC1.1 F0x00835950 PC1.0 0x00758640 XB1.0 ?.
template <typename T>
hkBool hkPointerMapBase<T>::isValid(Dummy* it) const
{
	return (int)it <= m_hashMod;
}

// FUNCTION PC1.2.1 0x008B0E60 XB1.2.1 0x8282F740 PC1.2 0x00709290 PC1.1 0x00758680 PC1.0 0x007586B0 XB1.0 ?.
template <typename T>
hkPointerMapBase<T>::~hkPointerMapBase()
{
	hkMemory::getInstance().deallocateChunk(m_elem, (m_hashMod + 1) * 2 * sizeof(T), HK_MEMORY_CLASS_ARRAY);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008B1060 XB1.2.1 0x827BE460 PC1.2 0x00709490 PC1.1 0x00758880 PC1.0 0x007588B0 XB1.0 ?.
// FUNCTION PC1.2.1 0x008B14B0 XB1.2.1 0x827BE840 PC1.2 0x007098E0 PC1.1 0x00758CD0 PC1.0 0x00758D00 XB1.0 ?.
template <typename T>
void hkPointerMapBase<T>::resizeTable(int newCapacity)
{
	const int oldCapacity = m_hashMod + 1;
	T* oldElements = m_elem;

	m_elem = static_cast<T*>(hkMemory::getInstance().allocateChunk(newCapacity * 2 * sizeof(T), HK_MEMORY_CLASS_ARRAY));
	hkString::memSet(m_elem, 0, newCapacity * sizeof(T));
	m_numElems = 0;
	m_hashMod = newCapacity - 1;

	int index = 0;
	if (oldCapacity > 0)
	{
		T* oldValues = oldElements + oldCapacity;
		do
		{
			if (oldElements[index] != 0)
			{
				insert(oldElements[index], *oldValues);
			}
			++index;
			++oldValues;
		}
		while (index < oldCapacity);
	}

	hkMemory::getInstance().deallocateChunk(oldElements, oldCapacity * 2 * sizeof(T), HK_MEMORY_CLASS_ARRAY);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008B0E80 XB1.2.1 0x827BE178 PC1.2 0x007092B0 PC1.1 0x007586A0 PC1.0 0x007586D0 XB1.0 ?.
template <typename T>
void hkPointerMapBase<T>::insert(T key, T val)
{
	if ((m_numElems + m_numElems) > m_hashMod)
	{
		resizeTable(m_hashMod + m_hashMod + 2);
	}

	T i = ((key >> 4) * 2654435761U) & m_hashMod;
	while (m_elem[i] != 0 && m_elem[i] != key)
	{
		i = (i + 1) & m_hashMod;
	}

	m_numElems += (m_elem[i] != key);
	m_elem[i] = key;
	m_elem[i + m_hashMod + 1] = val;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008B0F00 XB1.2.1 ? PC1.2 0x00709330 PC1.1 0x00758720 PC1.0 0x00758750 XB1.0 ?.
template <typename T>
Dummy* hkPointerMapBase<T>::findKey(T key) const
{
	T i = ((key >> 4) * 2654435761U) & m_hashMod;
	while (m_elem[i] != 0)
	{
		if (m_elem[i] == key)
		{
			return (Dummy*)i;
		}
		i = (i + 1) & m_hashMod;
	}
	return (Dummy*)(m_hashMod + 1);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008B0F40 XB1.2.1 0x827BE290 PC1.2 0x00709370 PC1.1 0x00758760 PC1.0 0x00758790 XB1.0 ?.
template <typename T>
hkResult hkPointerMapBase<T>::get(T key, T* out) const
{
	Dummy* it = findKey(key);
	if (isValid(it))
	{
		*out = getValue(it);
		return HK_SUCCESS;
	}
	return HK_FAILURE;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008B0FA0 XB1.2.1 ? PC1.2 0x007093D0 PC1.1 0x007587C0 PC1.0 0x007587F0 XB1.0 ?.
template <typename T>
void hkPointerMapBase<T>::remove(Dummy* it)
{
	T index = (T)it;
	--m_numElems;
	m_elem[index] = 0;

	T lo = (index + m_hashMod) & m_hashMod;
	while (m_elem[lo] != 0)
	{
		lo = (lo + m_hashMod) & m_hashMod;
	}
	lo = (lo + 1) & m_hashMod;

	T empty = index;
	for (index = (index + 1) & m_hashMod; m_elem[index] != 0; index = (index + 1) & m_hashMod)
	{
		T hash = ((m_elem[index] >> 4) * 2654435761U) & m_hashMod;

		if ((index >= lo) && (hash > empty))
		{
			continue;
		}
		else if ((index < empty) && (hash > empty || hash <= index))
		{
			continue;
		}
		else if (hash > empty && hash < lo)
		{
			continue;
		}

		m_elem[empty] = m_elem[index];
		m_elem[empty + m_hashMod + 1] = m_elem[index + m_hashMod + 1];
		m_elem[index] = 0;
		empty = index;
	}
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008B1570 XB1.2.1 ? PC1.2 0x007099A0 PC1.1 0x00758D90 PC1.0 0x00758DC0 XB1.0 ?.
template <typename T>
hkResult hkPointerMapBase<T>::remove(T key)
{
	Dummy* it = findKey(key);
	if (isValid(it))
	{
		remove(it);
		return HK_SUCCESS;
	}
	return HK_FAILURE;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008B0DA0 XB1.2.1 0x827BE000 PC1.2 0x007091B0 PC1.1 0x007585C0 PC1.0 0x007585D0 XB1.0 ?.
template <typename T>
void hkPointerMapBase<T>::clear()
{
	const int tableCapacity = m_hashMod + 1;
	hkString::memSet(m_elem, 0, 2 * tableCapacity * sizeof(T));
	m_numElems = 0;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008B1550 XB1.2.1 0x827BE960 PC1.2 0x00709980 PC1.1 0x00758D70 PC1.0 0x00758DA0 XB1.0 ?.
template <typename T>
T hkPointerMapBase<T>::getWithDefault(T key, T def) const
{
	T result = def;
	get(key, &result);
	return result;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008B15C0 XB1.2.1 ? PC1.2 0x007099F0 PC1.1 0x00758DE0 PC1.0 0x00758E10 XB1.0 ?.
// FUNCTION PC1.2.1 0x008B15E0 XB1.2.1 ? PC1.2 0x00709A10 PC1.1 0x00758E00 PC1.0 0x00758E30 XB1.0 ?.
template <typename T>
void hkPointerMapBase<T>::reserve(int numElements)
{
	numElements *= 3;
	int size = 4;
	while (size < numElements)
	{
		size *= 2;
	}
	resizeTable(size);
}

// FUNCTION PC1.2.1 0x008B0E10 XB1.2.1 0x827BE0D0 PC1.2 0x00709240 PC1.1 0x00758630 PC1.0 0x00758660 XB1.0 ?.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008B1100 XB1.2.1 0x827BE528 PC1.2 0x00709530 PC1.1 0x00758920 PC1.0 0x00758950 XB1.0 ?.
template <typename T>
hkPointerMapBase<T>::hkPointerMapBase()
{
	const int initialCapacity = 16;
	m_elem = static_cast<T*>(hkMemory::getInstance().allocateChunk(initialCapacity * 2 * sizeof(T), HK_MEMORY_CLASS_ARRAY));
	hkString::memSet(m_elem, 0, initialCapacity * 2 * sizeof(T));
	m_numElems = 0;
	m_hashMod = initialCapacity - 1;
	clear();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008B1150 XB1.2.1 ? PC1.2 0x00709580 PC1.1 0x00758970 PC1.0 0x007589A0 XB1.0 ?.
// FUNCTION PC1.2.1 0x008B1170 XB1.2.1 0x827BE5D0 PC1.2 0x007095A0 PC1.1 0x00758990 PC1.0 0x007589C0 XB1.0 ?.
// FUNCTION PC1.2.1 0x008B1250 XB1.2.1 ? PC1.2 0x00709680 PC1.1 0x00758A70 PC1.0 0x00758AA0 XB1.0 ?.
// FUNCTION PC1.2.1 0x008B12E0 XB1.2.1 ? PC1.2 0x00709710 PC1.1 0x00758B00 PC1.0 0x00758B30 XB1.0 ?.
// At the end: clang instantiates only the members defined above an explicit instantiation.
template class hkPointerMapBase<unsigned long>;
template class hkPointerMapBase<unsigned __int64>;
