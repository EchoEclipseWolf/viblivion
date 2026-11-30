// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiMain/NiTArray.inl).
// Inline functions of NiTArray.h; included at the end of it, like Gamebryo's NiTArray.inl.

// The size argument is never passed in Oblivion, but the SetSize call is what
// gives owning constructors their EH frame (NiScreenTexture 0x73DE50).
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
template <class T> inline
NiTPrimitiveArray<T>::NiTPrimitiveArray(unsigned int uiMaxSize)
    : m_pBase(0), m_uiMaxSize(0), m_uiSize(0)
{
    if (uiMaxSize)
        SetSize(uiMaxSize);
}

// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
template <class T> inline
NiTPrimitiveArray<T>::~NiTPrimitiveArray()
{
    delete[] m_pBase;
}

// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
template <class T> inline
void NiTPrimitiveArray<T>::Add(const T& element)
{
    if (m_uiSize == m_uiMaxSize)
        SetSize(m_uiMaxSize > 0 ? 2 * m_uiMaxSize : 1);
    m_pBase[m_uiSize++] = element;
}

// Name src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
template <class T> inline
unsigned int NiTPrimitiveArray<T>::GetSize() const
{
    return m_uiSize;
}

// Name src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
template <class T> inline
const T& NiTPrimitiveArray<T>::GetAt(unsigned int index) const
{
    return m_pBase[index];
}

// Name src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
template <class T> inline
T& NiTPrimitiveArray<T>::GetAt(unsigned int index)
{
    return m_pBase[index];
}

// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
template <class T> inline
void NiTPrimitiveArray<T>::RemoveAll()
{
    m_uiSize = 0;
}

// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
template <class T> inline
int NiTPrimitiveArray<T>::Find(const T& element) const
{
    for (unsigned int i = 0; i < m_uiSize; ++i)
        if (m_pBase[i] == element)
            return static_cast<int>(i);
    return -1;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
template <class T> inline
void NiTArray<T>::SetGrowBy(unsigned int blockSize)
{
    m_usGrowBy = blockSize;
}

// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
template <class T> inline
NiTArray<T>::NiTArray(unsigned int maxSize, unsigned int blockSize)
{
    m_usMaxSize = maxSize;
    m_usGrowBy = blockSize;
    m_usSize = 0;
    m_usESize = 0;
    if (m_usMaxSize > 0)
        m_pBase = new T[m_usMaxSize];
    else
        m_pBase = 0;
}

// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
template <class T> inline
NiTArray<T>::~NiTArray()
{
    delete[] m_pBase;
}

// Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
template <class T> inline
unsigned int NiTArray<T>::SetAtGrow(unsigned int uiIndex, const T& element)
{
    if (uiIndex >= m_usMaxSize)
        SetSize(uiIndex + m_usGrowBy);
    SetAt(uiIndex, element);
    return uiIndex;
}

// Name src: inferred. Args src: OR PDB.
// FUNCTION PC1.2.1 - XB1.2.1 0x825ABF38 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
// Name & args src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 F0x0042D800 XB1.2.1 ? PC1.2 F0x004BAA20 PC1.1 F0x0042C8B0 PC1.0 F0x0042C960 XB1.0 ?.
template <class T> inline
unsigned int NiTArray<T>::Add(const T& element)
{
    unsigned int index = m_usSize;
    if (index >= m_usMaxSize)
        SetSize(index + m_usGrowBy);
    SetAt(index, element);
    return index;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
template <class T> inline
const T& NiTArray<T>::GetAt(unsigned int index) const
{
    return m_pBase[index];
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
template <class T> inline
unsigned int NiTArray<T>::GetSize() const
{
    return m_usSize;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
template <class T> inline
unsigned int NiTArray<T>::GetEffectiveSize() const
{
    return m_usESize;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
template <class T> inline
unsigned int NiTArray<T>::GetAllocatedSize() const
{
    return m_usMaxSize;
}

// Clears the first slot holding the element; returns its index or -1.
// Out-of-line instances carry named annotations in their TUs.
// Name src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
template <class T>
unsigned int NiTArray<T>::Remove(const T& element)
{
    if (element != T(0))
    {
        for (unsigned short i = 0; i < m_usSize; i++)
        {
            if (m_pBase[i] == element)
            {
                m_pBase[i] = T(0);
                m_usESize--;
                if (i == m_usSize - 1)
                    m_usSize--;
                return i;
            }
        }
    }
    return (unsigned int)~0;
}

// Name src: Gamebryo 1.2.2.6. Locals src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
template <class T> inline
void NiTArray<T>::RemoveAll()
{
    for (unsigned short i = 0; i < m_usSize; ++i)
        m_pBase[i] = T();
    m_usSize = 0;
    m_usESize = 0;
}

// Name src: Gamebryo 1.2.2.6. Locals src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
template <class T> inline
T NiTArray<T>::RemoveAt(unsigned int index)
{
    if (index >= m_usSize)
        return T();
    T element = m_pBase[index];
    m_pBase[index] = T();
    if (element)
        --m_usESize;
    if (index == m_usSize - 1)
        --m_usSize;
    return element;
}

// Clears a slot and moves the last used slot into it.
// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
template <class T> inline
T NiTArray<T>::RemoveAtAndFill(unsigned int index)
{
    if (index >= m_usSize)
        return T();
    m_usSize--;
    T element = m_pBase[index];
    m_pBase[index] = m_pBase[m_usSize];
    m_pBase[m_usSize] = T();
    if (element)
        m_usESize--;
    return element;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
template <class T> inline
T NiTArray<T>::RemoveEnd()
{
    if (m_usSize == 0)
        return 0;
    m_usSize--;
    T element = m_pBase[m_usSize];
    m_pBase[m_usSize] = 0;
    if (element)
        m_usESize--;
    return element;
}
