// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/TESObjectTREE.h).
#ifndef TESSHARED_TESOBJECTTREE_H
#define TESSHARED_TESOBJECTTREE_H

#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint2.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTArray.h"
#include "TESShared/Settings/Setting.h"
#include "TESShared/TESIconTree.h"
#include "TESShared/TESModelTree.h"
#include "TESShared/TESObject.h"

// Returns rand(), reseeding first with seed, or with the time when a reseed is
// pending and seed is 0.
int Random(UInt32 seed);
// Name src: inferred.
// FUNCTION PC1.2.1 0x0047DFD0 XB1.2.1 ? PC1.2 0x0047DDF0 PC1.1 0x00476770 PC1.0 0x00476840 XB1.0 ?.
int RandomRange(int aiMin, int aiMax);

// Tree form (TREE). Field names follow the CNAM/BNAM subrecord layout.
// CLASS TESObjectTREE. Name src: EXE
class NiTriShapeData;
// CNAM subrecord.
// Type location src: FNV PDB.
// CLASS OBJ_TREE. Name src: OR PDB
struct OBJ_TREE
{
    float fCurveScalar;        // 00. Name src: OR PDB
    float fMinimumLeafAngle;         // 04. Name src: OR PDB
    float fMaximumLeafAngle;         // 08. Name src: OR PDB
    float fBranchDimming;   // 0C. Name src: OR PDB
    float fLeafDimming;     // 10. Name src: OR PDB
    SInt32 iCanopyShadowRadius;        // 14. Name src: OR PDB
    float fRockSpeed;            // 18. Name src: OR PDB
    float fRustleSpeed;          // 1C. Name src: OR PDB
};

// Type location src: OR PDB.
class TESObjectTREE : public TESBoundTreeObject, public TESModelTree, public TESIconTree
{
public:
    // FUNCTION PC1.2.1 0x004B9DA0 XB1.2.1 0x821ED538 PC1.2 0x004B9B00 PC1.1 0x004B1100 PC1.0 0x004B12A0 XB1.0 ?.
    TESObjectTREE();

    // FUNCTION PC1.2.1 0x004B9F90 XB1.2.1 0x82192560 PC1.2 0x004B9CF0 PC1.1 0x004B12E0 PC1.0 0x004B1470 XB1.0 ?.
    virtual ~TESObjectTREE();
    // Name src: EXE. Args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004BAD20 XB1.2.1 0x821ED7B8 PC1.2 0x004BAA60 PC1.1 0x004B1E20 PC1.0 0x004B1F70 XB1.0 ?.
    virtual bool Load(TESFile* file);                   // 07
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004BAF50 XB1.2.1 0x821EDC58 PC1.2 0x004BAC90 PC1.1 0x004B2050 PC1.0 0x004B21A0 XB1.0 ?.
    virtual void Copy(TESForm* apCopy);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004BA0A0 XB1.2.1 0x821EDAF8 PC1.2 0x004B9E00 PC1.1 0x004B13F0 PC1.0 0x004B1580 XB1.0 ?.
    virtual void Save();
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004BA170 XB1.2.1 0x821EDE00 PC1.2 0x004B9ED0 PC1.1 0x004B14C0 PC1.0 0x004B1650 XB1.0 ?.
    virtual bool Compare(TESForm* form);                    // 2E
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004BAA80 XB1.2.1 0x821EE768 PC1.2 0x004BA800 PC1.1 0x004B1D50 PC1.0 0x004B1EA0 XB1.0 ?.
    virtual void CreateDistant3D(NiPoint3* apLocArray, NiPoint3* apRotArray, float* apColorArray,
                        UInt32 aiArraySize, UInt32 aiCellChunk, UInt32 aiCellKey, NiNode* apInstancedNode, NiNode* apFullNode); // 47
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004BA030 XB1.2.1 0x821ED718 PC1.2 0x004B9D90 PC1.1 0x004B1380 PC1.0 0x004B1510 XB1.0 ?.
    virtual UInt8 GetIndexForSeed(UInt32 seed);             // 49
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004BA060 XB1.2.1 0x821ED760 PC1.2 0x004B9DC0 PC1.1 0x004B13B0 PC1.0 0x004B1540 XB1.0 ?.
    virtual UInt32 GetSeedAtIndex(UInt8 index);             // 4A
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x007B22F0 XB1.2.1 0x826CF110 PC1.2 0x004B9C00 PC1.1 0x004B11E0 PC1.0 0x004B1380 XB1.0 ?.
    virtual OBJ_TREE* GetData();                            // 4B
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004BA2A0 XB1.2.1 0x821EDF48 PC1.2 0x004BA000 PC1.1 0x004B1560 PC1.0 0x004B16F0 XB1.0 ?.
    virtual UInt32 GetRandomSeed() const;                         // 4C
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004B9EA0 XB1.2.1 0x821EEB78 PC1.2 0x004B9C10 PC1.1 0x004B11F0 PC1.0 0x004B1390 XB1.0 ?.
    virtual float GetCurveScalar() const;                       // 4D
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004B9EB0 XB1.2.1 0x821EEB70 PC1.2 0x004B9C20 PC1.1 0x004B1200 PC1.0 0x004B13A0 XB1.0 ?.
    virtual void SetCurveScalar(float value);             // 4E
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004B9EC0 XB1.2.1 0x821EEB68 PC1.2 0x004B9C30 PC1.1 0x004B1210 PC1.0 0x004B13B0 XB1.0 ?.
    virtual float GetMinimumLeafAngle() const;                        // 4F
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004B9ED0 XB1.2.1 0x821EEB60 PC1.2 0x004B9C40 PC1.1 0x004B1220 PC1.0 0x004B13C0 XB1.0 ?.
    virtual void SetMinimumLeafAngle(float value);              // 50
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x004B9EE0 XB1.2.1 ? PC1.2 F0x004B9C50 PC1.1 F0x004B1230 PC1.0 F0x004A21F0 XB1.0 ?.
    virtual float GetMaximumLeafAngle() const { return Data.fMaximumLeafAngle; } // 51
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004B9EF0 XB1.2.1 0x821EEB58 PC1.2 0x004B9C60 PC1.1 0x004B1240 PC1.0 0x004B13D0 XB1.0 ?.
    virtual void SetMaximumLeafAngle(float value);              // 52
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x004A9810 XB1.2.1 ? PC1.2 F0x004A9550 PC1.1 F0x004A20C0 PC1.0 F0x004A2200 XB1.0 ?.
    virtual float GetBranchDimming() const { return Data.fBranchDimming; } // 53
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004B9F00 XB1.2.1 0x821EEB50 PC1.2 0x004B9C70 PC1.1 0x004B1250 PC1.0 0x004B13E0 XB1.0 ?.
    virtual void SetBranchDimming(float value);        // 54
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004B9F10 XB1.2.1 0x821EEB48 PC1.2 0x004B9C80 PC1.1 0x004B1260 PC1.0 0x004B13F0 XB1.0 ?.
    virtual float GetLeafDimming() const;                    // 55
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004B9F20 XB1.2.1 0x821EEB40 PC1.2 0x004B9C90 PC1.1 0x004B1270 PC1.0 0x004B1400 XB1.0 ?.
    virtual void SetLeafDimming(float value);          // 56
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004B9F30 XB1.2.1 0x821EEB20 PC1.2 0x004B9CA0 PC1.1 0x004B1280 PC1.0 0x004B1410 XB1.0 ?.
    virtual float GetShadowRadius() const;                        // 57
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004B9F40 XB1.2.1 0x821EEB10 PC1.2 0x004B9CB0 PC1.1 0x004B1290 PC1.0 0x004B1420 XB1.0 ?.
    virtual void SetShadowRadius(float value);              // 58
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x004B9F60 XB1.2.1 ? PC1.2 F0x00607240 PC1.1 F0x004A20E0 PC1.0 F0x004A2220 XB1.0 ?.
    virtual float GetRockSpeed() const { return Data.fRockSpeed; } // 59
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004B9F70 XB1.2.1 0x821EEB08 PC1.2 0x004B9CD0 PC1.1 0x004B12B0 PC1.0 0x004B1440 XB1.0 ?.
    virtual void SetRockSpeed(float value);                 // 5A
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x004A9830 XB1.2.1 ? PC1.2 F0x004A9570 PC1.1 F0x004A20F0 PC1.0 F0x004A2230 XB1.0 ?.
    virtual float GetRustleSpeed() const { return Data.fRustleSpeed; } // 5B
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004B9F80 XB1.2.1 0x821EEB00 PC1.2 0x004B9CE0 PC1.1 0x004B12C0 PC1.0 0x004B1450 XB1.0 ?.
    virtual void SetRustleSpeed(float value);               // 5C
    // Copies the SpeedTree path of the model into path.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004B9C40 XB1.2.1 0x821EDFB0 PC1.2 0x004B99A0 PC1.1 0x004B0F60 PC1.0 0x004B1120 XB1.0 ?.
    void GetBillboardTextureFilename(char* path);
    // Builds the quad of the billboard.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004BA3C0 XB1.2.1 0x821EE098 PC1.2 0x004BA140 PC1.1 0x004B1590 PC1.0 0x004B1720 XB1.0 ?.
    NiPointer<NiTriShapeData> CreateBillboardGeomData(bool abZUp);
    // Builds the tree's scene graph.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004B9CB0 XB1.2.1 ? PC1.2 0x004B9A10 PC1.1 0x004B0FD0 PC1.0 0x004B1190 XB1.0 ?.
    bool IsLargeEnoughForDistantLOD();
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004BA780 XB1.2.1 0x821EE4D0 PC1.2 0x004BA500 PC1.1 0x004B1A60 PC1.0 0x004B1BF0 XB1.0 ?.
    NiNode* BuildDistant3D(bool abZUp);

protected:
    NiTArray<UInt32> SeedArray;     // 48 SNAM. Name src: OR PDB
    OBJ_TREE Data;          // 58. Name src: OR PDB
    NiPoint2 BillboardSize;         // 78 BNAM. Name src: OR PDB
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x004A9B70 XB1.2.1 ? PC1.2 F0x004AEFE0 PC1.1 F0x004A1E80 PC1.0 F0x004A7160 XB1.0 ?.
    virtual void InitItem();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    const NiPoint2& GetBillboardSize();
};

// Queued model replacement of a tree, run once the model is loaded.
// Type location src: FNV PDB.
// CLASS TREE_BILLBOARD_DATA. Name src: OR PDB
struct TREE_BILLBOARD_DATA
{
    // FUNCTION PC1.2.1 0x004BA2D0 XB1.2.1 ? PC1.2 0x004BA030 PC1.1 - PC1.0 - XB1.0 ?.
    TREE_BILLBOARD_DATA(TESObjectTREE* apTree, UInt32 aiCellChunk, UInt32 aiCellKey, NiNode* apInstancedNode,
        UInt32 aiArraySize, NiPoint3* apLocArray, float* apColorArray);
    // FUNCTION PC1.2.1 0x004B9CF0 XB1.2.1 ? PC1.2 0x004B9A50 PC1.1 - PC1.0 - XB1.0 ?.
    ~TREE_BILLBOARD_DATA();

    TESObjectTREE* pTree;               // 00. Name src: OR PDB
    UInt32 iCellChunk;                  // 04. Name src: OR PDB
    UInt32 iCellKey;                    // 08. Name src: OR PDB
    NiNode* pInstancedNode;             // 0C. Name src: OR PDB
    UInt32 iArraySize;                  // 10. Name src: OR PDB
    NiPoint3* pLocArray;                // 14 copy owned by the task. Name src: OR PDB
    float* pColorArray;                 // 18 copy owned by the task. Name src: OR PDB
};

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004B9F30 XB1.2.1 0x821EEB20 PC1.2 0x004B9CA0 PC1.1 0x004B1280 PC1.0 0x004B1410 XB1.0 ?.
inline float TESObjectTREE::GetShadowRadius() const
{
    return Data.iCanopyShadowRadius;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004B9F40 XB1.2.1 0x821EEB10 PC1.2 0x004B9CB0 PC1.1 0x004B1290 PC1.0 0x004B1420 XB1.0 ?.
inline void TESObjectTREE::SetShadowRadius(float aiRadius)
{
    Data.iCanopyShadowRadius = aiRadius;
}

#endif
