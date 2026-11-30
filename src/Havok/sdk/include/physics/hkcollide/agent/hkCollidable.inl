// File src: OR PDB (W:/Altar/Oblivion/Sources/Havok/sdk/include/physics/hkcollide/agent/hkCollidable.inl).

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
HK_FORCE_INLINE void* hkCollidable::getOwner() const
{ return const_cast<char*>(reinterpret_cast<const char*>(this)) + m_ownerOffset; }

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
HK_FORCE_INLINE int hkCollidable::getType() const { return m_broadPhaseHandle.m_type; }

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
HK_FORCE_INLINE void hkCollidable::setQualityType(hkCollidableQualityType type) { m_broadPhaseHandle.m_objectQualityType = hkUint16(type); }
