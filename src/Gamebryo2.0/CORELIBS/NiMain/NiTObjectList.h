// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiMain/NiTObjectList.h).
#ifndef GAMEBRYO_NITOBJECTLIST_H
#define GAMEBRYO_NITOBJECTLIST_H

#include "Gamebryo2.0/CORELIBS/NiMain/NiTList.h"

// No constructor or destructor runs on the element.
template <class T> class NiTObjectAllocator;

// Type location src: FNV PDB.
// CLASS NiTObjectList. Name src: Gamebryo 1.2
template <class T>
class NiTObjectList : public NiTListBase<NiTObjectAllocator<T>, T>
{
    typedef NiTListBase<NiTObjectAllocator<T>, T> Base;
    typedef NiTListItem<T> Item;
public:
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    virtual ~NiTObjectList() { RemoveAll(); }

    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    T* AddNewHead()
    {
        Item* item = NewItem();
        item->m_pkPrev = 0;
        item->m_pkNext = this->m_pkHead;
        if (this->m_pkHead)
            this->m_pkHead->m_pkPrev = item;
        else
            this->m_pkTail = item;
        this->m_pkHead = item;
        ++this->m_uiCount;
        return &item->m_element;
    }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    T* AddNewTail()
    {
        Item* item = NewItem();
        item->m_pkNext = 0;
        item->m_pkPrev = this->m_pkTail;
        if (this->m_pkTail)
            this->m_pkTail->m_pkNext = item;
        else
            this->m_pkHead = item;
        this->m_pkTail = item;
        ++this->m_uiCount;
        return &item->m_element;
    }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    T* InsertNewBefore(void* pos)
    {
        Item* next = (Item*)pos;
        if (next == this->m_pkHead)
            return AddNewHead();
        Item* item = NewItem();
        item->m_pkNext = next;
        item->m_pkPrev = next->m_pkPrev;
        next->m_pkPrev->m_pkNext = item;
        next->m_pkPrev = item;
        ++this->m_uiCount;
        return &item->m_element;
    }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    T* InsertNewAfter(void* pos)
    {
        Item* prev = (Item*)pos;
        if (prev == this->m_pkTail)
            return AddNewTail();
        Item* item = NewItem();
        item->m_pkPrev = prev;
        item->m_pkNext = prev->m_pkNext;
        prev->m_pkNext->m_pkPrev = item;
        prev->m_pkNext = item;
        ++this->m_uiCount;
        return &item->m_element;
    }

    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    T* GetHead() const { return this->m_pkHead ? &this->m_pkHead->m_element : 0; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    T* GetTail() const { return this->m_pkTail ? &this->m_pkTail->m_element : 0; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    T* Get(void* pos) const { return pos ? &((Item*)pos)->m_element : 0; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    T* GetNext(void*& pos) const
    {
        if (!pos)
            return 0;
        T* element = &((Item*)pos)->m_element;
        pos = ((Item*)pos)->m_pkNext;
        return element;
    }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    T* GetPrev(void*& pos) const
    {
        if (!pos)
            return 0;
        T* element = &((Item*)pos)->m_element;
        pos = ((Item*)pos)->m_pkPrev;
        return element;
    }
    // Name src: inferred.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void* GetNextPos(void* pos) const { return pos ? ((Item*)pos)->m_pkNext : 0; }
    // Name src: inferred.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void* GetPrevPos(void* pos) const { return pos ? ((Item*)pos)->m_pkPrev : 0; }

    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void RemoveHead()
    {
        Item* item = this->m_pkHead;
        this->m_pkHead = item->m_pkNext;
        if (this->m_pkHead)
            this->m_pkHead->m_pkPrev = 0;
        else
            this->m_pkTail = 0;
        DeleteItem(item);
        --this->m_uiCount;
    }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void RemoveTail()
    {
        Item* item = this->m_pkTail;
        this->m_pkTail = item->m_pkPrev;
        if (this->m_pkTail)
            this->m_pkTail->m_pkNext = 0;
        else
            this->m_pkHead = 0;
        DeleteItem(item);
        --this->m_uiCount;
    }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void RemovePos(void*& pos)
    {
        Item* item = (Item*)pos;
        if (item == this->m_pkHead)
        {
            pos = item->m_pkNext;
            RemoveHead();
        }
        else if (item == this->m_pkTail)
        {
            pos = 0;
            RemoveTail();
        }
        else
        {
            Item* prev = item->m_pkPrev;
            Item* next = item->m_pkNext;
            pos = next;
            prev->m_pkNext = next;
            next->m_pkPrev = prev;
            DeleteItem(item);
            --this->m_uiCount;
        }
    }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void Remove(const T* element)
    {
        void* pos = FindPos(element);
        if (pos)
            RemovePos(pos);
    }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void* FindPos(const T* element, void* start = 0) const
    {
        Item* item = start ? (Item*)start : this->m_pkHead;
        while (item)
        {
            if (&item->m_element == element)
                return item;
            item = item->m_pkNext;
        }
        return 0;
    }
    // Name src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void RemoveAll()
    {
        Item* item = this->m_pkHead;
        while (item)
        {
            Item* next = item->m_pkNext;
            DeleteItem(item);
            item = next;
        }
        this->m_uiCount = 0;
        this->m_pkHead = 0;
        this->m_pkTail = 0;
    }

protected:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    virtual Item* NewItem() { return (Item*)operator new(sizeof(Item)); }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    virtual void DeleteItem(Item* item) { operator delete(item); }
};

#endif
