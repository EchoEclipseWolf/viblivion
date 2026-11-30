// File src: OR PDB (W:/Altar/Oblivion/Sources/Oblivion/Magic/AssociatedItemEffect.h).
#ifndef OBLIVION_ASSOCIATEDITEMEFFECT_H
#define OBLIVION_ASSOCIATEDITEMEFFECT_H

#include "Oblivion/Magic/ActiveEffect.h"
#include "Types.h"

// Type location src: OR PDB.
// CLASS AssociatedItemEffect. Name src: EXE
class AssociatedItemEffect : public ActiveEffect
{
public:
    // Args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0068F2B0 XB1.2.1 0x82447580 PC1.2 0x0068ECF0 PC1.1 0x00678670 PC1.0 0x00678900 XB1.0 ?.
    AssociatedItemEffect(MagicCaster* caster, MagicItem* item, EffectItem* effectItem);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0068F340 XB1.2.1 0x82447600 PC1.2 0x0068ED80 PC1.1 0x006786E0 PC1.0 0x00678970 XB1.0 ?.
    virtual ActiveEffect* Copy();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x006A3680 XB1.2.1 ? PC1.2 F0x00693A30 PC1.1 F0x0068B120 PC1.0 F0x0068CBF0 XB1.0 ?.
    virtual UInt16 GetSaveSize(Actor* apActor);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0068F3C0 XB1.2.1 0x82447780 PC1.2 0x0068EE00 PC1.1 0x006787A0 PC1.0 0x00678A30 XB1.0 ?.
    virtual void SaveGame(Actor* apActor);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0068F250 XB1.2.1 0x824477E0 PC1.2 0x0068EC90 PC1.1 0x006787E0 PC1.0 0x00678A70 XB1.0 ?.
    virtual void LoadGame(Actor* apActor);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0068F280 XB1.2.1 0x82447828 PC1.2 0x0068ECC0 PC1.1 0x00678810 PC1.0 0x00678AA0 XB1.0 ?.
    virtual void InitLoadGame(Actor* apActor);
protected:
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0068F1F0 XB1.2.1 0x82447688 PC1.2 0x0068EC30 PC1.1 0x00678750 PC1.0 0x006789E0 XB1.0 ?.
    virtual void CopyData(ActiveEffect* apDestination);

private:
    TESForm* pAssociatedItem; // 38. Name src: OR PDB
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    TESForm* GetAssociatedItem() { return pAssociatedItem; }
};

#endif
