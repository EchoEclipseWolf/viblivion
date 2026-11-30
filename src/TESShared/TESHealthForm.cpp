// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/TESHealthForm.cpp).
#include "TESShared/TESForm.h"
#include "TESShared/TESHealthForm.h"

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0046C9C0 XB1.2.1 0x8263E890 PC1.2 F0x004702B0 PC1.1 F0x00469A20 PC1.0 F0x00469B30 XB1.0 ?.
void TESHealthForm::InitializeDataComponent()
{
    iHealth = 0;
}

// FUNCTION PC1.2.1 0x0046CA50 XB1.2.1 ? PC1.2 0x0046C950 PC1.1 0x00466550 PC1.0 0x004665A0 XB1.0 ?.
TESHealthForm::TESHealthForm()
{
    iHealth = 0;
}

// FUNCTION PC1.2.1 0x0046C9B0 XB1.2.1 ? PC1.2 0x0046C8B0 PC1.1 0x00466490 PC1.0 0x004664E0 XB1.0 ?.
TESHealthForm::~TESHealthForm()
{
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0046CA60 XB1.2.1 0x82194E98 PC1.2 0x0046C960 PC1.1 0x004664A0 PC1.0 0x004664F0 XB1.0 ?.
void TESHealthForm::CopyComponent(BaseFormComponent* apCopyFC)
{
    TESHealthForm* pCopy = dynamic_cast<TESHealthForm*>(apCopyFC);
    if (pCopy)
        iHealth = pCopy->GetFormHealth();
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0046C9D0 XB1.2.1 0x82194F00 PC1.2 0x0046C8C0 PC1.1 0x004664D0 PC1.0 0x00466520 XB1.0 ?.
bool TESHealthForm::CompareComponent(BaseFormComponent* apCompareFC)
{
    TESHealthForm* pCompare = dynamic_cast<TESHealthForm*>(apCompareFC);
    if (!pCompare)
        return true;
    return GetFormHealth() != pCompare->GetFormHealth() ? true : false;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x004B2460 XB1.2.1 0x8282F428 PC1.2 0x0046C940 PC1.1 0x0077DD90 PC1.0 0x007FF000 XB1.0 ?.
UInt32 TESHealthForm::GetFormHealth()
{
    return iHealth;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0046CA20 XB1.2.1 0x82194F98 PC1.2 0x0046C910 PC1.1 0x00466520 PC1.0 0x00466570 XB1.0 ?.
UInt32 TESHealthForm::GetFormHealth(TESForm* apForm)
{
    TESHealthForm* pComponent = dynamic_cast<TESHealthForm*>(apForm);
    if (pComponent)
        return pComponent->GetFormHealth();
    return 0;
}
