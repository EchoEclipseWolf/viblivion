// File src: OR PDB (W:/Altar/Oblivion/Sources/Oblivion/Magic/AbsorbEffect.h).
#ifndef OBLIVION_ABSORBEFFECT_H
#define OBLIVION_ABSORBEFFECT_H

#include "BSShader/BoltShaderProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAVObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSmartPointer.h"
#include "Oblivion/Magic/ActiveEffect.h"
#include "Oblivion/Magic/ValueModifierEffect.h"
#include "Types.h"

class NiAVObject;
class NiNode;
// Type location src: OR PDB.
// CLASS AbsorbEffect. Name src: EXE
class AbsorbEffect : public ValueModifierEffect
{
public:
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0068D700 XB1.2.1 0x824451A0 PC1.2 0x0068D0F0 PC1.1 0x00676980 PC1.0 0x00676CA0 XB1.0 ?.
    virtual void FinishInitLoadGame(Actor* apActor);
protected:
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0068D720 XB1.2.1 0x82444658 PC1.2 0x0068D110 PC1.1 0x006769A0 PC1.0 0x00676CC0 XB1.0 ?.
    virtual void CopyData(ActiveEffect* apDestination);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0068D740 XB1.2.1 0x82444840 PC1.2 0x0068D130 PC1.1 0x006769C0 PC1.0 0x00676CE0 XB1.0 ?.
    virtual void Start();
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0068D2A0 XB1.2.1 0x82444B90 PC1.2 0x0068CC90 PC1.1 0x00676470 PC1.0 0x00676790 XB1.0 ?.
    virtual void Finish();
    // Name src: Gamebryo 1.2.2.6. Args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0068D0B0 XB1.2.1 0x824448D8 PC1.2 0x0068CAA0 PC1.1 0x00676A20 PC1.0 0x00676D40 XB1.0 ?.
    virtual void Update(float afSecondsElapsed);
public:
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x0068CC50 XB1.2.1 0x82445050 PC1.2 0x0068C640 PC1.1 0x00676890 PC1.0 0x00676BB0 XB1.0 ?.
    void Update3D(float afSecondsElapsed);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0068D380 XB1.2.1 0x82444C70 PC1.2 0x0068CD70 PC1.1 0x00676540 PC1.0 0x00676860 XB1.0 ?.
    void Start3D();
    // FUNCTION PC1.2.1 0x0068CEA0 XB1.2.1 0x824446B8 PC1.2 0x0068C890 PC1.1 0x00676280 PC1.0 0x006765A0 XB1.0 ?.
    virtual ~AbsorbEffect();
    // Args src: OR PDB.
    // FUNCTION PC1.2.1 0x0068CD90 XB1.2.1 0x824445B0 PC1.2 0x0068C780 PC1.1 0x00676180 PC1.0 0x006764A0 XB1.0 ?.
    AbsorbEffect(MagicCaster* caster, MagicItem* item, EffectItem* effectItem);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0068D030 XB1.2.1 0x824447B0 PC1.2 0x0068CA20 PC1.1 0x00676400 PC1.0 0x00676720 XB1.0 ?.
    virtual ActiveEffect* Copy();

private:
    NiPointer<NiNode> spBoltNode;    // 3C. Name src: OR PDB
    NiPointer<NiAVObject> spSource;      // 40. Name src: OR PDB
    NiPointer<NiAVObject> spTarget;      // 44. Name src: OR PDB
    NiPointer<class BoltShaderProperty> spBoltProperty; // 48. Name src: OR PDB
public:
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 F0x00691A50 XB1.2.1 ? PC1.2 F0x006929B0 PC1.1 F0x0068C050 PC1.0 F0x0067B230 XB1.0 ?.
    virtual bool CheckDeletedCaster(MagicCaster* apCaster);
};

#endif
