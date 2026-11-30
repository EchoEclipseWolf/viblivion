// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/TESLandTexture.h).
#ifndef TESSHARED_TESLANDTEXTURE_H
#define TESSHARED_TESLANDTEXTURE_H

#include "Gamebryo2.0/CORELIBS/NiMain/NiSmartPointer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSourceTexture.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTMap.h"
#include "TESShared/BSSimpleList.h"
#include "TESShared/TESForm.h"
#include "TESShared/TESTexture.h"
#include "BSHavok/bhkCharacterListener.h"
class NiSourceTexture;

class NiTexture;
class TESGrass;

// Physics settings (HNAM).
// Type location src: FNV PDB.
// CLASS TEXTURE_HAVOK_DATA. Name src: OR PDB
struct TEXTURE_HAVOK_DATA
{
    UInt8 cMaterialType;         // 00. Name src: OR PDB
    UInt8 cFriction;             // 01. Name src: OR PDB
    UInt8 cRestitution;          // 02. Name src: OR PDB
};

// Landscape texture (LTEX).
// Type location src: OR PDB.
// CLASS TESLandTexture. Name src: EXE
class TESLandTexture : public TESForm, public TESTexture
{
#if OBLIVION_VERSION >= OBLIVION_1_2_0214 // 1.2 addition
    // GLOBAL PC1.2.1 0x00B09414 XB1.2.1 0x82A71174 PC1.2 0x00B09414 PC1.1 - PC1.0 - XB1.0 ?. Name src: OR PDB
    static NiTMap<NiSourceTexture*, unsigned int> LandTextureUseMap;
#endif
public:
    // FUNCTION PC1.2.1 0x004C93D0 XB1.2.1 0x821FF690 PC1.2 0x004C93D0 PC1.1 0x004C0430 PC1.0 0x004C0310 XB1.0 ?.
    TESLandTexture();
    // FUNCTION PC1.2.1 0x004C9490 XB1.2.1 ? PC1.2 0x004C9490 PC1.1 0x004C04E0 PC1.0 0x004C03C0 XB1.0 ?.
    virtual ~TESLandTexture();
#if OBLIVION_VERSION < OBLIVION_1_2_0214
    // Name src: OR PDB. Args src: inferred.
    // FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x004C05D0 PC1.0 0x004C04B0 XB1.0 ?.
    void QueueTexture(class BSFileLoader* apLoader);
#else
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004C9530 XB1.2.1 0x821FFE50 PC1.2 0x004C9530 PC1.1 - PC1.0 - XB1.0 ?.
    void QueueTexture();
#endif
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004C95B0 XB1.2.1 0x821FFEC0 PC1.2 0x004C95B0 PC1.1 0x004C0280 PC1.0 0x004C0160 XB1.0 ?.
    bool AddToTesTextures();
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004C9230 XB1.2.1 0x82200050 PC1.2 0x004C9230 PC1.1 0x004C03F0 PC1.0 0x004C02D0 XB1.0 ?.
    bool RemoveFromTesTextures();
    // Releases the textures of every land texture; true when one was released.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004C9300 XB1.2.1 0x82200120 PC1.2 0x004C9300 PC1.1 - PC1.0 - XB1.0 ?.
    static bool AttemptFreeAllLandTextures();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004C8D80 XB1.2.1 0x821FF7D0 PC1.2 0x004C8D80 PC1.1 0x004BFE60 PC1.0 0x004BFD40 XB1.0 ?.
    virtual void InitializeData();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004C8DD0 XB1.2.1 0x821FF830 PC1.2 0x004C8DD0 PC1.1 0x004BFEB0 PC1.0 0x004BFD90 XB1.0 ?.
    virtual void ClearData();
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004C91C0 XB1.2.1 0x821FFD68 PC1.2 0x004C91C0 PC1.1 0x004C0210 PC1.0 0x004C00F0 XB1.0 ?.
    virtual void Save();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004C8E30 XB1.2.1 0x821FF880 PC1.2 0x004C8E30 PC1.1 0x004BFEF0 PC1.0 0x004BFDD0 XB1.0 ?.
    virtual void Copy(TESForm* apCopy);
    // Name src: EXE. Args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004C90A0 XB1.2.1 0x821FFBB8 PC1.2 0x004C90A0 PC1.1 0x004C00F0 PC1.0 0x004BFFD0 XB1.0 ?.
    virtual bool Load(TESFile* file);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004C8FB0 XB1.2.1 0x821FFA58 PC1.2 0x004C8FB0 PC1.1 0x004C0000 PC1.0 0x004BFEE0 XB1.0 ?.
    virtual void InitItem();                             // 1B
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004C8EF0 XB1.2.1 0x821FF948 PC1.2 0x004C8EF0 PC1.1 0x004BFF70 PC1.0 0x004BFE50 XB1.0 ?.
    virtual bool Compare(TESForm* form);                    // 2E

    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004C1670 XB1.2.1 ? PC1.2 0x004C1680 PC1.1 0x004B7610 PC1.0 0x004B7760 XB1.0 ?.
    NiPointer<NiSourceTexture> GetImage();
    // Havok material type. Name src: inferred
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004C8D10 XB1.2.1 ? PC1.2 0x004C8D10 PC1.1 0x004BFE40 PC1.0 0x004BFD20 XB1.0 ?.
    MATERIAL_TYPE GetHavokMaterialType();

private:
    NiPointer<NiSourceTexture> spImage; // 24. Name src: OR PDB
    TEXTURE_HAVOK_DATA HavokData;                // 28 HNAM. Name src: OR PDB
    UInt8 cSpecularExponent;         // 2B SNAM. Name src: OR PDB
    BSSimpleList<TESGrass*> TextureGrassList; // 2C GNAM. Name src: OR PDB

public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x004C8D00 XB1.2.1 ? PC1.2 F0x006D06F0 PC1.1 F0x00405380 PC1.0 F0x004055E0 XB1.0 ?.
    BSSimpleList<TESGrass*>* GetGrassList();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004C8D20 XB1.2.1 ? PC1.2 0x004C8D20 PC1.1 0x004BFE50 PC1.0 0x004BFD30 XB1.0 ?.
    UInt8 GetSpecularExponent();
};

#endif
