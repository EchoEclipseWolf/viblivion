// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiCollision/NiBoundingVolume.h).
#ifndef GAMEBRYO_NIBOUNDINGVOLUME_H
#define GAMEBRYO_NIBOUNDINGVOLUME_H

#include "Gamebryo2.0/CORELIBS/NiMain/NiBound.h"
#include "Types.h"

class NiStream;
class NiPoint3;
class NiTransform;
template <class T> class NiTArray;
typedef NiTArray<char*> NiViewerStringsArray;

// CLASS NiBoundingVolume. Name src: EXE
class NiBoundingVolume;
class NiPoint3;
typedef NiBoundingVolume* (*NiBVConvertToSphereFunction)(float fRad, const NiPoint3& kCenter);
typedef NiBoundingVolume* (*NiBVConvertToBoxFunction)(unsigned short usQuantity, const NiPoint3* pkVertex);

// Intersection function type definitions
typedef bool(*NiBVTestIntersectFunction)
   (float, const NiBoundingVolume&, const NiPoint3&, const NiBoundingVolume&, 
     const NiPoint3&); 

typedef bool(*NiBVFindIntersectFunction)
   (float, const NiBoundingVolume&, const NiPoint3&, const NiBoundingVolume&, 
     const NiPoint3&, float&, NiPoint3&, bool, NiPoint3&, NiPoint3&); 

typedef bool(*NiBVTriTestIntersectFunction)
   (float, const NiBoundingVolume&, const NiPoint3&, 
     const NiPoint3&, const NiPoint3&, const NiPoint3&, const NiPoint3&); 

typedef bool(*NiBVTriFindIntersectFunction)
   (float, const NiBoundingVolume&, const NiPoint3&, 
     const NiPoint3&, const NiPoint3&, const NiPoint3&, const NiPoint3&, 
     float&, NiPoint3&, bool, NiPoint3&, NiPoint3&); 

// Type location src: OR PDB.
class NiBoundingVolume
{
public:
    typedef NiBoundingVolume* (*CreateFunction)(NiStream& stream);

    // Type location src: OR PDB.
    enum BoundType
    {
        BASE_BV = -1,
        SPHERE_BV = 0,
        BOX_BV = 1,
        CAPSULE_BV = 2,
        LOZENGE_BV = 3,
        UNION_BV = 4,
        HALFSPACE_BV = 5,
        MAXTYPE_BV = 6
    };

    // Name & args & locals src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x0095DB10 XB1.2.1 0x8288C3B8 PC1.2 0x006BECA0 PC1.1 0x006A5930 PC1.0 0x006A57A0 XB1.0 ?.
    static NiBoundingVolume* CreateFromStream(NiStream& kStream);
protected:
    static CreateFunction ms_apfnLoaders[MAXTYPE_BV];

public:
    // Intersection test/find routines that do function lookups based on the
    // types of input parameter bounding volumes.
    // Name src: Gamebryo 2.3.0.1. Args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0095D920 XB1.2.1 0x8288C038 PC1.2 0x006BEA60 PC1.1 0x006A5760 PC1.0 0x006A55D0 XB1.0 ?.
    static bool TestIntersect(float fTime,
        const NiBoundingVolume& kBV0, const NiPoint3& kVel0, 
        const NiBoundingVolume& kBV1, const NiPoint3& kVel1);
    
    // Name src: Gamebryo 2.3.0.1. Args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0095D9B0 XB1.2.1 0x8288C138 PC1.2 0x006BEAF0 PC1.1 0x006A57E0 PC1.0 0x006A5650 XB1.0 ?.
    static bool FindIntersect(float fTime,
        const NiBoundingVolume& kBV0, const NiPoint3& kVel0, 
        const NiBoundingVolume& kBV1, const NiPoint3& kVel1,
        float& fIntrTime, NiPoint3& kIntrPt, bool bCalcNormals,
        NiPoint3& kNormal0, NiPoint3& kNormal1);
    
    // Name src: Gamebryo 2.3.0.1. Args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0095DA70 XB1.2.1 0x8288C290 PC1.2 0x006BEBB0 PC1.1 0x006A5890 PC1.0 0x006A5700 XB1.0 ?.
    static bool TestTriIntersect(float fTime,
        const NiBoundingVolume& kBV, const NiPoint3& kVel0,
        const NiPoint3& kVert0, const NiPoint3& kVert1,
        const NiPoint3& kVert2, const NiPoint3& kVel1);
    
    // Name src: Gamebryo 2.3.0.1. Args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0095DAB0 XB1.2.1 0x8288C310 PC1.2 0x006BEBF0 PC1.1 0x006A58D0 PC1.0 0x006A5740 XB1.0 ?.
    static bool FindTriIntersect(float fTime,
        const NiBoundingVolume& kBV, const NiPoint3& kVel0,
        const NiPoint3& kVert0, const NiPoint3& kVert1,
        const NiPoint3& kVert2, const NiPoint3& kVel1, float& fIntrTime,
        NiPoint3& kIntrPt, bool bCalcNormals, NiPoint3& kNormal0,
        NiPoint3& kNormal1);

    // Converter hooks installed by the collision library.
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static NiBoundingVolume* ConvertToSphereBV_Fast(const NiBound& kBound)
    {
        if (ms_pfnConvertToSphereBV_Fast)
            return ms_pfnConvertToSphereBV_Fast(kBound.GetRadius(), kBound.GetCenter());
        else
            return 0;
    }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static NiBoundingVolume* ConvertToSphereBV_Safe(const NiBound& kBound)
    {
        if (ms_pfnConvertToSphereBV_Safe)
            return ms_pfnConvertToSphereBV_Safe(kBound.GetRadius(), kBound.GetCenter());
        else
            return 0;
    }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static NiBoundingVolume* ConvertToBoxBV(unsigned short usQuantity, const NiPoint3* pkVertex)
    {
        if (ms_pfnConvertToBoxBV)
            return ms_pfnConvertToBoxBV(usQuantity, pkVertex);
        else
            return 0;
    }
protected:
    static NiBVConvertToSphereFunction ms_pfnConvertToSphereBV_Fast;
    static NiBVConvertToSphereFunction ms_pfnConvertToSphereBV_Safe;
    static NiBVConvertToBoxFunction ms_pfnConvertToBoxBV;

public:
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0068F970 XB1.2.1 ? PC1.2 0x0060CEB0 PC1.1 0x004C06E0 PC1.0 F0x00465800 XB1.0 ?.
    virtual void LoadBinary(NiStream& stream);
    // Name & args src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x0095DB50 XB1.2.1 0x8288C450 PC1.2 0x006BECE0 PC1.1 0x006A5980 PC1.0 0x006A57F0 XB1.0 ?.
    virtual void SaveBinary(NiStream& kStream);
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    virtual ~NiBoundingVolume() {}
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006F7030 XB1.2.1 ? PC1.2 0x007F14D0 PC1.1 F0x00794DA0 PC1.0 F0x005FCD30 XB1.0 ?.
    virtual int Type() const;
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006F7070 XB1.2.1 ? PC1.2 0x009567E0 PC1.1 0x008868F0 PC1.0 0x00818730 XB1.0 ?.
    virtual UInt32 WhichObjectIntersect() const;
    virtual void UpdateWorldData(const NiBoundingVolume& kModelBV,
        const NiTransform& kWorld) = 0;
    virtual NiBoundingVolume* Create() const = 0;
    virtual NiBoundingVolume* Clone() const = 0;
    virtual void Copy(const NiBoundingVolume& kBV) = 0;
    virtual bool operator==(const NiBoundingVolume& kBV) const = 0;
    virtual bool operator!=(const NiBoundingVolume& kBV) const = 0;
    virtual void AddViewerStrings(const char* pcPrefix,
        NiViewerStringsArray* pkStrings) const = 0;

protected:
    friend class NiCollisionSDM;

    static NiBVTestIntersectFunction* ms_pfnTestFuncTable;
    static NiBVFindIntersectFunction* ms_pfnFindFuncTable;
    static NiBVTriTestIntersectFunction* ms_pfnTriTestFuncTable;
    static NiBVTriFindIntersectFunction* ms_pfnTriFindFuncTable;
public:
    typedef NiBoundingVolume*(*CreateFunction)(NiStream&);
};

#endif
