// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiCollision/NiIntersector.h).
#ifndef GAMEBRYO_NIINTERSECTOR_H
#define GAMEBRYO_NIINTERSECTOR_H

#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint3.h"

// Type location src: OR PDB.
// CLASS NiIntersector. Name src: EXE
class NiIntersector
{
public:
    // Type location src: OR PDB.
    enum IntersectionType
    {
        IT_INVALID,
        IT_EMPTY,
        IT_CONTACT,
        IT_OVERLAP
    };

    // Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x0096F0E0 XB1.2.1 0x8289B700 PC1.2 0x006D0400 PC1.1 0x006B5CC0 PC1.0 0x006B5B30 XB1.0 ?.
    NiIntersector(float fMaxTime, float fDerivativeTimeStep = 0.001f,
        float fPseudodistanceThreshold = 0.0001f, int iMaxIterations = 32);
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    ~NiIntersector() {}
    // Name & args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x0096F160 XB1.2.1 0x8289B6E8 PC1.2 0x006D0480 PC1.1 0x006B5D40 PC1.0 0x006B5BB0 XB1.0 ?.
    virtual void Test(const NiPoint3& kV0, const NiPoint3& kV1);
    // Name & args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x0096F170 XB1.2.1 0x8289B768 PC1.2 0x006D0490 PC1.1 0x006B5D50 PC1.0 0x006B5BC0 XB1.0 ?.
    virtual void Find(const NiPoint3& kV0, const NiPoint3& kV1);
protected:
    virtual float Pseudodistance(const NiPoint3& kV0,
        const NiPoint3& kV1, float fTime) const = 0;
    virtual void ComputeContactInformation(const NiPoint3& kV0,
        const NiPoint3& kV1) = 0;

public:
    // Name & args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 F0x00438DB0 XB1.2.1 ? PC1.2 F0x004BCE80 PC1.1 F0x0061B8B0 PC1.0 F0x0061BB20 XB1.0 ?.
    IntersectionType GetIntersectionType() const;
    // Name & args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 F0x00680CC0 XB1.2.1 ? PC1.2 F0x00680650 PC1.1 F0x004A1F90 PC1.0 F0x004A20C0 XB1.0 ?.
    float GetContactTime() const;
    // Name & args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 F0x004E7DE0 XB1.2.1 ? PC1.2 F0x006D06E0 PC1.1 F0x004B5C20 PC1.0 F0x004DDE20 XB1.0 ?.
    const NiPoint3& GetContactPoint() const;
    // Name & args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 F0x004C8D00 XB1.2.1 ? PC1.2 F0x006D06F0 PC1.1 F0x00405380 PC1.0 F0x004055E0 XB1.0 ?.
    const NiPoint3& GetContactNormal() const;

protected:
    float m_fMaxTime;                   // 04. Name src: Gamebryo 2.3.0.1
    float m_fDerivativeTimeStep;        // 08. Name src: Gamebryo 2.3.0.1
    float m_fInvDerivativeTimeStep;     // 0C. Name src: Gamebryo 2.3.0.1
    float m_fPseudodistanceThreshold;   // 10. Name src: Gamebryo 2.3.0.1
    int m_iMaxIterations;               // 14. Name src: Gamebryo 2.3.0.1
    IntersectionType m_eIntersectionType; // 18. Name src: Gamebryo 2.3.0.1
    float m_fContactTime;               // 1C. Name src: Gamebryo 2.3.0.1
    NiPoint3 m_kContactPoint;            // 20. Name src: Gamebryo 2.3.0.1
    NiPoint3 m_kContactNormal;           // 2C. Name src: Gamebryo 2.3.0.1
};

#endif
