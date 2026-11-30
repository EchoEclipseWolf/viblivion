// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiMain/NiPoint2.inl).
// Inline functions of NiPoint2.h; included at the end of it, like Gamebryo's NiPoint2.inl.

// Name src: EXE.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline NiPoint2 NiPoint2::operator+ (const NiPoint2& pt) const
{
    NiPoint2 result = *this;
    result.x += pt.x;
    result.y += pt.y;
    return result;
}

// Name src: EXE.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline NiPoint2 NiPoint2::operator- (const NiPoint2& pt) const
{
    NiPoint2 result = *this;
    result.x -= pt.x;
    result.y -= pt.y;
    return result;
}

// Name src: EXE.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline NiPoint2& NiPoint2::operator/= (float fScalar)
{
    x /= fScalar;
    y /= fScalar;
    return *this;
}

// Name src: EXE.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline NiPoint2& NiPoint2::operator*= (float fScalar)
{
    x *= fScalar;
    y *= fScalar;
    return *this;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline float NiPoint2::SqrLength () const
{
    return x*x+y*y;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline float NiPoint2::Length () const
{
    return NiSqrt(SqrLength());
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline float NiPoint2::Dot (const NiPoint2& pt) const
{
    return x*pt.x+y*pt.y;
}

// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline NiPoint2::NiPoint2()
{
}

// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline NiPoint2::NiPoint2(float fX, float fY)
{
    x = fX; y = fY;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline bool NiPoint2::operator==(const NiPoint2& pt) const
{
    return (x == pt.x && y == pt.y);
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline bool NiPoint2::operator!=(const NiPoint2& pt) const
{
    return !operator==(pt);
}

// Name src: Gamebryo 2.3.0.1. Args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00499020 XB1.2.1 0x821CD438 PC1.2 0x00498EE0 PC1.1 0x00491770 PC1.0 0x00491A90 XB1.0 ?.
inline float NiPoint2::Unitize()
{
    float fLength = Length();

    if (fLength > 1e-06f)
    {
        float fRecip = 1.0f / fLength;
        x *= fRecip;
        y *= fRecip;
    }
    else
    {
        x = 0.0f;
        y = 0.0f;
        fLength = 0.0f;
    }

    return fLength;
}
