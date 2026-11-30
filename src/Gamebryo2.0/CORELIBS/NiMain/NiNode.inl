// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiMain/NiNode.inl).
// Inline functions of NiNode.h; included at its end, like Gamebryo's NiNode.inl.

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiNode::RemoveAllChildren()
{
    m_kChildren.RemoveAll();
}

// Out-of-line in NiNode.cpp; declared so the generic NiTArray::Compact body is not used.
template <> void NiTArray<NiPointer<NiAVObject> >::Compact();

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiNode::CompactChildArray()
{
    m_kChildren.Compact();
    m_kChildren.UpdateSize();
}

// Last NiNode slot; true only for BSFadeNode.
// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x0069D990 XB1.2.1 ? PC1.2 F0x004D9B30 PC1.1 F0x0055F310 PC1.0 F0x006E2710 XB1.0 ?.
inline bool NiNode::IsFadeNode()
{
    return false;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline UInt32 NiNode::GetChildCount() const
{
    return m_kChildren.GetEffectiveSize();
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline UInt32 NiNode::GetArrayCount() const
{
    return m_kChildren.m_usSize;
}

// Bethesda pick-off flag; shares bit 0x40 with NiAVObject DISABLE_SORTING.
// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline bool NiNode::QPickOff()
{
    return GetSortingDisabled();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiNode::SetPickOff(bool bPickOff)
{
    SetBit(bPickOff, DISABLE_SORTING);
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x00405790 XB1.2.1 ? PC1.2 0x00405750 PC1.1 0x00405040 PC1.0 0x00405090 XB1.0 ?.
inline NiAVObject* NiNode::GetAt(UInt32 index) const
{
    return GetArrayCount() <= index ? 0 : m_kChildren.m_pBase[index].m_pObject;
}
