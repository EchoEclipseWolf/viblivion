// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiMain/NiTriBasedGeomData.inl).
// Inline functions of NiTriBasedGeomData.h; included at the end of it, like Gamebryo's NiTriBasedGeomData.inl.

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiTriBasedGeomData::SetTriangleCount(unsigned short usTriangles)
{
    m_usTriangles = usTriangles;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 F0x0068F970 XB1.2.1 ? PC1.2 F0x0060CEB0 PC1.1 F0x004C06E0 PC1.0 F0x00465800 XB1.0 ?.
inline void NiTriBasedGeomData::SetActiveTriangleCount(UInt16 count)
{
    m_usTriangles = count;
}

// Name src: Gamebryo 2.3.0.1. Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x00702950 XB1.2.1 ? PC1.2 F0x004AEE70 PC1.1 F0x004A7430 PC1.0 F0x006F8790 XB1.0 ?.
inline UInt16 NiTriBasedGeomData::GetActiveTriangleCount() const
{
    return m_usTriangles;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 F0x005E1850 XB1.2.1 ? PC1.2 F0x0060CEE0 PC1.1 F0x005D6250 PC1.0 F0x007C8D20 XB1.0 ?.
inline void NiTriBasedGeomData::GetTriangleIndices(UInt16, UInt16& index0, UInt16& index1, UInt16& index2) const
{
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline UInt16 NiTriBasedGeomData::GetTriangleCount() const
{
    return m_usTriangles;
}
