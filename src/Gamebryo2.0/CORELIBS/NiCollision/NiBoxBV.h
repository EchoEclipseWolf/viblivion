// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiCollision/NiBoxBV.h).
#ifndef GAMEBRYO_NIBOXBV_H
#define GAMEBRYO_NIBOXBV_H

#include "Gamebryo2.0/CORELIBS/NiCollision/NiBoundingVolume.h"
#include "Gamebryo2.0/CORELIBS/NiCollision/NiBox.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint3.h"

// Type location src: OR PDB.
// CLASS NiBoxBV. Name src: EXE
class NiBoxBV : public NiBoundingVolume
{
public:
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00968210 XB1.2.1 0x828932A8 PC1.2 0x006C9480 PC1.1 0x006AF410 PC1.0 0x006AF2A0 XB1.0 ?.
    static NiBoundingVolume* CreateFromStream(NiStream& stream);
    // Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00961580 XB1.2.1 0x8288E9B8 PC1.2 0x006C2810 PC1.1 0x006A90F0 PC1.0 0x006A8F80 XB1.0 ?.
    NiBoxBV(
        const NiPoint3& kExtent = NiPoint3::UNIT_ALL,
        const NiPoint3& kCenter = NiPoint3::ZERO,
        const NiPoint3& kXAxis = NiPoint3::UNIT_X,
        const NiPoint3& kYAxis = NiPoint3::UNIT_Y,
        const NiPoint3& kZAxis = NiPoint3::UNIT_Z);
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiBoxBV(const NiBoxBV& kABV);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00968270 XB1.2.1 0x8288E928 PC1.2 0x006C94E0 PC1.1 0x006AF470 PC1.0 0x006AF300 XB1.0 ?.
    virtual void LoadBinary(NiStream& stream);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00968290 XB1.2.1 0x8288E970 PC1.2 0x006C9500 PC1.1 0x006AF490 PC1.0 0x006AF320 XB1.0 ?.
    virtual void SaveBinary(NiStream& stream);
    // FUNCTION PC1.2.1 F0x0096CD80 XB1.2.1 ? PC1.2 F0x006CDFF0 PC1.1 F0x004C06F0 PC1.0 F0x006A7FA0 XB1.0 ?.
    virtual ~NiBoxBV();
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0091FEA0 XB1.2.1 ? PC1.2 0x0060E1E0 PC1.1 0x00818790 PC1.0 0x0063A1D0 XB1.0 ?.
    virtual int Type() const;
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00961680 XB1.2.1 0x8288EA70 PC1.2 0x006C28F0 PC1.1 0x006A91D0 PC1.0 0x006A9060 XB1.0 ?.
    virtual void UpdateWorldData(const NiBoundingVolume& kModelABV,
        const NiTransform& kWorld);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x009682B0 XB1.2.1 0x82893340 PC1.2 0x006C9520 PC1.1 0x006AF4B0 PC1.0 0x006AF340 XB1.0 ?.
    virtual NiBoundingVolume* Create() const;
    // Name & args src: Gamebryo 1.2.2.6. Locals src: OR PDB. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00968AD0 XB1.2.1 0x828939A8 PC1.2 0x006C9D40 PC1.1 0x006AFAF0 PC1.0 0x006AF980 XB1.0 ?.
    virtual NiBoundingVolume* Clone() const;
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00961600 XB1.2.1 ? PC1.2 0x006C2890 PC1.1 0x006A9170 PC1.0 0x006A9000 XB1.0 ?.
    virtual void Copy(const NiBoundingVolume& kABV);
    virtual bool operator==(const NiBoundingVolume& kABV) const;
    virtual bool operator!=(const NiBoundingVolume& kABV) const;
    // Name src: Gamebryo 1.2.2.6. Args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x0096C3B0 XB1.2.1 0x82896950 PC1.2 0x006CD620 PC1.1 0x006B3070 PC1.0 0x006B2F00 XB1.0 ?.
    virtual void AddViewerStrings(const char* pcPrefix,
        NiViewerStringsArray* pkStrings) const;

    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetBox(const NiBox& box);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    const NiBox& GetBox() const;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetCenter(const NiPoint3& center);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    const NiPoint3& GetCenter() const;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetAxis(int which, const NiPoint3& axis);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    const NiPoint3& GetAxis(int which) const;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetExtent(int which, float extent);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    float GetExtent(int which) const;
    // Name & args src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x009647B0 XB1.2.1 0x82890838 PC1.2 0x006C5A20 PC1.1 0x006ABA60 PC1.0 0x006AB8F0 XB1.0 ?.
    NiPoint3 GetNormal(int iSign0, int iSign1, int iSign2,
        const NiPoint3 kVelocity) const;

    // Name & args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (restructured).
    // FUNCTION PC1.2.1 0x009682F0 XB1.2.1 0x828933B0 PC1.2 0x006C9560 PC1.1 0x006AF4F0 PC1.0 0x006AF380 XB1.0 ?.
    static bool BoxSphereTestIntersect(float fTime,
        const NiBoundingVolume& kABV0, const NiPoint3& kV0,
        const NiBoundingVolume& kABV1, const NiPoint3& kV1);

    // Name src: Gamebryo 2.3.0.1. Args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00961790 XB1.2.1 0x8288EBC0 PC1.2 0x006C2A00 PC1.1 0x006A92D0 PC1.0 0x006A9160 XB1.0 ?.
    static bool BoxBoxTestIntersect(float fTime,
        const NiBoundingVolume& kABV0, const NiPoint3& kV0,
        const NiBoundingVolume& kABV1, const NiPoint3& kV1);

    // Name & args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x00962CF0 XB1.2.1 0x8288F800 PC1.2 0x006C3F60 PC1.1 0x006AA3B0 PC1.0 0x006AA240 XB1.0 ?.
    static bool BoxCapsuleTestIntersect(float fTime,
        const NiBoundingVolume& kABV0, const NiPoint3& kV0,
        const NiBoundingVolume& kABV1, const NiPoint3& kV1);

    // Name src: Gamebryo 2.3.0.1. Args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00962E30 XB1.2.1 0x8288F938 PC1.2 0x006C40A0 PC1.1 0x006AA4A0 PC1.0 0x006AA330 XB1.0 ?.
    static bool BoxTriTestIntersect(float fTime,
        const NiBoundingVolume& kABV0, const NiPoint3& kV0,
        const NiPoint3& kVert0, const NiPoint3& kVert1,
        const NiPoint3& kVert2, const NiPoint3& kV1);

    // Name & args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x009646B0 XB1.2.1 0x82890710 PC1.2 0x006C5920 PC1.1 0x006AB970 PC1.0 0x006AB800 XB1.0 ?.
    static bool BoxSphereFindIntersect(float fTime,
        const NiBoundingVolume& kABV0, const NiPoint3& kV0,
        const NiBoundingVolume& kABV1, const NiPoint3& kV1,
        float& fIntrTime, NiPoint3& kIntrPt, bool bCalcNormals,
        NiPoint3& kNormal0, NiPoint3& kNormal1);

    // Name src: Gamebryo 2.3.0.1. Args src: OR PDB.
    // FUNCTION PC1.2.1 0x00968B00 XB1.2.1 0x82893A18 PC1.2 0x006C9D70 PC1.1 0x006AFB20 PC1.0 0x006AF9B0 XB1.0 ?.
    static bool BoxBoxFindIntersect(float fTime,
        const NiBoundingVolume& kABV0, const NiPoint3& kV0,
        const NiBoundingVolume& kABV1, const NiPoint3& kV1,
        float& fIntrTime, NiPoint3& kIntrPt, bool bCalcNormals,
        NiPoint3& kNormal0, NiPoint3& kNormal1);

    // Name & args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x009649B0 XB1.2.1 0x82890B08 PC1.2 0x006C5C20 PC1.1 0x006ABC70 PC1.0 0x006ABB00 XB1.0 ?.
    static bool BoxCapsuleFindIntersect(float fTime,
        const NiBoundingVolume& kABV0, const NiPoint3& kV0,
        const NiBoundingVolume& kABV1, const NiPoint3& kV1,
        float& fIntrTime, NiPoint3& kIntrPt, bool bCalcNormals,
        NiPoint3& kNormal0, NiPoint3& kNormal1);

    // Name src: Gamebryo 2.3.0.1. Args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00964AB0 XB1.2.1 0x82890C30 PC1.2 0x006C5D20 PC1.1 0x006ABD60 PC1.0 0x006ABBF0 XB1.0 ?.
    static bool BoxTriFindIntersect(float fTime,
        const NiBoundingVolume& kABV0, const NiPoint3& kV0,
        const NiPoint3& kVert0, const NiPoint3& kVert1,
        const NiPoint3& kVert2, const NiPoint3& kV1,
        float& fIntrTime, NiPoint3& kIntrPt, bool bCalcNormals,
        NiPoint3& kNormal0, NiPoint3& kNormal1);

protected:
    // Name src: Gamebryo 2.3.0.1. Args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x009684F0 XB1.2.1 0x82893598 PC1.2 0x006C9760 PC1.1 0x006AF6A0 PC1.0 0x006AF530 XB1.0 ?.
    static void RefinePoint(float fTime, const NiBoxBV* pkBV0,
        const NiPoint3* pkV0, const NiBoxBV* pkBV1, const NiPoint3* pkV1,
        float& fIntrTime, NiPoint3& kIntrPt);
    NiBox m_kBox;  // Name src: Gamebryo 1.2.2.6

public:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    const NiPoint3* GetAxes() const;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    const float* GetExtents() const;
};

#include "Gamebryo2.0/CORELIBS/NiCollision/NiBoxBV.inl"

class NiStream;
// Name src: inferred.
// FUNCTION PC1.2.1 0x006DE270 XB1.2.1 ? PC1.2 0x006D0300 PC1.1 - PC1.0 - XB1.0 ?.
void NiStreamLoadFloats(NiStream& stream, float* values, UInt32 count);
// Name src: inferred.
// FUNCTION PC1.2.1 0x006DE2B0 XB1.2.1 ? PC1.2 0x006D0320 PC1.1 - PC1.0 - XB1.0 ?.
void NiStreamSaveFloats(NiStream& stream, const float* values, UInt32 count);

#endif
