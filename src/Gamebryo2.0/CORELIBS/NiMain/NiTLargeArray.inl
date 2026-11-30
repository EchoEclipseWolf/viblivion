// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiMain/NiTLargeArray.inl).
// Inline functions of NiTLargeArray.h; included at the end of it, like Gamebryo's NiTLargeArray.inl.

// Gamebryo 2.3.0.1 NiTLargeArray.inl.
// Name src: inferred. Args & locals src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
template <class T>
inline T NiTLargeArray<T>::RemoveAt(UInt32 uiIndex)
{
    if (uiIndex >= m_uiSize)
        return T(0);
    T element = m_pBase[uiIndex];
    m_pBase[uiIndex] = T(0);
    if (element != T(0))
        m_uiESize--;
    if (uiIndex == m_uiSize - 1)
        m_uiSize--;
    return element;
}

// Name src: inferred. Args & locals src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
template <class T>
void NiTLargeArray<T>::SetSize(UInt32 uiMaxSize)
{
    if (uiMaxSize == m_uiMaxSize)
        return;
    UInt32 i;
    if (uiMaxSize < m_uiSize)
    {
        for (i = uiMaxSize; i < m_uiSize; i++)
        {
            if (m_pBase[i] != T(0))
            {
                m_pBase[i] = T(0);
                m_uiESize--;
            }
        }
        m_uiSize = uiMaxSize;
    }
    T* pSaveBase = m_pBase;
    m_uiMaxSize = uiMaxSize;
    if (uiMaxSize > 0)
    {
        m_pBase = new T[m_uiMaxSize];
        for (i = 0; i < m_uiSize; i++)
            m_pBase[i] = pSaveBase[i];
        for (i = m_uiSize; i < m_uiMaxSize; i++)
            m_pBase[i] = T(0);
    }
    else
    {
        m_pBase = 0;
    }
    delete[] pSaveBase;
}

// Name src: inferred. Args src: FNV PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
template <class T>
inline void NiTLargeArray<T>::SetAt(UInt32 uiIndex, const T& element)
{
    if (uiIndex >= m_uiSize)
    {
        m_uiSize = uiIndex + 1;
        if (element != T(0))
            m_uiESize++;
    }
    else
    {
        if (element != T(0))
        {
            if (m_pBase[uiIndex] == T(0))
                m_uiESize++;
        }
        else
        {
            if (m_pBase[uiIndex] != T(0))
                m_uiESize--;
        }
    }
    m_pBase[uiIndex] = element;
}

// Name src: inferred. Args src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
template <class T>
UInt32 NiTLargeArray<T>::SetAtGrow(UInt32 uiIndex, const T& element)
{
    if (uiIndex >= m_uiMaxSize)
        SetSize(uiIndex + m_uiGrowBy);
    SetAt(uiIndex, element);
    return uiIndex;
}

// Name src: inferred. Args src: FNV PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
template <class T>
UInt32 NiTLargeArray<T>::Add(const T& element)
{
    return SetAtGrow(m_uiSize, element);
}

// Name src: inferred. Locals src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
template <class T>
void NiTLargeArray<T>::RemoveAll()
{
    for (UInt32 i = 0; i < m_uiSize; i++)
        m_pBase[i] = T(0);
    m_uiSize = 0;
    m_uiESize = 0;
}

// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
template <class T> inline
NiTLargeArray<T>::NiTLargeArray()
{
}

// Gamebryo assignment order (max, growBy, size, esize, base) and array new
// reproduce bhkExtraData::bhkExtraData.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
template <class T> inline
NiTLargeArray<T>::NiTLargeArray(UInt32 maxSize, UInt32 growBy)
{
    m_uiMaxSize = maxSize;
    m_uiGrowBy = growBy;
    m_uiSize = 0;
    m_uiESize = 0;
    if (m_uiMaxSize > 0)
        m_pBase = new T[m_uiMaxSize];
    else
        m_pBase = 0;
}

// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
template <class T> inline
NiTLargeArray<T>::~NiTLargeArray()
{
    delete[] m_pBase;
}

// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline NiTLargeArray<NiPointer<NiObject> >::NiTLargeArray()
{
}

// Gamebryo 2.3.0.1 NiTLargeArray(maxSize, growBy).
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline NiTLargeArray<NiPointer<NiObject> >::NiTLargeArray(UInt32 maxSize, UInt32 growBy)
{
    m_uiMaxSize = maxSize;
    m_uiGrowBy = growBy;
    m_uiSize = 0;
    m_uiESize = 0;
    if (m_uiMaxSize > 0)
        m_pBase = new NiPointer<NiObject>[m_uiMaxSize];
    else
        m_pBase = 0;
}

// Name src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline UInt32 NiTLargeArray<NiPointer<NiObject> >::GetSize() const
{
    return m_uiSize;
}

// Name src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline UInt32 NiTLargeArray<NiPointer<NiObject> >::GetAllocatedSize() const
{
    return m_uiMaxSize;
}

// Name src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline NiObject* NiTLargeArray<NiPointer<NiObject> >::GetAt(UInt32 index) const
{
    return m_pBase[index];
}

// Name src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 0x008BCD40 XB1.2.1 0x825A4CE8 PC1.2 0x00715100 PC1.1 0x00706650 PC1.0 0x0078E590 XB1.0 ?.
inline void NiTLargeArray<NiPointer<NiObject> >::SetAt(UInt32 index, const NiPointer<NiObject>& object)
{
    if (index >= m_uiSize)
    {
        m_uiSize = index + 1;
        if (object != NiPointer<NiObject>(0))
            ++m_uiESize;
    }
    else if (object != NiPointer<NiObject>(0))
    {
        if (m_pBase[index] == NiPointer<NiObject>(0))
            ++m_uiESize;
    }
    else if (m_pBase[index] != NiPointer<NiObject>(0))
        --m_uiESize;
    m_pBase[index] = object;
}

// Name src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiTLargeArray<NiPointer<NiObject> >::Add(const NiPointer<NiObject>& object)
{
    UInt32 index = m_uiSize;
    if (index >= m_uiMaxSize)
        SetSize(index + m_uiGrowBy);
    SetAt(index, object);
}

// Name src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
template <class T>
inline UInt32 NiTLargeArray<T>::GetSize() const
{
    return m_uiSize;
}

// Name src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
template <class T>
inline UInt32 NiTLargeArray<T>::GetEffectiveSize() const
{
    return m_uiESize;
}

// Name src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
template <class T>
inline void NiTLargeArray<T>::SetGrowBy(UInt32 growBy)
{
    m_uiGrowBy = growBy;
}
