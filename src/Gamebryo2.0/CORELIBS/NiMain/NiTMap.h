// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiMain/NiTMap.h).
#ifndef GAMEBRYO_NITMAP_H
#define GAMEBRYO_NITMAP_H

#include "Gamebryo2.0/CORELIBS/NiMain/NiSmartPointer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTDefaultAllocator.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTMapBase.h"

// Retail NewItem/DeleteItem clear scalar values; aggregate values are left raw.
// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
template <class V> inline void NiTMapClearValue(V&) {}
// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
template <class V> inline void NiTMapClearValue(V*& value) { value = 0; }
// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiTMapClearValue(float& value) { value = 0.0f; }
// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiTMapClearValue(unsigned char& value) { value = 0; }
// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiTMapClearValue(unsigned short& value) { value = 0; }
// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiTMapClearValue(unsigned int& value) { value = 0; }
// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiTMapClearValue(int& value) { value = 0; }

// Type location src: OR PDB.
// CLASS NiTMap. Name src: EXE
template <class Key, class Value>
class NiTMap : public NiTMapBase<DFALL<Value>, Key, Value>
{
public:
    NiTMap(UInt32 hashSize = 37);
    virtual ~NiTMap();

protected:
    virtual NiTMapItem<Key, Value>* NewItem();
    virtual void DeleteItem(NiTMapItem<Key, Value>* item);
};

// Smart-pointer values keep the constructed/destructed item form.
// Type location src: OR PDB.
template <class Key, class T>
class NiTMap<Key, NiPointer<T> > : public NiTMapBase<DFALL<NiPointer<T> >, Key, NiPointer<T> >
{
public:
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    inline NiTMap(UInt32 hashSize = 37)
        : NiTMapBase<DFALL<NiPointer<T> >, Key, NiPointer<T> >(hashSize) {}
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    virtual ~NiTMap() { this->RemoveAll(); }

protected:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    virtual NiTMapItem<Key, NiPointer<T> >* NewItem()
    {
        NiTMapItem<Key, NiPointer<T> >* item =
            new NiTMapItem<Key, NiPointer<T> >;
        item->m_val = 0;
        return item;
    }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    virtual void DeleteItem(NiTMapItem<Key, NiPointer<T> >* item)
    {
        item->m_val = 0;
        delete item;
    }
};

// Type location src: OR PDB.
#define NI_TMAP_INLINE_DTOR(Key, Value) \
template <> \
class NiTMap<Key, Value> : public NiTMapBase<DFALL<Value>, Key, Value> \
{ \
public: \
    inline NiTMap(UInt32 hashSize = 37) : NiTMapBase<DFALL<Value>, Key, Value>(hashSize) {} \
    virtual ~NiTMap() { this->RemoveAll(); } \
protected: \
    virtual NiTMapItem<Key, Value>* NewItem() \
    { \
        NiTMapItem<Key, Value>* item = static_cast<NiTMapItem<Key, Value>*>(this->PoolAllocator().Allocate()); \
        NiTMapClearValue(item->m_val); \
        return item; \
    } \
    virtual void DeleteItem(NiTMapItem<Key, Value>* item) \
    { \
        NiTMapClearValue(item->m_val); \
        this->PoolAllocator().Deallocate(item); \
    } \
};

#include "Gamebryo2.0/CORELIBS/NiMain/NiTMap.inl"

#endif
