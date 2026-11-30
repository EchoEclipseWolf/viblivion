// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/Region System/TESRegionDataLandscape.h).
#ifndef TESSHARED_TESREGIONDATALANDSCAPE_H
#define TESSHARED_TESREGIONDATALANDSCAPE_H

#include "Gamebryo2.0/CORELIBS/NiMain/NiRefObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSmartPointer.h"
#include "TESShared/BSSimpleList.h"
#include "TESShared/BSString.h"
#include "TESShared/RegionSystem/TESRegionData.h"
#include "TESShared/TESForm.h"
#include "TESShared/TESTexture.h"

class NiTexturingProperty;
class TESFile;

class TESTexture;

template <class T> class BSStringT;

// Type location src: OR PDB.
// CLASS TESRegionDataLandscape. Name src: EXE
class TESRegionDataLandscape : public TESRegionData
{
public:
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 F0x004A5000 XB1.2.1 ? PC1.2 F0x004A55A0 PC1.1 F0x0049C540 PC1.0 F0x0049DB70 XB1.0 ?.
    virtual TESRegionData* Blend(const TESRegionData* apRegionData) const;
    // FUNCTION PC1.2.1 0x004A3CD0 XB1.2.1 ? PC1.2 0x004A3B00 PC1.1 0x0049CAD0 PC1.0 0x0049CBC0 XB1.0 ?.
    TESRegionDataLandscape();
    // FUNCTION PC1.2.1 0x004A3D80 XB1.2.1 ? PC1.2 0x004A3BB0 PC1.1 0x0049CB70 PC1.0 0x0049CC60 XB1.0 ?.
    TESRegionDataLandscape(const TESRegionData& aData);
    // FUNCTION PC1.2.1 0x004A3BF0 XB1.2.1 0x821D2860 PC1.2 0x004A3A20 PC1.1 0x0049C860 PC1.0 0x0049C950 XB1.0 ?.
    virtual ~TESRegionDataLandscape();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004A3B90 XB1.2.1 0x821D28E0 PC1.2 0x004A39C0 PC1.1 0x0049C800 PC1.0 0x0049C8F0 XB1.0 ?.
    virtual void Save();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x00924E30 XB1.2.1 ? PC1.2 F0x006C07F0 PC1.1 F0x00686C40 PC1.0 F0x007A3C10 XB1.0 ?.
    virtual REGION_DATA_ID GetID() const;                                     // 03
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004A3EE0 XB1.2.1 0x821D2A90 PC1.2 0x004A3D10 PC1.1 0x0049CCB0 PC1.0 0x0049CDA0 XB1.0 ?.
    virtual TESRegionData* Copy() const;                                      // 04
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004A3F50 XB1.2.1 0x821D2B60 PC1.2 0x004A3D80 PC1.1 0x0049CD10 PC1.0 0x0049CE00 XB1.0 ?.
    virtual void BlendInto(const TESRegionData* apRegionData, UInt32 aiTotalBlending);           // 06
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004A41A0 XB1.2.1 0x821D2DC0 PC1.2 0x004A3FD0 PC1.1 0x0049C8D0 PC1.0 0x0049C9C0 XB1.0 ?.
    virtual bool Validate() const;                                              // 07
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004A3BB0 XB1.2.1 0x821D2920 PC1.2 0x004A39E0 PC1.1 0x0049C820 PC1.0 0x0049C910 XB1.0 ?.
    virtual bool LoadRegionDataLandscape(TESFile* file);                // 08
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004A3E20 XB1.2.1 0x821D2990 PC1.2 0x004A3C50 PC1.1 0x0049CC00 PC1.0 0x0049CCF0 XB1.0 ?.
    virtual void GetCanopyShadowTexture(BSStringT<char>& out) const;                // 09
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004A3E60 XB1.2.1 0x821D29D0 PC1.2 0x004A3C90 PC1.1 0x0049CC40 PC1.0 0x0049CD30 XB1.0 ?.
    virtual bool SetCanopyShadowTexture(const BSStringT<char>& aCanopyShadowTexture);               // 0A

    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004A3C60 XB1.2.1 ? PC1.2 0x004A3A90 PC1.1 0x0049CA70 PC1.0 0x0049CB60 XB1.0 ?.
    static void ClearDefaultTextureProps();

protected:
    // GLOBAL PC1.2.1 0x00B35414 XB1.2.1 ? PC1.2 0x00B35414 PC1.1 0x00AF11A4 PC1.0 0x00AD9C50 XB1.0 ?. Name src: OR PDB
    static NiPointer<NiTexturingProperty> spDefaultEmptyMaskTextureProp;
    // GLOBAL PC1.2.1 0x00B35418 XB1.2.1 ? PC1.2 0x00B35418 PC1.1 0x00AF1174 PC1.0 0x00AD9C4C XB1.0 ?. Name src: OR PDB
    static NiPointer<NiTexturingProperty> spDefaultFullMaskTextureProp;

    TESTexture* pCanopyShadowTexture;                                                 // 08. Name src: OR PDB
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004A41E0 XB1.2.1 0x821D2E18 PC1.2 0x004A4010 PC1.1 0x0049C900 PC1.0 0x0049C9F0 XB1.0 ?.
    static NiTexturingProperty* GetDefaultFullMaskTextureProp();
};

#endif
