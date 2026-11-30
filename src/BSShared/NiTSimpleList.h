// File src: OR PDB (W:/Altar/Oblivion/Sources/BSShared/NiTSimpleList.h).
#ifndef BSSHARED_NITSIMPLELIST_H
#define BSSHARED_NITSIMPLELIST_H

#include "SDK/BSMemory/MemoryHeap.h"
#include "Types.h"

// Singly linked list whose head node is embedded; an empty list is a head with no item.
// Type location src: OR PDB.
// CLASS NiTSimpleList. Name src: OR PDB
template <class T>
class NiTSimpleList
{
public:
    NiTSimpleList();
    NiTSimpleList(T item);

    void SetItem(T item);
    T GetItem() const;
    void SetNext(NiTSimpleList<T>* apNext);
    NiTSimpleList<T>* GetNext() const;
    bool IsEmpty() const;

    bool IsInList(T item) const;

    UInt32 ItemsInList() const;

    void AddHead(T item);

    void AddTail(T item);

    void RemoveHead();

    void Remove(T item);

    void RemoveAll();

    T m_item;                           // 00. Name src: inferred
    NiTSimpleList<T>* m_pkNext;         // 04. Name src: inferred
};

#include "BSShared/NiTSimpleList.inl"

#endif
