// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/Region System/TESRegionGrassObject.h).
#ifndef TESSHARED_TESREGIONGRASSOBJECT_H
#define TESSHARED_TESREGIONGRASSOBJECT_H

#include "TESShared/BSSimpleList.h"
#include "TESShared/BSString.h"
#include "TESShared/RegionSystem/TESRegionData.h"
#include "TESShared/TESForm.h"
#include "TESShared/TESTexture.h"
#include "TESShared/RegionSystem/TESRegionDataDef.h"

class TESWorldSpace;
class TESGrass;
class TESLandTexture;

// Type location src: OR PDB.
// CLASS TESRegionGrassObject. Name src: EXE
class TESRegionGrassObject : public TESRegionObjectBase
{
public:
    // A grass object picked for generation and its density fraction.
    // Type location src: inferred.
    // CLASS TESRegionGrassObject::GenGrass. Name src: FNV PDB
    struct GenGrass
    {
        TESRegionGrassObject* pForm; // 00. Name src: OR PDB
        float fdensity;                     // 04. Name src: OR PDB
    };

    // RDGS entry.
    // Type location src: FNV PDB.
    // CLASS TESRegionGrassObject::REGION_GRASS_OBJECT_FILE_DATA. Name src: OR PDB
    struct REGION_GRASS_OBJECT_FILE_DATA
    {
        UInt32 iFormID;                 // 00. Name src: OR PDB
        UInt32 iParentFormID;           // 04. Name src: OR PDB
    };

    // Enum src: OR PDB.
    // Type location src: OR PDB.
    enum REGION_GRASS_OBJECT_VALID
    {
        RGOV_VALID = 0,
        RGOV_INVALID_GENERAL = 1,
        RGOV_INVALID_DELETED = 2,
        RGOV_INVALID_NOT_GRASS = 3,
        RGOV_INVALID_MODEL_LENGTH = 4,
    };
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    TESRegionGrassObject(TESGrass* apObject, TESLandTexture* apParent) : pObject(apObject), pParent(apParent) {}
    // Args src: OR PDB.
    // FUNCTION PC1.2.1 0x004A59E0 XB1.2.1 0x821D4B08 PC1.2 0x004A5820 PC1.1 0x0049E390 PC1.0 0x0049E4A0 XB1.0 ?.
    TESRegionGrassObject(REGION_GRASS_OBJECT_FILE_DATA* apObjectData);

    // Shared with other functions returning 1.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x0091FEA0 XB1.2.1 ? PC1.2 F0x0060E1E0 PC1.1 F0x00818790 PC1.0 F0x0063A1D0 XB1.0 ?.
    virtual REGION_OBJECT_ID GetID() const { return REGION_OBJECT_GRASS_ID; }                               // 00
    // Name src: EXE.
    // FUNCTION PC1.2.1 F0x004B2460 XB1.2.1 ? PC1.2 F0x0046C940 PC1.1 F0x0077DD90 PC1.0 F0x007FF000 XB1.0 ?.
    virtual TESForm* GetObject() const { return (TESForm*)pObject; }                           // 01
    virtual ~TESRegionGrassObject() {}                                  // 02
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x00452A60 XB1.2.1 ? PC1.2 F0x0053AEB0 PC1.1 F0x0077DFD0 PC1.0 F0x007FF190 XB1.0 ?.
    virtual TESLandTexture* GetParentTexture() const { return pParent; }                          // 03
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00468230 XB1.2.1 0x8262CF58 PC1.2 0x004680E0 PC1.1 0x00461E50 PC1.0 0x00668B30 XB1.0 ?.
    virtual void SetParentTexture(TESLandTexture* grass);                                 // 04
    // Returns a copy, or the destination unchanged when one is given.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004A5C00 XB1.2.1 0x821D4CB0 PC1.2 0x004A5A40 PC1.1 0x0049E8A0 PC1.0 0x0049E9B0 XB1.0 ?.
    virtual TESRegionGrassObject* Copy(TESRegionGrassObject* dest) const;    // 05
    // Density of the grass at a position (a NiPoint3 passed by value), 0 where it
    // can't grow.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004A5CA0 XB1.2.1 0x821D4D50 PC1.2 0x004A5AE0 PC1.1 0x0049E5C0 PC1.0 0x0049E6D0 XB1.0 ?.
    virtual float GetGenerateChance(NiPoint3 arWorldLoc, TESWorldSpace* apWorldSpace, bool abRegionTest); // 06

protected:
    TESGrass* pObject;          // 04. Name src: OR PDB
    TESLandTexture* pParent;    // 08. Name src: OR PDB
};

#endif
