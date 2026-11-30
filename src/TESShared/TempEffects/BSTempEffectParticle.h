// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/TempEffects/BSTempEffectParticle.h).
#ifndef TESSHARED_BSTEMPEFFECTPARTICLE_H
#define TESSHARED_BSTEMPEFFECTPARTICLE_H

#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint3.h"
#include "TESShared/TempEffects/BSTempEffect.h"
#include "TESShared/TempEffects/BSTempEffectParticle.h"

class NiAVObject;
class TESObjectCELL;
class NiNode;

// Type location src: OR PDB.
// CLASS BSTempEffectParticle. Name src: EXE
class BSTempEffectParticle : public BSTempEffect
{
public:
    // FUNCTION PC1.2.1 0x00570700 XB1.2.1 ? PC1.2 0x00570620 PC1.1 0x00563AB0 PC1.0 0x00563C50 XB1.0 ?.
    BSTempEffectParticle();
protected:
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005708F0 XB1.2.1 0x822CA428 PC1.2 0x00570810 PC1.1 0x00563B40 PC1.0 0x00563CE0 XB1.0 ?.
    void ResetGravityRecursive(NiAVObject* apObject, NiTArray<NiAVObject*>& arObjects, UInt32& arCount);
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x00570A30 XB1.2.1 0x822CA5D0 PC1.2 0x00570950 PC1.1 0x00563C80 PC1.0 0x00563E20 XB1.0 ?.
    void ResetGravity(NiAVObject* apRoot);
public:
    // Args src: OR PDB.
    // FUNCTION PC1.2.1 0x005713F0 XB1.2.1 0x822CA6A8 PC1.2 0x00571310 PC1.1 0x00564770 PC1.0 0x00564910 XB1.0 ?.
    BSTempEffectParticle(TESObjectCELL* apCell, float afLifetime, NiNode* apParent, const char* apFileName,
        NiPoint3 aDirection, NiPoint3 aPosition, float afScale, bool abShared);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00570B40 XB1.2.1 0x822CA988 PC1.2 0x00570A60 PC1.1 0x00563E60 PC1.0 0x00564000 XB1.0 ?.
    float GetControllerLifetime(NiAVObject* apAVObject);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00570C00 XB1.2.1 0x822CAA68 PC1.2 0x00570B20 PC1.1 0x00563F30 PC1.0 0x005640D0 XB1.0 ?.
    void PlaySequence(const char* apcSequenceName);
    // FUNCTION PC1.2.1 0x005707A0 XB1.2.1 0x822CA898 PC1.2 0x005706C0 PC1.1 0x00563D70 PC1.0 0x00563F10 XB1.0 ?.
    virtual ~BSTempEffectParticle();
    // FUNCTION PC1.2.1 0x005708D0 XB1.2.1 0x822CA3C8 PC1.2 0x005707F0 PC1.1 0x00564750 PC1.0 0x005648F0 XB1.0 ?.
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x00570790 XB1.2.1 0x822CB228 PC1.2 0x005706B0 PC1.1 0x00563B30 PC1.0 0x00563CD0 XB1.0 ?.
    NiDeclareRTTI;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x008CF6B0 XB1.2.1 ? PC1.2 F0x008D4DD0 PC1.1 F0x00759B60 PC1.0 F0x00800FA0 XB1.0 ?.
    virtual TEMP_EFFECT_TYPE GetType() { return TEMP_EFFECT_PARTICLE; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005708B0 XB1.2.1 0x822CAB18 PC1.2 0x005707D0 PC1.1 0x00563FC0 PC1.0 0x00564160 XB1.0 ?.
    virtual bool CheckShouldSave();
#if OBLIVION_VERSION < OBLIVION_1_2_0214
    virtual UInt16 GetSaveSize();
#else
    virtual UInt32 GetSaveSize();
#endif
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00570DA0 XB1.2.1 0x822CAC20 PC1.2 0x00570CC0 PC1.1 0x005640D0 PC1.0 0x00564270 XB1.0 ?.
    virtual void SaveGame();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00570FF0 XB1.2.1 0x822CAE58 PC1.2 0x00570F10 PC1.1 0x00564320 PC1.0 0x005644C0 XB1.0 ?.
    virtual bool LoadGame();

protected:
    NiPointer<NiAVObject> spParticleObject; // 18. Name src: OR PDB
    const char* pFilename;               // 1C. Name src: OR PDB
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiAVObject* GetParticleObject() { return spParticleObject; }
};

#endif
