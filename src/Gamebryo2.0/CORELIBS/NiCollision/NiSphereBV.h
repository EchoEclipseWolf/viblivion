// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiCollision/NiSphereBV.h).
#ifndef GAMEBRYO_NISPHEREBV_H
#define GAMEBRYO_NISPHEREBV_H

#include "Gamebryo2.0/CORELIBS/NiCollision/NiBoundingVolume.h"
#include "Gamebryo2.0/CORELIBS/NiCollision/NiSphere.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint3.h"

// Type location src: OR PDB.
// CLASS NiSphereBV. Name src: EXE
class NiSphereBV : public NiBoundingVolume
{
public:
    // Name & args src: Gamebryo 1.2.2.6. Locals src: OR PDB. Body src: Gamebryo 1.2.2.6 (, -> ;NiPoint3; , -> ;NiPoint3; , -> ;float; , -> ;float).
    // FUNCTION PC1.2.1 0x0096D640 XB1.2.1 0x82897AB0 PC1.2 0x006CE8B0 PC1.1 0x006B41A0 PC1.0 0x006B4010 XB1.0 ?.
    static NiBoundingVolume* ConvertLozengeToSphereBoundingVolume(
        NiStream& kStream);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0096CCF0 XB1.2.1 ? PC1.2 0x006CDF60 PC1.1 0x006B38F0 PC1.0 0x006B3760 XB1.0 ?.
    static NiBoundingVolume* CreateFromStream(NiStream& stream);
    // Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0096C420 XB1.2.1 0x82896AF0 PC1.2 0x006CD690 PC1.1 0x006B30E0 PC1.0 0x006B2F70 XB1.0 ?.
    NiSphereBV(float radius = 1.0f,
        const NiPoint3& center = NiPoint3::ZERO);
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiSphereBV(const NiSphereBV& kABV);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0096CD40 XB1.2.1 0x82896A60 PC1.2 0x006CDFB0 PC1.1 F0x006B3950 PC1.0 F0x006B37C0 XB1.0 ?.
    virtual void LoadBinary(NiStream& stream);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0096CD60 XB1.2.1 0x82896AA8 PC1.2 0x006CDFD0 PC1.1 0x006B3950 PC1.0 0x006B37C0 XB1.0 ?.
    virtual void SaveBinary(NiStream& stream);
    // FUNCTION PC1.2.1 F0x0096CD80 XB1.2.1 ? PC1.2 F0x006CDFF0 PC1.1 F0x004C06F0 PC1.0 F0x006A7FA0 XB1.0 ?.
    virtual ~NiSphereBV();
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x006F7070 XB1.2.1 ? PC1.2 F0x009567E0 PC1.1 F0x008868F0 PC1.0 F0x00818730 XB1.0 ?.
    virtual int Type() const;
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0096C4C0 XB1.2.1 0x82896B50 PC1.2 0x006CD730 PC1.1 0x006B31A0 PC1.0 0x006B3010 XB1.0 ?.
    virtual void UpdateWorldData(const NiBoundingVolume& kModelABV,
        const NiTransform& kWorld);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0096CDA0 XB1.2.1 0x828972B0 PC1.2 0x006CE010 PC1.1 0x006B3990 PC1.0 0x006B3800 XB1.0 ?.
    virtual NiBoundingVolume* Create() const;
    // Name & args src: Gamebryo 1.2.2.6. Locals src: OR PDB. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0096D600 XB1.2.1 0x82897A28 PC1.2 0x006CE870 PC1.1 0x006B4160 PC1.0 0x006B3FD0 XB1.0 ?.
    virtual NiBoundingVolume* Clone() const;
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0096C450 XB1.2.1 0x82896B20 PC1.2 0x006CD6C0 PC1.1 0x006B3110 PC1.0 0x006B2FA0 XB1.0 ?.
    virtual void Copy(const NiBoundingVolume& kABV);
    virtual bool operator==(const NiBoundingVolume& kABV) const;
    virtual bool operator!=(const NiBoundingVolume& kABV) const;
    // Name src: Gamebryo 1.2.2.6. Args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x0096D6C0 XB1.2.1 0x82897BC0 PC1.2 0x006CE930 PC1.1 0x006B4270 PC1.0 0x006B40E0 XB1.0 ?.
    virtual void AddViewerStrings(const char* pcPrefix,
        NiViewerStringsArray* pkStrings) const;

    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    const NiSphere& GetSphere() const;
    // Name & args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x0096CF80 XB1.2.1 0x828974F8 PC1.2 0x006CE1F0 PC1.1 0x006B3B80 PC1.0 0x006B39F0 XB1.0 ?.
    static bool SphereTriFindIntersect(float fTime,
        const NiBoundingVolume& kABV0, const NiPoint3& kV0,
        const NiPoint3& kVert0, const NiPoint3& kVert1,
        const NiPoint3& kVert2, const NiPoint3& kV1, float& fIntrTime,
        NiPoint3& kIntrPt, bool bCalcNormals, NiPoint3& kNormal0,
        NiPoint3& kNormal1);

    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    const NiPoint3& GetCenter() const;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    float GetRadius() const;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetSphere(const NiSphere& sphere);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetCenter(const NiPoint3& center);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetRadius(float radius);

    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0096C550 XB1.2.1 ? PC1.2 0x006CD7C0 PC1.1 0x006B3220 PC1.0 0x006B3090 XB1.0 ?.
    static bool SphereSphereTestIntersect(float fTime,
        const NiBoundingVolume& kABV0, const NiPoint3& kV0,
        const NiBoundingVolume& kABV1, const NiPoint3& kV1);

    // Name & args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x0096C6A0 XB1.2.1 ? PC1.2 0x006CD910 PC1.1 0x006B3350 PC1.0 0x006B31C0 XB1.0 ?.
    static bool SphereSphereFindIntersect(float fTime,
        const NiBoundingVolume& kABV0, const NiPoint3& kV0,
        const NiBoundingVolume& kABV1, const NiPoint3& kV1,
        float& fIntrTime, NiPoint3& kIntrPt, bool bCalcNormals,
        NiPoint3& kNormal0, NiPoint3& kNormal1);

    // Name & args src: Gamebryo 2.3.0.1. Body src: Gamebryo 1.2.2.6 (restructured).
    // FUNCTION PC1.2.1 0x0096CDD0 XB1.2.1 0x82897330 PC1.2 0x006CE040 PC1.1 0x006B39D0 PC1.0 0x006B3840 XB1.0 ?.
    static bool SphereTriTestIntersect(float fTime,
        const NiBoundingVolume& kABV0, const NiPoint3& kV0,
        const NiPoint3& kVert0, const NiPoint3& kVert1,
        const NiPoint3& kVert2, const NiPoint3& kV1);

protected:
    NiSphere m_kSphere;                 // 04. Name src: Gamebryo 1.2.2.6
};

#include "Gamebryo2.0/CORELIBS/NiCollision/NiSphereBV.inl"

#endif
