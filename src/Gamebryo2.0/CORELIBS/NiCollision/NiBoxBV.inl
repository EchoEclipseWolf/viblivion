// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiCollision/NiBoxBV.inl).
// Inline functions of NiBoxBV.h; included at the end of it, like Gamebryo's NiBoxBV.inl.

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline const NiPoint3* NiBoxBV::GetAxes() const
{
    return m_kBox.m_akAxis;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline const float* NiBoxBV::GetExtents() const
{
    return m_kBox.m_afExtent;
}

// FUNCTION PC1.2.1 F0x0096CD80 XB1.2.1 ? PC1.2 F0x006CDFF0 PC1.1 F0x004C06F0 PC1.0 F0x006A7FA0 XB1.0 ?.
inline NiBoxBV::~NiBoxBV()
{
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0091FEA0 XB1.2.1 ? PC1.2 0x0060E1E0 PC1.1 0x00818790 PC1.0 0x0063A1D0 XB1.0 ?.
inline int NiBoxBV::Type() const
{
    return BOX_BV;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiBoxBV::SetBox(const NiBox& box)
{
    m_kBox = box;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline const NiBox& NiBoxBV::GetBox() const
{
    return m_kBox;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiBoxBV::SetCenter(const NiPoint3& center)
{
    m_kBox.m_kCenter = center;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline const NiPoint3& NiBoxBV::GetCenter() const
{
    return m_kBox.m_kCenter;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiBoxBV::SetAxis(int which, const NiPoint3& axis)
{
    m_kBox.m_akAxis[which] = axis;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline const NiPoint3& NiBoxBV::GetAxis(int which) const
{
    return m_kBox.m_akAxis[which];
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiBoxBV::SetExtent(int which, float extent)
{
    m_kBox.m_afExtent[which] = extent;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline float NiBoxBV::GetExtent(int which) const
{
    return m_kBox.m_afExtent[which];
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x009682B0 XB1.2.1 0x82893340 PC1.2 0x006C9520 PC1.1 0x006AF4B0 PC1.0 0x006AF340 XB1.0 ?.
inline NiBoundingVolume* NiBoxBV::Create() const
{
    return new NiBoxBV;
}
