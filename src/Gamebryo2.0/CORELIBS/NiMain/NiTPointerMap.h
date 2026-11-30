// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiMain/NiTPointerMap.h).
#ifndef GAMEBRYO_NITPOINTERMAP_H
#define GAMEBRYO_NITPOINTERMAP_H

#include "Gamebryo2.0/CORELIBS/NiMain/NiTMapBase.h"

// CLASS NiTPointerMap. Name src: EXE
template <class Key, class Value>
class NiTPointerMap : public NiTMapBase<NiTPointerAllocator<UInt32>,
    Key, Value>
{
public:
    NiTPointerMap(UInt32 hashSize = 37);
    virtual ~NiTPointerMap();

protected:
    virtual NiTMapItem<Key, Value>* NewItem();
    virtual void DeleteItem(NiTMapItem<Key, Value>* item);
};

// Type location src: OR PDB.
// CLASS NiTPointerMap. Name src: EXE
template <>
class NiTPointerMap<NiObject*, NiObject*>
    : public NiTMapBase<NiTPointerAllocator<unsigned int>, NiObject*, NiObject*>
{
public:
    NiTPointerMap(UInt32 hashSize = 37);
    virtual ~NiTPointerMap();
    virtual NiTMapItem<NiObject*, NiObject*>* NewItem();
    virtual void DeleteItem(NiTMapItem<NiObject*, NiObject*>* pkItem);
};

// Type location src: OR PDB.
// CLASS NiTPointerMap. Name src: EXE
template <>
class NiTPointerMap<const NiObject*, unsigned int>
    : public NiTMapBase<NiTPointerAllocator<unsigned int>, const NiObject*, unsigned int>
{
public:
    NiTPointerMap(UInt32 hashSize = 37);
    virtual ~NiTPointerMap();
    virtual NiTMapItem<const NiObject*, unsigned int>* NewItem();
    virtual void DeleteItem(NiTMapItem<const NiObject*, unsigned int>* item);
};

// CLASS NiTPointerMap. Name src: EXE

#include "Gamebryo2.0/CORELIBS/NiMain/NiTPointerMap.inl"

#endif
