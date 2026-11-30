// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/BSSimpleList.inl).

// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
template <class T> inline
BSSimpleList<T>::BSSimpleList()
    : m_item(0), m_pkNext(0)
{
}

// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
template <class T> inline
BSSimpleList<T>::BSSimpleList(T item)
    : m_item(item), m_pkNext(0)
{
}

// Returns a copy of the item (a counted copy for smart pointers).
// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
template <class T> inline
T BSSimpleList<T>::GetItem() const
{
    return m_item;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
template <class T> inline
void BSSimpleList<T>::SetItem(T item)
{
    m_item = item;
}

// Inserts at the front. The head slot is filled first; otherwise the old head
// item moves into a new node right behind the head.
// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00446CB0 XB1.2.1 0x8213E988 PC1.2 0x00683580 PC1.1 0x00423510 PC1.0 0x00452C20 XB1.0 ?.
template <class T> inline
void BSSimpleList<T>::AddHead(T item)
{
    if (!item)
        return;
    if (m_item)
    {
        BSSimpleList<T>* pkTmp = new BSSimpleList<T>(m_item);
        pkTmp->m_pkNext = m_pkNext;
        m_pkNext = pkTmp;
        m_item = item;
    }
    else
        m_item = item;
}

// Appends at the end. The head slot is used when the list is empty.
// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
template <class T> inline
void BSSimpleList<T>::AddTail(T item)
{
    if (!item)
        return;
    BSSimpleList<T>* pkCur = this;
    while (pkCur->m_pkNext)
        pkCur = pkCur->m_pkNext;
    if (pkCur->m_item)
        pkCur->m_pkNext = new BSSimpleList<T>(item);
    else
        pkCur->m_item = item;
}

// Frees every node but not the items (for lists that don't own them).
#if OBLIVION_VERSION < OBLIVION_1_2_0214
#define BSSIMPLELIST_REMOVEALL_INLINE
#else
#define BSSIMPLELIST_REMOVEALL_INLINE inline
#endif
// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004526E0 XB1.2.1 0x82140F38 PC1.2 0x004F5EE0 PC1.1 0x00534DA0 PC1.0 0x004E5720 XB1.0 ?.
template <class T> BSSIMPLELIST_REMOVEALL_INLINE
void BSSimpleList<T>::RemoveAll()
{
    while (m_pkNext)
    {
        BSSimpleList<T>* pkSave = m_pkNext->m_pkNext;
        delete m_pkNext;
        m_pkNext = pkSave;
    }
    m_item = 0;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0046CB60 XB1.2.1 0x821702E8 PC1.2 0x004FA080 PC1.1 0x00461100 PC1.0 0x00668F40 XB1.0 ?.
template <class T> inline
bool BSSimpleList<T>::IsEmpty() const
{
    return !m_pkNext && m_item == T();
}

// Whether an item is in the list.
// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
template <class T> inline
bool BSSimpleList<T>::IsInList(T item) const
{
    const BSSimpleList<T>* node = this;
    while (node && node->m_item != item)
        node = node->m_pkNext;
    return node != 0;
}

// Drops the head item and pulls the next node's item forward.
// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
template <class T> inline
void BSSimpleList<T>::RemoveHead()
{
    if (m_pkNext)
    {
        BSSimpleList<T>* pkNext = m_pkNext;
        m_pkNext = pkNext->m_pkNext;
        m_item = pkNext->m_item;
        delete pkNext;
    }
    else
        m_item = 0;
}

// Number of nodes holding an item.
// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
template <class T> inline
UInt32 BSSimpleList<T>::ItemsInList() const
{
    UInt32 uiItems = 0;
    for (const BSSimpleList<T>* node = this; node; node = node->m_pkNext)
    {
        if (node->GetItem())
            uiItems++;
    }
    return uiItems;
}

// Deletes every item, then every node.
// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
template <class T> inline
void BSSimpleList<T>::DeleteAll()
{
    T item;
    while ((item = m_item) != 0)
    {
        delete item;
        RemoveHead();
    }
}
