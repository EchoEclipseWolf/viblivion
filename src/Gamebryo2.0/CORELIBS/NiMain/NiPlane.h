// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiMain/NiPlane.h).
#ifndef GAMEBRYO_NIPLANE_H
#define GAMEBRYO_NIPLANE_H

#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint3.h"

// Type location src: OR PDB.
// CLASS NiPlane. Name src: Gamebryo 1.2.2.6
class NiPlane
{
public:
    enum { NO_SIDE = 0, POSITIVE_SIDE = 1, NEGATIVE_SIDE = 2 };

    // Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00716DB0 XB1.2.1 ? PC1.2 0x008E2720 PC1.1 0x0072A140 PC1.0 0x0072A390 XB1.0 ?.
    NiPlane();
    // Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00716DE0 XB1.2.1 ? PC1.2 0x008E2750 PC1.1 0x0072A170 PC1.0 0x0072A3C0 XB1.0 ?.
    NiPlane(const NiPoint3& kNormal, float fConstant);
    // Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00716E00 XB1.2.1 ? PC1.2 0x008E2770 PC1.1 0x0072A1A0 PC1.0 0x0072A3F0 XB1.0 ?.
    NiPlane(const NiPoint3& kNormal, const NiPoint3& kPoint);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 F0x0073B770 XB1.2.1 ? PC1.2 F0x009582F0 PC1.1 F0x00616C30 PC1.0 F0x006BBAD0 XB1.0 ?.
    inline bool operator==(const NiPlane& plane)
    {
        return m_kNormal.x == plane.m_kNormal.x &&
            m_kNormal.y == plane.m_kNormal.y &&
            m_kNormal.z == plane.m_kNormal.z &&
            m_fConstant == plane.m_fConstant;
    }
    bool operator!=(const NiPlane& kPlane);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x00716EA0 XB1.2.1 ? PC1.2 F0x008E2810 PC1.1 F0x006BBC60 PC1.0 F0x0072A490 XB1.0 ?.
    void LoadBinary(NiStream& kStream);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x00716EE0 XB1.2.1 ? PC1.2 F0x008F5A20 PC1.1 F0x0072A240 PC1.0 F0x0072A4D0 XB1.0 ?.
    void SaveBinary(NiStream& kStream);
    // Name src: Gamebryo 1.2.2.6. Args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x00716E40 XB1.2.1 0x8260C290 PC1.2 0x008E27B0 PC1.1 0x0072A1E0 PC1.0 0x0072A430 XB1.0 ?.
    char* GetViewerString(const char* pcPrefix) const;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    const NiPoint3& GetNormal() const { return m_kNormal; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    float GetConstant() const { return m_fConstant; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetNormal(const NiPoint3& normal) { m_kNormal = normal; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetConstant(float constant) { m_fConstant = constant; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    // Body src: Gamebryo 1.2 NiPlane.inl (verbatim). A/B-decided 2026-11-29 over 7 spellings
    // (hand-tuned y,x,z sum, point*n, n*point, Dot both ways, fDot locals): this one MATCHes
    // 0x95E250/0x95E980 and +4 rows each in 1.0/1.1, no MATCH lost. Do not change it without
    // re-running that A/B across NiHalfSpaceBV, NiPSysPlanarCollider and the NiBound callers.
    float Distance(const NiPoint3& kPoint) const { return m_kNormal * kPoint - m_fConstant; }
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x007415E0 XB1.2.1 ? PC1.2 0x007E0E90 PC1.1 0x007E6D90 PC1.0 0x007E6BF0 XB1.0 ?.
    int WhichSide(const NiPoint3& kPoint) const
    {
        float fDistance = m_kNormal.x * kPoint.x + 
                          m_kNormal.y * kPoint.y + 
                          m_kNormal.z * kPoint.z - m_fConstant;

        if (fDistance < 0.0f)
            return NiPlane::NEGATIVE_SIDE;
        else if (fDistance > 0.0f)
            return NiPlane::POSITIVE_SIDE;
        else
            return NiPlane::NO_SIDE;
    }

    union
    {
        struct { NiPoint3 m_kNormal; float m_fConstant; };  // Name src: Gamebryo 1.2.2.6
        struct { float m_fA, m_fB, m_fC, m_fD; };  // Name src: inferred
    };
};

#endif
