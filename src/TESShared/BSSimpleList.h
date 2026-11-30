// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/BSSimpleList.h).
#ifndef GAME_BSSIMPLELIST_H
#define GAME_BSSIMPLELIST_H

#include "SDK/BSMemory/MemoryHeap.h"
#include "Types.h"

// Bethesda's singly linked list. The list object is itself the head node, and
// extra nodes are allocated lists, so an empty list is a head with no item.
// Type location src: OR PDB.
// CLASS BSSimpleList. Name src: OR PDB
template <class T>
class BSSimpleList
{
public:
    BSSimpleList();
    BSSimpleList(T item);

    T GetItem() const;
    void SetItem(T item);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    BSSimpleList<T>* GetNext() const { return m_pkNext; }

    void AddHead(T item);

    // Inserts before the first item the comparator orders after it. Name src: OR PDB
    void Insert(T item, int (*compare)(T, T));

    void AddTail(T item);

    void RemoveAll();

    bool IsEmpty() const;

    bool IsInList(T item) const;

    // Sorts the items with a comparison function.
    void Sort(int (*compare)(T, T));
    // Swap sort used when the stack array cannot be allocated.
    void BubbleSort(int (*compare)(T, T));
    void ShellSort(T* items, int (*compare)(T, T), SInt32 count);

    // Number of nodes holding an item.
    UInt32 CountItems() const;

    // Appends a non-null item.
    void Append(T item);

    // Unlinks the first node holding item.
    void Remove(T item);

    void RemoveHead();

    UInt32 ItemsInList() const;

    void DeleteAll();

    T m_item;                   // 00. Name src: inferred
    BSSimpleList<T>* m_pkNext;    // 04. Name src: FNV PDB
};

#include "TESShared/BSSimpleList.inl"

#endif
