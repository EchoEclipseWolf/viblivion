// File src: OR PDB (W:/Altar/Oblivion/Sources/BSHavok/bhkConvert.h).
#ifndef BSHAVOK_BHKCONVERT_H
#define BSHAVOK_BHKCONVERT_H

#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint3.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMatrix3.h"
#include <hkmath/hkMath.h>
#include "Types.h"
#include "OblivionVersion.h"

class NiPoint3;

// Vector type of the Bethesda cinfo records and their stream helpers: four plain floats with the hkVector4
// layout. It default-constructs to zero and copies per component with x87 loads/stores (the cinfo
// constructors store every vector twice: once here, once in their own body), and, unlike the SDK hkVector4,
// it never makes a function /GS-protected. Name src: OR PDB
class __declspec(align(16)) bhkVector4
{
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bhkVector4() : fX(0.0f), fY(0.0f), fZ(0.0f), fW(0.0f) {}
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bhkVector4(const bhkVector4& arOther) : fX(arOther.fX), fY(arOther.fY), fZ(arOther.fZ), fW(arOther.fW) {}

    // Name src: EXE.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void operator=(const bhkVector4& arOther)
    {
        fX = arOther.fX;
        fY = arOther.fY;
        fZ = arOther.fZ;
        fW = arOther.fW;
    }
    // Name src: EXE.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void operator=(const hkVector4& arOther)
    {
        fX = arOther(0);
        fY = arOther(1);
        fZ = arOther(2);
        fW = arOther(3);
    }

    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void setZero4() { fX = 0.0f; fY = 0.0f; fZ = 0.0f; fW = 0.0f; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void setAll3(float afValue) { fX = afValue; fY = afValue; fZ = afValue; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void mul4(float afScale) { fX *= afScale; fY *= afScale; fZ *= afScale; fW *= afScale; }
    // Name src: EXE.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void set(float afX, float afY, float afZ, float afW)
    {
        fX = afX;
        fY = afY;
        fZ = afZ;
        fW = afW;
    }

    // Stores a Gamebryo point scaled to Havok units (fW untouched by the scale).
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004F8840 XB1.2.1 ? PC1.2 0x004F88D0 PC1.1 0x004EDF50 PC1.0 0x004EE410 XB1.0 ?.
    void NI2HKNS(const NiPoint3& arPoint)
    {
        float dScale = 0.1428767293691635f;
        __m128 kTemp;
        float* pTemp = (float*)&kTemp;
        pTemp[0] = arPoint.x * dScale;
        pTemp[1] = arPoint.y * dScale;
        pTemp[2] = arPoint.z * dScale;
        *(__m128*)&fX = kTemp;
    }

    float& operator()(int i) { return m_afQuad[i]; }
    const float& operator()(int i) const { return m_afQuad[i]; }

    // The record viewed as the SDK vector it is streamed into.
    // Name src: inferred.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    hkVector4& AsHk() { return *reinterpret_cast<hkVector4*>(this); }
    // Name src: inferred.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    const hkVector4& AsHk() const { return *reinterpret_cast<const hkVector4*>(this); }
    // Name src: EXE.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    operator hkVector4&() { return AsHk(); }
    operator const hkVector4&() const { return AsHk(); }

    // Out-of-line copy from an SDK vector: reads with the SSE accessors, writes x87 floats.
    bhkVector4& FromHK(const hkVector4* apSrc);

    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    hkVector4& ToHK(hkVector4& arOut) const
    {
        arOut.set(fX, fY, fZ, fW);
        return arOut;
    }

    // Gamebryo point scaled into Havok units; fW is zeroed.
    bhkVector4& NI2HK(const NiPoint3& arPoint);

    union
    {
        struct
        {
            float fX;                    // 00
            float fY;                    // 04
            float fZ;                    // 08
            float fW;                    // 0C
        };
        float m_afQuad[4];
        __m128 m_quad;
    };
};

// Builds an SDK vector component by component from four floats (the cinfo Init paths pass their
// record vectors through it, so the floats land in by-value slots before the vector is written).
// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline hkVector4 bhkMakeVector4(float afX, float afY, float afZ, float afW)
{
    hkVector4 kOut;
    kOut(0) = afX;
    kOut(1) = afY;
    kOut(2) = afZ;
    kOut(3) = afW;
    return kOut;
}

class NiMatrix3;
class NiTransform;

// Rotation record of the Bethesda cinfos: three bhkVector4 columns with the hkRotation layout.
// Type location src: FNV PDB.
// CLASS bhkMatrix3. Name src: OR PDB
class bhkMatrix3
{
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void setIdentity()
    {
        Col0.set(1.0f, 0.0f, 0.0f, 0.0f);
        Col1.set(0.0f, 1.0f, 0.0f, 0.0f);
        Col2.set(0.0f, 0.0f, 1.0f, 0.0f);
    }
    // Copies the three columns to a Havok rotation.
    hkRotation& ToHK(hkRotation& arDst) const;
    // Copies the three columns of another record.
    bhkMatrix3& operator=(const bhkMatrix3& arSrc);

    bhkVector4 Col0;                    // 00. Name src: OR PDB
    bhkVector4 Col1;                    // 10. Name src: OR PDB
    bhkVector4 Col2;                    // 20. Name src: OR PDB
};

// Transform record of the Bethesda cinfos: rotation columns plus translation, hkTransform layout; default-
// constructs to all zeros.
// Type location src: FNV PDB.
// CLASS bhkTransform. Name src: OR PDB
class bhkTransform
{
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void setIdentity()
    {
        Rot.setIdentity();
        Trans.setZero4();
    }
    // Copies the transform to a Havok transform (rotation through bhkMatrix3::ToHK, translation as floats).
    hkTransform& ToHK(hkTransform& arOut) const;
    // Copies the four rows of another transform.
    bhkTransform& operator=(const bhkTransform& arSrc);

    // Name src: inferred.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    hkTransform& AsHk() { return *reinterpret_cast<hkTransform*>(this); }
    // Name src: inferred.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    const hkTransform& AsHk() const { return *reinterpret_cast<const hkTransform*>(this); }

    bhkMatrix3 Rot;                     // 00. Name src: OR PDB
    bhkVector4 Trans;                   // 30. Name src: OR PDB
};

#if OBLIVION_VERSION < OBLIVION_1_2_0214
// Name src: OR PDB.
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline hkRotation& bhkMatrix3::ToHK(hkRotation& arDst) const
{
    Col0.ToHK(arDst.getColumn(0));
    Col1.ToHK(arDst.getColumn(1));
    Col2.ToHK(arDst.getColumn(2));
    return arDst;
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 F0x00734080 PC1.0 F0x00734230 XB1.0 ?.
inline hkTransform& bhkTransform::ToHK(hkTransform& arDst) const
{
    Rot.ToHK(arDst.getRotation());
    Trans.ToHK(arDst.getTranslation());
    return arDst;
}
#endif

// Scalar unit conversions between Gamebryo and Havok space.
// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline float NI2HK(float afValue) { return (float)(afValue * 0.14287673f); }
// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline float HK2NI(float afValue) { return (float)(afValue * 6.999040126800537f); }

// Copies a Gamebryo point into a Havok vector (no unit scale, w untouched).
// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline hkVector4& NI2HKNS(hkVector4& arOut, const NiPoint3& arPoint)
{
    arOut(0) = arPoint.x;
    arOut(1) = arPoint.y;
    arOut(2) = arPoint.z;
    return arOut;
}

// Converts a Havok vector to a Gamebryo point.
#if OBLIVION_VERSION < OBLIVION_1_2_0214
// Name src: OR PDB.
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x004CD060 PC1.0 0x004CD220 XB1.0 ?.
inline void HK2NINS(NiPoint3* apOut, const hkVector4* apVec)
{
    apOut->x = apVec->getSimdAt(0);
    apOut->y = apVec->getSimdAt(1);
    apOut->z = apVec->getSimdAt(2);
}
#else
void HK2NINS(NiPoint3* apOut, const hkVector4* apVec);
#endif

// Copies the transposed rotation of a Gamebryo transform into a Havok transform (three columns of vectors).
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00539850 XB1.2.1 ? PC1.2 0x005398A0 PC1.1 0x0052E220 PC1.0 0x0052E7B0 XB1.0 ?.
hkRotation* NI2HK(hkRotation* apOut, const class NiMatrix3* apIn);

// Converts a Gamebryo transform to a Havok transform: transposed rotation and scaled translation.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005398E0 XB1.2.1 ? PC1.2 0x00539930 PC1.1 0x0052E280 PC1.0 0x0052E810 XB1.0 ?.
hkTransform* NI2HK(hkTransform* apOut, const class NiTransform* apIn);

// Game units to Havok units.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004529E0 XB1.2.1 ? PC1.2 0x004529C0 PC1.1 0x0044CBA0 PC1.0 0x0044CD00 XB1.0 ?.
hkVector4* NI2HK(hkVector4* apOut, const NiPoint3* apIn);

NiMatrix3* HK2NI(NiMatrix3* apOut, const hkVector4* apRotation);

// Copies the rotation of a Havok transform into a Gamebryo matrix, transposed.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00607740 XB1.2.1 ? PC1.2 0x00607590 PC1.1 0x005F7560 PC1.0 0x005F7650 XB1.0 ?.
inline NiMatrix3* HK2NI(NiMatrix3* apOut, const hkTransform* apIn)
{
    for (int i = 0; i < 3; i++)
    {
        hkVector4 kColumn = apIn->getRotation().getColumn(i);
        hkReal fX = kColumn.getSimdAt(0);
        hkReal fY = kColumn.getSimdAt(1);
        hkReal fZ = kColumn.getSimdAt(2);
        apOut->SetCol(i, fX, fY, fZ);
    }
    return apOut;
}

// Converts a Havok vector to a scaled world vector.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0043F3E0 XB1.2.1 0x822BE0D0 PC1.2 0x0043F680 PC1.1 0x0043A390 PC1.0 0x0043A3B0 XB1.0 ?.
inline NiPoint3* HK2NI(NiPoint3* out, const hkVector4* vector)
{
    float scale = 6.999040126800537f;
    out->x = (float)vector->getSimdAt(0) * scale;
    out->y = (float)vector->getSimdAt(1) * scale;
    out->z = (float)vector->getSimdAt(2) * scale;
    return out;
}

#endif
