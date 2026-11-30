// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/TESUsesForm.cpp).
#include "TESShared/TESUsesForm.h"

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00470320 XB1.2.1 0x82199378 PC1.2 0x004693B0 PC1.1 F0x004631C0 PC1.0 0x004698C0 XB1.0 ?.
void TESUsesForm::InitializeDataComponent()
{
    iUses = 0;
}

// FUNCTION PC1.2.1 0x00470330 XB1.2.1 ? PC1.2 0x00470220 PC1.1 0x00469830 PC1.0 0x00469940 XB1.0 ?.
TESUsesForm::TESUsesForm()
{
    iUses = 0;
}

// FUNCTION PC1.2.1 0x00470310 XB1.2.1 ? PC1.2 0x00470210 PC1.1 0x004697B0 PC1.0 0x004698B0 XB1.0 ?.
TESUsesForm::~TESUsesForm()
{
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00470340 XB1.2.1 0x82199388 PC1.2 0x00470230 PC1.1 0x004697C0 PC1.0 0x004698D0 XB1.0 ?.
void TESUsesForm::CopyComponent(BaseFormComponent* apCopyFC)
{
    TESUsesForm* pCopy = dynamic_cast<TESUsesForm*>(apCopyFC);
    if (pCopy)
        SetFormUses(pCopy->GetFormUses());
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00470370 XB1.2.1 0x821993E0 PC1.2 0x00470260 PC1.1 0x004697F0 PC1.0 0x00469900 XB1.0 ?.
bool TESUsesForm::CompareComponent(BaseFormComponent* apCompareFC)
{
    TESUsesForm* pCompare = dynamic_cast<TESUsesForm*>(apCompareFC);
    if (!pCompare)
        return true;
    return iUses != pCompare->iUses ? true : false;
}
