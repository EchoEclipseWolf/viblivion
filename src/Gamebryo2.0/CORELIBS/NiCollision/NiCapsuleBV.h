// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiCollision/NiCapsuleBV.h).
#ifndef GAMEBRYO_NICAPSULEBV_H
#define GAMEBRYO_NICAPSULEBV_H

#include "Gamebryo2.0/CORELIBS/NiCollision/NiBoundingVolume.h"
#include "Gamebryo2.0/CORELIBS/NiCollision/NiCapsule.h"
#include "Gamebryo2.0/CORELIBS/NiCollision/NiSegment.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint3.h"

// Type location src: OR PDB.
// CLASS NiCapsuleBV. Name src: EXE
class NiCapsuleBV : public NiBoundingVolume
{
public:
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00961350 XB1.2.1 0x8288E4C0 PC1.2 0x006C25E0 PC1.1 0x006A8E30 PC1.0 0x006A8CC0 XB1.0 ?.
    static NiBoundingVolume* CreateFromStream(NiStream& stream);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    const NiCapsule& GetCapsule() const;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetAxis(const NiPoint3& kAxis);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetCenter(const NiPoint3& kCenter);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetExtent(const float fExtent);
    // Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x009604C0 XB1.2.1 0x8288D880 PC1.2 0x006C1750 PC1.1 0x006A80B0 PC1.0 0x006A7F40 XB1.0 ?.
    NiCapsuleBV(float fRadius = 1.0f,
        float fExtent = 1.0f, NiPoint3 kCenter = NiPoint3::ZERO,
        NiPoint3 kAxis = NiPoint3::UNIT_X);
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 0x006A8EB0 PC1.0 0x006A8D40 XB1.0 ?.
    NiCapsuleBV(const NiCapsuleBV& volume);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00961480 XB1.2.1 0x8288E560 PC1.2 0x006C2710 PC1.1 0x006A8FA0 PC1.0 0x006A8E30 XB1.0 ?.
    virtual void LoadBinary(NiStream& stream);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x009614D0 XB1.2.1 0x8288E5F0 PC1.2 0x006C2760 PC1.1 0x006A9010 PC1.0 0x006A8EA0 XB1.0 ?.
    virtual void SaveBinary(NiStream& stream);
    // FUNCTION PC1.2.1 F0x0096CD80 XB1.2.1 ? PC1.2 F0x006CDFF0 PC1.1 F0x004C06F0 PC1.0 F0x006A7FA0 XB1.0 ?.
    virtual ~NiCapsuleBV();
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x008CF6B0 XB1.2.1 0x82648B18 PC1.2 0x008D4DD0 PC1.1 0x00759B60 PC1.0 0x00800FA0 XB1.0 ?.
    virtual int Type() const;
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00960200 XB1.2.1 0x8288D548 PC1.2 0x006C1490 PC1.1 0x006A7E10 PC1.0 0x006A7CA0 XB1.0 ?.
    virtual void UpdateWorldData(const NiBoundingVolume& kModelABV,
        const NiTransform& kWorld);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x009613E0 XB1.2.1 0x8288E708 PC1.2 0x006C2670 PC1.1 0x006A8F10 PC1.0 0x006A8DA0 XB1.0 ?.
    virtual NiBoundingVolume* Create() const;
    // Name & args src: Gamebryo 1.2.2.6. Locals src: OR PDB. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00961450 XB1.2.1 0x8288E780 PC1.2 0x006C26E0 PC1.1 0x006A8F80 PC1.0 0x006A8E10 XB1.0 ?.
    virtual NiBoundingVolume* Clone() const;
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00960180 XB1.2.1 0x8288D4F0 PC1.2 0x006C1410 PC1.1 0x006A7D80 PC1.0 0x006A7BF0 XB1.0 ?.
    virtual void Copy(const NiBoundingVolume& kABV);
    virtual bool operator==(const NiBoundingVolume& kABV) const;
    virtual bool operator!=(const NiBoundingVolume& kABV) const;
    // Name src: Gamebryo 1.2.2.6. Args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x00961510 XB1.2.1 0x8288E7D8 PC1.2 0x006C27A0 PC1.1 0x006A9080 PC1.0 0x006A8F10 XB1.0 ?.
    virtual void AddViewerStrings(const char* pcPrefix,
        NiViewerStringsArray* pkStrings) const;

    // Name & args src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x009607B0 XB1.2.1 0x8288DB90 PC1.2 0x006C1A40 PC1.1 0x006A8390 PC1.0 0x006A8220 XB1.0 ?.
    static bool CapsuleTriTestIntersect(float fTime,
        const NiBoundingVolume& kABV0, const NiPoint3& kV0,
        const NiPoint3& kVert0, const NiPoint3& kVert1,
        const NiPoint3& kVert2, const NiPoint3& kV1);
    // Name & args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (restructured).
    // FUNCTION PC1.2.1 0x00960CB0 XB1.2.1 0x8288DF60 PC1.2 0x006C1F40 PC1.1 0x006A8810 PC1.0 0x006A86A0 XB1.0 ?.
    static bool CapsuleTriFindIntersect(float fTime,
        const NiBoundingVolume& kABV0, const NiPoint3& kV0,
        const NiPoint3& kVert0, const NiPoint3& kVert1,
        const NiPoint3& kVert2, const NiPoint3& kV1, float& fIntrTime,
        NiPoint3& kIntrPt, bool bCalcNormals, NiPoint3& kNormal0,
        NiPoint3& kNormal1);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (if -> bool bMoving=!; ! -> =; +);if(bMoving).
    // FUNCTION PC1.2.1 0x00960650 XB1.2.1 0x8288DA40 PC1.2 0x006C18E0 PC1.1 0x006A8250 PC1.0 0x006A80E0 XB1.0 ?.
    static bool CapsuleCapsuleTestIntersect(float fTime,
        const NiBoundingVolume& kABV0, const NiPoint3& kV0,
        const NiBoundingVolume& kABV1, const NiPoint3& kV1);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (if -> bool bMoving=!; ! -> =; +);if(bMoving).
    // FUNCTION PC1.2.1 0x00960510 XB1.2.1 0x8288D910 PC1.2 0x006C17A0 PC1.1 0x006A8130 PC1.0 0x006A7FC0 XB1.0 ?.
    static bool CapsuleSphereTestIntersect(float fTime,
        const NiBoundingVolume& kABV0, const NiPoint3& kV0,
        const NiBoundingVolume& kABV1, const NiPoint3& kV1);

    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    const NiPoint3& GetCenter() const;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    const NiPoint3& GetAxis() const;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    float GetExtent() const;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    float GetRadius() const;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    const NiSegment& GetSegment() const;

    // Name & args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x009602C0 XB1.2.1 0x8288D630 PC1.2 0x006C1550 PC1.1 0x006A7ED0 PC1.0 0x006A7D60 XB1.0 ?.
    static bool CapsuleSphereFindIntersect(float fTime,
        const NiBoundingVolume& kABV0, const NiPoint3& kV0,
        const NiBoundingVolume& kABV1, const NiPoint3& kV1,
        float& fIntrTime, NiPoint3& kIntrPt, bool bCalcNormals,
        NiPoint3& kNormal0, NiPoint3& kNormal1);

    // Name & args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x009603C0 XB1.2.1 0x8288D758 PC1.2 0x006C1650 PC1.1 0x006A7FC0 PC1.0 0x006A7E50 XB1.0 ?.
    static bool CapsuleCapsuleFindIntersect(float fTime,
        const NiBoundingVolume& kABV0, const NiPoint3& kV0,
        const NiBoundingVolume& kABV1, const NiPoint3& kV1,
        float& fIntrTime, NiPoint3& kIntrPt, bool bCalcNormals,
        NiPoint3& kNormal0, NiPoint3& kNormal1);

protected:
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x009600B0 XB1.2.1 0x8288D430 PC1.2 0x006C1340 PC1.1 0x006A7CD0 PC1.0 0x006A7B40 XB1.0 ?.
    __declspec(nothrow) void CalculateCapsule();
    NiPoint3 m_kCenter;  // Name src: Gamebryo 1.2.2.6
    NiPoint3 m_kAxis;  // Name src: Gamebryo 1.2.2.6
    float m_fExtent;  // Name src: Gamebryo 1.2.2.6
    NiCapsule m_kCapsule;  // Name src: Gamebryo 1.2.2.6

public:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetRadius(const float fRadius);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    const NiPoint3& GetOrigin() const;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    const NiPoint3& GetDirection() const;
};

#include "Gamebryo2.0/CORELIBS/NiCollision/NiCapsuleBV.inl"

#endif
