// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiMain/NiTListBase.inl).
// Inline functions of NiTListBase.h; included at its end, like Gamebryo's NiTListBase.inl.

// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
template <class Allocator, class T> inline
NiTListBase<Allocator, T>::NiTListBase()
{
    m_uiCount = 0;
    m_pkHead = 0;
    m_pkTail = 0;
}

// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
template <class Allocator, class T> inline
NiTListBase<Allocator, T>::~NiTListBase()
{
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
template <class Allocator, class T> inline
UInt32 NiTListBase<Allocator, T>::GetSize() const
{
    return m_uiCount;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
template <class Allocator, class T> inline
bool NiTListBase<Allocator, T>::IsEmpty() const
{
    return m_uiCount == 0;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
template <class Allocator, class T> inline
typename NiTListBase<Allocator, T>::NiTListIterator NiTListBase<Allocator, T>::GetHeadPos() const
{
    return m_pkHead;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
template <class Allocator, class T> inline
typename NiTListBase<Allocator, T>::NiTListIterator NiTListBase<Allocator, T>::GetTailPos() const
{
    return m_pkTail;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
template <class Allocator, class T> inline
void* NiTListBase<Allocator, T>::GetNextPos(void* pos) const
{
    return pos ? ((NiTListItem<T>*)pos)->m_pkNext : 0;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
template <class Allocator, class T> inline
void* NiTListBase<Allocator, T>::GetPrevPos(void* pos) const
{
    return pos ? ((NiTListItem<T>*)pos)->m_pkPrev : 0;
}

// Name src: Gamebryo 1.2.2.6. Locals src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
template <class Allocator, class T> inline
void NiTListBase<Allocator, T>::RemoveAll()
{
    NiTListItem<T>* pkCurr = m_pkHead;
    while (pkCurr)
    {
        NiTListItem<T>* pkDel = pkCurr;
        pkCurr = pkCurr->m_pkNext;
        DeleteItem(pkDel);
    }
    m_uiCount = 0;
    m_pkHead = 0;
    m_pkTail = 0;
}

// Links a node in (Gamebryo NiTListBase.inl).
// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
template <class Allocator, class T> inline
void NiTListBase<Allocator, T>::AddNodeHead(NiTListItem<T>* pkNode)
{
    pkNode->m_pkPrev = 0;
    pkNode->m_pkNext = m_pkHead;
    if (m_pkHead)
        m_pkHead->m_pkPrev = pkNode;
    else
        m_pkTail = pkNode;
    m_pkHead = pkNode;
    m_uiCount++;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
template <class Allocator, class T> inline
void NiTListBase<Allocator, T>::AddNodeTail(NiTListItem<T>* pkNode)
{
    pkNode->m_pkNext = 0;
    pkNode->m_pkPrev = m_pkTail;
    if (m_pkTail)
        m_pkTail->m_pkNext = pkNode;
    else
        m_pkHead = pkNode;
    m_pkTail = pkNode;
    m_uiCount++;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
template <class Allocator, class T> inline
typename NiTListBase<Allocator, T>::NiTListIterator NiTListBase<Allocator, T>::AddNodeBefore(NiTListIterator kPos, NiTListItem<T>* pkNode)
{
    NiTListItem<T>* pkNext = (NiTListItem<T>*)kPos;
    pkNode->m_pkNext = pkNext;
    pkNode->m_pkPrev = pkNext->m_pkPrev;
    if (pkNext->m_pkPrev)
        pkNext->m_pkPrev->m_pkNext = pkNode;
    else
        m_pkHead = pkNode;
    pkNext->m_pkPrev = pkNode;
    m_uiCount++;
    return pkNode;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
template <class Allocator, class T> inline
typename NiTListBase<Allocator, T>::NiTListIterator NiTListBase<Allocator, T>::AddNodeAfter(NiTListIterator kPos, NiTListItem<T>* pkNode)
{
    NiTListItem<T>* pkPrev = (NiTListItem<T>*)kPos;
    pkNode->m_pkPrev = pkPrev;
    pkNode->m_pkNext = pkPrev->m_pkNext;
    if (pkPrev->m_pkNext)
        pkPrev->m_pkNext->m_pkPrev = pkNode;
    else
        m_pkTail = pkNode;
    pkPrev->m_pkNext = pkNode;
    m_uiCount++;
    return pkNode;
}

// Moves the node at kMove in front of the node at kBefore.
// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
template <class Allocator, class T> inline
void NiTListBase<Allocator, T>::MoveToBefore(NiTListIterator kMove, NiTListIterator kBefore)
{
    if (kMove == kBefore)
        return;
    if (m_pkHead == kMove)
        m_pkHead = kMove->m_pkNext;
    if (m_pkHead == kBefore)
        m_pkHead = kMove;
    if (m_pkTail == kMove)
        m_pkTail = kMove->m_pkPrev;
    if (kMove->m_pkNext)
        kMove->m_pkNext->m_pkPrev = kMove->m_pkPrev;
    if (kMove->m_pkPrev)
        kMove->m_pkPrev->m_pkNext = kMove->m_pkNext;
    NiTListItem<T>* pkPrev = kBefore->m_pkPrev;
    kMove->m_pkPrev = pkPrev;
    kMove->m_pkNext = kBefore;
    if (pkPrev)
        pkPrev->m_pkNext = kMove;
    kBefore->m_pkPrev = kMove;
}

// Moves the node at kMove behind the node at kAfter.
// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
template <class Allocator, class T> inline
void NiTListBase<Allocator, T>::MoveToAfter(NiTListIterator kMove, NiTListIterator kAfter)
{
    if (kMove == kAfter)
        return;
    if (m_pkHead == kMove)
        m_pkHead = kMove->m_pkNext;
    if (m_pkTail == kMove)
        m_pkTail = kMove->m_pkPrev;
    if (m_pkTail == kAfter)
        m_pkTail = kMove;
    if (kMove->m_pkNext)
        kMove->m_pkNext->m_pkPrev = kMove->m_pkPrev;
    if (kMove->m_pkPrev)
        kMove->m_pkPrev->m_pkNext = kMove->m_pkNext;
    NiTListItem<T>* pkNext = kAfter->m_pkNext;
    kMove->m_pkNext = pkNext;
    kMove->m_pkPrev = kAfter;
    if (pkNext)
        pkNext->m_pkPrev = kMove;
    kAfter->m_pkNext = kMove;
}

// Gamebryo keeps the count inside the pool allocator (m_kAllocator.m_uiCount); same storage.
// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
template <class Allocator, class T> inline
Allocator& NiTListBase<Allocator, T>::PoolAllocator()
{
    return *reinterpret_cast<Allocator*>(&m_uiCount);
}
