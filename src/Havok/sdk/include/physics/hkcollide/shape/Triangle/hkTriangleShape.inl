// File src: OR PDB (W:/Altar/Oblivion/Sources/Havok/sdk/include/physics/hkcollide/shape/triangle/hkTriangleShape.inl).

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
HK_FORCE_INLINE void hkTriangleShape::setVertex(int i, const hkVector4& vertex) { (&m_vertexA)[i] = vertex; }

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
HK_FORCE_INLINE hkTriangleShape::hkTriangleShape(float radius) : hkConvexShape(radius) {}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline hkTriangleShape::hkTriangleShape(const hkVector4& v0, const hkVector4& v1, const hkVector4& v2, hkReal radius) : hkConvexShape(radius)
{
    m_vertexA = v0;
    m_vertexB = v1;
    m_vertexC = v2;
}
