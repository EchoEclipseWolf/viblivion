// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/TESWeightForm.h).
#ifndef TESSHARED_TESWEIGHTFORM_H
#define TESSHARED_TESWEIGHTFORM_H

#include "TESShared/BaseFormComponent.h"

class TESForm;

// Type location src: OR PDB.
// CLASS TESWeightForm. Name src: EXE
class TESWeightForm : public BaseFormComponent
{
public:
    // FUNCTION PC1.2.1 0x004705A0 XB1.2.1 ? PC1.2 0x00470490 PC1.1 0x00469B30 PC1.0 0x00469C40 XB1.0 ?.
    TESWeightForm();
    // FUNCTION PC1.2.1 0x00470580 XB1.2.1 ? PC1.2 0x00470480 PC1.1 0x00469A10 PC1.0 0x00469B20 XB1.0 ?.
    ~TESWeightForm();

    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00470590 XB1.2.1 ? PC1.2 F0x0046E1F0 PC1.1 0x00469A20 PC1.0 0x00469B30 XB1.0 ?.
    virtual void InitializeDataComponent();
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004705B0 XB1.2.1 0x821996E8 PC1.2 0x004704A0 PC1.1 0x00469A30 PC1.0 0x00469B40 XB1.0 ?.
    virtual void CopyComponent(BaseFormComponent* component);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004705E0 XB1.2.1 0x82199740 PC1.2 0x004704D0 PC1.1 0x00469A60 PC1.0 0x00469B70 XB1.0 ?.
    virtual bool CompareComponent(BaseFormComponent* component);

    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00470620 XB1.2.1 0x821997C0 PC1.2 0x00470510 PC1.1 0x00469AA0 PC1.0 0x00469BB0 XB1.0 ?.
    static float GetFormWeight(TESForm* apForm);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    float GetFormWeight() { return fWeight; }

    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetFormWeight(float afWeight) { fWeight = afWeight; }

private:
    float fWeight; // 04. Name src: OR PDB
};

#endif
