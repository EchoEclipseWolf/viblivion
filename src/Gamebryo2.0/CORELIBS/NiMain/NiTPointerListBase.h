// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiMain/NiTPointerListBase.h).
#ifndef GAMEBRYO_NITPOINTERLISTBASE_H
#define GAMEBRYO_NITPOINTERLISTBASE_H

#include "Gamebryo2.0/CORELIBS/NiMain/NiTListBase.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTDefaultAllocator.h"

// Pool or default-allocated list items. DFALL is the executable's name for NiTDefaultAllocator.
// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
template <class A, class T> inline NiTListItem<T>* NiTListAllocItem(A& allocator, NiTListItem<T>*)
{ return (NiTListItem<T>*)allocator.Allocate(); }
// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
template <class A, class T> inline void NiTListFreeItem(A& allocator, NiTListItem<T>* item) { allocator.Deallocate(item); }

// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
template <class V> inline void NiTListClearValue(V&) {}
// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
template <class V> inline void NiTListClearValue(V*& value) { value = 0; }
// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
template <class V> inline void NiTListClearValue(NiPointer<V>& value) { value = 0; }
// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiTListClearValue(float& value) { value = 0.0f; }
// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiTListClearValue(unsigned char& value) { value = 0; }
// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiTListClearValue(unsigned short& value) { value = 0; }
// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiTListClearValue(unsigned int& value) { value = 0; }
// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiTListClearValue(int& value) { value = 0; }
// DFALL items: new, then the element is cleared (NiTDefaultAllocator NewItem/DeleteItem).
// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
template <class T> inline NiTListItem<T>* NiTListAllocItem(DFALL<T>&, NiTListItem<T>*)
{ NiTListItem<T>* item = new NiTListItem<T>; NiTListClearValue(item->m_element); return item; }
// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
template <class T> inline void NiTListFreeItem(DFALL<T>&, NiTListItem<T>* item) { delete item; }

// Type location src: Gamebryo 2.3.0.1.
// CLASS NiTPointerListBase. Name src: EXE
template <class Allocator, class T>
class NiTPointerListBase : public NiTListBase<Allocator, T>
{
public:
    virtual ~NiTPointerListBase();

    typedef typename NiTListBase<Allocator, T>::NiTListIterator NiTListIterator;

    const T& GetHead() const;
    const T& GetTail() const;

    T& GetNext(NiTListIterator& pos) const;
    T& GetNext(void*& pos) const;
    T& GetPrev(void*& pos) const;
    T& GetPrev(NiTListIterator& pos) const;

    void AddHead(const T& element);

    void AddTail(const T& element);

    NiTListIterator InsertBefore(NiTListIterator pos, const T& element);

    T& Get(void* pos) const;
    void* InsertAfter(void* pos, const T& element);
    NiTListIterator InsertAfter(NiTListIterator pos, const T& element);

    NiTListIterator FindPos(const T& element, NiTListIterator pos = 0) const;

    T RemovePos(NiTListIterator& pos);

    T RemovePos(void*& pos);

    T RemoveHead();

    T RemoveTail();

    // Defined per element type by explicit specialization (see NiNode.cpp).
    T Remove(const T& element);

protected:
    virtual NiTListItem<T>* NewItem();
    virtual void DeleteItem(NiTListItem<T>* item);
};

#include "Gamebryo2.0/CORELIBS/NiMain/NiTPointerListBase.inl"

#endif
