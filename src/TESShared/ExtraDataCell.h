// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/ExtraDataCell.h).

#ifndef TESSHARED_EXTRACELL3D_H
#define TESSHARED_EXTRACELL3D_H

#include "RHI/D3DXMath.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSmartPointer.h"
#include "TESShared/ExtraDataList.h"

class NiRenderedTexture;
class bhkWorld;
class NiNode;

// Extra data of type 0x03: the loaded scene graph root of a cell.
// Type location src: OR PDB.
// CLASS ExtraCell3D. Name src: EXE
class ExtraCell3D : public BSExtraData
{
public:
    // FUNCTION PC1.2.1 0x0041D7F0 XB1.2.1 ? PC1.2 0x0041D610 PC1.1 0x0041C400 PC1.0 0x0041C590 XB1.0 ?.
    ExtraCell3D();
    // FUNCTION PC1.2.1 0x0041D870 XB1.2.1 ? PC1.2 0x0041D690 PC1.1 0x0041C480 PC1.0 0x0041C610 XB1.0 ?.
    virtual ~ExtraCell3D();

    NiPointer<NiNode> spCellNode;     // 0C. Name src: OR PDB
};

#endif

#ifndef TESSHARED_EXTRACELLCANOPYSHADOWMASK_H
#define TESSHARED_EXTRACELLCANOPYSHADOWMASK_H

class NiRefObject;

// Type location src: OR PDB.
// CLASS ExtraCellCanopyShadowMask. Name src: EXE
class ExtraCellCanopyShadowMask : public BSExtraData
{
public:
    // Enum src: OR PDB.
    // Type location src: OR PDB.
    enum CELL_STATE
    {
        CS_NONE = 0,
        CS_PARTIAL = 1,
        CS_FULL = 2,
    };
    // FUNCTION PC1.2.1 0x0041DD30 XB1.2.1 0x82132120 PC1.2 0x0041DB50 PC1.1 0x0041C760 PC1.0 0x0041C8F0 XB1.0 ?.
    virtual ~ExtraCellCanopyShadowMask();
    // Args src: OR PDB.
    // FUNCTION PC1.2.1 0x0041DC80 XB1.2.1 ? PC1.2 0x0041DAA0 PC1.1 0x0041C6C0 PC1.0 0x0041C850 XB1.0 ?.
    ExtraCellCanopyShadowMask(ExtraCellCanopyShadowMask::CELL_STATE aeState, NiRenderedTexture* apTex);

    ExtraCellCanopyShadowMask::CELL_STATE eState;                       // 0C. Name src: OR PDB
    NiPointer<NiRenderedTexture> spMask;       // 10 shadow mask object. Name src: OR PDB
    _D3DLOCKED_RECT Rect;               // 14. Name src: OR PDB
};

#endif

#ifndef TESSHARED_EXTRACELLCLIMATE_H
#define TESSHARED_EXTRACELLCLIMATE_H

class TESClimate;
// Extra data of type 0x0C: the climate of a cell.
// Type location src: OR PDB.
// CLASS ExtraCellClimate. Name src: EXE
class ExtraCellClimate : public BSExtraData
{
public:
    // Args src: OR PDB.
    // FUNCTION PC1.2.1 F0x0042AE30 XB1.2.1 ? PC1.2 F0x0042AC40 PC1.1 F0x0041C120 PC1.0 F0x0041C2B0 XB1.0 ?.
    ExtraCellClimate(TESClimate* value);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0041D740 XB1.2.1 0x82131F60 PC1.2 0x0041D560 PC1.1 0x0041C270 PC1.0 0x0041C400 XB1.0 ?.
    virtual bool Compare(BSExtraData* other);

    TESClimate* pClimate; // 0C. Name src: OR PDB
};

#endif

#ifndef TESSHARED_EXTRACELLMUSICTYPE_H
#define TESSHARED_EXTRACELLMUSICTYPE_H

// Extra data of type 0x0B: the music type of a cell.
// Type location src: OR PDB.
// CLASS ExtraCellMusicType. Name src: EXE
class ExtraCellMusicType : public BSExtraData
{
public:
    // Args src: OR PDB.
    // FUNCTION PC1.2.1 F0x0042AE30 XB1.2.1 ? PC1.2 F0x0042AC40 PC1.1 F0x0041C120 PC1.0 F0x0041C2B0 XB1.0 ?.
    ExtraCellMusicType(CELL_MUSIC_TYPE aeType);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0041D6F0 XB1.2.1 0x82131E50 PC1.2 0x0041D510 PC1.1 0x0041C200 PC1.0 0x0041C390 XB1.0 ?.
    virtual bool Compare(BSExtraData* other);

    char cType;  // 0C. Name src: OR PDB
};

#endif

#ifndef TESSHARED_EXTRACELLWATERTYPE_H
#define TESSHARED_EXTRACELLWATERTYPE_H

class TESWaterForm;

// Extra data of type 0x05: the water type of a cell.
// Type location src: OR PDB.
// CLASS ExtraCellWaterType. Name src: EXE
class ExtraCellWaterType : public BSExtraData
{
public:
    // FUNCTION PC1.2.1 F0x0042AE30 XB1.2.1 ? PC1.2 F0x0042AC40 PC1.1 F0x0041C120 PC1.0 F0x0041C2B0 XB1.0 ?.
    ExtraCellWaterType();
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0041D790 XB1.2.1 0x82132010 PC1.2 0x0041D5B0 PC1.1 0x0041C2E0 PC1.0 0x0041C470 XB1.0 ?.
    virtual bool Compare(BSExtraData* other);

    TESWaterForm* pWater;    // 0C. Name src: OR PDB
};

#endif

#ifndef TESSHARED_EXTRADETACHTIME_H
#define TESSHARED_EXTRADETACHTIME_H

// Extra data of type 0x10: the time a reference was detached.
// Type location src: OR PDB.
// CLASS ExtraDetachTime. Name src: EXE
class ExtraDetachTime : public BSExtraData
{
public:
    // FUNCTION PC1.2.1 F0x0042AE30 XB1.2.1 ? PC1.2 F0x0042AC40 PC1.1 F0x0041C120 PC1.0 F0x0041C2B0 XB1.0 ?.
    ExtraDetachTime();

    UInt32 iTime;        // 0C. Name src: OR PDB
};

#endif

#ifndef TESSHARED_EXTRAHAVOK_H
#define TESSHARED_EXTRAHAVOK_H

#include "Gamebryo2.0/CORELIBS/NiMain/NiRefObject.h"
#include "Types.h"

class CellMopp;
// Type location src: OR PDB.
// CLASS ExtraHavok. Name src: EXE
class ExtraHavok : public BSExtraData
{
public:
    // Args src: OR PDB.
    // FUNCTION PC1.2.1 0x0041DAC0 XB1.2.1 0x82131D38 PC1.2 0x0041D8E0 PC1.1 0x0041C520 PC1.0 0x0041C6B0 XB1.0 ?.
    ExtraHavok(bhkWorld* apWorld);
    // FUNCTION PC1.2.1 0x0041DB90 XB1.2.1 ? PC1.2 0x0041D9B0 PC1.1 0x0041C5E0 PC1.0 0x0041C770 XB1.0 ?.
    virtual ~ExtraHavok();

    NiPointer<bhkWorld> spWorld;   // 0C bhkWorld (OBSE). Name src: OR PDB
    NiPointer<CellMopp> spCellMopp;   // 10. Name src: OR PDB
};

#endif

#ifndef TESSHARED_EXTRANORTHROTATION_H
#define TESSHARED_EXTRANORTHROTATION_H

// Extra data of type 0x4C: the rotation of north on an interior cell's map.
// Type location src: OR PDB.
// CLASS ExtraNorthRotation. Name src: EXE
class ExtraNorthRotation : public BSExtraData
{
public:
    // FUNCTION PC1.2.1 F0x0042AE30 XB1.2.1 ? PC1.2 F0x0042AC40 PC1.1 F0x0041C120 PC1.0 F0x0041C2B0 XB1.0 ?.
    ExtraNorthRotation();

    float fNorthRot;     // 0C. Name src: OR PDB
};

#endif

#ifndef TESSHARED_EXTRAPROCESSMIDDLELOW_H
#define TESSHARED_EXTRAPROCESSMIDDLELOW_H

// Extra data of type 0x0D: middle-low process data.
// Type location src: OR PDB.
// CLASS ExtraProcessMiddleLow. Name src: EXE
class ExtraProcessMiddleLow : public BSExtraData
{
public:
    // FUNCTION PC1.2.1 F0x0042AE30 XB1.2.1 ? PC1.2 F0x0042AC40 PC1.1 F0x0041C120 PC1.0 F0x0041C2B0 XB1.0 ?.
    ExtraProcessMiddleLow();

    UInt32 iRefCount;               // 0C. Name src: OR PDB
};

#endif

#ifndef TESSHARED_EXTRASEENDATA_H
#define TESSHARED_EXTRASEENDATA_H

class SeenData;

// Extra data of type 0x09: the local map fog of war of a cell.
// Type location src: OR PDB.
// CLASS ExtraSeenData. Name src: EXE
class ExtraSeenData : public BSExtraData
{
public:
    // FUNCTION PC1.2.1 0x0041D9E0 XB1.2.1 ? PC1.2 0x0041D800 PC1.1 0x0041C350 PC1.0 0x0041C4E0 XB1.0 ?.
    ExtraSeenData();
    // FUNCTION PC1.2.1 0x0041DA00 XB1.2.1 ? PC1.2 0x0041D820 PC1.1 0x0041C370 PC1.0 0x0041C500 XB1.0 ?.
    virtual ~ExtraSeenData();

    SeenData* pSeenData;     // 0C. Name src: OR PDB
};

#endif

#ifndef TESSHARED_EXTRAWATERHEIGHT_H
#define TESSHARED_EXTRAWATERHEIGHT_H

// Extra data of type 0x04: the water height of a cell.
// Type location src: OR PDB.
// CLASS ExtraWaterHeight. Name src: EXE
class ExtraWaterHeight : public BSExtraData
{
public:
    // Args src: OR PDB.
    // FUNCTION PC1.2.1 F0x0042AE30 XB1.2.1 ? PC1.2 F0x0042AC40 PC1.1 F0x0041C120 PC1.0 F0x0041C2B0 XB1.0 ?.
    ExtraWaterHeight(float height);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0041D690 XB1.2.1 0x82131C88 PC1.2 0x0041D4B0 PC1.1 0x0041C160 PC1.0 0x0041C2F0 XB1.0 ?.
    virtual bool Compare(BSExtraData* other);

    float fWaterHeight;       // 0C. Name src: OR PDB
};

// CLASS ExtraRegionList. Name src: EXE
class TESRegionList;

// Type location src: OR PDB.
class ExtraRegionList : public BSExtraData
{
public:
    // Args src: OR PDB.
    // FUNCTION PC1.2.1 F0x0042AE30 XB1.2.1 ? PC1.2 F0x0042AC40 PC1.1 F0x0041C120 PC1.0 F0x0041C2B0 XB1.0 ?.
    ExtraRegionList(TESRegionList* apList);

    TESRegionList* pList;      // 0C. Name src: OR PDB
};

#endif
