// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiMain/NiColor.h).

#ifndef GAMEBRYO_NICOLOR_H
#define GAMEBRYO_NICOLOR_H

class NiStream;
// Type location src: OR PDB.
// CLASS NiColor. Name src: Gamebryo 1.2.2.6
class NiColor
{
public:
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiColor() : r(0.0f), g(0.0f), b(0.0f) {}
    // GLOBAL PC1.2.1 0x00B3FA90 XB1.2.1 0x82A85230 PC1.2 0x00BA4990 PC1.1 0x00B62070 PC1.0 0x00B483F0 XB1.0 ?. Name src: Gamebryo 1.2.2.6
    static const NiColor BLACK;
    // GLOBAL PC1.2.1 0x00B25AC4 XB1.2.1 ? PC1.2 0x00B2C6FC PC1.1 0x00AE4E24 PC1.0 0x00ACF814 XB1.0 ?. Name src: Gamebryo 1.2.2.6
    static const NiColor WHITE;
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00709430 XB1.2.1 0x825FAB88 PC1.2 0x008D29E0 PC1.1 0x006FCE00 PC1.0 0x006FFC70 XB1.0 ?.
    void LoadBinary(NiStream& stream);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x007094A0 XB1.2.1 0x825FAC18 PC1.2 0x008D4BA0 PC1.1 0x006FFA40 PC1.0 0x006FCFB0 XB1.0 ?.
    void SaveBinary(NiStream& stream);
    // Name src: Gamebryo 1.2.2.6. Inline per OR PDB (10 inlined sites); retail calls the.
    // FUNCTION PC1.2.1 F0x008AA390 XB1.2.1 ? PC1.2 F0x00544470 PC1.1 F0x00751ED0 PC1.0 F0x0042A1C0 XB1.0 ?.
    bool operator!=(const NiColor& other) const
    {
        return !(*this == other);
    }
    // Name src: Gamebryo 1.2.2.6. Locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00775F60 XB1.2.1 ? PC1.2 0x007E0E50 PC1.1 0x006DADB0 PC1.0 0x006DAE00 XB1.0 ?.
    NiColor operator*(float fScalar) const;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 F0x0069DD70 XB1.2.1 ? PC1.2 F0x0069D950 PC1.1 F0x0043A300 PC1.0 F0x00686680 XB1.0 ?.
    NiColor& operator*=(float fScalar) { r *= fScalar; g *= fScalar; b *= fScalar; return *this; }
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 2.3.0.1 (restructured).
    // FUNCTION PC1.2.1 0x00709370 XB1.2.1 0x825FAA60 PC1.2 0x008D4AE0 PC1.1 0x006FF980 PC1.0 0x006FFBB0 XB1.0 ?.
    char* GetViewerString(const char* pPrefix) const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008823C0 XB1.2.1 ? PC1.2 0x00891820 PC1.1 - PC1.0 - XB1.0 ?.
    float Luminance();
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00709340 XB1.2.1 ? PC1.2 0x008D4AB0 PC1.1 0x006FF940 PC1.0 0x006FFB70 XB1.0 ?.
    void Clamp();
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool operator==(const NiColor& other) const
    {
        return r == other.r && g == other.g && b == other.b;
    }

    // Remaining Gamebryo NiColor.inl arithmetic
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiColor(float fR, float fG, float fB) : r(fR), g(fG), b(fB) {}
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiColor& operator=(float fScalar) { r = fScalar; g = fScalar; b = fScalar; return *this; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiColor operator+(const NiColor& c) const
    { NiColor result = *this; result.r += c.r; result.g += c.g; result.b += c.b; return result; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiColor operator-(const NiColor& c) const
    { NiColor result = *this; result.r -= c.r; result.g -= c.g; result.b -= c.b; return result; }
    // Name src: Gamebryo 1.2.2.6. Args & locals src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiColor operator*(const NiColor& c) const
    { NiColor Result = *this; Result.r *= c.r; Result.g *= c.g; Result.b *= c.b; return Result; }
    // Name src: Gamebryo 1.2.2.6. Locals src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiColor operator/(float fScalar) const
    { NiColor Result = *this; Result.r /= fScalar; Result.g /= fScalar; Result.b /= fScalar; return Result; }
    // Name src: Gamebryo 1.2.2.6. Locals src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiColor operator/(const NiColor& c) const
    { NiColor Result = *this; Result.r /= c.r; Result.g /= c.g; Result.b /= c.b; return Result; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiColor operator-() const { return NiColor(-r, -g, -b); }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiColor& operator+=(const NiColor& c) { r += c.r; g += c.g; b += c.b; return *this; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiColor& operator-=(const NiColor& c) { r -= c.r; g -= c.g; b -= c.b; return *this; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiColor& operator*=(const NiColor& c) { r *= c.r; g *= c.g; b *= c.b; return *this; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiColor& operator/=(float fScalar) { r /= fScalar; g /= fScalar; b /= fScalar; return *this; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiColor& operator/=(const NiColor& c) { r /= c.r; g /= c.g; b /= c.b; return *this; }

    float r;  // Name src: Gamebryo 1.2.2.6
    float g;  // Name src: Gamebryo 1.2.2.6
    float b;  // Name src: Gamebryo 1.2.2.6

    // Name src: OR PDB. Body: Gamebryo 2.3 donor.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void Scale ();
};
#endif

#ifndef GAMEBRYO_NICOLORA_H
#define GAMEBRYO_NICOLORA_H

class NiStream;

// Type location src: OR PDB.
// CLASS NiColorA. Name src: Gamebryo 1.2.2.6
class NiColorA
{
public:
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiColorA(float red = 0.0f, float green = 0.0f, float blue = 0.0f, float alpha = 0.0f)
        : r(red), g(green), b(blue), a(alpha) {}
    // FUNCTION PC1.2.1 0x0047EA50 XB1.2.1 ? PC1.2 0x0047E870 PC1.1 0x00477300 PC1.0 0x004773F0 XB1.0 ?.
    // GLOBAL PC1.2.1 0x00B25AD0 XB1.2.1 ? PC1.2 0x00B2C708 PC1.1 0x00AE4E30 PC1.0 0x00ACF820 XB1.0 ?. Name src: Gamebryo 1.2.2.6
    static const NiColorA BLACK;
    // GLOBAL PC1.2.1 0x00B25AE0 XB1.2.1 ? PC1.2 0x00B2C718 PC1.1 0x00AE4E40 PC1.0 0x00ACF830 XB1.0 ? NiColorA::WHITE. Name src: Gamebryo 1.2.2.6
    static const NiColorA WHITE;
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x00715420 XB1.2.1 0x825FACA8 PC1.2 0x008D4C10 PC1.1 F0x00724910 PC1.0 F0x00724B70 XB1.0 ?.
    void LoadBinary(NiStream& stream);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00709510 XB1.2.1 0x825FAD58 PC1.2 0x008D4CA0 PC1.1 0x006FFAB0 PC1.0 0x006FFCE0 XB1.0 ?.
    void SaveBinary(NiStream& stream);
#ifdef XENON
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 - XB1.2.1 ? PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    bool operator!=(const NiColorA& other) const { return !(*this == other); }
#else
    bool operator!=(const NiColorA& other) const;
#endif
    // Name src: Gamebryo 1.2.2.6. Locals src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiColorA operator*(float scalar) const
    { NiColorA Result = *this; Result.r *= scalar; Result.g *= scalar; Result.b *= scalar; Result.a *= scalar; return Result; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiColorA operator+(const NiColorA& other) const
    { NiColorA result = *this; result.r += other.r; result.g += other.g; result.b += other.b; result.a += other.a; return result; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    friend NiColorA operator*(float scalar, const NiColorA& color)
    { return color * scalar; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiColorA& operator+=(const NiColorA& other)
    { r += other.r; g += other.g; b += other.b; a += other.a; return *this; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiColorA& operator*=(float scalar)
    { r *= scalar; g *= scalar; b *= scalar; a *= scalar; return *this; }
    // Name src: Gamebryo 1.2.2.6. Args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x007093D0 XB1.2.1 0x825FAAF0 PC1.2 0x008D4B40 PC1.1 0x006FF9E0 PC1.0 0x006FFC10 XB1.0 ?.
    char* GetViewerString(const char* pPrefix) const;
#ifdef XENON
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 - XB1.2.1 ? PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    bool operator==(const NiColorA& c) const
    { return r == c.r && g == c.g && b == c.b && a == c.a; }
#else
    bool operator==(const NiColorA& c) const;
#endif

    // Remaining Gamebryo NiColor.inl arithmetic
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiColorA& operator=(float fScalar) { r = fScalar; g = fScalar; b = fScalar; a = fScalar; return *this; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiColorA operator-(const NiColorA& c) const
    { NiColorA result = *this; result.r -= c.r; result.g -= c.g; result.b -= c.b; result.a -= c.a; return result; }
    // Name src: Gamebryo 1.2.2.6. Args & locals src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiColorA operator*(const NiColorA& c) const
    { NiColorA Result = *this; Result.r *= c.r; Result.g *= c.g; Result.b *= c.b; Result.a *= c.a; return Result; }
    // Name src: Gamebryo 1.2.2.6. Locals src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiColorA operator/(float fScalar) const
    { NiColorA Result = *this; Result.r /= fScalar; Result.g /= fScalar; Result.b /= fScalar; Result.a /= fScalar; return Result; }
    // Name src: Gamebryo 1.2.2.6. Locals src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiColorA operator/(const NiColorA& c) const
    { NiColorA Result = *this; Result.r /= c.r; Result.g /= c.g; Result.b /= c.b; Result.a /= c.a; return Result; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiColorA operator-() const { return NiColorA(-r, -g, -b, -a); }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiColorA& operator-=(const NiColorA& c) { r -= c.r; g -= c.g; b -= c.b; a -= c.a; return *this; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiColorA& operator*=(const NiColorA& c) { r *= c.r; g *= c.g; b *= c.b; a *= c.a; return *this; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiColorA& operator/=(float fScalar) { r /= fScalar; g /= fScalar; b /= fScalar; a /= fScalar; return *this; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiColorA& operator/=(const NiColorA& c) { r /= c.r; g /= c.g; b /= c.b; a /= c.a; return *this; }

    float r;  // Name src: Gamebryo 1.2.2.6
    float g;  // Name src: Gamebryo 1.2.2.6
    float b;  // Name src: Gamebryo 1.2.2.6
    float a;  // Name src: Gamebryo 1.2.2.6
};

// Name src: OR PDB. Body: Gamebryo 2.3 donor.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiColor::Scale()
{
    // Scale down by maximum component (preserves the final color).
    float fMax = r;
    if ( g > fMax )
        fMax = g;
    if ( b > fMax )
        fMax = b;

    if ( fMax > 1.0f )
    {
        float fInvMax = 1.0f/fMax;
        r *= fInvMax;
        g *= fInvMax;
        b *= fInvMax;
    }
}

#endif
