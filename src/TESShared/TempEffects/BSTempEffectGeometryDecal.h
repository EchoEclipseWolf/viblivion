// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/TempEffects/BSTempEffectGeometryDecal.h).
#ifndef TESSHARED_BSTEMPEFFECTGEOMETRYDECAL_H
#define TESSHARED_BSTEMPEFFECTGEOMETRYDECAL_H

#include "Gamebryo2.0/CORELIBS/NiMain/NiSkinData.h"
#include "TESShared/TempEffects/BSTempEffectDecal.h"

class NiTriBasedGeom;
class NiNode;
class NiGeometry;

// Type location src: OR PDB.
// CLASS BSTempEffectGeometryDecal. Name src: EXE
class BSTempEffectGeometryDecal : public BSTempEffect
{
    friend class ProcessLists;
public:
    // FUNCTION PC1.2.1 0x0056CDE0 XB1.2.1 ? PC1.2 0x0056CD00 PC1.1 0x00560410 PC1.0 0x00560A00 XB1.0 ?.
    BSTempEffectGeometryDecal();
    // FUNCTION PC1.2.1 0x0056CE90 XB1.2.1 0x822C67C0 PC1.2 0x0056CDB0 PC1.1 0x005604B0 PC1.0 0x00560AA0 XB1.0 ?.
    BSTempEffectGeometryDecal(TESObjectCELL* apCell, float afLifetime, DECAL_DATA* apDecalData, NiTriBasedGeom* apShape,
        NiPoint3 akPos, NiPoint3 akNormal, float afSize, float afRotation);
    // FUNCTION PC1.2.1 0x005704A0 XB1.2.1 0x822C90E8 PC1.2 0x005703C0 PC1.1 0x00563870 PC1.0 0x00563A10 XB1.0 ?.
    virtual ~BSTempEffectGeometryDecal();
    // FUNCTION PC1.2.1 0x00570690 XB1.2.1 0x822C6760 PC1.2 0x005705B0 PC1.1 0x00563A40 PC1.0 0x00563BE0 XB1.0 ?.
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x0056CE80 XB1.2.1 0x822CA2B8 PC1.2 0x0056CDA0 PC1.1 0x005604A0 PC1.0 0x00560A90 XB1.0 ?.
    NiDeclareRTTI;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0056FB40 XB1.2.1 0x822C9008 PC1.2 0x0056FA60 PC1.1 0x005637B0 PC1.0 0x00563940 XB1.0 ?.
    virtual void Initialize();
    // Builds the decal on a skinned shape.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0056D9E0 XB1.2.1 0x822C6B00 PC1.2 0x0056D900 PC1.1 0x00561820 PC1.0 0x00561E40 XB1.0 ?.
    void InitializeUsingADG();
protected:
    // Whether a triangle touches the decal.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0056CB70 XB1.2.1 0x822C6988 PC1.2 0x0056CA90 PC1.1 0x00560230 PC1.0 0x00560820 XB1.0 ?.
    bool ShouldAddTriangle(UInt32 auiTriangle, SInt32 aiBaseVertex, bool abStrip, UInt16* apIndices, NiPoint3* apVerts,
        UInt16* apRemap);
public:
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0056CFF0 XB1.2.1 0x822C8C10 PC1.2 0x0056CF10 PC1.1 0x00560B60 PC1.0 0x00561180 XB1.0 ?.
    void CreateGeometry(NiTriBasedGeom* apGeometry, UInt16 inewvertex, UInt16 inewindex, NiPoint3* pgeomvertex,
        NiPoint3* pgeomtexcoord, UInt16* pgeomindex, NiSkinData::BoneData* apOldIndex);
    // Name src: OR PDB
    void CreateGeometry(NiTriBasedGeom*, UInt16, UInt16, NiPoint3*, NiPoint3*, UInt16*, UInt16*);
    // Builds the decal on a rigid shape.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0056ECD0 XB1.2.1 0x822C7BE8 PC1.2 0x0056EBF0 PC1.1 0x00562A20 PC1.0 0x00562C10 XB1.0 ?.
    void InitializeUsingData();
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0056CCE0 XB1.2.1 0x822C9268 PC1.2 0x0056CC00 PC1.1 0x005603B0 PC1.0 0x005609A0 XB1.0 ?.
    virtual bool Update(float time);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x0091FEA0 XB1.2.1 ? PC1.2 F0x0060E1E0 PC1.1 F0x00818790 PC1.0 F0x0063A1D0 XB1.0 ?.
    virtual TEMP_EFFECT_TYPE GetType() { return TEMP_EFFECT_GEOMETRY_DECAL; }
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0056D480 XB1.2.1 0x822C92A8 PC1.2 0x0056D3A0 PC1.1 0x00560600 PC1.0 0x00560BF0 XB1.0 ?.
    virtual bool CheckShouldSave();
#if OBLIVION_VERSION < OBLIVION_1_2_0214
    virtual UInt16 GetSaveSize();
#else
    virtual UInt32 GetSaveSize();
#endif
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0056D5F0 XB1.2.1 0x822C94A8 PC1.2 0x0056D510 PC1.1 0x00560770 PC1.0 0x00560D60 XB1.0 ?.
    virtual void SaveGame();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0056FC00 XB1.2.1 0x822C9908 PC1.2 0x0056FB20 PC1.1 0x00560FE0 PC1.0 0x00561600 XB1.0 ?.
    virtual bool LoadGame();

protected:
    DECAL_DATA* pDecalData;      // 18. Name src: OR PDB
    NiPointer<NiTriBasedGeom> spDecalGeometry;       // 1C; NiTriShape at runtime. Name src: OR PDB
    class NiTriBasedGeom* pGeometry; // 20. Name src: OR PDB
    UInt16* pOldIndex;              // 24. Name src: OR PDB
    bool bFinished;                  // 28. Name src: OR PDB
public:
    UInt8 m_pad29[3];                  // 29. Name src: inferred
protected:
    NiPointer<NiTriBasedGeom> spTargetGeom;    // 2C. Name src: OR PDB
    NiPointer<NiNode> spParent; // 30. Name src: OR PDB
    NiPoint3 pOrigin;               // 34. Name src: OR PDB
    NiPoint3 pVector;               // 40. Name src: OR PDB
    float fScale;                   // 4C. Name src: OR PDB
    float fRotation;                // 50. Name src: OR PDB
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    DECAL_DATA* GetDecalData() { return pDecalData; }
};

#endif
