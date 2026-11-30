// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiMain/NiTSet.inl).
// Inline functions of NiTSet.h; included at its end, like Gamebryo's NiTSet.inl.

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
template <class T> inline
NiTSet<T>::NiTSet(unsigned int uiInitialSize)
{
    if (uiInitialSize > 0)
        m_pBase = new T[uiInitialSize];
    else
        m_pBase = 0;
    m_uiAlloced = uiInitialSize;
    m_uiUsed = 0;
}

// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
template <class T> inline
NiTSet<T>::~NiTSet()
{
    delete[] m_pBase;
}

// Name src: inferred. Args src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
template <class T> inline
void NiTSet<T>::Add(const T& element)
{
    if (m_uiUsed == m_uiAlloced)
        Realloc(m_uiAlloced > 0 ? (2 * m_uiAlloced) : 1);
    m_pBase[m_uiUsed++] = element;
}

// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
template <class T>
void NiTSet<T>::AddUnique(const T& element)
{
    if (Find(element) == -1)
        Add(element);
}

// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
template <class T> inline
int NiTSet<T>::Find(const T& element) const
{
    unsigned int i;
    for (i = 0; i < m_uiUsed; i++)
    {
        if (m_pBase[i] == element)
            return i;
    }
    return -1;
}

// Name src: inferred. Args src: FNV PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
template <class T> inline
void NiTSet<T>::Realloc(unsigned int uiNewSize)
{
    if (uiNewSize != m_uiAlloced)
    {
        T* pNewBase;
        unsigned int i;
        if (uiNewSize > 0)
        {
            pNewBase = new T[uiNewSize];
            for (i = 0; i < m_uiUsed; i++)
                pNewBase[i] = m_pBase[i];
        }
        else
            pNewBase = 0;
        delete[] m_pBase;
        m_pBase = pNewBase;
        m_uiAlloced = uiNewSize;
    }
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
template <class T> inline
unsigned int NiTSet<T>::GetSize() const
{
    return m_uiUsed;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
template <class T> inline
T* NiTSet<T>::GetBase() const
{
    return m_pBase;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
template <class T> inline
const T& NiTSet<T>::GetAt(unsigned int uiIndex) const
{
    return m_pBase[uiIndex];
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
template <class T> inline
T& NiTSet<T>::GetAt(unsigned int uiIndex)
{
    return m_pBase[uiIndex];
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
template <class T> inline
void NiTSet<T>::RemoveAt(unsigned int uiIndex)
{
    m_pBase[uiIndex] = m_pBase[--m_uiUsed];
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
template <class T> inline
void NiTSet<T>::OrderedRemoveAt(unsigned int uiIndex)
{
    for (unsigned int ui = uiIndex; ui < m_uiUsed - 1; ui++)
        m_pBase[ui] = m_pBase[ui + 1];
    m_uiUsed--;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
template <class T> inline
void NiTSet<T>::ReplaceAt(unsigned int uiIndex, const T& element)
{
    if (uiIndex >= m_uiUsed)
        return;
    m_pBase[uiIndex] = element;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
template <class T> inline
void NiTSet<T>::RemoveAll()
{
    m_uiUsed = 0;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
template <class T> inline
void NiTSet<T>::Realloc()
{
    Realloc(m_uiUsed);
}
