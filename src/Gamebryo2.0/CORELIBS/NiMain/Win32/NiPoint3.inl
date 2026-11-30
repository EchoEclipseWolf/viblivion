// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiMain/Win32/NiPoint3.inl).
// Inline functions of NiPoint3.h; included at the end of it, like Gamebryo's NiPoint3.inl.

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline NiPoint3 NiPoint3::Perpendicular () const
{
    if(NiAbs(x) < NiAbs(y))
    {
        if(NiAbs(z) < NiAbs(x))
            return UnitCross(NiPoint3::UNIT_Z);
        else
            return UnitCross(NiPoint3::UNIT_X);
    }
    else
    {
        if(NiAbs(z) < NiAbs(y))
            return UnitCross(NiPoint3::UNIT_Z);
        else
            return UnitCross(NiPoint3::UNIT_Y);
    }
}

// Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiPoint3::UnitizeVector (NiPoint3& v)
{
    float fLeng;
    short sExp;
    unsigned int* pUIRep = (unsigned int*)&fLeng;

    fLeng = v.x * v.x + v.y * v.y + v.z * v.z;

    if (!(*pUIRep))
        fLeng = 0.0f;
    else
    {
        sExp = ((*pUIRep) >> 23) - 127;
        *pUIRep &= 0x7fffff;
        if (sExp & 0x1)
            *pUIRep |= 0x800000;
        sExp >>= 1;
        *pUIRep = ms_pSqrtTable[(*pUIRep) >> 16] | ((sExp + 127) << 23);
        fLeng = 1.0f / fLeng;
    }

    v.x *= fLeng;
    v.y *= fLeng;
    v.z *= fLeng;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline float NiPoint3::VectorLength (const NiPoint3& v)
{
    return v.Length();
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiPoint3::LoadBinary(NiStream& stream, NiPoint3* pkValues, unsigned int uiNumValues)
{
    NiStreamLoadBinary(stream, (float*)pkValues, uiNumValues * 3);
}

// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline NiPoint3::NiPoint3()
{
}

// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline NiPoint3::NiPoint3(float fX, float fY, float fZ)
{
    x = fX; y = fY; z = fZ;
}

// Name src: Gamebryo 1.2.2.6. Inline in Win32/NiPoint3.inl per OR PDB.
// FUNCTION PC1.2.1 0x008AA350 XB1.2.1 ? PC1.2 0x00702760 PC1.1 0x00538840 PC1.0 0x00538EC0 XB1.0 ?.
inline bool NiPoint3::operator==(const NiPoint3& point) const
{
    return x == point.x && y == point.y && z == point.z;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x0047D9B0 XB1.2.1 ? PC1.2 0x0047D7E0 PC1.1 0x00476290 PC1.0 0x00476320 XB1.0 ?.
inline NiPoint3 NiPoint3::operator+(const NiPoint3& point) const
{
    return NiPoint3(x + point.x, y + point.y, z + point.z);
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 F0x004121A0 XB1.2.1 ? PC1.2 F0x00412170 PC1.1 F0x004117B0 PC1.0 F0x00411910 XB1.0 ?.
inline NiPoint3 NiPoint3::operator-(const NiPoint3& point) const
{
    return NiPoint3(x - point.x, y - point.y, z - point.z);
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline NiPoint3 NiPoint3::operator-() const
{
    return NiPoint3(-x, -y, -z);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00404C90 XB1.2.1 0x827C7C90 PC1.2 0x00404CA0 PC1.1 0x00404450 PC1.0 0x004043B0 XB1.0 ?.
inline float NiPoint3::Length() const
{
    return NiSqrt(x * x + y * y + z * z);
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0043F350 XB1.2.1 0x82120950 PC1.2 0x0043F5F0 PC1.1 0x0043A330 PC1.0 0x0043A350 XB1.0 ?.
inline float NiPoint3::Unitize()
{
    float fLength = Length();

    if ( fLength > 1e-06f )
    {
        float fRecip = 1.0f/fLength;
        x *= fRecip;
        y *= fRecip;
        z *= fRecip;
    }
    else
    {
        x = 0.0f;
        y = 0.0f;
        z = 0.0f;
        fLength = 0.0f;
    }

    return fLength;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline float NiPoint3::XYLength() const
{
    return sqrtf(x * x + y * y);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0047DA40 XB1.2.1 ? PC1.2 0x0047D870 PC1.1 0x004762F0 PC1.0 0x00476380 XB1.0 ?.
inline float NiPoint3::SqrLength() const
{
    return x * x + y * y + z * z;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x004707B0 XB1.2.1 ? PC1.2 0x004706A0 PC1.1 0x00469B40 PC1.0 0x00469C50 XB1.0 ?.
inline NiPoint3 NiPoint3::operator*(float scale) const
{
    return NiPoint3(scale * x, scale * y, scale * z);
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x004BF9B0 XB1.2.1 ? PC1.2 0x004BF8A0 PC1.1 0x004B5CD0 PC1.0 0x004B5DF0 XB1.0 ?.
inline NiPoint3 NiPoint3::operator/(float scale) const
{
    float fInvScalar = 1.0f / scale;
    return NiPoint3(fInvScalar * x, fInvScalar * y, fInvScalar * z);
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline NiPoint3& NiPoint3::operator/=(float fScalar)
{
    float fInvScalar = 1.0f / fScalar;
    x *= fInvScalar;
    y *= fInvScalar;
    z *= fInvScalar;
    return *this;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline float& NiPoint3::operator[](int i) const
{
    // warning:  safe for 4-byte aligned class member data
    const float* base = &x;
    return (float&) base[i];
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x0047D9E0 XB1.2.1 ? PC1.2 0x0047D810 PC1.1 - PC1.0 - XB1.0 ?.
inline float NiPoint3::operator*(const NiPoint3& point) const
{
    return x * point.x + y * point.y + z * point.z;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline float NiPoint3::Dot(const NiPoint3& point) const
{
    return x * point.x + y * point.y + z * point.z;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x004121D0 XB1.2.1 ? PC1.2 0x004121A0 PC1.1 0x004117E0 PC1.0 0x00411940 XB1.0 ?.
inline NiPoint3& NiPoint3::operator+=(const NiPoint3& point)
{
    x += point.x;
    y += point.y;
    z += point.z;
    return *this;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x0043F320 XB1.2.1 ? PC1.2 0x0043F5C0 PC1.1 0x0043A2D0 PC1.0 0x0043A320 XB1.0 ?.
inline NiPoint3& NiPoint3::operator-=(const NiPoint3& point)
{
    x -= point.x;
    y -= point.y;
    z -= point.z;
    return *this;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x0069DD70 XB1.2.1 ? PC1.2 0x0069D950 PC1.1 0x0043A300 PC1.0 0x00686680 XB1.0 ?.
inline NiPoint3& NiPoint3::operator*=(float scale)
{
    x *= scale;
    y *= scale;
    z *= scale;
    return *this;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00498FE0 XB1.2.1 ? PC1.2 0x00498EA0 PC1.1 0x00491730 PC1.0 0x00491A50 XB1.0 ?.
inline NiPoint3 NiPoint3::Cross(const NiPoint3& pt) const
{
    return NiPoint3(y * pt.z - z * pt.y,
        z * pt.x - x * pt.z, x * pt.y - y * pt.x);
}

