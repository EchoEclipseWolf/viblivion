// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/Region System/TESRegionDataMap.h).
#ifndef TESSHARED_TESREGIONDATAMAP_H
#define TESSHARED_TESREGIONDATAMAP_H

#include "TESShared/BSSimpleList.h"
#include "TESShared/BSString.h"
#include "TESShared/RegionSystem/TESRegionData.h"
#include "TESShared/TESForm.h"
#include "TESShared/TESTexture.h"

class TESFile;

class name;

// Type location src: OR PDB.
// CLASS TESRegionDataMap. Name src: EXE
class TESRegionDataMap : public TESRegionData
{
public:
    // FUNCTION PC1.2.1 0x004A4A80 XB1.2.1 ? PC1.2 0x004A48B0 PC1.1 0x0049D600 PC1.0 0x0049D6F0 XB1.0 ?.
    TESRegionDataMap();
    // Copies the header and map name of another entry.
    // FUNCTION PC1.2.1 0x004A4EA0 XB1.2.1 0x825EE7F0 PC1.2 0x004A4CD0 PC1.1 0x0049D660 PC1.0 0x0049D750 XB1.0 ?.
    TESRegionDataMap(const TESRegionData& aData);
    // FUNCTION PC1.2.1 0x004A4AF0 XB1.2.1 ? PC1.2 0x004A4920 PC1.1 0x0049D720 PC1.0 0x0049D810 XB1.0 ?.
    virtual ~TESRegionDataMap();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x0073DAA0 XB1.2.1 ? PC1.2 F0x00909940 PC1.1 F0x00418600 PC1.0 F0x008A6780 XB1.0 ?.
    virtual REGION_DATA_ID GetID() const;                                     // 03
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004A4F70 XB1.2.1 0x821D3B18 PC1.2 0x004A4DA0 PC1.1 0x0049D7B0 PC1.0 0x0049D8A0 XB1.0 ?.
    virtual TESRegionData* Copy() const;                                      // 04
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 F0x004A5000 XB1.2.1 ? PC1.2 F0x004A55A0 PC1.1 F0x0049C540 PC1.0 F0x0049DB70 XB1.0 ?.
    virtual TESRegionData* Blend(const TESRegionData* apRegionData) const;                 // 05
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004A4BF0 XB1.2.1 0x821D3BE8 PC1.2 0x004A4A20 PC1.1 0x0049D810 PC1.0 0x0049D900 XB1.0 ?.
    virtual void BlendInto(const TESRegionData* apRegionData, UInt32 aiTotalBlending);           // 06
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x00977C50 XB1.2.1 ? PC1.2 F0x004B20C0 PC1.1 F0x004A0610 PC1.0 F0x00775F20 XB1.0 ?.
    virtual bool Validate() const;                                              // 07
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004A49F0 XB1.2.1 0x821D39C0 PC1.2 0x004A4820 PC1.1 0x0049D530 PC1.0 0x0049D620 XB1.0 ?.
    virtual bool LoadRegionDataMap(TESFile* file);                      // 08
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004A4BC0 XB1.2.1 0x821D3A50 PC1.2 0x004A49F0 PC1.1 0x0049D780 PC1.0 0x0049D870 XB1.0 ?.
    virtual BSStringT<char> GetMapName() const;                                     // 09
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004A4A60 XB1.2.1 0x821D3A98 PC1.2 0x004A4890 PC1.1 0x0049D590 PC1.0 0x0049D680 XB1.0 ?.
    virtual void GetMapName(BSStringT<char>& aMapName) const;                      // 0A
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004A4E50 XB1.2.1 0x821D3AB0 PC1.2 0x004A4C80 PC1.1 0x0049D5B0 PC1.0 0x0049D6A0 XB1.0 ?.
    virtual bool SetMapName(const BSStringT<char>& apMapName);                           // 0B
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004A4B60 XB1.2.1 0x821D3920 PC1.2 0x004A4990 PC1.1 0x0049D4E0 PC1.0 0x0049D5D0 XB1.0 ?.
    virtual void Save();                                                // 01

protected:
    BSStringT<char> MapName;                                                    // 08. Name src: OR PDB
};

#endif
