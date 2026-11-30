// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiMain/NiBound.h).
#ifndef GAMEBRYO_NIBOUND_H
#define GAMEBRYO_NIBOUND_H

#include "Gamebryo2.0/CORELIBS/NiMain/NiPlane.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint3.h"
#include "Types.h"

class NiTransform;

// Gamebryo 1.2 NiBound value layout used by Oblivion geometry data.
// Type location src: OR PDB.
// CLASS NiBound. Name src: Gamebryo 1.2.2.6
class NiBound
{
    // GLOBAL PC1.2.1 0x00B27520 XB1.2.1 0x82A4FF28 PC1.2 0x00B2E1E8 PC1.1 0x00AE6484 PC1.0 0x00AD0E74 XB1.0 ?. Name src: Gamebryo 1.2.2.6
    static float ms_fTolerance;
public:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetCenter(const NiPoint3& v) { m_kCenter = v; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetCenter(float x, float y, float z) { m_kCenter.x = x; m_kCenter.y = y; m_kCenter.z = z; }
    NiPoint3 m_kCenter;  // Name src: Gamebryo 1.2.2.6
    float m_fRadius;  // Name src: Gamebryo 1.2.2.6

    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetRadius(float radius) { m_fRadius = radius; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    float GetRadius() const { return m_fRadius; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    const NiPoint3& GetCenter() const { return m_kCenter; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetCenterAndRadius(const NiPoint3& kCenter, float fRadius)
    {
        m_kCenter = kCenter;
        m_fRadius = fRadius;
    }
    bool operator==(const NiBound& other);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    inline bool operator!=(const NiBound& other) { return !(*this == other); }

    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0047DA70 XB1.2.1 ? PC1.2 0x0047D8A0 PC1.1 0x00476310 PC1.0 0x004763A0 XB1.0 ?.
    int WhichSide(const NiPlane& kPlane) const;

    // Name src: Gamebryo 1.2.2.6. Args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x0072A040 XB1.2.1 0x82620EB8 PC1.2 0x008F59C0 PC1.1 0x007494F0 PC1.0 0x00749590 XB1.0 ?.
    char* GetViewerString(const char* pcPrefix) const;
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0072A0F0 XB1.2.1 0x8260AE08 PC1.2 0x008F5AB0 PC1.1 0x007497C0 PC1.0 0x00749860 XB1.0 ?.
    void ComputeFromData(int iQuantity, const NiPoint3* pkData);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0072A820 XB1.2.1 0x8260B360 PC1.2 0x008F61E0 PC1.1 0x00749DC0 PC1.0 0x00749E60 XB1.0 ?.
    void Update(const NiBound& kBound, const NiTransform& kXform);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0072A6B0 XB1.2.1 0x8260B258 PC1.2 0x008F6070 PC1.1 0x00749CA0 PC1.0 0x00749D40 XB1.0 ?.
    void Merge(const NiBound* pkBound);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00716EA0 XB1.2.1 0x8260C320 PC1.2 0x008E2810 PC1.1 F0x006BBC60 PC1.0 0x0072A490 XB1.0 ?.
    void LoadBinary(NiStream& kStream);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00716EE0 XB1.2.1 0x828A1130 PC1.2 0x008F5A20 PC1.1 0x0072A240 PC1.0 0x0072A4D0 XB1.0 ?.
    void SaveBinary(NiStream& kStream);

    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static bool TestIntersect(float fTime,
        const NiBound& kB0, const NiPoint3& kV0,
        const NiBound& kB1, const NiPoint3& kV1);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static bool FindIntersect(float fTime,
        const NiBound& kB0, const NiPoint3& kV0,
        const NiBound& kB1, const NiPoint3& kV1,
        float& fIntrTime, NiPoint3& kIntrPt, bool bCalcNormals,
        NiPoint3& kNormal0, NiPoint3& kNormal1);
};

#if OBLIVION_VERSION < OBLIVION_1_2_0214
// 1.2 change: moved out of line into NiBound.cpp.
// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline int NiBound::WhichSide(const NiPlane& kPlane) const
{
    float fDistance = kPlane.Distance(m_kCenter);

    if (fDistance <= -m_fRadius)
        return NiPlane::NEGATIVE_SIDE;
    else if (fDistance >= m_fRadius)
        return NiPlane::POSITIVE_SIDE;
    else
        return NiPlane::NO_SIDE;
}
#endif

#endif
