// File src: OR PDB (W:/Altar/Oblivion/Sources/Oblivion/Magic/LightEffect.h).
#ifndef OBLIVION_LIGHTEFFECT_H
#define OBLIVION_LIGHTEFFECT_H

#include "Gamebryo2.0/CORELIBS/NiMain/NiPointLight.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSmartPointer.h"
#include "Oblivion/Magic/ActiveEffect.h"
#include "Types.h"

// Type location src: OR PDB.
// CLASS LightEffect. Name src: EXE
class LightEffect : public ActiveEffect
{
    // GLOBAL PC1.2.1 0x00B3C0B4 XB1.2.1 0x82AF1694 PC1.2 0x00B3C0B4 PC1.1 0x00AFF424 PC1.0 0x00AE5AF4 XB1.0 ?. Name src: OR PDB
    static SInt32 iLightCount;
public:
    // The destructor is compiler-generated; see LightEffect.cpp.
    // Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x00694420 XB1.2.1 ? PC1.2 0x00694000 PC1.1 0x0067D400 PC1.0 0x0067D730 XB1.0 ?.
    LightEffect(MagicCaster* caster, MagicItem* item, EffectItem* effectItem);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00694A30 XB1.2.1 0x8244E640 PC1.2 0x00694610 PC1.1 0x0067D950 PC1.0 0x0067DC70 XB1.0 ?.
    static ActiveEffect* Instantiate(MagicCaster* apCaster, MagicItem* apSpell, EffectItem* apEffect);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00694540 XB1.2.1 0x8244DE58 PC1.2 0x00694120 PC1.1 0x0067D490 PC1.0 0x0067D7C0 XB1.0 ?.
    virtual ActiveEffect* Copy();
protected:
    // Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
    // FUNCTION PC1.2.1 0x006943E0 XB1.2.1 0x8244E000 PC1.2 0x00693FC0 PC1.1 0x0067D540 PC1.0 0x0067D870 XB1.0 ?.
    virtual void Update(float afSecondsElapsed);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00694AD0 XB1.2.1 0x8244DDE0 PC1.2 0x006946B0 PC1.1 0x0067D9E0 PC1.0 0x0067DD00 XB1.0 ?.
    virtual void FinishInitLoadGame(Actor* apActor);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00694AB0 XB1.2.1 0x8244E708 PC1.2 0x00694690 PC1.1 0x0067D9C0 PC1.0 0x0067DCE0 XB1.0 ?.
    virtual void Revert(Actor* apActor);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00694AF0 XB1.2.1 0x8244DFC0 PC1.2 0x006946D0 PC1.1 0x0067DA70 PC1.0 0x0067DD90 XB1.0 ?.
    virtual void Start();
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00694B10 XB1.2.1 0x8244E070 PC1.2 0x006946F0 PC1.1 0x0067DA90 PC1.0 0x0067DDB0 XB1.0 ?.
    virtual void Finish();
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x006945C0 XB1.2.1 0x8244DEF0 PC1.2 0x006941A0 PC1.1 0x0067D500 PC1.0 0x0067D830 XB1.0 ?.
    virtual void CopyData(ActiveEffect* apDestination);
    // Creates the point light of the effect and registers it with the target.
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 F0x0075FA90 XB1.2.1 ? PC1.2 F0x0089CD80 PC1.1 F0x00470EF0 PC1.0 F0x006FF250 XB1.0 ?.
    void AttachLight();
    // Removes the point light of the effect from the target.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x006948B0 XB1.2.1 0x8244E428 PC1.2 0x00694490 PC1.1 0x0067D7E0 PC1.0 0x0067DB00 XB1.0 ?.
    void DetachLight();

    // Updates the light of a target from its active light effects.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00694980 XB1.2.1 0x8244E530 PC1.2 0x00694560 PC1.1 0x0067D8B0 PC1.0 0x0067DBD0 XB1.0 ?.
    static void AttachBestLightEffect(MagicTarget* apTarget);

private:
    NiPointer<NiPointLight> spPointLight; // 38. Name src: OR PDB
protected:
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 F0x006938F0 XB1.2.1 ? PC1.2 F0x00693180 PC1.1 F0x0068B0A0 PC1.0 F0x0067CD70 XB1.0 ?.
    virtual bool CheckTarget(MagicTarget* apTarget);
};

#endif
