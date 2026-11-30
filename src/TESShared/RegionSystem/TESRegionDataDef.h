// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/Region System/TESRegionDataDef.h).
// Def header holds an enum.
#ifndef TESSHARED_TESREGIONDATADEF_H
#define TESSHARED_TESREGIONDATADEF_H

// Enum src: OR PDB.
// Type location src: inferred.
enum REGION_DATA_ID
{
    REGION_DATA_NONE = 0,
    REGION_DATA_GENERAL_ID = 1,
    REGION_DATA_OBJECTS_ID = 2,
    REGION_DATA_WEATHER_ID = 3,
    REGION_DATA_MAP_ID = 4,
    REGION_DATA_LANDSCAPE_ID = 5,
    REGION_DATA_GRASS_ID = 6,
    REGION_DATA_SOUND_ID = 7,
    REGION_DATA_COUNT = 8,
};

// Enum src: OR PDB
// Type location src: inferred.
enum REGION_OBJECT_ID
{
    REGION_OBJECT_OBJECT_ID = 0,
    REGION_OBJECT_GRASS_ID = 1,
    REGION_OBJECT_COUNT = 2,
};

class TESForm;

// Base of the objects placed by region generation.
// Type location src: inferred.
// CLASS TESRegionObjectBase. Name src: OR PDB
class TESRegionObjectBase
{
public:
    virtual REGION_OBJECT_ID GetID() const = 0;                               // 00
    virtual TESForm* GetObject() const = 0;                                    // 01
};

#endif
