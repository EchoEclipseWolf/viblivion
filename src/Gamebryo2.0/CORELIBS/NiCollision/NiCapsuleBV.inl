// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiCollision/NiCapsuleBV.inl).
// Inline functions of NiCapsuleBV.h; included at the end of it, like Gamebryo's NiCapsuleBV.inl.

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiCapsuleBV::SetRadius(float fRadius)
{
    m_kCapsule.m_fRadius = fRadius;
    CalculateCapsule();
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline const NiPoint3& NiCapsuleBV::GetOrigin() const
{
    return m_kCapsule.m_kSegment.m_kOrigin;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline const NiPoint3& NiCapsuleBV::GetDirection() const
{
    return m_kCapsule.m_kSegment.m_kDirection;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x009600B0 XB1.2.1 0x8288D430 PC1.2 0x006C1340 PC1.1 0x006A7CD0 PC1.0 0x006A7B40 XB1.0 ?.
inline void NiCapsuleBV::CalculateCapsule()
{
    m_kCapsule.m_kSegment.m_kOrigin =
        m_kCenter - m_kAxis * (m_fExtent - m_kCapsule.m_fRadius);
    m_kCapsule.m_kSegment.m_kDirection =
        m_kAxis * (m_fExtent - m_kCapsule.m_fRadius) * 2.0f;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline const NiCapsule& NiCapsuleBV::GetCapsule() const
{
    return m_kCapsule;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiCapsuleBV::SetAxis(const NiPoint3& kAxis)
{
    m_kAxis = kAxis; CalculateCapsule();
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiCapsuleBV::SetCenter(const NiPoint3& kCenter)
{
    m_kCenter = kCenter; CalculateCapsule();
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiCapsuleBV::SetExtent(const float fExtent)
{
    m_fExtent = fExtent; CalculateCapsule();
}

// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 0x006A8EB0 PC1.0 0x006A8D40 XB1.0 ?.
inline NiCapsuleBV::NiCapsuleBV(const NiCapsuleBV& volume)
{
    Copy(volume);
}

// FUNCTION PC1.2.1 F0x0096CD80 XB1.2.1 ? PC1.2 F0x006CDFF0 PC1.1 F0x004C06F0 PC1.0 F0x006A7FA0 XB1.0 ?.
inline NiCapsuleBV::~NiCapsuleBV()
{
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x008CF6B0 XB1.2.1 0x82648B18 PC1.2 0x008D4DD0 PC1.1 0x00759B60 PC1.0 0x00800FA0 XB1.0 ?.
inline int NiCapsuleBV::Type() const
{
    return CAPSULE_BV;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline const NiPoint3& NiCapsuleBV::GetCenter() const
{
    return m_kCenter;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline const NiPoint3& NiCapsuleBV::GetAxis() const
{
    return m_kAxis;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline float NiCapsuleBV::GetExtent() const
{
    return m_fExtent;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline float NiCapsuleBV::GetRadius() const
{
    return m_kCapsule.m_fRadius;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline const NiSegment& NiCapsuleBV::GetSegment() const
{
    return m_kCapsule.m_kSegment;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x009613E0 XB1.2.1 0x8288E708 PC1.2 0x006C2670 PC1.1 0x006A8F10 PC1.0 0x006A8DA0 XB1.0 ?.
inline NiBoundingVolume* NiCapsuleBV::Create() const
{
    return new NiCapsuleBV;
}
