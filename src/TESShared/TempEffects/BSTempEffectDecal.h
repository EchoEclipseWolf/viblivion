// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/TempEffects/BSTempEffectDecal.h).
#ifndef TESSHARED_BSTEMPEFFECTDECAL_H
#define TESSHARED_BSTEMPEFFECTDECAL_H

#include "BSShader/BSShaderProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSourceTexture.h"
#include "TESShared/TempEffects/BSTempEffect.h"

// Type location src: OR PDB.
// CLASS BSTempEffectDecal. Name src: EXE
class BSTempEffectDecal : public BSTempEffect
{
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x006F7070 XB1.2.1 ? PC1.2 F0x009567E0 PC1.1 F0x008868F0 PC1.0 F0x00818730 XB1.0 ?.
    virtual TEMP_EFFECT_TYPE GetType() { return TEMP_EFFECT_DECAL; }
    // FUNCTION PC1.2.1 0x0056BDE0 XB1.2.1 ? PC1.2 0x0056BD00 PC1.1 0x0055F470 PC1.0 0x0055FA60 XB1.0 ?.
    BSTempEffectDecal();
    // Projects the decal onto an object from a hit position and normal, rotated about the normal.
    // FUNCTION PC1.2.1 0x0056BE50 XB1.2.1 0x822C5B30 PC1.2 0x0056BD70 PC1.1 0x0055F4C0 PC1.0 0x0055FAB0 XB1.0 ?.
    BSTempEffectDecal(TESObjectCELL* apCell, float afLifetime, DECAL_DATA* apData, NiTriBasedGeom* apObject, NiPoint3 akPos,
        NiPoint3 akNormal, float afUnused, float afRotation);
    // FUNCTION PC1.2.1 0x0056CAA0 XB1.2.1 ? PC1.2 0x0056C9C0 PC1.1 0x005600D0 PC1.0 0x005606C0 XB1.0 ?.
    virtual ~BSTempEffectDecal();
    // FUNCTION PC1.2.1 0x0056CB50 XB1.2.1 0x822C5A50 PC1.2 0x0056CA70 PC1.1 0x00560180 PC1.0 0x00560770 XB1.0 ?.
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x0056BE40 XB1.2.1 0x822C6750 PC1.2 0x0056BD60 PC1.1 0x0055F490 PC1.0 0x0055FA80 XB1.0 ?.
    NiDeclareRTTI;
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0056BE10 XB1.2.1 0x822C5D18 PC1.2 0x0056BD30 PC1.1 0x0055F4A0 PC1.0 0x0055FA90 XB1.0 ?.
    virtual bool Update(float time);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0056C180 XB1.2.1 0x822C5D50 PC1.2 0x0056C0A0 PC1.1 0x0055F710 PC1.0 0x0055FD00 XB1.0 ?.
    virtual bool CheckShouldSave();
#if OBLIVION_VERSION < OBLIVION_1_2_0214
    virtual UInt16 GetSaveSize();
#else
    virtual UInt32 GetSaveSize();
#endif
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0056C1D0 XB1.2.1 0x822C5EC8 PC1.2 0x0056C0F0 PC1.1 0x0055F820 PC1.0 0x0055FE10 XB1.0 ?.
    virtual void SaveGame();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0056C4C0 XB1.2.1 0x822C61C0 PC1.2 0x0056C3E0 PC1.1 0x0055FB10 PC1.0 0x00560100 XB1.0 ?.
    virtual bool LoadGame();

protected:
    DECAL_DATA* pDecalData; // 18. Name src: OR PDB
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    DECAL_DATA* GetDecalData() { return pDecalData; }
};

#endif
