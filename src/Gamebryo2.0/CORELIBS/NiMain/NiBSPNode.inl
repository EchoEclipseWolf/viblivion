// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiMain/NiBSPNode.inl).
// Inline functions of NiBSPNode.h; included at the end of it, like Gamebryo's NiBSPNode.inl.

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiBSPNode::AttachLeft(NiAVObject* pkChild)
{
    SetAt(0,pkChild);
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiBSPNode::AttachRight(NiAVObject* pkChild)
{
    SetAt(1,pkChild);
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline NiPointer<NiAVObject> NiBSPNode::DetachLeft()
{
    return DetachChildAt(0);
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline NiPointer<NiAVObject> NiBSPNode::DetachRight()
{
    return DetachChildAt(1);
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline int NiBSPNode::WhichSide(const NiPoint3& kP) const
{
    return m_kWorldPlane.WhichSide(kP);
}

// Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00741A50 XB1.2.1 0x8263D488 PC1.2 0x0090DE90 PC1.1 0x007E7210 PC1.0 0x007E7080 XB1.0 ?.
inline NiBSPNode::NiBSPNode()
{
    m_kChildren.SetSize(2);
    m_kChildren.SetGrowBy(0);
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiBSPNode::SetModelPlane(const NiPlane& kPlane)
{
    m_kModelPlane = kPlane; UpdateWorldPlane();
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline const NiPlane& NiBSPNode::GetModelPlane() const
{
    return m_kModelPlane;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline const NiPlane& NiBSPNode::GetWorldPlane() const
{
    return m_kWorldPlane;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline NiPointer<NiAVObject> NiBSPNode::GetLeft()
{
    return GetAt(0);
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline NiPointer<NiAVObject> NiBSPNode::GetRight()
{
    return GetAt(1);
}
