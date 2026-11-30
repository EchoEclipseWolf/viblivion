// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/TESLevSpell.h).
#ifndef TESSHARED_TESLEVSPELL_H
#define TESSHARED_TESLEVSPELL_H

#include "TESShared/Magic/MagicSystem.h"
#include "TESShared/TESActorBase.h"
#include "TESShared/TESLeveledList.h"
#include "TESShared/TESObject.h"

class TESForm;

class TESFile;
class SpellItem;
class Actor;

// Leveled spell list (LVSP).
// Type location src: OR PDB.
// CLASS TESLevSpell. Name src: EXE
class TESLevSpell : public TESBoundObject, public TESLeveledList
{
public:
    // FUNCTION PC1.2.1 0x004B0400 XB1.2.1 ? PC1.2 0x004B0110 PC1.1 0x004A83E0 PC1.0 0x004A8600 XB1.0 ?.
    TESLevSpell();
    
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004B03C0 XB1.2.1 0x821E0B60 PC1.2 0x004B00D0 PC1.1 0x004A8640 PC1.0 0x004A8860 XB1.0 ?.
    virtual bool Compare(TESForm* form);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004B0390 XB1.2.1 0x821E0AF8 PC1.2 0x004B00A0 PC1.1 0x004A8610 PC1.0 0x004A8830 XB1.0 ?.
    virtual void Copy(TESForm* apCopy);
    // FUNCTION PC1.2.1 0x004B0310 XB1.2.1 0x821E0820 PC1.2 0x004B0020 PC1.1 0x004A8450 PC1.0 0x004A8670 XB1.0 ?.
    virtual ~TESLevSpell();
    // Name src: EXE. Args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004B04A0 XB1.2.1 0x821E0908 PC1.2 0x004B01D0 PC1.1 0x004A84E0 PC1.0 0x004A8700 XB1.0 ?.
    virtual bool Load(TESFile* file);

    // Resolves the leveled list into a new list of spells for the actor.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004B07C0 XB1.2.1 0x821E0E68 PC1.2 0x004B0520 PC1.1 0x004A88A0 PC1.0 0x004A8A90 XB1.0 ?.
    BSSimpleList<SpellItem*>* GetLeveledSpells(MagicSystem::School aeSchool, SInt16 asLevel);
    // Picks the current spell for a school and level.
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x004B0770 XB1.2.1 0x821E0DE0 PC1.2 0x004B04D0 PC1.1 0x004A8850 PC1.0 0x004A8A40 XB1.0 ?.
    SpellItem* GetLeveledSpell(MagicSystem::School aeSchool, SInt16 asLevel);
private:
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004B05E0 XB1.2.1 0x821E0BE8 PC1.2 0x004B0340 PC1.1 0x004A86D0 PC1.0 0x004A88C0 XB1.0 ?.
    void CalculateCurrentForm(MagicSystem::School aeSchool, UInt16 asLevel, TESForm*& apOutForm, UInt16& asOutCount, bool abRecurse);
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x004B0140 XB1.2.1 ? PC1.2 F0x004B01B0 PC1.1 F0x004A84C0 PC1.0 F0x004A86E0 XB1.0 ?.
    virtual void Save();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x004B02D0 XB1.2.1 ? PC1.2 F0x004B0310 PC1.1 F0x004A8680 PC1.0 F0x004A8530 XB1.0 ?.
    virtual void InitItem();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004B0920 XB1.2.1 0x821E0FF0 PC1.2 0x004B0680 PC1.1 0x004A8A00 PC1.0 0x004A8BF0 XB1.0 ?.
    BSSimpleList<SpellItem*>* GetLeveledSpells(Actor* apCaster);
};

#endif
