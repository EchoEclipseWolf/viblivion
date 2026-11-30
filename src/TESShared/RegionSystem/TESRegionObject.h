// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/Region System/TESRegionObject.h).
#ifndef TESREGIONOBJECT_H_GUARD
#define TESREGIONOBJECT_H_GUARD

#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint3.h"
#include "TESShared/BSSimpleList.h"
#include "Types.h"
#include "TESShared/RegionSystem/TESRegionDataDef.h"

class TESForm;
class TESRegionObjectList;

// Type location src: OR PDB.
// CLASS TESRegionObject. Name src: OR PDB
class TESRegionObject : public TESRegionObjectBase
{
    friend class TESRegionObjectList;
public:
    // Name src: OR PDB
    virtual REGION_OBJECT_ID GetID() const;
    // Name src: OR PDB
    virtual TESForm* GetObject() const;
    // Whether the object form is a land texture.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool IsFormLandTexture() const;

protected:
    TESForm* pForm;                 // 04. Name src: OR PDB
public:
    // OBRD data of a region object.
    // Type location src: FNV PDB.
    // CLASS REGION_OBJECT_DATA. Name src: OR PDB
    struct REGION_OBJECT_DATA
    {
        float fDensity;                 // 00. Name src: OR PDB
        UInt8 cCluster;                 // 04. Name src: OR PDB
        UInt8 cMinSlopeDegrees;         // 05. Name src: OR PDB
        UInt8 cMaxSlopeDegrees;         // 06. Name src: OR PDB
        UInt8 cObjectFlags;             // 07. Name src: OR PDB
        UInt16 sParentRadius;           // 08. Name src: OR PDB
        UInt16 sGenerateNearRadius;     // 0A. Name src: OR PDB
        float fMinimumZ;                // 0C. Name src: OR PDB
        float fMaximumZ;                // 10. Name src: OR PDB
        float fSinkBase;                // 14. Name src: OR PDB
        float fSinkVariance;            // 18. Name src: OR PDB
        float fScaleVariance;           // 1C. Name src: OR PDB
        SInt16 sXAngleVariance;         // 20. Name src: OR PDB
        SInt16 sYAngleVariance;         // 22. Name src: OR PDB
        SInt16 sZAngleVariance;         // 24. Name src: OR PDB
        unsigned long dVertexColor;     // 28. Name src: OR PDB
    };

protected:
    REGION_OBJECT_DATA Data;        // 08. Name src: OR PDB
    TESRegionObjectList* pChildren;    // 34. Name src: OR PDB
    TESRegionObject* pParent;          // 38 initialised by the CS ctor 0x4C4010 (game never constructs one). Name src: OR PDB

public:
    // Enum src: OR PDB.
    // Type location src: OR PDB.
    enum REGION_OBJECT_VALID
    {
        ROV_VALID = 0,
        ROV_INVALID_GENERAL = 1,
        ROV_INVALID_DELETED = 2,
        ROV_INVALID_NOT_ICON = 3,
        ROV_INVALID_ICON_LENGTH = 4,
        ROV_INVALID_NOT_OBJECT = 5,
        ROV_INVALID_NOT_MODEL = 6,
        ROV_INVALID_MODEL_LENGTH = 7,
    };
    // Enum src: OR PDB.
    // Type location src: OR PDB.
    enum REGION_OBJECT_WATER_STATE
    {
        ROWS_ABOVE_ONLY_ATLEAST = 0,
        ROWS_ABOVE_ONLY_ATMOST = 1,
        ROWS_BELOW_ONLY_ATLEAST = 2,
        ROWS_BELOW_ONLY_ATMOST = 3,
        ROWS_BOTH_ATLEAST = 4,
        ROWS_BOTH_ATMOST = 5,
        ROWS_BOTH_ATMOST_ABOVE = 6,
        ROWS_BOTH_ATMOST_BELOW = 7,
        ROWS_COUNT = 8,
    };
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004A6810 XB1.2.1 ? PC1.2 0x004A6650 PC1.1 0x0049F150 PC1.0 0x0049F270 XB1.0 ?.
    static float ConvertNormalToAngle(NiPoint3 aNormal);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    TESRegionObjectList* GetChildren() const;
};

#include "TESShared/RegionSystem/TESRegionObjectList.h"

#endif
