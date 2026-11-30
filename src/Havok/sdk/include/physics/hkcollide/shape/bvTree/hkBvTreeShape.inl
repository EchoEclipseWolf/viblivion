// File src: OR PDB (W:/Altar/Oblivion/Sources/Havok/sdk/include/physics/hkcollide/shape/bvtree/hkBvTreeShape.inl).

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
HK_FORCE_INLINE hkBvTreeShape::hkBvTreeShape(const hkShapeCollection* c) : m_shapeCollection(c) { m_shapeCollection->addReference(); }

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline hkBvTreeShape::hkBvTreeShape(hkFinishLoadedObjectFlag flag) : hkShape(flag)
{
}
