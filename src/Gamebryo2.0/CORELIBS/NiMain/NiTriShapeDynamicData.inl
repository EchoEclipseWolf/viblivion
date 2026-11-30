// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiMain/NiTriShapeDynamicData.inl).
// Inline functions of NiTriShapeDynamicData.h; included at its end, like Gamebryo's NiTriShapeDynamicData.inl.

// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline NiTriShapeDynamicData::NiTriShapeDynamicData()
    : m_usActiveVertices(0), m_usActiveTriangles(0)
{
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0072AB80 XB1.2.1 0x82621430 PC1.2 0x008F6550 PC1.1 0x007626F0 PC1.0 0x00762800 XB1.0 ?.
inline void NiTriShapeDynamicData::SetActiveVertexCount(UInt16 usActiveVertices)
{
    m_usActiveVertices = usActiveVertices;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0072AB90 XB1.2.1 0x82621438 PC1.2 0x008F6560 PC1.1 0x00762700 PC1.0 0x00762810 XB1.0 ?.
inline void NiTriShapeDynamicData::SetActiveTriangleCount(UInt16 usActiveTriangles)
{
    m_usActiveTriangles = usActiveTriangles;
}
