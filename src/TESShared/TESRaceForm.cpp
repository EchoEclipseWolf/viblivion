// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/TESRaceForm.cpp).
#include <float.h>
#include "TESShared/MessageHandler.h"
#include <stdlib.h>
#include "TESShared/TESForm.h"
#include "TESShared/TESRace.h"
#include "TESShared/TESRaceForm.h"
#include <time.h>

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x0046C9C0 XB1.2.1 ? PC1.2 F0x004702B0 PC1.1 F0x00469A20 PC1.0 F0x00469B30 XB1.0 ?.
void TESRaceForm::InitializeDataComponent()
{
    pFormRace = 0;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0046E450 XB1.2.1 ? PC1.2 0x0046E350 PC1.1 0x00467A40 PC1.0 0x00467AA0 XB1.0 ?.
TESRaceForm::TESRaceForm()
{
    pFormRace = 0;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0046E460 XB1.2.1 ? PC1.2 0x0046E360 PC1.1 0x00467A50 PC1.0 0x00467AB0 XB1.0 ?.
void TESRaceForm::Save()
{
    if (pFormRace)
        TESForm::AddChunk(RNAM_ID, this->pFormRace->GetFormIDForSave());
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0046E480 XB1.2.1 0x82197030 PC1.2 0x0046E380 PC1.1 0x00467A70 PC1.0 0x00467AD0 XB1.0 ?.
void TESRaceForm::CopyComponent(BaseFormComponent* apCopyFC)
{
    TESRaceForm* pcopy = dynamic_cast<TESRaceForm*>(apCopyFC);
    if (pcopy)
        pFormRace = pcopy->pFormRace;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0046E4B0 XB1.2.1 0x82197088 PC1.2 0x0046E3B0 PC1.1 0x00467AA0 PC1.0 0x00467B00 XB1.0 ?.
bool TESRaceForm::CompareComponent(BaseFormComponent* apCompareFC)
{
    TESRaceForm* pcompare = dynamic_cast<TESRaceForm*>(apCompareFC);
    if (!pcompare)
        return true;
    return pFormRace != pcompare->pFormRace ? true : false;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0046E4F0 XB1.2.1 ? PC1.2 0x0046E3F0 PC1.1 0x00467AE0 PC1.0 0x00467B40 XB1.0 ?.
void TESRaceForm::InitItem(TESForm* apOwner)
{
    if (pFormRace)
    {
        UInt32 itempint = (UInt32)(uintptr_t)this->pFormRace;
        TESForm::AddCompileIndex(itempint, apOwner->GetFile(-1));
        pFormRace = dynamic_cast<TESRace*>(TESForm::GetFormByNumericID(itempint));
        if (!pFormRace)
        {
            if (apOwner)
            {
                if (apOwner->GetFormEditorIDLength())
                    Warning("Unable to find race (%08X) on owner object \"%s\".", itempint, apOwner->GetFormEditorID());
                else
                    Warning("Unable to find race (%08X) on owner object (%08X).", itempint, apOwner->GetFormID());
            }
            else
                Warning("Unable to find race (%08X) on unknown owner.", itempint);
        }
    }
}
