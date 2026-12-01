// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiMain/NiTMapBase.h).
#ifndef GAMEBRYO_NITMAPBASE_H
#define GAMEBRYO_NITMAPBASE_H

#include "Gamebryo2.0/CORELIBS/NiMain/NiTPointerAllocator.h"
#include "SDK/BSMemory/MemoryHeap.h"
#include <string.h>
#include "Types.h"

class NiObject;
class NiVBSet;

typedef void* NiTMapIterator;

// Type location src: inferred.
template <class Key>
struct NiTMapReplaceExistingKey
{
    // Non-string keys: an existing item is refilled through ClearValue + SetValue.
    enum { IN_PLACE = 0 };
    static bool IsCopy(const void*, size_t);
};

// Type location src: inferred.
template <>
struct NiTMapReplaceExistingKey<const char*>
{
    // String keys: the value is assigned in place, the key only when the map does not copy keys.
    // 1.0/1.1 (older Gamebryo) still refill string-keyed items through ClearValue + SetValue.
#if OBLIVION_VERSION < OBLIVION_1_2_0214
    enum { IN_PLACE = 0 };
#else
    enum { IN_PLACE = 1 };
#endif
    // The string map's m_bCopy flag, right after the base map: copied keys are kept, borrowed keys are replaced.
    static bool IsCopy(const void* map, size_t uiBaseSize);
};

// Type location src: inferred.
// CLASS NiTMapItem. Name src: Gamebryo 1.2.2.6
template <class Key, class Value>
class NiTMapItem
{
public:
    NiTMapItem* m_pkNext;  // Name src: Gamebryo 1.2.2.6
    Key m_key;  // Name src: Gamebryo 1.2.2.6
    Value m_val;  // Name src: Gamebryo 1.2.2.6
};

// Retail Gamebryo hash-map layout. The allocator is an empty base, leaving
// the count immediately after the hash-table pointer.
// Type location src: Gamebryo 1.2.2.6.
// CLASS NiTMapBase. Name src: EXE
template <class Allocator, class Key, class Value>
class NiTMapBase
{
public:
    NiTMapBase(UInt32 hashSize = 37);

    virtual ~NiTMapBase();

    UInt32 GetCount() const;
    Allocator& PoolAllocator();
    bool IsEmpty() const;
    bool GetAt(Key key, Value& value) const;
    NiTMapIterator GetFirstPos() const;

    void GetNext(NiTMapIterator& pos, Key& key, Value& value) const;

    void SetAt(Key key, Value value);

    void RemoveAll();

    bool RemoveAt(Key key);

protected:
    virtual UInt32 KeyToHashIndex(Key key) const;
    virtual bool IsKeysEqual(Key lhs, Key rhs) const;
    virtual void SetValue(NiTMapItem<Key, Value>* item, Key key, Value value);
    virtual void ClearValue(NiTMapItem<Key, Value>* item);
    virtual NiTMapItem<Key, Value>* NewItem() = 0;
    virtual void DeleteItem(NiTMapItem<Key, Value>* item) = 0;

public:
    UInt32 m_uiHashSize;  // Name src: Gamebryo 1.2.2.6
    NiTMapItem<Key, Value>** m_ppkHashTable;  // Name src: Gamebryo 1.2.2.6
    UInt32 m_uiCount;  // Name src: Gamebryo 1.2.2.6
};

// Type location src: Gamebryo 1.2.2.6.
// CLASS NiTMapBase. Name src: EXE
template <>
class NiTMapBase<NiTPointerAllocator<unsigned int>, NiObject*, NiObject*>
{
public:
    NiTMapBase(UInt32 hashSize = 37);
    virtual ~NiTMapBase();
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (unsigned int -> UInt32).
    // FUNCTION PC1.2.1 0x006A9060 XB1.2.1 0x825D72E0 PC1.2 0x008BCB00 PC1.1 0x0084CC20 PC1.0 0x00552C70 XB1.0 ?.
    virtual UInt32 KeyToHashIndex(NiObject* key) const;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x00763E80 XB1.2.1 0x825E2850 PC1.2 0x008F8640 PC1.1 0x00499EE0 PC1.0 0x00552C80 XB1.0 ?.
    virtual bool IsKeysEqual(NiObject* first, NiObject* second) const;
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x0067F130 XB1.2.1 ? PC1.2 F0x00452AE0 PC1.1 F0x00415D30 PC1.0 F0x0042F720 XB1.0 ?.
    virtual void SetValue(NiTMapItem<NiObject*, NiObject*>* item, NiObject* key, NiObject* value);
    virtual void ClearValue(NiTMapItem<NiObject*, NiObject*>* item);
    virtual NiTMapItem<NiObject*, NiObject*>* NewItem() = 0;
    virtual void DeleteItem(NiTMapItem<NiObject*, NiObject*>* item) = 0;

    void SetAt(NiObject* key, NiObject* val);
    // Name & args src: Gamebryo 1.2.2.6. Locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0055E000 XB1.2.1 0x82236008 PC1.2 0x004E8670 PC1.1 0x00469F90 PC1.0 0x006E0F60 XB1.0 ?.
    bool GetAt(NiObject* key, NiObject*& value) const;
    void RemoveAll();

    UInt32 m_uiHashSize;           // 04. Name src: Gamebryo 1.2.2.6
    NiTMapItem<NiObject*, NiObject*>** m_ppkHashTable; // 08. Name src: Gamebryo 1.2.2.6
    NiTPointerAllocator<unsigned int> m_kAllocator; // 0C. Name src: Gamebryo 1.2.2.6
};

// Type location src: Gamebryo 1.2.2.6.
// CLASS NiTMapBase. Name src: EXE
template <>
class NiTMapBase<NiTPointerAllocator<unsigned int>, const NiObject*, unsigned int>
{
public:
    NiTMapBase(UInt32 hashSize = 37);
    virtual ~NiTMapBase();
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (unsigned int -> UInt32).
    // FUNCTION PC1.2.1 0x006A9060 XB1.2.1 0x825D72E0 PC1.2 0x008BCB00 PC1.1 0x0084CC20 PC1.0 0x00552C70 XB1.0 ?.
    virtual UInt32 KeyToHashIndex(const NiObject* key) const;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x00763E80 XB1.2.1 0x825E2850 PC1.2 0x008F8640 PC1.1 0x00499EE0 PC1.0 0x00552C80 XB1.0 ?.
    virtual bool IsKeysEqual(const NiObject* first, const NiObject* second) const;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x0067F130 XB1.2.1 0x822290F8 PC1.2 0x00452AE0 PC1.1 0x00415D30 PC1.0 0x0042F720 XB1.0 ?.
    virtual void SetValue(NiTMapItem<const NiObject*, unsigned int>* item, const NiObject* key, UInt32 value);
    // Name src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x0068F970 XB1.2.1 ? PC1.2 F0x0060CEB0 PC1.1 F0x004C06E0 PC1.0 F0x00465800 XB1.0 ?.
    virtual void ClearValue(NiTMapItem<const NiObject*, unsigned int>* item);
    virtual NiTMapItem<const NiObject*, unsigned int>* NewItem() = 0;
    virtual void DeleteItem(NiTMapItem<const NiObject*, unsigned int>* item) = 0;

    void RemoveAll();
    // Name src: Gamebryo 1.2.2.6. Args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0055E000 XB1.2.1 0x82236008 PC1.2 0x004E8670 PC1.1 0x00469F90 PC1.0 0x006E0F60 XB1.0 ?.
    bool GetAt(const NiObject* key, UInt32& value) const;
    // Name src: Gamebryo 1.2.2.6. Locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00452570 XB1.2.1 0x8218BCB0 PC1.2 0x004E85E0 PC1.1 F0x00676DF0 PC1.0 F0x006E3B90 XB1.0 ?.
    void SetAt(const NiObject* key, UInt32 val);
    // Name & args src: Gamebryo 1.2.2.6. Locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004524C0 XB1.2.1 0x82235EB0 PC1.2 0x004EF2C0 PC1.1 0x0066C120 PC1.0 0x006E2F60 XB1.0 ?.
    bool RemoveAt(const NiObject* key);

    UInt32 m_uiHashSize;             // 04. Name src: Gamebryo 1.2.2.6
    NiTMapItem<const NiObject*, unsigned int>** m_ppkHashTable; // 08. Name src: Gamebryo 1.2.2.6
    NiTPointerAllocator<unsigned int> m_kAllocator; // 0C. Name src: Gamebryo 1.2.2.6
};

#include "Gamebryo2.0/CORELIBS/NiMain/NiTMapBase.inl"

#endif
