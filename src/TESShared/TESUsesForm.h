// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/TESUsesForm.h).
#ifndef TESSHARED_TESUSESFORM_H
#define TESSHARED_TESUSESFORM_H

#include "TESShared/BaseFormComponent.h"

class TESForm;

// Type location src: OR PDB.
// CLASS TESUsesForm. Name src: EXE
class TESUsesForm : public BaseFormComponent
{
public:
    // FUNCTION PC1.2.1 0x00470330 XB1.2.1 ? PC1.2 0x00470220 PC1.1 0x00469830 PC1.0 0x00469940 XB1.0 ?.
    TESUsesForm();
    // FUNCTION PC1.2.1 0x00470310 XB1.2.1 ? PC1.2 0x00470210 PC1.1 0x004697B0 PC1.0 0x004698B0 XB1.0 ?.
    ~TESUsesForm();

    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00470320 XB1.2.1 0x82199378 PC1.2 0x004693B0 PC1.1 F0x004631C0 PC1.0 0x004698C0 XB1.0 ?.
    virtual void InitializeDataComponent();
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00470340 XB1.2.1 0x82199388 PC1.2 0x00470230 PC1.1 0x004697C0 PC1.0 0x004698D0 XB1.0 ?.
    virtual void CopyComponent(BaseFormComponent* component);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00470370 XB1.2.1 0x821993E0 PC1.2 0x00470260 PC1.1 0x004697F0 PC1.0 0x00469900 XB1.0 ?.
    virtual bool CompareComponent(BaseFormComponent* component);

    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    SInt32 GetFormUses() { return iUses; }
    // Name src: OR PDB
    static SInt32 GetFormUses(TESForm*);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetFormUses(SInt32 aiUses) { iUses = aiUses; }

private:
    UInt8 iUses;         // 04. Name src: OR PDB
public:
    UInt8 pad05[3];     // 05. Name src: inferred
};

#endif
