// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiMain/NiTPointerListBase.inl).
// Inline functions of NiTPointerListBase.h; included at its end, like Gamebryo's NiTPointerListBase.inl.

// FUNCTION PC1.2.1 0x00803600 XB1.2.1 ? PC1.2 0x00812B50 PC1.1 0x0089A5E0 PC1.0 0x00899A80 XB1.0 ?.
// FUNCTION PC1.2.1 0x0049A170 XB1.2.1 0x821CD610 PC1.2 0x00499FF0 PC1.1 0x00494260 PC1.0 0x00494340 XB1.0 ?.
template <class Allocator, class T> inline
NiTPointerListBase<Allocator, T>::~NiTPointerListBase()
{
    this->RemoveAll();
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
template <class Allocator, class T> inline
const T& NiTPointerListBase<Allocator, T>::GetHead() const
{
    return this->m_pkHead->m_element;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
template <class Allocator, class T> inline
const T& NiTPointerListBase<Allocator, T>::GetTail() const
{
    return this->m_pkTail->m_element;
}

// Returns the element at the position and advances it.
// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
template <class Allocator, class T> inline
T& NiTPointerListBase<Allocator, T>::GetNext(NiTListIterator& pos) const
{
    T* element = &pos->m_element;
    pos = pos->m_pkNext;
    return *element;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
template <class Allocator, class T> inline
T& NiTPointerListBase<Allocator, T>::GetNext(void*& pos) const
{
    return GetNext(reinterpret_cast<NiTListIterator&>(pos));
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
template <class Allocator, class T> inline
T& NiTPointerListBase<Allocator, T>::GetPrev(void*& pos) const
{
    return GetPrev(reinterpret_cast<NiTListIterator&>(pos));
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
template <class Allocator, class T> inline
T& NiTPointerListBase<Allocator, T>::GetPrev(NiTListIterator& pos) const
{
    T* element = &pos->m_element;
    pos = pos->m_pkPrev;
    return *element;
}

// Name src: Gamebryo 1.2.2.6. Args src: FNV PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
template <class Allocator, class T> inline
void NiTPointerListBase<Allocator, T>::AddHead(const T& element)
{
    NiTListItem<T>* item = this->NewItem();
    item->m_element = element;
    this->AddNodeHead(item);
}

// Name src: Gamebryo 1.2.2.6. Args & locals src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
template <class Allocator, class T> inline
void NiTPointerListBase<Allocator, T>::AddTail(const T& element)
{
    NiTListItem<T>* pkNode = this->NewItem();
    pkNode->m_element = element;
    this->AddNodeTail(pkNode);
}

// Inserts the element before the item at pos and returns the new item.
// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
template <class Allocator, class T> inline
typename NiTPointerListBase<Allocator, T>::NiTListIterator NiTPointerListBase<Allocator, T>::InsertBefore(NiTListIterator pos, const T& element)
{
    NiTListItem<T>* item = this->NewItem();
    item->m_element = element;
    return this->AddNodeBefore(pos, item);
}

// Inserts the element after the item at pos and returns the new item.
// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
template <class Allocator, class T> inline
T& NiTPointerListBase<Allocator, T>::Get(void* pos) const
{
    return ((NiTListItem<T>*)pos)->m_element;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
template <class Allocator, class T> inline
void* NiTPointerListBase<Allocator, T>::InsertAfter(void* pos, const T& element)
{
    return InsertAfter((NiTListIterator)pos, element);
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
template <class Allocator, class T> inline
typename NiTPointerListBase<Allocator, T>::NiTListIterator NiTPointerListBase<Allocator, T>::InsertAfter(NiTListIterator pos, const T& element)
{
    NiTListItem<T>* item = this->NewItem();
    item->m_element = element;
    return this->AddNodeAfter(pos, item);
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
template <class Allocator, class T> inline
typename NiTPointerListBase<Allocator, T>::NiTListIterator NiTPointerListBase<Allocator, T>::FindPos(const T& element, NiTListIterator pos) const
{
    if (pos == 0)
        pos = this->m_pkHead;
    while (pos)
    {
        NiTListIterator current = pos;
        if (element == GetNext(pos))
            return current;
    }
    return 0;
}

// Unlinks the item at pos, advances pos to the next item and returns the element.
// Name src: inferred. Locals src: OR PDB.
// FUNCTION PC1.2.1 - XB1.2.1 0x826EB2D8 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
template <class Allocator, class T> inline
T NiTPointerListBase<Allocator, T>::RemovePos(NiTListIterator& pos)
{
    if (pos == this->m_pkHead)
    {
        pos = pos->m_pkNext;
        return RemoveHead();
    }
    if (pos == this->m_pkTail)
    {
        pos = 0;
        return RemoveTail();
    }
    NiTListItem<T>* pkNode = pos;
    NiTListItem<T>* pkPrev = pkNode->m_pkPrev;
    NiTListItem<T>* pkNext = pkNode->m_pkNext;
    pos = pkNext;
    if (pkPrev)
        pkPrev->m_pkNext = pkNext;
    if (pkNext)
        pkNext->m_pkPrev = pkPrev;
    T element = pkNode->m_element;
    this->DeleteItem(pkNode);
    --this->m_uiCount;
    return element;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
template <class Allocator, class T> inline
T NiTPointerListBase<Allocator, T>::RemovePos(void*& pos)
{
    return RemovePos(reinterpret_cast<NiTListIterator&>(pos));
}

// Name & locals src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x0054A3B0 XB1.2.1 0x825E4708 PC1.2 0x0054A470 PC1.1 0x0053EBA0 PC1.0 0x008583A0 XB1.0 ?.
template <class Allocator, class T> inline
T NiTPointerListBase<Allocator, T>::RemoveHead()
{
    NiTListItem<T>* pkNode = this->m_pkHead;
    this->m_pkHead = pkNode->m_pkNext;
    if (this->m_pkHead)
        this->m_pkHead->m_pkPrev = 0;
    else
        this->m_pkTail = 0;
    T element = pkNode->m_element;
    this->DeleteItem(pkNode);
    --this->m_uiCount;
    return element;
}

// Name src: Gamebryo 1.2.2.6. Locals src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
template <class Allocator, class T> inline
T NiTPointerListBase<Allocator, T>::RemoveTail()
{
    NiTListItem<T>* pkNode = this->m_pkTail;
    this->m_pkTail = pkNode->m_pkPrev;
    if (this->m_pkTail)
        this->m_pkTail->m_pkNext = 0;
    else
        this->m_pkHead = 0;
    T element = pkNode->m_element;
    this->DeleteItem(pkNode);
    --this->m_uiCount;
    return element;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
template <class Allocator, class T> inline
NiTListItem<T>* NiTPointerListBase<Allocator, T>::NewItem()
{
    return NiTListAllocItem(this->PoolAllocator(), (NiTListItem<T>*)0);
}

// Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
template <class Allocator, class T> inline
void NiTPointerListBase<Allocator, T>::DeleteItem(NiTListItem<T>* pkItem)
{
    NiTListClearValue(pkItem->m_element);
    NiTListFreeItem(this->PoolAllocator(), pkItem);
}
