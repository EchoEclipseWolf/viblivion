// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiMain/NiTPointerMap.inl).
// Inline functions of NiTPointerMap.h; included at its end, like Gamebryo's NiTPointerMap.inl.

// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
template <class Key, class Value> inline
NiTPointerMap<Key, Value>::NiTPointerMap(UInt32 uiHashSize)
    : NiTMapBase<NiTPointerAllocator<UInt32>, Key, Value>(uiHashSize)
{
}

// FUNCTION PC1.2.1 0x006C4EC0 XB1.2.1 ? PC1.2 0x008E1ED0 PC1.1 0x00703180 PC1.0 0x007033E0 XB1.0 ?.
template <class Key, class Value> inline
NiTPointerMap<Key, Value>::~NiTPointerMap()
{
    this->RemoveAll();
}

// Items come from the shared pointer-map pool (the NiTPointerAllocator sharing m_uiCount, see PoolAllocator), as DeleteItem returns them there.
// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
template <class Key, class Value> inline
NiTMapItem<Key, Value>* NiTPointerMap<Key, Value>::NewItem()
{
    return (NiTMapItem<Key, Value>*)reinterpret_cast<NiTPointerAllocator<UInt32>&>(this->m_uiCount).Allocate();
}

// Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
template <class Key, class Value> inline
void NiTPointerMap<Key, Value>::DeleteItem(NiTMapItem<Key, Value>* pkItem)
{
    // set m_val to 0 so smart pointers get decremented
    pkItem->m_val = 0;
    reinterpret_cast<NiTPointerAllocator<UInt32>&>(this->m_uiCount).Deallocate(pkItem);
}

// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline NiTPointerMap<const NiObject*, unsigned int>::NiTPointerMap(UInt32 hashSize)
    : NiTMapBase<NiTPointerAllocator<unsigned int>, const NiObject*, unsigned int>(hashSize)
{
}
