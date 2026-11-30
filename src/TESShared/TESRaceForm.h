// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/TESRaceForm.h).
#ifndef TESSHARED_TESRACEFORM_H
#define TESSHARED_TESRACEFORM_H

#include "TESShared/BaseFormComponent.h"

class TESRace;
class TESForm;

// Type location src: OR PDB.
// CLASS TESRaceForm. Name src: EXE
class TESRaceForm : public BaseFormComponent
{
public:
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0046E450 XB1.2.1 ? PC1.2 0x0046E350 PC1.1 0x00467A40 PC1.0 0x00467AA0 XB1.0 ?.
    TESRaceForm();
    // Shared with TESHealthForm/TESValueForm::Init.
    // Resolves the race form ID after loading.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0046E4F0 XB1.2.1 ? PC1.2 0x0046E3F0 PC1.1 0x00467AE0 PC1.0 0x00467B40 XB1.0 ?.
    void InitItem(TESForm* owner);
    // Writes the RNAM subrecord.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0046E460 XB1.2.1 ? PC1.2 0x0046E360 PC1.1 0x00467A50 PC1.0 0x00467AB0 XB1.0 ?.
    void TESRaceForm::Save();

    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x0046C9C0 XB1.2.1 ? PC1.2 F0x004702B0 PC1.1 F0x00469A20 PC1.0 F0x00469B30 XB1.0 ?.
    virtual void InitializeDataComponent();
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0046E480 XB1.2.1 0x82197030 PC1.2 0x0046E380 PC1.1 0x00467A70 PC1.0 0x00467AD0 XB1.0 ?.
    virtual void CopyComponent(BaseFormComponent* component);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0046E4B0 XB1.2.1 0x82197088 PC1.2 0x0046E3B0 PC1.1 0x00467AA0 PC1.0 0x00467B00 XB1.0 ?.
    virtual bool CompareComponent(BaseFormComponent* component);

    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    TESRace* GetFormRace() { return pFormRace; }
    // Name src: OR PDB
    static TESRace* GetFormRace(TESForm*);
private:
    TESRace* pFormRace; // 04. Name src: OR PDB
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetFormRace(TESRace* aFormRace) { pFormRace = aFormRace; }
};

#endif
