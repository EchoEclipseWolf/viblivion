// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiMain/NiPoint2.h).
#ifndef GAMEBRYO_NIPOINT2_H
#define GAMEBRYO_NIPOINT2_H

#include "Gamebryo2.0/CORELIBS/NiMain/NiMath.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStream.h"

// Type location src: OR PDB.
// CLASS NiPoint2. Name src: Gamebryo 1.2.2.6
class NiPoint2
{
public:
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiPoint2();
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiPoint2(float fX, float fY);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00714BA0 XB1.2.1 0x82602620 PC1.2 0x008E0230 PC1.1 0x0073D4F0 PC1.0 0x0073D6A0 XB1.0 ?.
    void LoadBinary(NiStream& stream);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00714BF0 XB1.2.1 0x82602688 PC1.2 0x008E0280 PC1.1 0x0073D540 PC1.0 0x0073D6F0 XB1.0 ?.
    void SaveBinary(NiStream& stream);
    bool operator==(const NiPoint2& pt) const;
    bool operator!=(const NiPoint2& pt) const;

    // GLOBAL PC1.2.1 0x00B3FC80 XB1.2.1 ? PC1.2 0x00BA4B80 PC1.1 0x00B62F9C PC1.0 0x00B4931C XB1.0 ?. Name src: Gamebryo 1.2.2.6
    static const NiPoint2 ZERO;
    // GLOBAL PC1.2.1 0x00B270FC XB1.2.1 ? PC1.2 0x00B2DD1C PC1.1 0x00AE6450 PC1.0 0x00AD0E40 XB1.0 ?. Name src: OR PDB
    static const NiPoint2 UNIT_X;
    // GLOBAL PC1.2.1 0x00B27104 XB1.2.1 ? PC1.2 0x00B2DD24 PC1.1 0x00AE6458 PC1.0 0x00AD0E48 XB1.0 ?. Name src: OR PDB
    static const NiPoint2 UNIT_Y;

    float x;  // Name src: Gamebryo 1.2.2.6
    float y;  // Name src: Gamebryo 1.2.2.6

    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    float SqrLength () const;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    float Length () const;
    // Name src: Gamebryo 2.3.0.1. Args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00499020 XB1.2.1 0x821CD438 PC1.2 0x00498EE0 PC1.1 0x00491770 PC1.0 0x00491A90 XB1.0 ?.
    float Unitize ();
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    float Dot (const NiPoint2& pt) const;
    // Name src: EXE.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiPoint2 operator+ (const NiPoint2& pt) const;
    // Name src: EXE.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiPoint2 operator- (const NiPoint2& pt) const;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiPoint2 operator- () const { return NiPoint2(-x, -y); }
    NiPoint2& operator/= (float fScalar);
    NiPoint2& operator*= (float fScalar);
    friend NiPoint2 operator* (float fScalar, const NiPoint2& pt);

    // Name src: OR PDB. Body: Gamebryo 2.3 donor.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static NiPoint2 ComponentProduct (const NiPoint2& p0, const NiPoint2& p1);

    // Name src: OR PDB. Body: Gamebryo 2.3 donor.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    char* GetViewerString (const char* pPrefix) const;

    // Name src: OR PDB. Body: Gamebryo 1.2.2.6 donor.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    float& operator[] (int i) const
        {
            // warning:  safe for 4-byte aligned class member data
            const float* base = &x;
            return (float&) base[i];
        }
};

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline NiPoint2 operator* (float fScalar, const NiPoint2& pt)
{
    NiPoint2 Result = pt;
    Result *= fScalar;
    return Result;
}

#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint2.inl"

// Name src: OR PDB. Body: Gamebryo 2.3 donor.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline NiPoint2 NiPoint2::ComponentProduct(const NiPoint2& p0,
                                            const NiPoint2& p1)
{
    return NiPoint2(p0.x*p1.x,p0.y*p1.y);
}

// Name src: OR PDB. Body: Gamebryo 2.3 donor.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline char* NiPoint2::GetViewerString(const char* pPrefix) const
{
    unsigned int uiLen = strlen(pPrefix) + 36;
    char* pString = NiAlloc(char, uiLen);
    NiSprintf(pString, uiLen, "%s = (%g,%g)", pPrefix, x, y);
    return pString;
}

#endif
