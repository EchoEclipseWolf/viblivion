// File src: OR PDB (W:/Altar/Oblivion/Sources/BSShared/NiTSimpleList.inl).

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
template <class T> inline
NiTSimpleList<T>::NiTSimpleList()
    : m_item(0), m_pkNext(0)
{
}

// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
template <class T> inline
NiTSimpleList<T>::NiTSimpleList(T item)
    : m_item(item), m_pkNext(0)
{
}

// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
template <class T> inline
void NiTSimpleList<T>::SetItem(T item)
{
    m_item = item;
}

// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
template <class T> inline
T NiTSimpleList<T>::GetItem() const
{
    return m_item;
}

// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
template <class T> inline
void NiTSimpleList<T>::SetNext(NiTSimpleList<T>* apNext)
{
    m_pkNext = apNext;
}

// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
template <class T> inline
NiTSimpleList<T>* NiTSimpleList<T>::GetNext() const
{
    return m_pkNext;
}

// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
template <class T> inline
bool NiTSimpleList<T>::IsEmpty() const
{
    return !m_pkNext && !m_item;
}

// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
template <class T> inline
bool NiTSimpleList<T>::IsInList(T item) const
{
    for (const NiTSimpleList<T>* pNode = this; pNode; pNode = pNode->m_pkNext)
    {
        if (pNode->m_item == item)
            return true;
    }
    return false;
}

// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
template <class T> inline
UInt32 NiTSimpleList<T>::ItemsInList() const
{
    UInt32 uiCount = 0;
    for (const NiTSimpleList<T>* pNode = this; pNode; pNode = pNode->m_pkNext)
    {
        if (pNode->m_item)
            uiCount++;
    }
    return uiCount;
}

// Inserts at the front; the head slot is filled first, otherwise the old head moves to a new node.
// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
template <class T> inline
void NiTSimpleList<T>::AddHead(T item)
{
    if (!item)
        return;
    if (m_item)
    {
        NiTSimpleList<T>* pNode = new NiTSimpleList<T>(m_item);
        pNode->m_pkNext = m_pkNext;
        m_pkNext = pNode;
    }
    m_item = item;
}

// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
template <class T> inline
void NiTSimpleList<T>::AddTail(T item)
{
    NiTSimpleList<T>* pLast = this;
    while (pLast->m_pkNext)
        pLast = pLast->m_pkNext;
    if (pLast->m_item)
        pLast->m_pkNext = new NiTSimpleList<T>(item);
    else
        pLast->m_item = item;
}

// Drops the head item, pulling the next node into the head.
// Name src: inferred. Locals src: OR PDB.
// FUNCTION PC1.2.1 - XB1.2.1 0x827AD9B8 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
template <class T> inline
void NiTSimpleList<T>::RemoveHead()
{
    NiTSimpleList<T>* pkNext = m_pkNext;
    if (pkNext)
    {
        m_pkNext = pkNext->m_pkNext;
        m_item = pkNext->m_item;
        delete pkNext;
    }
    else
        m_item = 0;
}

// Name src: inferred. Args src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
template <class T> inline
void NiTSimpleList<T>::Remove(T item)
{
#if OBLIVION_VERSION < OBLIVION_1_2_0214
    // 1.2 change: a null item or an empty list no longer skips the search.
    if (item && !IsEmpty())
    {
        NiTSimpleList<T>* pPrev = this;
        for (NiTSimpleList<T>* pNode = this; pNode; pPrev = pNode, pNode = pNode->m_pkNext)
        {
            if (pNode->m_item == item)
            {
                if (pNode == this)
                    RemoveHead();
                else
                {
                    pPrev->m_pkNext = pNode->m_pkNext;
                    delete pNode;
                }
                return;
            }
        }
    }
#else
    if (m_item == item)
    {
        RemoveHead();
        return;
    }
    NiTSimpleList<T>* pPrev = this;
    for (NiTSimpleList<T>* pNode = m_pkNext; pNode; pPrev = pNode, pNode = pNode->m_pkNext)
    {
        if (pNode->m_item == item)
        {
            pPrev->m_pkNext = pNode->m_pkNext;
            delete pNode;
            return;
        }
    }
#endif
}

// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
template <class T> inline
void NiTSimpleList<T>::RemoveAll()
{
    while (m_pkNext)
    {
        NiTSimpleList<T>* pNext = m_pkNext->m_pkNext;
        delete m_pkNext;
        m_pkNext = pNext;
    }
    m_item = 0;
}
