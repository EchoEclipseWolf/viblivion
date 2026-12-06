// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/TESEnchantableForm.cpp).
#include "TESShared/MessageHandler.h"
#include "TESShared/Magic/EnchantmentItem.h"
#include "TESShared/Magic/SpellItem.h"
#include "TESShared/TESEnchantableForm.h"
#include "TESShared/TESForm.h"

// FUNCTION PC1.2.1 0x0046A790 XB1.2.1 ? PC1.2 0x0046A650 PC1.1 0x004644B0 PC1.0 0x00464500 XB1.0 ?.
TESEnchantableForm::TESEnchantableForm()
{
    pFormEnchanting = 0;
    iAmountofEnchantment = 0;
    eCastingType = MagicSystem::CASTING_COUNT;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0046A770 XB1.2.1 0x82191EC0 PC1.2 0x0046A630 PC1.1 0x004642A0 PC1.0 0x004642F0 XB1.0 ?.
void TESEnchantableForm::InitializeDataComponent()
{
    pFormEnchanting = 0;
    iAmountofEnchantment = 0;
    eCastingType = MagicSystem::CASTING_COUNT;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0046A7B0 XB1.2.1 0x82191ED8 PC1.2 0x0046A670 PC1.1 0x004642C0 PC1.0 0x00464310 XB1.0 ?.
void TESEnchantableForm::Save()
{
    if (pFormEnchanting)
    {
        UInt32 tempint = this->pFormEnchanting->GetFormIDForSave();
#ifdef XENON
        tempint = __loadwordbytereverse(0, &tempint);
#endif
        TESForm::AddChunk(ENAM_ID, &tempint, sizeof(tempint));
    }
    if (iAmountofEnchantment)
    {
#ifdef XENON
        // Xbox: written as a byte-swapped 16-bit value (file data is little-endian).
        UInt16 tempshort = this->iAmountofEnchantment;
        tempshort = __loadshortbytereverse(0, &tempshort);
#else
        UInt16 tempshort = this->iAmountofEnchantment;
#endif
        TESForm::AddChunk(ANAM_ID, &tempshort, sizeof(UInt16));
    }
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0046A800 XB1.2.1 0x82191F68 PC1.2 0x0046A6C0 PC1.1 0x00464310 PC1.0 0x00464360 XB1.0 ?.
void TESEnchantableForm::CopyComponent(BaseFormComponent* apCopyFC)
{
    TESEnchantableForm* pCopy = dynamic_cast<TESEnchantableForm*>(apCopyFC);
    if (pCopy)
    {
        pFormEnchanting = pCopy->pFormEnchanting;
        iAmountofEnchantment = pCopy->iAmountofEnchantment;
        eCastingType = pCopy->GetCastingType();
    }
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0046A840 XB1.2.1 0x82191FE0 PC1.2 0x0046A700 PC1.1 0x00464350 PC1.0 0x004643A0 XB1.0 ?.
bool TESEnchantableForm::CompareComponent(BaseFormComponent* apCompareFC)
{
    TESEnchantableForm* pCompare = dynamic_cast<TESEnchantableForm*>(apCompareFC);
    if (!pCompare)
        return true;
    else if (GetFormEnchanting() != pCompare->GetFormEnchanting())
        return true;
    else
        return iAmountofEnchantment != pCompare->iAmountofEnchantment ? true : false;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0046A880 XB1.2.1 0x82192070 PC1.2 0x0046A740 PC1.1 0x00464390 PC1.0 0x004643E0 XB1.0 ?.
void TESEnchantableForm::InitItem(TESForm* apOwner)
{
    if (!pFormEnchanting)
        return;
    UInt32 tempint = (UInt32)(uintptr_t)this->pFormEnchanting;
    if (apOwner)
        TESForm::AddCompileIndex(tempint, apOwner->GetFile(-1));
    pFormEnchanting = dynamic_cast<EnchantmentItem*>(TESForm::GetFormByNumericID(tempint));
    if (!pFormEnchanting)
    {
        if (apOwner)
        {
            if (apOwner->GetFormEditorIDLength())
                Warning("Unable to find enchanting (%08X) on owner object \"%s\".", tempint, apOwner->GetFormEditorID());
            else
                Warning("Unable to find enchanting (%08X) on owner object (%08X).", tempint, apOwner->GetFormID());
        }
        else
            Warning("Unable to find enchanting (%08X) on unknown owner.", tempint);
    }
    if (pFormEnchanting && apOwner && !pFormEnchanting->IsValidEnchantForObject(apOwner))
    {
        Warning("Enchanting (%08X) '%s' has invalid cast type or magic effect for object (%08X) '%s'.",
            pFormEnchanting->GetFormID(), pFormEnchanting->GetFormEditorID(), apOwner->GetFormID(), apOwner->GetFormEditorID());
        pFormEnchanting = 0;
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00484340 XB1.2.1 ? PC1.2 0x00484170 PC1.1 0x0047D150 PC1.0 0x0047D2C0 XB1.0 ?.
UInt32 TESEnchantableForm::GetFormEnchantmentAmount(TESForm* apForm)
{
    TESEnchantableForm* pEF = dynamic_cast<TESEnchantableForm*>(apForm);
    if (pEF)
        return pEF->iAmountofEnchantment;
    return 0;
}
