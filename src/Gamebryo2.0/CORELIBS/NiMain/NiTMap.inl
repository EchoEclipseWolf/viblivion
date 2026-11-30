// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiMain/NiTMap.inl).
// Inline functions of NiTMap.h; included at its end, like Gamebryo's NiTMap.inl.

// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
template <class Key, class Value> inline
NiTMap<Key, Value>::NiTMap(UInt32 hashSize)
    : NiTMapBase<DFALL<Value>, Key, Value>(hashSize)
{
}

// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
template <class Key, class Value> inline
NiTMap<Key, Value>::~NiTMap()
{
    this->RemoveAll();
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
template <class Key, class Value> inline
NiTMapItem<Key, Value>* NiTMap<Key, Value>::NewItem()
{
    NiTMapItem<Key, Value>* item = static_cast<NiTMapItem<Key, Value>*>(this->PoolAllocator().Allocate());
    NiTMapClearValue(item->m_val);
    return item;
}

// Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
template <class Key, class Value> inline
void NiTMap<Key, Value>::DeleteItem(NiTMapItem<Key, Value>* pkItem)
{
    NiTMapClearValue(pkItem->m_val);
    this->PoolAllocator().Deallocate(pkItem);
}
