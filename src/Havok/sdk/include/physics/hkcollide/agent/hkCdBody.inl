// File src: OR PDB (W:/Altar/Oblivion/Sources/Havok/sdk/include/physics/hkcollide/agent/hkCdBody.inl).

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
HK_FORCE_INLINE const hkCollidable* hkCdBody::getRootCollidable() const
{
    const hkCdBody* b = this;
    while (b->m_parent) b = b->m_parent;
    return reinterpret_cast<const hkCollidable*>(b);
}
