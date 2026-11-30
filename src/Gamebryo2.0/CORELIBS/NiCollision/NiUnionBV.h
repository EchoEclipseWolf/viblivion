// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiCollision/NiUnionBV.h).
#ifndef GAMEBRYO_NIUNIONBV_H
#define GAMEBRYO_NIUNIONBV_H

#include "Gamebryo2.0/CORELIBS/NiCollision/NiBoundingVolume.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTArray.h"

// Type location src: OR PDB.
// CLASS NiUnionBV. Name src: EXE
class NiUnionBV : public NiBoundingVolume
{
public:
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0095FE70 XB1.2.1 0x8288D058 PC1.2 0x006C1060 PC1.1 0x006A7A30 PC1.0 0x006A78A0 XB1.0 ?.
    static NiBoundingVolume* CreateFromStream(NiStream& stream);
    // Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0095F810 XB1.2.1 0x8288C628 PC1.2 0x006C0A10 PC1.1 - PC1.0 - XB1.0 ?.
    NiUnionBV() throw();
    // Args src: FNV PDB. Locals src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x0095F880 XB1.2.1 0x8288C6A8 PC1.2 0x006C0A70 PC1.1 0x006A7400 PC1.0 0x006A7270 XB1.0 ?.
    NiUnionBV(const NiUnionBV& kABV);
    // Name & args & locals src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x0095FF20 XB1.2.1 0x8288D1E8 PC1.2 0x006C11B0 PC1.1 0x006A7AD0 PC1.0 0x006A7940 XB1.0 ?.
    virtual void LoadBinary(NiStream& stream);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (restructured).
    // FUNCTION PC1.2.1 0x0095FF70 XB1.2.1 0x8288D0C8 PC1.2 0x006C1200 PC1.1 0x006A7B60 PC1.0 0x006A79D0 XB1.0 ?.
    virtual void SaveBinary(NiStream& stream);
    // Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0095FEB0 XB1.2.1 ? PC1.2 0x006C1140 PC1.1 - PC1.0 - XB1.0 ?.
    virtual ~NiUnionBV() throw();
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x0073DAA0 XB1.2.1 ? PC1.2 F0x00909940 PC1.1 F0x00418600 PC1.0 F0x008A6780 XB1.0 ?.
    virtual int Type() const { return UNION_BV; }
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x0095F870 XB1.2.1 ? PC1.2 F0x0053AEC0 PC1.1 F0x007B5FA0 PC1.0 F0x005300C0 XB1.0 ?.
    virtual UInt32 WhichObjectIntersect() const
    {
        return m_uiWhichObjectIntersect;
    }
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0095FB00 XB1.2.1 0x8288CAF8 PC1.2 0x006C0CF0 PC1.1 0x006A76C0 PC1.0 0x006A7530 XB1.0 ?.
    virtual void UpdateWorldData(const NiBoundingVolume& kModelABV,
        const NiTransform& kWorld);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0095F960 XB1.2.1 0x8288C868 PC1.2 0x006C0B50 PC1.1 0x006A7500 PC1.0 0x006A7370 XB1.0 ?.
    virtual NiBoundingVolume* Create() const;
    // Name & args src: Gamebryo 1.2.2.6. Locals src: OR PDB. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0095FE50 XB1.2.1 0x8288D000 PC1.2 0x006C1040 PC1.1 0x006A7A10 PC1.0 0x006A7880 XB1.0 ?.
    virtual NiBoundingVolume* Clone() const;
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0095FA10 XB1.2.1 0x8288C968 PC1.2 0x006C0C00 PC1.1 0x006A75D0 PC1.0 0x006A7440 XB1.0 ?.
    virtual void Copy(const NiBoundingVolume& kABV);
    virtual bool operator==(const NiBoundingVolume& kABV) const;
    virtual bool operator!=(const NiBoundingVolume& kABV) const;
    // Name src: Gamebryo 1.2.2.6. Args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x0095FFF0 XB1.2.1 0x8288D2A0 PC1.2 0x006C1280 PC1.1 0x006A7C10 PC1.0 0x006A7A80 XB1.0 ?.
    virtual void AddViewerStrings(const char* pcPrefix,
        NiViewerStringsArray* pkStrings) const;

    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0095FEE0 XB1.2.1 ? PC1.2 0x006C1170 PC1.1 - PC1.0 - XB1.0 ?.
    void AddBoundingVolume(NiBoundingVolume* pkABV);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0095F900 XB1.2.1 0x8288C7C0 PC1.2 0x006C0AF0 PC1.1 0x006A74B0 PC1.0 0x006A7320 XB1.0 ?.
    void RemoveAllBoundingVolumes();
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    UInt32 GetSize() const { return m_kBoundingVolume.GetSize(); }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    const NiBoundingVolume* GetBoundingVolume(UInt32 index) const
    {
        return index < GetSize() ? m_kBoundingVolume.GetAt(index) : 0;
    }

    // Name src: Gamebryo 2.3.0.1. Args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0095FB40 XB1.2.1 0x8288CB68 PC1.2 0x006C0D30 PC1.1 0x006A7700 PC1.0 0x006A7570 XB1.0 ?.
    static bool UnionOtherTestIntersect(float fTime,
        const NiBoundingVolume& kABV0, const NiPoint3& kV0,
        const NiBoundingVolume& kABV1, const NiPoint3& kV1);

    // Name src: Gamebryo 2.3.0.1. Args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0095FC90 XB1.2.1 0x8288CD78 PC1.2 0x006C0E80 PC1.1 0x006A7860 PC1.0 0x006A76D0 XB1.0 ?.
    static bool UnionOtherFindIntersect(float fTime,
        const NiBoundingVolume& kABV0, const NiPoint3& kV0,
        const NiBoundingVolume& kABV1, const NiPoint3& kV1,
        float& fIntrTime, NiPoint3& kIntrPt, bool bCalcNormals,
        NiPoint3& kNormal0, NiPoint3& kNormal1);

    // Name src: Gamebryo 2.3.0.1. Args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0095FBA0 XB1.2.1 0x8288CC00 PC1.2 0x006C0D90 PC1.1 0x006A7760 PC1.0 0x006A75D0 XB1.0 ?.
    static bool UnionUnionTestIntersect(float fTime,
        const NiBoundingVolume& kABV0, const NiPoint3& kV0,
        const NiBoundingVolume& kABV1, const NiPoint3& kV1);

    // Name src: Gamebryo 2.3.0.1. Args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0095FD10 XB1.2.1 0x8288CE38 PC1.2 0x006C0F00 PC1.1 0x006A78E0 PC1.0 0x006A7750 XB1.0 ?.
    static bool UnionUnionFindIntersect(float fTime,
        const NiBoundingVolume& kABV0, const NiPoint3& kV0,
        const NiBoundingVolume& kABV1, const NiPoint3& kV1,
        float& fIntrTime, NiPoint3& kIntrPt, bool bCalcNormals,
        NiPoint3& kNormal0, NiPoint3& kNormal1);

    // Name src: Gamebryo 2.3.0.1. Args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0095FC20 XB1.2.1 0x8288CCD0 PC1.2 0x006C0E10 PC1.1 0x006A77F0 PC1.0 0x006A7660 XB1.0 ?.
    static bool UnionTriTestIntersect(float fTime,
        const NiBoundingVolume& kABV0, const NiPoint3& kV0,
        const NiPoint3& kVert0, const NiPoint3& kVert1,
        const NiPoint3& kVert2, const NiPoint3& kV1);

    // Name src: Gamebryo 2.3.0.1. Args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0095FDC0 XB1.2.1 0x8288CF30 PC1.2 0x006C0FB0 PC1.1 0x006A7990 PC1.0 0x006A7800 XB1.0 ?.
    static bool UnionTriFindIntersect(float fTime,
        const NiBoundingVolume& kABV0, const NiPoint3& kV0,
        const NiPoint3& kVert0, const NiPoint3& kVert1,
        const NiPoint3& kVert2, const NiPoint3& kV1,
        float& fIntrTime, NiPoint3& kIntrPt, bool bCalcNormals,
        NiPoint3& kNormal0, NiPoint3& kNormal1);

protected:
    NiTArray<NiBoundingVolume*> m_kBoundingVolume;  // Name src: Gamebryo 1.2.2.6
    UInt32 m_uiWhichObjectIntersect;  // Name src: Gamebryo 1.2.2.6

public:
    // Name src: OR PDB. Body: Gamebryo 2.3 donor.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void RemoveBoundingVolume(NiBoundingVolume* pkABV);
};

// Name src: OR PDB. Body: Gamebryo 2.3 donor.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiUnionBV::RemoveBoundingVolume(NiBoundingVolume* pkABV)
{
    for (unsigned int i = 0; i < m_kBoundingVolume.GetSize(); i++)
    {
        if (pkABV == m_kBoundingVolume.GetAt(i))
        {
            delete m_kBoundingVolume.RemoveAt(i);
            return;
        }
    }
}

#endif
