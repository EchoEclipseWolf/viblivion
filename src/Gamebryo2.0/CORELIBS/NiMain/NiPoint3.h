// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiMain/NiPoint3.h).
#ifndef GAMEBRYO_NIPOINT3_H
#define GAMEBRYO_NIPOINT3_H


#include "Gamebryo2.0/CORELIBS/NiMain/NiMath.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStream.h"
#include <math.h>

class NiStream;

#define NiPointPlusPoint(result,pt0,pt1) \
{ \
    result.x = (pt0).x + (pt1).x; \
    result.y = (pt0).y + (pt1).y; \
    result.z = (pt0).z + (pt1).z; \
}

#define NiPointMinusPoint(result,pt0,pt1) \
{ \
    result.x = (pt0).x - (pt1).x; \
    result.y = (pt0).y - (pt1).y; \
    result.z = (pt0).z - (pt1).z; \
}

#define NiPointDotPoint(result,pt0,pt1) \
{ \
    result = (pt0).x * (pt1).x + (pt0).y * (pt1).y + (pt0).z * (pt1).z; \
}

#define NiScalarTimesPoint(result,s,pt) \
{ \
    result.x = s * (pt).x; \
    result.y = s * (pt).y; \
    result.z = s * (pt).z; \
}

#define NiScalarTimesPointPlusPoint(result,s,pt0,pt1) \
{ \
    result.x = s * (pt0).x + (pt1).x; \
    result.y = s * (pt0).y + (pt1).y; \
    result.z = s * (pt0).z + (pt1).z; \
}

#define NiScalarTimesPointPlusScalarTimesPoint(result,s0,pt0,s1,pt1) \
{ \
    result.x = s0 * (pt0).x + s1 * (pt1).x; \
    result.y = s0 * (pt0).y + s1 * (pt1).y; \
    result.z = s0 * (pt0).z + s1 * (pt1).z; \
}

// Gamebryo 3D vector.

// Type location src: OR PDB.
// CLASS NiPoint3. Name src: Gamebryo 1.2.2.6
class NiPoint3
{
public:
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiPoint3();
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiPoint3(float fX, float fY, float fZ);
    // GLOBAL PC1.2.1 0x00B3F9A8 XB1.2.1 0x82A84DA4 PC1.2 0x00BA48A8 PC1.1 0x00B61F54 PC1.0 0x00B482D0 XB1.0 ?. Name src: Gamebryo 1.2.2.6
    static const NiPoint3 ZERO;
    // GLOBAL PC1.2.1 0x00B258D0 XB1.2.1 0x82A4ECF4 PC1.2 0x00B2C50C PC1.1 0x00AE4DF0 PC1.0 0x00ACF7E0 XB1.0 ?. Name src: Gamebryo 1.2.2.6
    static const NiPoint3 UNIT_X;
    // GLOBAL PC1.2.1 0x00B258DC XB1.2.1 0x82A4ED00 PC1.2 0x00B2C518 PC1.1 0x00AE4DFC PC1.0 0x00ACF7EC XB1.0 ?. Name src: Gamebryo 1.2.2.6
    static const NiPoint3 UNIT_Y;
    // GLOBAL PC1.2.1 0x00B258E8 XB1.2.1 0x82A4ED0C PC1.2 0x00B2C524 PC1.1 0x00AE4E08 PC1.0 0x00ACF7F8 XB1.0 ?. Name src: Gamebryo 1.2.2.6
    static const NiPoint3 UNIT_Z;
    // GLOBAL PC1.2.1 0x00B258F4 XB1.2.1 0x82A4ED18 PC1.2 0x00B2C530 PC1.1 0x00AE4E14 PC1.0 0x00ACF804 XB1.0 ?. Name src: Gamebryo 1.2.2.6
    static const NiPoint3 UNIT_ALL;
protected:
    // GLOBAL PC1.2.1 0x00B3FD88 XB1.2.1 0x82A8571C PC1.2 0x00BA4C88 PC1.1 0x00B630E0 PC1.0 0x00B49460 XB1.0 ?. Name src: Gamebryo 2.3.0.1
    static unsigned int* ms_pSqrtTable;
    // Name & args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x007072E0 XB1.2.1 0x825EEB38 PC1.2 0x008D2950 PC1.1 0x006FCD90 PC1.0 0x006FCF40 XB1.0 ?.
    static unsigned int* InitSqrtTable();
public:
    // Name src: Gamebryo 2.3.0.1. Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00725860 XB1.2.1 0x82620BF0 PC1.2 0x008F11A0 PC1.1 0x007447B0 PC1.0 0x007448A0 XB1.0 ?.
    static void _SDMInit();
    // Name & args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x00725870 XB1.2.1 0x82620C18 PC1.2 0x008F11B0 PC1.1 0x007447C0 PC1.0 0x007448B0 XB1.0 ?.
    static void _SDMShutdown();
    // Name src: Gamebryo 2.3.0.1. Args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00725890 XB1.2.1 ? PC1.2 0x008F11D0 PC1.1 0x007447E0 PC1.0 0x007448D0 XB1.0 ?.
    static void UnitizeVectors(NiPoint3* pkV, unsigned int uiNum, unsigned int uiStride);
    // Name src: Gamebryo 2.3.0.1. Args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00725BD0 XB1.2.1 0x82620CF8 PC1.2 0x008F1510 PC1.1 0x00744AF0 PC1.0 0x00744BE0 XB1.0 ?.
    static void PointsPlusEqualFloatTimesPoints(NiPoint3* pkDst, float f, const NiPoint3* pkSrc, unsigned int uiVerts);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x00709430 XB1.2.1 ? PC1.2 F0x008D29E0 PC1.1 F0x006FCE00 PC1.0 F0x006FFC70 XB1.0 ?.
    void LoadBinary(NiStream& stream);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static void LoadBinary(NiStream& stream, NiPoint3* pkValues, unsigned int uiNumValues);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x007094A0 XB1.2.1 ? PC1.2 F0x008D4BA0 PC1.1 F0x006FFA40 PC1.0 F0x006FCFB0 XB1.0 ?.
    void SaveBinary(NiStream& stream);
    // Name src: Gamebryo 1.2.2.6. Args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x00707280 XB1.2.1 0x825EEAA8 PC1.2 0x008D28F0 PC1.1 0x006FCD30 PC1.0 0x006FCEE0 XB1.0 ?.
    char* GetViewerString(const char* pPrefix) const;
    // Name src: Gamebryo 1.2.2.6. Inline in NiPoint3.h per OR PDB; the retail.
    // FUNCTION PC1.2.1 F0x008AA390 XB1.2.1 ? PC1.2 F0x00544470 PC1.1 F0x00751ED0 PC1.0 F0x0042A1C0 XB1.0 ?.
    bool operator!=(const NiPoint3& point) const
    {
        return !(*this == point);
    }
    bool operator==(const NiPoint3& pt) const;
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0043F350 XB1.2.1 0x82120950 PC1.2 0x0043F5F0 PC1.1 0x0043A330 PC1.0 0x0043A350 XB1.0 ?.
    float Unitize();
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x004BF9E0 XB1.2.1 0x821FEDD0 PC1.2 0x004BF8D0 PC1.1 0x004B5D00 PC1.0 0x004B5E20 XB1.0 ?.
    NiPoint3 UnitCross(const NiPoint3& pt) const;

    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x0047D9B0 XB1.2.1 ? PC1.2 0x0047D7E0 PC1.1 0x00476290 PC1.0 0x00476320 XB1.0 ?.
    NiPoint3 operator+(const NiPoint3& point) const;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 F0x004121A0 XB1.2.1 ? PC1.2 F0x00412170 PC1.1 F0x004117B0 PC1.0 F0x00411910 XB1.0 ?.
    NiPoint3 operator-(const NiPoint3& point) const;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiPoint3 operator-() const;
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00404C90 XB1.2.1 0x827C7C90 PC1.2 0x00404CA0 PC1.1 0x00404450 PC1.0 0x004043B0 XB1.0 ?.
    float Length() const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    float XYLength() const;
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0047DA40 XB1.2.1 ? PC1.2 0x0047D870 PC1.1 0x004762F0 PC1.0 0x00476380 XB1.0 ?.
    float SqrLength() const;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x004707B0 XB1.2.1 ? PC1.2 0x004706A0 PC1.1 0x00469B40 PC1.0 0x00469C50 XB1.0 ?.
    NiPoint3 operator*(float scale) const;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x004BF9B0 XB1.2.1 ? PC1.2 0x004BF8A0 PC1.1 0x004B5CD0 PC1.0 0x004B5DF0 XB1.0 ?.
    NiPoint3 operator/(float scale) const;
    NiPoint3& operator/=(float fScalar);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    float& operator[] (int i) const;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x0047D9E0 XB1.2.1 ? PC1.2 0x0047D810 PC1.1 - PC1.0 - XB1.0 ?.
    float operator*(const NiPoint3& point) const;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    float Dot(const NiPoint3& point) const;

    NiPoint3& operator+=(const NiPoint3& point);
    NiPoint3& operator-=(const NiPoint3& point);
    NiPoint3& operator*=(float scale);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00498FE0 XB1.2.1 ? PC1.2 0x00498EA0 PC1.1 0x00491730 PC1.0 0x00491A50 XB1.0 ?.
    NiPoint3 Cross(const NiPoint3& pt) const;

    float x;    // 00. Name src: Gamebryo 1.2.2.6
    float y;    // 04. Name src: Gamebryo 1.2.2.6
    float z;    // 08. Name src: Gamebryo 1.2.2.6

    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiPoint3 Perpendicular () const;
    // Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static void UnitizeVector (NiPoint3& v);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static float VectorLength (const NiPoint3& v);
};


// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x0047DA10 XB1.2.1 ? PC1.2 0x0047D840 PC1.1 0x004762C0 PC1.0 0x00476350 XB1.0 ?.
inline NiPoint3 operator*(float scale, const NiPoint3& point)
{
    return NiPoint3(scale * point.x, scale * point.y, scale * point.z);
}

#include "Gamebryo2.0/CORELIBS/NiMain/Win32/NiPoint3.inl"

#endif
