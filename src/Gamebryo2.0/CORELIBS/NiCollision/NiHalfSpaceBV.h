// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiCollision/NiHalfSpaceBV.h).
#ifndef GAMEBRYO_NIHALFSPACEBV_H
#define GAMEBRYO_NIHALFSPACEBV_H

#include "Gamebryo2.0/CORELIBS/NiCollision/NiBoundingVolume.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPlane.h"

// Type location src: OR PDB.
// CLASS NiHalfSpaceBV. Name src: EXE
class NiHalfSpaceBV : public NiBoundingVolume
{
public:
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0095F720 XB1.2.1 0x82899870 PC1.2 0x006C0900 PC1.1 0x006A7310 PC1.0 0x006A7180 XB1.0 ?.
    static NiBoundingVolume* CreateFromStream(NiStream& kStream);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetCenter(NiPoint3& kCenter);
    // Args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0095F620 XB1.2.1 0x82899718 PC1.2 0x006C0800 PC1.1 0x006A71F0 PC1.0 0x006A7060 XB1.0 ?.
    NiHalfSpaceBV(
        const NiPoint3& kPoint = NiPoint3::ZERO,
        const NiPoint3& kNormal = NiPoint3::UNIT_Y);
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiHalfSpaceBV(const NiHalfSpaceBV& kABV);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0095F5C0 XB1.2.1 0x82897D58 PC1.2 0x006C0790 PC1.1 0x006A7190 PC1.0 0x006A7000 XB1.0 ?.
    virtual void LoadBinary(NiStream& stream);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0095F5F0 XB1.2.1 0x82897DA8 PC1.2 0x006C07C0 PC1.1 0x006A71C0 PC1.0 0x006A7030 XB1.0 ?.
    virtual void SaveBinary(NiStream& stream);
    // FUNCTION PC1.2.1 F0x0096CD80 XB1.2.1 ? PC1.2 F0x006CDFF0 PC1.1 F0x004C06F0 PC1.0 F0x006A7FA0 XB1.0 ?.
    virtual ~NiHalfSpaceBV();
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00924E30 XB1.2.1 0x827E5B80 PC1.2 0x006C07F0 PC1.1 0x00686C40 PC1.0 0x007A3C10 XB1.0 ?.
    virtual int Type() const;
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0095DC20 XB1.2.1 0x82897F30 PC1.2 0x006BEDF0 PC1.1 0x006A5AB0 PC1.0 0x006A5920 XB1.0 ?.
    virtual void UpdateWorldData(const NiBoundingVolume& kModelABV,
        const NiTransform& kWorld);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0095F6A0 XB1.2.1 0x828997C0 PC1.2 0x006C0880 PC1.1 0x006A7290 PC1.0 0x006A7100 XB1.0 ?.
    virtual NiBoundingVolume* Create() const;
    // Name & args src: Gamebryo 1.2.2.6. Locals src: OR PDB. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0095F6D0 XB1.2.1 0x82899818 PC1.2 0x006C08B0 PC1.1 0x006A72C0 PC1.0 0x006A7130 XB1.0 ?.
    virtual NiBoundingVolume* Clone() const;
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0095DBD0 XB1.2.1 0x82897EB0 PC1.2 0x006BEDA0 PC1.1 0x006A5A60 PC1.0 0x006A58D0 XB1.0 ?.
    virtual void Copy(const NiBoundingVolume& kABV);
    virtual bool operator==(const NiBoundingVolume& kABV) const;
    virtual bool operator!=(const NiBoundingVolume& kABV) const;
    // Name src: Gamebryo 1.2.2.6. Args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x0095F770 XB1.2.1 0x828998F0 PC1.2 0x006C0950 PC1.1 0x006A7360 PC1.0 0x006A71D0 XB1.0 ?.
    virtual void AddViewerStrings(const char* pcPrefix,
        NiViewerStringsArray* pkStrings) const;

    // Name & args src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x0095DB70 XB1.2.1 0x82897DF8 PC1.2 0x006BED40 PC1.1 0x006A5A10 PC1.0 0x006A5880 XB1.0 ?.
    __declspec(nothrow) void SetPlane(
        const NiPlane& plane);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    const NiPlane& GetPlane() const;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    const NiPoint3& GetCenter() const;

    // 'test' functions
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0095DCA0 XB1.2.1 ? PC1.2 0x006BEE70 PC1.1 - PC1.0 - XB1.0 ?.
    static bool HalfSpaceSphereTestIntersect(float fTime,
        const NiBoundingVolume& kABV0, const NiPoint3& kV0,
        const NiBoundingVolume& kABV1, const NiPoint3& kV1);

    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0095DD70 XB1.2.1 0x82898060 PC1.2 0x006BEF40 PC1.1 0x006A5BC0 PC1.0 0x006A5A30 XB1.0 ?.
    static bool HalfSpaceBoxTestIntersect(float fTime,
        const NiBoundingVolume& kABV0, const NiPoint3& kV0,
        const NiBoundingVolume& kABV1, const NiPoint3& kV1);

    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0095DEE0 XB1.2.1 ? PC1.2 0x006BF0B0 PC1.1 - PC1.0 - XB1.0 ?.
    static bool HalfSpaceCapsuleTestIntersect(float fTime,
        const NiBoundingVolume& kABV0, const NiPoint3& kV0,
        const NiBoundingVolume& kABV1, const NiPoint3& kV1);

    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0095E000 XB1.2.1 ? PC1.2 0x006BF1D0 PC1.1 0x006A5DB0 PC1.0 0x006A5C20 XB1.0 ?.
    static bool HalfSpaceHalfSpaceTestIntersect(float fTime,
        const NiBoundingVolume& kABV0, const NiPoint3& kV0,
        const NiBoundingVolume& kABV1, const NiPoint3& kV1);

    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0095E0E0 XB1.2.1 ? PC1.2 0x006BF2B0 PC1.1 0x006A5E50 PC1.0 0x006A5CC0 XB1.0 ?.
    static bool HalfSpaceTriTestIntersect(float fTime,
        const NiBoundingVolume& kABV0, const NiPoint3& kV0,
        const NiPoint3& kVert0, const NiPoint3& kVert1,
        const NiPoint3& kVert2, const NiPoint3& kV1);

    // 'find' functions
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0095E250 XB1.2.1 ? PC1.2 0x006BF420 PC1.1 0x006A5F70 PC1.0 0x006A5DE0 XB1.0 ?.
    static bool HalfSpaceSphereFindIntersect(float fTime,
        const NiBoundingVolume& kABV0, const NiPoint3& kV0,
        const NiBoundingVolume& kABV1, const NiPoint3& kV1,
        float& fIntrTime, NiPoint3& kIntrPt, bool bCalcNormals,
        NiPoint3& kNormal0, NiPoint3& kNormal1);

    // Name & args & locals src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x0095E4D0 XB1.2.1 ? PC1.2 0x006BF6A0 PC1.1 0x006A61D0 PC1.0 0x006A6040 XB1.0 ?.
    static bool HalfSpaceBoxFindIntersect(float fTime,
        const NiBoundingVolume& kABV0, const NiPoint3& kV0,
        const NiBoundingVolume& kABV1, const NiPoint3& kV1,
        float& fIntrTime, NiPoint3& kIntrPt, bool bCalcNormals,
        NiPoint3& kNormal0, NiPoint3& kNormal1);

    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0095E980 XB1.2.1 ? PC1.2 0x006BFB50 PC1.1 0x006A6600 PC1.0 0x006A6470 XB1.0 ?.
    static bool HalfSpaceCapsuleFindIntersect(float fTime,
        const NiBoundingVolume& kABV0, const NiPoint3& kV0,
        const NiBoundingVolume& kABV1, const NiPoint3& kV1,
        float& fIntrTime, NiPoint3& kIntrPt, bool bCalcNormals,
        NiPoint3& kNormal0, NiPoint3& kNormal1);

    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0095EEF0 XB1.2.1 ? PC1.2 0x006C00C0 PC1.1 0x006A6BB0 PC1.0 0x006A6A20 XB1.0 ?.
    static bool HalfSpaceHalfSpaceFindIntersect(float fTime,
        const NiBoundingVolume& kABV0, const NiPoint3& kV0,
        const NiBoundingVolume& kABV1, const NiPoint3& kV1,
        float& fIntrTime, NiPoint3& kIntrPt, bool bCalcNormals,
        NiPoint3& kNormal0, NiPoint3& kNormal1);

    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0095F210 XB1.2.1 ? PC1.2 0x006C03E0 PC1.1 0x006A6E60 PC1.0 0x006A6CD0 XB1.0 ?.
    static bool HalfSpaceTriFindIntersect(float fTime,
        const NiBoundingVolume& kABV0, const NiPoint3& kV0,
        const NiPoint3& kVert0, const NiPoint3& kVert1,
        const NiPoint3& kVert2, const NiPoint3& kV1,
        float& fIntrTime, NiPoint3& kIntrPt, bool bCalcNormals,
        NiPoint3& kNormal0, NiPoint3& kNormal1);

protected:
    NiPlane m_kPlane;  // Name src: Gamebryo 1.2.2.6
    NiPoint3 m_kCenter;  // Name src: Gamebryo 1.2.2.6

public:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetNormal(NiPoint3& kNormal);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    const NiPoint3& GetNormal() const;
};

#include "Gamebryo2.0/CORELIBS/NiCollision/NiHalfSpaceBV.inl"

#endif
