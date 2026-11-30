// File src: OR PDB (W:/Altar/Oblivion/Sources/Havok/sdk/include/physics/hkcollide/shape/hkShapeRayCastOutput.inl).

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00538A70 XB1.2.1 ? PC1.2 0x00538A60 PC1.1 0x0052D240 PC1.0 0x0052D7B0 XB1.0 ?.
inline hkBool hkShapeRayCastOutput::hasHit() const { return m_hitFraction < 1.0f; }

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
HK_FORCE_INLINE void hkShapeRayCastOutput::reset() { m_hitFraction = 1.0f; m_shapeKey = 0xffffffff; }

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
HK_FORCE_INLINE hkShapeRayCastOutput::hkShapeRayCastOutput() {}
