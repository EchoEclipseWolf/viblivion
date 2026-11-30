// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiMain/NiBillboardNode.inl).
// Inline functions of NiBillboardNode.h; included at its end, like Gamebryo's NiBillboardNode.inl.

// FUNCTION PC1.2.1 0x004BA360 XB1.2.1 0x821EEBE0 PC1.2 0x004BA0C0 PC1.1 0x004B10A0 PC1.0 0x004B1260 XB1.0 ?.
inline NiBillboardNode::NiBillboardNode()
    : NiNode(0)
{
    m_fSavedTime = 0.0f;
    m_uFlags = 9;
}

// NiDeclareFlags(unsigned short) bit helpers (Gamebryo NiFlags.h)
// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiBillboardNode::SetBit(bool bVal, UInt16 uMask)
{
    if (bVal)
        m_uFlags |= uMask;
    else
        m_uFlags &= ~uMask;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline bool NiBillboardNode::GetBit(UInt16 uMask) const
{
    return (m_uFlags & uMask) != 0;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiBillboardNode::SetField(UInt16 uVal, UInt16 uMask, UInt16 uPos)
{
    m_uFlags = (UInt16)((m_uFlags & ~uMask) | (uVal << uPos));
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline UInt16 NiBillboardNode::GetField(UInt16 uMask, UInt16 uPos) const
{
    return (UInt16)((m_uFlags & uMask) >> uPos);
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiBillboardNode::SetMode(FaceMode eMode)
{
    SetField((UInt16)eMode, FACE_MODE_MASK, FACE_MODE_POS);
}

// Name src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiBillboardNode::SetUpdateControllers(bool bUpdate)
{
    SetBit(bUpdate, UPDATECONTROLLERS_MASK);
}

// Name src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline bool NiBillboardNode::GetUpdateControllers() const
{
    return (m_uFlags & UPDATECONTROLLERS_MASK) != 0;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline NiBillboardNode::FaceMode NiBillboardNode::GetMode() const
{
    return (FaceMode)((m_uFlags & FACE_MODE_MASK) >> FACE_MODE_POS);
}
