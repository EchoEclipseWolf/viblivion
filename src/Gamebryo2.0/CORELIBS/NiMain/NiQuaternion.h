// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiMain/NiQuaternion.h).
#ifndef GAMEBRYO_NIQUATERNION_H
#define GAMEBRYO_NIQUATERNION_H

#include "Gamebryo2.0/CORELIBS/NiMain/NiMath.h"

class NiMatrix3;
class NiPoint3;
class NiStream;

// Type location src: OR PDB.
// CLASS NiQuaternion. Name src: Gamebryo 1.2.2.6
class NiQuaternion
{
public:
    // GLOBAL PC1.2.1 0x00A7EAB0 XB1.2.1 0x8204698C PC1.2 0x00A9A140 PC1.1 0x00A4E4E8 PC1.0 0x00A3D958 XB1.0 ?. Name src: OR PDB
    static const float ms_fEpsilon;
    // GLOBAL PC1.2.1 0x00B27110 XB1.2.1 ? PC1.2 0x00B2DD30 PC1.1 0x00AE61CC PC1.0 0x00AD0BBC XB1.0 ?. Name src: Gamebryo 1.2.2.6
    static const NiQuaternion IDENTITY;
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiQuaternion();
    // Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00714C40 XB1.2.1 0x82609438 PC1.2 0x008E02D0 PC1.1 0x00724230 PC1.0 0x00724490 XB1.0 ?.
    NiQuaternion(float w, float x, float y, float z);
    bool operator!=(const NiQuaternion& other) const;
    bool operator==(const NiQuaternion& q) const;
    // Name src: Gamebryo 1.2.2.6. Args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x007153C0 XB1.2.1 0x82609C98 PC1.2 0x008E0A50 PC1.1 0x007248B0 PC1.0 0x00724B10 XB1.0 ?.
    char* GetViewerString(const char* pPrefix) const;
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0047C600 XB1.2.1 0x821A82E8 PC1.2 0x0047C440 PC1.1 0x004753F0 PC1.0 0x00475480 XB1.0 ?.
    void ToRotation(NiMatrix3& rot) const;
    // Name & args src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x00715000 XB1.2.1 0x826098F0 PC1.2 0x008E0690 PC1.1 0x00724590 PC1.0 0x007247F0 XB1.0 ?.
    void ToAngleAxis(float& angle, NiPoint3& axis) const;
    // Name src: Gamebryo 1.2.2.6. Args src: FNV PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void FromAngleAxisX(float fAngle);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x007150F0 XB1.2.1 0x826099B0 PC1.2 0x008E0780 PC1.1 0x00724660 PC1.0 0x007248C0 XB1.0 ?.
    void FromRotation(const NiMatrix3& rot);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x0072F930 XB1.2.1 0x8262BB28 PC1.2 0x00902690 PC1.1 0x007736B0 PC1.0 0x00773950 XB1.0 ?.
    NiQuaternion operator*(float c) const;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x00714CF0 XB1.2.1 ? PC1.2 0x008E0380 PC1.1 0x007242E0 PC1.0 0x00724540 XB1.0 ?.
    NiQuaternion operator*(const NiQuaternion& q) const;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x00714CC0 XB1.2.1 ? PC1.2 0x008E0350 PC1.1 0x007242B0 PC1.0 0x00724510 XB1.0 ?.
    NiQuaternion operator-() const;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x00714C60 XB1.2.1 0x82609450 PC1.2 0x008E02F0 PC1.1 0x00724250 PC1.0 0x007244B0 XB1.0 ?.
    NiQuaternion operator+(const NiQuaternion& q) const;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x00714C90 XB1.2.1 ? PC1.2 0x008E0320 PC1.1 0x00724280 PC1.0 0x007244E0 XB1.0 ?.
    NiQuaternion operator-(const NiQuaternion& q) const;
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00714D80 XB1.2.1 0x82609590 PC1.2 0x008E0410 PC1.1 0x00724370 PC1.0 0x007245D0 XB1.0 ?.
    static NiQuaternion UnitInverse(const NiQuaternion& q);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0072FC00 XB1.2.1 0x8262BD38 PC1.2 0x00902960 PC1.1 0x007738B0 PC1.0 0x00773B50 XB1.0 ?.
    static NiQuaternion Slerp(float t, const NiQuaternion& p, const NiQuaternion& q);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00714F80 XB1.2.1 0x826095C0 PC1.2 0x008E0610 PC1.1 0x00724520 PC1.0 0x00724780 XB1.0 ?.
    static NiQuaternion Squad(float t, const NiQuaternion& p, const NiQuaternion& a, const NiQuaternion& b, const NiQuaternion& q);
protected:
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0072FBA0 XB1.2.1 ? PC1.2 0x00902900 PC1.1 - PC1.0 - XB1.0 ?.
    static float CounterWarp(float t, float fCos);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static float Lerp(float v0, float v1, float percent);
public:
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 2.3.0.1 (restructured).
    // FUNCTION PC1.2.1 0x0072F9F0 XB1.2.1 0x8262BC70 PC1.2 0x00902750 PC1.1 0x00773740 PC1.0 0x007739E0 XB1.0 ?.
    static NiQuaternion Exp(const NiQuaternion& q);
    // Name & args src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x00714DB0 XB1.2.1 0x82609648 PC1.2 0x008E0440 PC1.1 0x007243A0 PC1.0 0x00724600 XB1.0 ?.
    static NiQuaternion Log(const NiQuaternion& q);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00714E70 XB1.2.1 0x826096F0 PC1.2 0x008E0500 PC1.1 0x00724430 PC1.0 0x00724690 XB1.0 ?.
    static NiQuaternion Intermediate(const NiQuaternion& q0, const NiQuaternion& q1, const NiQuaternion& q2);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0072FAC0 XB1.2.1 0x8262BBC8 PC1.2 0x00902820 PC1.1 0x007737F0 PC1.0 0x00773A90 XB1.0 ?.
    void FastNormalize();
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00715340 XB1.2.1 0x82609C10 PC1.2 0x008E09D0 PC1.1 0x00724840 PC1.0 0x00724AA0 XB1.0 ?.
    void Normalize();
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x007152A0 XB1.2.1 ? PC1.2 0x008E0930 PC1.1 0x007247A0 PC1.0 0x00724A00 XB1.0 ?.
    void Snap();
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00715420 XB1.2.1 ? PC1.2 F0x008D4C10 PC1.1 0x00724910 PC1.0 0x00724B70 XB1.0 ?.
    void LoadBinary(NiStream& stream);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x007154B0 XB1.2.1 0x82609D30 PC1.2 0x008E0AB0 PC1.1 0x00724990 PC1.0 0x00724BF0 XB1.0 ?.
    void SaveBinary(NiStream& stream);

    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    float GetW() const;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    float GetX() const;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    float GetY() const;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    float GetZ() const;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetW(float value);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetX(float value);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetY(float value);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetZ(float value);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void GetValues(float& rw, float& rx, float& ry, float& rz) const;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetValues(float nw, float nx, float ny, float nz);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static float Dot(const NiQuaternion& p, const NiQuaternion& q);

    float m_fW; // 00. Name src: Gamebryo 1.2.2.6
    float m_fX; // 04. Name src: Gamebryo 1.2.2.6
    float m_fY; // 08. Name src: Gamebryo 1.2.2.6
    float m_fZ; // 0C. Name src: Gamebryo 1.2.2.6

protected:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static inline float ISqrt_approx_in_neighborhood(float s);

public:
    // Name src: OR PDB. Body: Gamebryo 2.3 donor.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void FromAngleAxis (float angle, const NiPoint3& axis);

    // Name src: OR PDB. Body: Gamebryo 2.3 donor.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void FromAngleAxisY(float fAngle);

    // Name src: OR PDB. Body: Gamebryo 2.3 donor.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void FromAngleAxisZ(float fAngle);
};

// Name src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (c -> scalar; c -> scalar; c -> scalar; c -> scalar).
// FUNCTION PC1.2.1 0x0072F990 XB1.2.1 0x8262BB78 PC1.2 0x009026F0 PC1.1 0x007736F0 PC1.0 0x00773990 XB1.0 ?.
NiQuaternion operator*(float scalar, const NiQuaternion& q);

#include "Gamebryo2.0/CORELIBS/NiMain/NiQuaternion.inl"

#endif
