// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/TESQualityForm.cpp).
#include "TESShared/TESForm.h"
#include "TESShared/TESQualityForm.h"

#if OBLIVION_VERSION >= OBLIVION_1_2_0214
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0046AFC0 XB1.2.1 ? PC1.2 0x0046AEC0 PC1.1 - PC1.0 - XB1.0 -.
UInt8 TESQualityForm::GetFormQuality()
{
    return (UInt8)cQuality;
}
#endif

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x00470590 XB1.2.1 0x82196EA8 PC1.2 0x0046E1F0 PC1.1 F0x00469A20 PC1.0 F0x00469B30 XB1.0 ?.
void TESQualityForm::InitializeDataComponent()
{
    cQuality = 0.0f;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0046E300 XB1.2.1 ? PC1.2 0x0046E200 PC1.1 0x00467A40 PC1.0 0x00467AA0 XB1.0 ?.
TESQualityForm::TESQualityForm()
{
    cQuality = 0.0f;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0046E2F0 XB1.2.1 ? PC1.2 0x0046E1E0 PC1.1 0x00467970 PC1.0 0x004679D0 XB1.0 ?.
TESQualityForm::~TESQualityForm()
{
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0046E310 XB1.2.1 0x82196EB8 PC1.2 0x0046E210 PC1.1 0x00467980 PC1.0 0x004679E0 XB1.0 ?.
void TESQualityForm::CopyComponent(BaseFormComponent* apCopyFC)
{
    TESQualityForm* pCopy = dynamic_cast<TESQualityForm*>(apCopyFC);
    if (pCopy)
        SetFormQuality(pCopy->GetFormQuality());
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0046E370 XB1.2.1 0x82196F30 PC1.2 0x0046E270 PC1.1 0x004679C0 PC1.0 0x00467A20 XB1.0 ?.
bool TESQualityForm::CompareComponent(BaseFormComponent* apCompareFC)
{
    TESQualityForm* pCompare = dynamic_cast<TESQualityForm*>(apCompareFC);
    if (!pCompare)
        return true;
    return GetFormQuality() != pCompare->GetFormQuality() ? true : false;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0046E3F0 XB1.2.1 0x82196FC8 PC1.2 0x0046E2F0 PC1.1 0x00467A10 PC1.0 0x00467A70 XB1.0 ?.
UInt8 TESQualityForm::GetFormQuality(TESForm* apForm)
{
    TESQualityForm* pComponent = dynamic_cast<TESQualityForm*>(apForm);
    if (pComponent)
        return pComponent->GetFormQuality();
    return 0xFF;
}
