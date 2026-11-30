// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiMain/NiTListBase.h).
#ifndef GAMEBRYO_NITLISTBASE_H
#define GAMEBRYO_NITLISTBASE_H

#include "Gamebryo2.0/CORELIBS/NiMain/NiTDefaultAllocator.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTPointerAllocator.h"
#include "Types.h"

#ifndef GAMEBRYO_NITPOINTERALLOCATOR_DECLARED
#define GAMEBRYO_NITPOINTERALLOCATOR_DECLARED
template <class T> class NiTPointerAllocator;
#endif
template <class T> class NiPointer;

typedef void* NiTListIterator;

// Type location src: inferred.
// CLASS NiTListItem. Name src: Gamebryo 1.2.2.6
template <class T>
struct NiTListItem
{
    NiTListItem* m_pkNext;  // Name src: Gamebryo 1.2.2.6
    NiTListItem* m_pkPrev;  // Name src: Gamebryo 1.2.2.6
    T m_element;  // Name src: Gamebryo 1.2.2.6
};

// Retail doubly-linked list: head, tail, count after the vtable.
// Type location src: Gamebryo 2.3.0.1.
// CLASS NiTListBase. Name src: EXE
template <class Allocator, class T>
class NiTListBase
{
public:
    NiTListBase();
    virtual ~NiTListBase();
    UInt32 GetSize() const;
    bool IsEmpty() const;
    typedef NiTListItem<T>* NiTListIterator;
    NiTListIterator GetHeadPos() const;
    NiTListIterator GetTailPos() const;
    void* GetNextPos(void* pos) const;
    void* GetPrevPos(void* pos) const;

    void RemoveAll();

    void AddNodeHead(NiTListItem<T>* pkNode);
    void AddNodeTail(NiTListItem<T>* pkNode);
    NiTListIterator AddNodeBefore(NiTListIterator kPos, NiTListItem<T>* pkNode);
    NiTListIterator AddNodeAfter(NiTListIterator kPos, NiTListItem<T>* pkNode);
    void MoveToBefore(NiTListIterator kMove, NiTListIterator kBefore);
    void MoveToAfter(NiTListIterator kMove, NiTListIterator kAfter);
protected:
    virtual NiTListItem<T>* NewItem() = 0;
    virtual void DeleteItem(NiTListItem<T>* item) = 0;

public:
    NiTListItem<T>* m_pkHead;  // Name src: Gamebryo 1.2.2.6
    NiTListItem<T>* m_pkTail;  // Name src: Gamebryo 1.2.2.6
    UInt32 m_uiCount;  // Name src: Gamebryo 1.2.2.6

    Allocator& PoolAllocator();
};

#include "Gamebryo2.0/CORELIBS/NiMain/NiTListBase.inl"

#endif
