// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiCollision/NiHalfSpaceBV.inl).
// Inline functions of NiHalfSpaceBV.h; included at the end of it, like Gamebryo's NiHalfSpaceBV.inl.

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiHalfSpaceBV::SetNormal(NiPoint3& kNormal)
{
    // ensure the normal is unitized for collision testing
    NiPoint3 kTemp = kNormal;
    kTemp.Unitize();

    m_kPlane.SetNormal(kTemp);
    m_kPlane.SetConstant(kTemp * m_kCenter);
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline const NiPoint3& NiHalfSpaceBV::GetNormal() const
{
    return m_kPlane.GetNormal();
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiHalfSpaceBV::SetCenter(NiPoint3& kCenter)
{
    m_kCenter = kCenter; m_kPlane.SetConstant(m_kPlane.GetNormal() * kCenter);
}

// FUNCTION PC1.2.1 F0x0096CD80 XB1.2.1 ? PC1.2 F0x006CDFF0 PC1.1 F0x004C06F0 PC1.0 F0x006A7FA0 XB1.0 ?.
inline NiHalfSpaceBV::~NiHalfSpaceBV()
{
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00924E30 XB1.2.1 0x827E5B80 PC1.2 0x006C07F0 PC1.1 0x00686C40 PC1.0 0x007A3C10 XB1.0 ?.
inline int NiHalfSpaceBV::Type() const
{
    return HALFSPACE_BV;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline const NiPlane& NiHalfSpaceBV::GetPlane() const
{
    return m_kPlane;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline const NiPoint3& NiHalfSpaceBV::GetCenter() const
{
    return m_kCenter;
}

// Args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0095F620 XB1.2.1 0x82899718 PC1.2 0x006C0800 PC1.1 0x006A71F0 PC1.0 0x006A7060 XB1.0 ?.
inline NiHalfSpaceBV::NiHalfSpaceBV(const NiPoint3& kPoint, const NiPoint3& kNormal)
{
    m_kCenter = kPoint;
    NiPlane kPlane;
    kPlane.SetNormal(kNormal);
    kPlane.SetConstant(kNormal * kPoint);
    SetPlane(kPlane);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0095F6A0 XB1.2.1 0x828997C0 PC1.2 0x006C0880 PC1.1 0x006A7290 PC1.0 0x006A7100 XB1.0 ?.
inline NiBoundingVolume* NiHalfSpaceBV::Create() const
{
    return new NiHalfSpaceBV;
}
