// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/TESScriptableForm.cpp).
#include "TESShared/MessageHandler.h"
#include "TESShared/TESForm.h"
#include "TESShared/TESScript.h"
#include "TESShared/TESScriptableForm.h"

// FUNCTION PC1.2.1 0x0046EF60 XB1.2.1 ? PC1.2 0x0046EE60 PC1.1 0x00468670 PC1.0 0x00468750 XB1.0 ?.
TESScriptableForm::TESScriptableForm()
{
    pFormScript = 0;
    bIsInitialized = false;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0046EF50 XB1.2.1 0x82197B60 PC1.2 0x0046EE50 PC1.1 0x004684E0 PC1.0 0x004685C0 XB1.0 ?.
void TESScriptableForm::InitializeDataComponent()
{
    pFormScript = 0;
    bIsInitialized = false;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0046EF80 XB1.2.1 ? PC1.2 0x0046EE80 PC1.1 0x004684F0 PC1.0 0x004685D0 XB1.0 ?.
void TESScriptableForm::Save()
{
    if (pFormScript)
    {
        UInt32 tempint = this->pFormScript->GetFormIDForSave();
        TESForm::AddChunk(SCRI_ID, &tempint, 4);
    }
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0046EFB0 XB1.2.1 0x82197B70 PC1.2 0x0046EEB0 PC1.1 0x00468520 PC1.0 0x00468600 XB1.0 ?.
void TESScriptableForm::CopyComponent(BaseFormComponent* apCopyFC)
{
    TESScriptableForm* pCopy = dynamic_cast<TESScriptableForm*>(apCopyFC);
    if (pCopy)
        pFormScript = pCopy->pFormScript;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0046EFE0 XB1.2.1 0x82197BC8 PC1.2 0x0046EEE0 PC1.1 0x00468550 PC1.0 0x00468630 XB1.0 ?.
bool TESScriptableForm::CompareComponent(BaseFormComponent* apCompareFC)
{
    TESScriptableForm* pCompare = dynamic_cast<TESScriptableForm*>(apCompareFC);
    if (!pCompare)
        return true;
    return pFormScript != pCompare->pFormScript ? true : false;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0046F020 XB1.2.1 0x82197C48 PC1.2 0x0046EF20 PC1.1 0x00468590 PC1.0 0x00468670 XB1.0 ?.
void TESScriptableForm::InitItem(TESForm* apOwner)
{
    if (bIsInitialized)
        return;
    if (pFormScript)
    {
        UInt32 tempint = (UInt32)(uintptr_t)this->pFormScript;
        TESForm::AddCompileIndex(tempint, apOwner->GetFile(-1));
        pFormScript = dynamic_cast<Script*>(TESForm::GetFormByNumericID(tempint));
        if (!pFormScript)
        {
            if (apOwner)
            {
                if (apOwner->GetFormEditorIDLength())
                    Warning("Unable to find script (%08X) on owner object \"%s\".", tempint, apOwner->GetFormEditorID());
                else
                    Warning("Unable to find script (%08X) on owner object (%08X).", tempint, apOwner->GetFormID());
            }
            else
                Warning("Unable to find script (%08X) on unknown owner.", tempint);
        }
    }
    this->bIsInitialized = true;
}

