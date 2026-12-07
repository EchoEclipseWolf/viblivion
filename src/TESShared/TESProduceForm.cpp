// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/TESProduceForm.cpp).
#include "TESShared/MessageHandler.h"
#include "TESShared/Magic/AlchemyItem.h"
#include "TESShared/TESProduceForm.h"

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0046E0B0 XB1.2.1 ? PC1.2 0x0046DFA0 PC1.1 0x00467950 PC1.0 0x004679B0 XB1.0 ?.
TESProduceForm::TESProduceForm()
{
    pFormIngredient = 0;
    memset(iProduceChance, 0, sizeof(iProduceChance));
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0046E0A0 XB1.2.1 0x82196D60 PC1.2 0x0046DF90 PC1.1 0x004677C0 PC1.0 0x00467820 XB1.0 ?.
void TESProduceForm::InitializeDataComponent()
{
    pFormIngredient = 0;
    memset(iProduceChance, 0, sizeof(iProduceChance));
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0046E0D0 XB1.2.1 ? PC1.2 0x0046DFC0 PC1.1 0x004677D0 PC1.0 0x00467830 XB1.0 ?.
void TESProduceForm::Save()
{
    if (pFormIngredient)
    {
        UInt32 itempint = this->pFormIngredient->GetFormIDForSave();
        TESForm::AddChunk(PFIG_ID, &itempint, 4);
    }
    TESForm::AddChunk(PFPC_ID, iProduceChance, 4);
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0046E110 XB1.2.1 0x82196D70 PC1.2 0x0046E000 PC1.1 0x00467810 PC1.0 0x00467870 XB1.0 ?.
void TESProduceForm::CopyComponent(BaseFormComponent* apCopyFC)
{
    TESProduceForm* pCopy = dynamic_cast<TESProduceForm*>(apCopyFC);
    if (pCopy)
    {
        pFormIngredient = pCopy->pFormIngredient;
        SetAllProductionChances(pCopy->iProduceChance);
    }
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0046E150 XB1.2.1 0x82196DF8 PC1.2 0x0046E040 PC1.1 0x00467850 PC1.0 0x004678B0 XB1.0 ?.
bool TESProduceForm::CompareComponent(BaseFormComponent* apCompareFC)
{
    TESProduceForm* pcompare = dynamic_cast<TESProduceForm*>(apCompareFC);
    if (!pcompare)
        return true;
    else if (GetFormIngredient() != pcompare->GetFormIngredient())
        return true;
    else
        return memcmp(iProduceChance, pcompare->iProduceChance, sizeof(iProduceChance)) ? true : false;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0046E220 XB1.2.1 ? PC1.2 0x0046E110 PC1.1 0x00467890 PC1.0 0x004678F0 XB1.0 ?.
void TESProduceForm::InitItem(TESForm* apOwner)
{
    if (pFormIngredient)
    {
        UInt32 itempint = (UInt32)(uintptr_t)this->pFormIngredient;
        TESForm::AddCompileIndex(itempint, apOwner->GetFile(-1));
        pFormIngredient = dynamic_cast<IngredientItem*>(TESForm::GetFormByNumericID(itempint));
        if (!pFormIngredient)
        {
            if (apOwner)
            {
                if (apOwner->GetFormEditorIDLength())
                    Warning("Unable to find ingredient (%08X) on owner object \"%s\".", itempint,
                                 apOwner->GetFormEditorID());
                else
                    Warning("Unable to find ingredient (%08X) on owner object (%08X).", itempint,
            apOwner->GetFormID());
            }
            else
                Warning("Unable to find ingredient (%08X) on unknown owner.", itempint);
        }
    }
}
