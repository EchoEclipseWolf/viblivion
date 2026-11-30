// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/TESSpellList.h).
#ifndef TESSHARED_TESSPELLLIST_H
#define TESSHARED_TESSPELLLIST_H

#include "TESShared/BaseFormComponent.h"
#include "TESShared/BSSimpleList.h"

class TESForm;

class SpellItem;
class TESLevSpell;

// Spells and leveled spells known by an actor base or race.
// Type location src: OR PDB.
// CLASS TESSpellList. Name src: EXE
class TESSpellList : public BaseFormComponent
{
    friend class PlayerCharacter;
    friend class Actor;
    friend class TESNPC;
public:
    // Writes the SPLO subrecords.
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0046F4B0 XB1.2.1 0x82198210 PC1.2 0x0046F3B0 PC1.1 0x00468A10 PC1.0 0x00468B10 XB1.0 ?.
    void TESSpellList::Save();
    
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0046FC10 XB1.2.1 0x821982E0 PC1.2 0x0046FB10 PC1.1 0x00469100 PC1.0 0x00469200 XB1.0 ?.
    void InitItem(TESForm* owner);
    // Adds a spell read from a plugin by form ID.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0046F420 XB1.2.1 0x82198150 PC1.2 0x0046F320 PC1.1 0x00468980 PC1.0 0x00468A80 XB1.0 ?.
    bool AddSpell(TESForm* formID);
    // Adds a leveled spell; false if it is already in the list.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0046F3D0 XB1.2.1 0x82198098 PC1.2 0x0046F2D0 PC1.1 0x00468930 PC1.0 0x00468A30 XB1.0 ?.
    bool AddSpell(TESLevSpell* spell);
    // Adds a spell; false if it is already in the list.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0046F350 XB1.2.1 0x82197FD8 PC1.2 0x0046F250 PC1.1 0x004688C0 PC1.0 0x004689C0 XB1.0 ?.
    bool AddSpell(SpellItem* spell);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0046F5F0 XB1.2.1 ? PC1.2 0x0046F4F0 PC1.1 0x00468B00 PC1.0 0x00468C00 XB1.0 ?.
    bool HasSpell(SpellItem* spell);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool HasLeveledSpell(TESLevSpell* apSpell);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0046FEF0 XB1.2.1 ? PC1.2 0x0046FDF0 PC1.1 0x004693E0 PC1.0 0x004694E0 XB1.0 ?.
    void RemoveSpell(SpellItem* spell);
    
    // FUNCTION PC1.2.1 0x0046F2C0 XB1.2.1 ? PC1.2 0x0046F1C0 PC1.1 0x00468830 PC1.0 0x00468930 XB1.0 ?.
    TESSpellList();
    // FUNCTION PC1.2.1 0x0046F2B0 XB1.2.1 ? PC1.2 0x0046F1B0 PC1.1 0x00468820 PC1.0 0x00468900 XB1.0 ?.
    ~TESSpellList();

    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x0060D0A0 XB1.2.1 ? PC1.2 F0x009569D0 PC1.1 F0x005287E0 PC1.0 F0x00463110 XB1.0 ?.
    virtual void InitializeDataComponent();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0046FC00 XB1.2.1 0x82197F18 PC1.2 0x0046FB00 PC1.1 0x004690F0 PC1.0 0x004691F0 XB1.0 ?.
    virtual void ClearDataComponent();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0046F520 XB1.2.1 0x82198540 PC1.2 0x0046F420 PC1.1 0x00468A80 PC1.0 0x00468B80 XB1.0 ?.
    virtual void CopyComponent(BaseFormComponent* apCopyFC);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0046FE30 XB1.2.1 0x821985F0 PC1.2 0x0046FD30 PC1.1 0x00469320 PC1.0 0x00469420 XB1.0 ?.
    virtual bool CompareComponent(BaseFormComponent* component);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0046F620 XB1.2.1 0x82198798 PC1.2 0x0046F520 PC1.1 0x00468B30 PC1.0 0x00468C30 XB1.0 ?.
    virtual UInt16 GetSaveSize(UInt32 mask);                      // 04
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0046F710 XB1.2.1 0x821988C8 PC1.2 0x0046F610 PC1.1 0x00468C20 PC1.0 0x00468D20 XB1.0 ?.
    virtual void SaveGame(UInt32 mask);                           // 05
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0046F8E0 XB1.2.1 0x82198A88 PC1.2 0x0046F7E0 PC1.1 0x00468DF0 PC1.0 0x00468EF0 XB1.0 ?.
    virtual void LoadGame(UInt32 aiFlags, UInt32 aiCurrentFlags);               // 06

    // Empties both lists. The spells themselves are not owned.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0046F2E0 XB1.2.1 0x82197F20 PC1.2 0x0046F1E0 PC1.1 0x00468850 PC1.0 0x00468950 XB1.0 ?.
    void FreeSpellList();

private:
    BSSimpleList<SpellItem*> spellList;             // 04. Name src: OR PDB
    BSSimpleList<TESLevSpell*> leveledSpellList;    // 0C. Name src: OR PDB
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    BSSimpleList<TESLevSpell*>* GetLeveledSpellList();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    BSSimpleList<SpellItem*>* GetSpellList() { return &spellList; }
};
#endif
