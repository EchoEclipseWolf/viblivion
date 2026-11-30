// File src: OR PDB (W:/Altar/Oblivion/Sources/Havok/sdk/include/common/hkbase/htl/hkArray.inl).

// Name src: TH1 PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
template <typename T> HK_FORCE_INLINE
void* hkArray<T>::operator new(hk_size_t nbytes)
{
    return hkMemory::getInstance().allocateChunk(nbytes, HK_MEMORY_CLASS_ARRAY);
}

// Name src: TH1 PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
template <typename T> HK_FORCE_INLINE
void hkArray<T>::operator delete(void* p)
{
    hkMemory::getInstance().deallocateChunk(p, sizeof(hkArray<T>), HK_MEMORY_CLASS_ARRAY);
}

// Name src: TH1 PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
template <typename T> HK_FORCE_INLINE
void* hkArray<T>::operator new(hk_size_t, void* p)
{
    return p;
}

// Name src: TH1 PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
template <typename T> HK_FORCE_INLINE
void hkArray<T>::operator delete(void*, void*)
{
}

// Name src: TDU PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
template <typename T> HK_FORCE_INLINE
hkArray<T>::hkArray()
    : m_data(HK_NULL), m_size(0), m_capacityAndFlags(DONT_DEALLOCATE_FLAG)
{
}

/* serialized arrays are already in place */
// Name src: TDU PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
template <typename T> HK_FORCE_INLINE
hkArray<T>::hkArray(hkFinishLoadedObjectFlag)
{
}

// Preallocated, size == capacity.
// Name src: TDU PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
template <typename T> HK_FORCE_INLINE
hkArray<T>::hkArray(int size)
    : m_data(static_cast<T*>(hkThreadMemory::getInstance().allocateChunk(size * sizeof(T), HK_MEMORY_CLASS_ARRAY))), m_size(size), m_capacityAndFlags(size)
{
}

// Name src: TDU PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
template <typename T> HK_FORCE_INLINE
hkArray<T>::hkArray(T* buffer, int size, int capacity)
    : m_data(buffer), m_size(size), m_capacityAndFlags(capacity | DONT_DEALLOCATE_FLAG)
{
}

// Free the storage unless it is not owned.
// Name src: TDU PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
template <typename T> HK_FORCE_INLINE
void hkArray<T>::releaseMemory()
{
	if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
	{
		hkThreadMemory::getInstance().deallocateChunk(m_data, getCapacity() * sizeof(T), HK_MEMORY_CLASS_ARRAY);
	}
}

// Name src: TDU PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
template <typename T> HK_FORCE_INLINE
hkArray<T>::~hkArray()
{
	releaseMemory();
}

// Free the storage (unless not owned) and reset to an empty unowned array, keeping the LOCKED flag.
// Name src: TDU PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
template <typename T> HK_FORCE_INLINE
void hkArray<T>::clearAndDeallocate()
{
	releaseMemory();
	m_data = HK_NULL;
	m_size = 0;
	m_capacityAndFlags = (m_capacityAndFlags & (DONT_DEALLOCATE_FLAG | LOCKED_FLAG)) | DONT_DEALLOCATE_FLAG;
}

// Deep copy: reallocate only when the capacity is too small, keep the LOCKED flag.
// Name src: TDU PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
template <typename T> HK_FORCE_INLINE
void HK_CALL hkArray<T>::copy(T* dst, const T* src, int n)
{
	for (int i = 0; i < n; ++i)
	{
		dst[i] = src[i];
	}
}

// Deep copy into a fresh block sized to the source.
// Name src: TDU PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
template <typename T> HK_FORCE_INLINE
hkArray<T>::hkArray(const hkArray& a)
{
	m_data = static_cast<T*>(hkThreadMemory::getInstance().allocateChunk(a.m_size * sizeof(T), HK_MEMORY_CLASS_ARRAY));
	m_size = a.m_size;
	m_capacityAndFlags = a.m_size;
	copy(m_data, a.m_data, a.m_size);
}

// Name src: TDU PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
template <typename T> HK_FORCE_INLINE
hkArray<T>& hkArray<T>::operator=(const hkArray& a)
{
	if ((m_capacityAndFlags & CAPACITY_MASK) < a.m_size)
	{
		if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
		{
			hkThreadMemory::getInstance().deallocateChunk(m_data, (m_capacityAndFlags & CAPACITY_MASK) * sizeof(T), HK_MEMORY_CLASS_ARRAY);
		}
		m_data = static_cast<T*>(hkThreadMemory::getInstance().allocateChunk(a.m_size * sizeof(T), HK_MEMORY_CLASS_ARRAY));
		m_capacityAndFlags = a.m_size | (m_capacityAndFlags & LOCKED_FLAG);
	}
	m_size = a.m_size;
	copy(m_data, a.m_data, m_size);
	return *this;
}

// Exchange storage with another array.
// Name src: TDU PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
template <typename T> HK_FORCE_INLINE
void hkArray<T>::swap(hkArray& a)
{
	T* d = m_data; m_data = a.m_data; a.m_data = d;
	int sz = m_size; m_size = a.m_size; a.m_size = sz;
	int c = m_capacityAndFlags; m_capacityAndFlags = a.m_capacityAndFlags; a.m_capacityAndFlags = c;
}

// Name src: TDU PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
template <typename T> HK_FORCE_INLINE
int hkArray<T>::getSize() const
{
    return m_size;
}

// Name src: TDU PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
template <typename T> HK_FORCE_INLINE
int hkArray<T>::getCapacity() const
{
    return m_capacityAndFlags & CAPACITY_MASK;
}

// Name src: TDU PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
template <typename T> HK_FORCE_INLINE
hkBool hkArray<T>::isEmpty() const
{
    return m_size == 0;
}

// Name src: TDU PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
template <typename T> HK_FORCE_INLINE
T& hkArray<T>::operator[](int i)
{
    return m_data[i];
}

// Name src: TDU PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
template <typename T> HK_FORCE_INLINE
const T& hkArray<T>::operator[](int i) const
{
    return m_data[i];
}

// Name src: TDU PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
template <typename T> HK_FORCE_INLINE
T* hkArray<T>::begin()
{
    return m_data;
}

// Name src: TDU PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
template <typename T> HK_FORCE_INLINE
const T* hkArray<T>::begin() const
{
    return m_data;
}

// Name src: TDU PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
template <typename T> HK_FORCE_INLINE
T* hkArray<T>::end()
{
    return m_data + m_size;
}

// Name src: TDU PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
template <typename T> HK_FORCE_INLINE
const T* hkArray<T>::end() const
{
    return m_data + m_size;
}

// Name src: TDU PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
template <typename T> HK_FORCE_INLINE
T& hkArray<T>::back()
{
    return m_data[m_size - 1];
}

// Name src: TDU PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
template <typename T> HK_FORCE_INLINE
void hkArray<T>::clear()
{
    m_size = 0;
}

// Name src: TDU PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
template <typename T> HK_FORCE_INLINE
void hkArray<T>::popBack(int numElemsToRemove)
{
    m_size -= numElemsToRemove;
}

// Grow to max(2 * capacity, n).
// Name src: TDU PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
template <typename T> inline
// Name src: TDU PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void hkArray<T>::setSizeUnchecked(int n)
{
	m_size = n;
}

/* Havok 5.1 hkArray.inl setSize */
// Name src: TDU PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
template <typename T> HK_FORCE_INLINE
void hkArray<T>::setSize(int n)
{
	reserve(n);
	m_size = n;
}

// Name src: TDU PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
template <typename T> HK_FORCE_INLINE
void hkArray<T>::setSize(int n, const T& fill)
{
	if (n > m_size)
	{
		int oldsize = m_size;
		reserve(n);
		for (int i = oldsize; i < n; ++i)
		{
			m_data[i] = fill;
		}
	}
	m_size = n;
}

// Name src: TDU PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
template <typename T> HK_FORCE_INLINE
void hkArray<T>::removeAtAndCopy(int index)
{
	--m_size;
	for (int i = index; i < m_size; i++) m_data[i] = m_data[i + 1];
}

/* grow to max(2 * capacity, n) (Havok 5.1 extlib hkArray.inl reserve) */
// Name src: TDU PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
template <typename T> HK_FORCE_INLINE
void hkArray<T>::reserve(int n)
{
	const int capacity = getCapacity();
	if (capacity < n)
	{
		int cap2 = 2 * capacity;
		int newSize = (n < cap2) ? cap2 : n;
		hkArrayUtil::_reserve(this, newSize, sizeof(T));
	}
}

// Name src: TDU PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
template <typename T> HK_FORCE_INLINE
void hkArray<T>::reserveExactly(int n)
{
	if (getCapacity() < n) hkArrayUtil::_reserve(this, n, sizeof(T));
}

// Name src: TDU PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
template <typename T> HK_FORCE_INLINE
void hkArray<T>::copyBackwards(T* dst, const T* src, int n)
{
	for (int i = n - 1; i >= 0; --i) dst[i] = src[i];
}

// Insert a whole array before index.
// Name src: TDU PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
template <typename T> inline
void hkArray<T>::insertAt(int index, const hkArray& source)
{
	const int count = source.m_size;
	const int newSize = count + m_size;
	const int countToMove = m_size - index;
	const int cap = getCapacity();
	if (cap < newSize)
	{
		int newCapacity = 2 * cap;
		if (newSize >= newCapacity) newCapacity = newSize;
		hkArrayUtil::_reserve(this, newCapacity, sizeof(T));
	}
	copyBackwards(m_data + index + count, m_data + index, countToMove);
	copyBackwards(m_data + index, source.m_data, count);
	m_size = newSize;
}

/* open numToInsert slots at index, shifting the tail up (Havok hkArray.inl expandAt) */
// Name src: TDU PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
template <typename T> HK_FORCE_INLINE
T* hkArray<T>::expandAt(int index, int numToInsert)
{
	const int newSize = m_size + numToInsert;
	const int numToMove = m_size - index;
	reserve(newSize);
	copyBackwards(m_data + index + numToInsert, m_data + index, numToMove);
	m_size = newSize;
	return m_data + index;
}

// Name src: TDU PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
template <typename T> HK_FORCE_INLINE
void hkArray<T>::pushBack(const T& e)
{
	if (m_size == getCapacity()) hkArrayUtil::_reserveMore(this, sizeof(T));
	m_data[m_size++] = e;
}

// Name src: TDU PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
template <typename T> HK_FORCE_INLINE
void hkArray<T>::pushBackUnchecked(const T& e)
{
    m_data[m_size++] = e;
}

// Name src: TDU PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
template <typename T> HK_FORCE_INLINE
T& hkArray<T>::expandOne()
{
	if (m_size == getCapacity()) hkArrayUtil::_reserveMore(this, sizeof(T));
	return m_data[m_size++];
}

// Name src: TDU PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
template <typename T> HK_FORCE_INLINE
T* hkArray<T>::expandBy(int n)
{
	int s = m_size;
	setSize(s + n);
	return m_data + s;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
template <typename T> HK_FORCE_INLINE
T* hkArray<T>::expandByUnchecked(int n)
{
	int oldSize = m_size;
	m_size = oldSize + n;
	return m_data + oldSize;
}

// Name src: TDU PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
template <typename T> HK_FORCE_INLINE
void hkArray<T>::removeAt(int index)
{
	m_data[index] = m_data[--m_size];
}

// Name & args src: TDU PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
template <typename T> HK_FORCE_INLINE
void hkArray<T>::optimizeCapacity(int numFreeElemsLeft)
{
	int requestedSize = m_size + numFreeElemsLeft;
	if (requestedSize + requestedSize <= (m_capacityAndFlags & CAPACITY_MASK))
	{
		hkArrayUtil::_reduce(this, sizeof(T), HK_NULL, 0);
	}
}

// Name src: TDU PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
template <typename T> HK_FORCE_INLINE
int hkArray<T>::indexOf(const T& t) const
{
	for (int i = 0; i < m_size; ++i)
		if (m_data[i] == t) return i;
	return -1;
}

// Name src: TDU PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
template <typename T, unsigned N> HK_FORCE_INLINE
hkInplaceArray<T, N>::hkInplaceArray()
    : hkArray<T>(m_storage, 0, N)
{
}

// Name src: TDU PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
template <typename T, unsigned N> HK_FORCE_INLINE
hkInplaceArray<T, N>::~hkInplaceArray()
{
}

// Name src: TDU PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
template <typename T, unsigned N> HK_FORCE_INLINE
hkInplaceArrayAligned16<T, N>::hkInplaceArrayAligned16()
    : hkArray<T>(reinterpret_cast<T*>(m_storage), 0, N)
{
}
