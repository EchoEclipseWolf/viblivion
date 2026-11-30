// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/TESReactionForm.h).
#ifndef TESSHARED_TESREACTIONFORM_H
#define TESSHARED_TESREACTIONFORM_H

#include "TESShared/BaseFormComponent.h"
#include "TESShared/BSSimpleList.h"

class TESForm;

// Type location src: FNV PDB.
// CLASS GROUP_REACTION. Name src: OR PDB
struct GROUP_REACTION
{
    // Name src: OR PDB
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    GROUP_REACTION() {}
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    GROUP_REACTION(const GROUP_REACTION& arOther) : pForm(arOther.pForm), iReaction(arOther.iReaction) {}
    TESForm* pForm;    // 00. Name src: OR PDB
    SInt32 iReaction;    // 04. Name src: OR PDB

    // On-disk XNAM form of a reaction: the form ID in place of the pointer.
    // Type location src: inferred.
    // CLASS GROUP_REACTION::ReadWriteData. Name src: OR PDB
    struct ReadWriteData
    {
        UInt32 pFormPtr;    // 00. Name src: OR PDB
        SInt32 iReaction;    // 04. Name src: OR PDB
    };
};

// Faction and race dispositions towards other forms.
// Type location src: OR PDB.
// CLASS TESReactionForm. Name src: EXE
class TESReactionForm : public BaseFormComponent
{
    friend class TESFaction;
    friend class TESRace;
public:
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0046E900 XB1.2.1 0x821974F0 PC1.2 0x0046E800 PC1.1 0x00467E90 PC1.0 0x00467F70 XB1.0 ?.
    void SetReaction(TESForm* target, SInt32 reaction);
    // Adds to the reaction towards a form.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0046E980 XB1.2.1 0x821975C0 PC1.2 0x0046E880 PC1.1 0x00467F10 PC1.0 0x00467FF0 XB1.0 ?.
    void ModReaction(TESForm* target, SInt32 delta);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0046E9F0 XB1.2.1 0x821976A0 PC1.2 0x0046E8F0 PC1.1 0x00467F80 PC1.0 0x00468060 XB1.0 ?.
    UInt16 GetSaveSize(UInt32 mask);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0046EC70 XB1.2.1 0x821978F8 PC1.2 0x0046EB70 PC1.1 0x00468200 PC1.0 0x004682E0 XB1.0 ?.
    void LoadGame(UInt32 aiFlags, UInt32 aiCurrentFlags);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0046EAC0 XB1.2.1 0x82197770 PC1.2 0x0046E9C0 PC1.1 0x00468050 PC1.0 0x00468130 XB1.0 ?.
    void SaveGame(UInt32 aiFlags);
    
    // Writes the reaction subrecords.
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0046E650 XB1.2.1 0x82197198 PC1.2 0x0046E550 PC1.1 0x00467C40 PC1.0 0x00467D20 XB1.0 ?.
    void TESReactionForm::Save();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0046E6B0 XB1.2.1 0x82197218 PC1.2 0x0046E5B0 PC1.1 0x00467CA0 PC1.0 0x00467D80 XB1.0 ?.
    void InitItem(TESForm* apOwner);
    
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0046EED0 XB1.2.1 ? PC1.2 0x0046EDD0 PC1.1 0x00468460 PC1.0 0x00468540 XB1.0 ?.
    void InitLoadGame(UInt32 aiFlags, UInt32 aiOldFlags);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0046E8D0 XB1.2.1 ? PC1.2 0x0046E7D0 PC1.1 0x00467E60 PC1.0 0x00467F40 XB1.0 ?.
    SInt32 GetReaction(TESForm* target);
    
    // FUNCTION PC1.2.1 0x0046E5E0 XB1.2.1 ? PC1.2 0x0046E4E0 PC1.1 0x00467BD0 PC1.0 0x00467CB0 XB1.0 ?.
    TESReactionForm();
    // FUNCTION PC1.2.1 0x0046E5C0 XB1.2.1 ? PC1.2 0x0046E4C0 PC1.1 0x00467BB0 PC1.0 0x00467C10 XB1.0 ?.
    ~TESReactionForm();

    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0046E5D0 XB1.2.1 0x82197108 PC1.2 0x0046E4D0 PC1.1 0x00467BC0 PC1.0 0x00467C20 XB1.0 ?.
    virtual void InitializeDataComponent();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0046EF40 XB1.2.1 0x82197118 PC1.2 0x0046EE40 PC1.1 0x004684D0 PC1.0 0x004685B0 XB1.0 ?.
    virtual void ClearDataComponent();
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0046E780 XB1.2.1 0x82197328 PC1.2 0x0046E680 PC1.1 0x00467D70 PC1.0 0x00467E50 XB1.0 ?.
    virtual void CopyComponent(BaseFormComponent* component);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0046E850 XB1.2.1 0x821973E0 PC1.2 0x0046E750 PC1.1 0x00467DE0 PC1.0 0x00467EC0 XB1.0 ?.
    virtual bool CompareComponent(BaseFormComponent* component);

    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0046E600 XB1.2.1 0x82197120 PC1.2 0x0046E500 PC1.1 0x00467BF0 PC1.0 0x00467CD0 XB1.0 ?.
    void FreeReactionList();

private:
    BSSimpleList<GROUP_REACTION*> m_reactionList;     // 04. Name src: OR PDB
    UInt8 m_cGroupFormType;                                // 0C. Name src: OR PDB
public:
    UInt8 pad0D[3];                             // 0D. Name src: inferred
protected:
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    BSSimpleList<GROUP_REACTION*>* GetReactionList() { return &m_reactionList; }
};

#endif
