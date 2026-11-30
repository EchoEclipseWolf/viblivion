// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiMain/NiTriStripsDynamicData.inl).
// Inline functions of NiTriStripsDynamicData.h; included at its end, like Gamebryo's NiTriStripsDynamicData.inl.

// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline NiTriStripsDynamicData::NiTriStripsDynamicData()
    : m_usActiveVertices(0), m_usActiveTriangles(0)
{
}

// Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
// FUNCTION PC1.2.1 0x0073B4A0 XB1.2.1 0x82636FC0 PC1.2 0x008FEA10 PC1.1 0x007E22D0 PC1.0 0x007E2200 XB1.0 ?.
inline void NiTriStripsDynamicData::SetActiveVertexCount(UInt16 usActiveVertices) { m_usActiveVertices = usActiveVertices; }

// Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
// FUNCTION PC1.2.1 0x0073B4B0 XB1.2.1 0x82636FC8 PC1.2 0x008FEA20 PC1.1 0x007E22E0 PC1.0 0x007E2210 XB1.0 ?.
inline void NiTriStripsDynamicData::SetActiveTriangleCount(UInt16 usActiveTriangles)
{
    m_usActiveTriangles = usActiveTriangles;
    if (m_usStrips)
        m_pusStripLengths[0] = usActiveTriangles;
}
