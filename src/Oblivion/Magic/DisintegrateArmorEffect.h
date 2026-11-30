// File src: OR PDB (W:/Altar/Oblivion/Sources/Oblivion/Magic/DisintegrateArmorEffect.h).
#ifndef OBLIVION_DISINTEGRATEARMOREFFECT_H
#define OBLIVION_DISINTEGRATEARMOREFFECT_H

#include "Oblivion/Magic/ActiveEffect.h"
#include "Types.h"

class ItemChange;

// Type location src: OR PDB.
// CLASS DisintegrateArmorEffect. Name src: EXE
class DisintegrateArmorEffect : public ActiveEffect
{
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    ItemChange* GetAffectedArmor();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00693550 XB1.2.1 0x8244CC28 PC1.2 0x006930F0 PC1.1 0x0067C740 PC1.0 0x0067CA00 XB1.0 ?.
    static ActiveEffect* Instantiate(MagicCaster* apCaster, MagicItem* apSpell, EffectItem* apEffect);
    // FUNCTION PC1.2.1 0x006935E0 XB1.2.1 ? PC1.2 0x006931B0 PC1.1 0x0067C8D0 PC1.0 0x0067CB90 XB1.0 ?.
    virtual ~DisintegrateArmorEffect();
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    DisintegrateArmorEffect(MagicCaster* caster, MagicItem* item, EffectItem* effectItem)
        : ActiveEffect(caster, item, effectItem) { pArmor = 0; }
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x006934C0 XB1.2.1 0x8244CA68 PC1.2 0x00693060 PC1.1 0x0067C650 PC1.0 0x0067C910 XB1.0 ?.
    virtual ActiveEffect* Copy();
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x006936D0 XB1.2.1 0x8244CCA0 PC1.2 0x006932A0 PC1.1 0x0067C7C0 PC1.0 0x0067CA80 XB1.0 ?.
    virtual UInt16 GetSaveSize(Actor* apActor);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00693780 XB1.2.1 0x8244CDB0 PC1.2 0x00693350 PC1.1 0x0067C870 PC1.0 0x0067CB30 XB1.0 ?.
    virtual void LoadGame(Actor* apActor);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x006936F0 XB1.2.1 0x8244CCE0 PC1.2 0x006932C0 PC1.1 0x0067C7E0 PC1.0 0x0067CAA0 XB1.0 ?.
    virtual void SaveGame(Actor* apActor);
protected:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00693650 XB1.2.1 0x8244CB58 PC1.2 0x00693220 PC1.1 0x0067C6D0 PC1.0 0x0067C990 XB1.0 ?.
    virtual void Start();

    ItemChange* pArmor;              // 38. Name src: OR PDB
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 F0x006938F0 XB1.2.1 ? PC1.2 0x00693180 PC1.1 F0x0068B0A0 PC1.0 F0x0067CD70 XB1.0 ?.
    virtual bool CheckTarget(MagicTarget* apTarget);
};

#endif
