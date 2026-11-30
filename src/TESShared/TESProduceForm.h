// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/TESProduceForm.h).
#ifndef TESSHARED_TESPRODUCEFORM_H
#define TESSHARED_TESPRODUCEFORM_H

#include <string.h>
#include "TESShared/BaseFormComponent.h"

class IngredientItem;
class TESForm;

// Harvestable ingredient and its chance per season (flora, trees).
// Type location src: OR PDB.
// CLASS TESProduceForm. Name src: EXE
class TESProduceForm : public BaseFormComponent
{
    friend class TESFlora;
public:
    enum
    {
        kSeason_Count = 4,
    };

    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0046E0B0 XB1.2.1 ? PC1.2 0x0046DFA0 PC1.1 0x00467950 PC1.0 0x004679B0 XB1.0 ?.
    TESProduceForm();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0046E0A0 XB1.2.1 0x82196D60 PC1.2 0x0046DF90 PC1.1 0x004677C0 PC1.0 0x00467820 XB1.0 ?.
    virtual void InitializeDataComponent();
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0046E110 XB1.2.1 0x82196D70 PC1.2 0x0046E000 PC1.1 0x00467810 PC1.0 0x00467870 XB1.0 ?.
    virtual void CopyComponent(BaseFormComponent* component);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0046E150 XB1.2.1 0x82196DF8 PC1.2 0x0046E040 PC1.1 0x00467850 PC1.0 0x004678B0 XB1.0 ?.
    virtual bool CompareComponent(BaseFormComponent* component);

    // Saves PFIG and PFPC.
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0046E0D0 XB1.2.1 ? PC1.2 0x0046DFC0 PC1.1 0x004677D0 PC1.0 0x00467830 XB1.0 ?.
    void Save();
    // Resolves the ingredient.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0046E220 XB1.2.1 ? PC1.2 0x0046E110 PC1.1 0x00467890 PC1.0 0x004678F0 XB1.0 ?.
    void InitItem(TESForm* owner);

    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetAllProductionChances(UInt8* src)
    {
        if (src)
            memcpy(iProduceChance, src, sizeof(iProduceChance));
    }

    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    IngredientItem* GetFormIngredient() { return pFormIngredient; }

    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    UInt8 GetProductionChance(UInt32 auiSeason) { return iProduceChance[auiSeason]; }

private:
    IngredientItem* pFormIngredient;     // 04. Name src: OR PDB
    UInt8 iProduceChance[kSeason_Count];   // 08 spring, summer, fall, winter. Name src: OR PDB
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetFormIngredient(IngredientItem* aFormIngredient) { pFormIngredient = aFormIngredient; }
};

#endif
