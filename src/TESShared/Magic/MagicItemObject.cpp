// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/Magic/MagicItemObject.cpp).
#include <malloc.h>
#ifdef VIBLIVION_OBSE
#include "TESShared/Magic/MagicExtensions.h"
#endif
#include "TESShared/MessageHandler.h"
#include <string.h>
#include "TESShared/Magic/MagicItemObject.h"
#include "TESShared/TESFile.h"
#ifdef XENON
#include "TESShared/Magic/AlchemyItem.h"
#endif
// The compiler-generated members of MagicItemObject and MagicItemForm are emitted
// with the concrete magic items that derive from them.

// FUNCTION PC1.2.1 0x004127E0 XB1.2.1 0x821249E0 PC1.2 0x004127B0 PC1.1 0x004120A0 PC1.0 0x00412200 XB1.0 ?.
// FUNCTION PC1.2.1 0x00412B50 XB1.2.1 0x82124930 PC1.2 0x00412BE0 PC1.1 0x00412420 PC1.0 0x004125D0 XB1.0 ?.
MagicItemObject::MagicItemObject()
{
}

// FUNCTION PC1.2.1 0x00412BC0 XB1.2.1 0x82124A48 PC1.2 0x00412C50 PC1.1 0x00412480 PC1.0 0x00412630 XB1.0 ?.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0041B490 XB1.2.1 0x8212F948 PC1.2 0x0041B250 PC1.1 0x0041A050 PC1.0 0x0041A1A0 XB1.0 ?.
void MagicItemObject::Save()
{
    StartForm();
    TESFullName::Save();
    SaveMagicItemComponents();
#ifdef XENON
    // The Xbox writes the data block little-endian: swap the cost override around the chunk write.
    AlchemyItem* pAlchemy = dynamic_cast<AlchemyItem*>(this);
    IngredientItem* pIngredient = dynamic_cast<IngredientItem*>(this);
    if (pAlchemy)
    {
        pAlchemy->data.iCostOverride = __loadwordbytereverse(0, &pAlchemy->data.iCostOverride);
        TESForm::AddChunk((CHUNK_ID)GetChunkID(), &pAlchemy->data, GetDataSize());
        pAlchemy->data.iCostOverride = __loadwordbytereverse(0, &pAlchemy->data.iCostOverride);
    }
    else if (pIngredient)
    {
        pIngredient->data.iCostOverride = __loadwordbytereverse(0, &pIngredient->data.iCostOverride);
        TESForm::AddChunk((CHUNK_ID)GetChunkID(), &pIngredient->data, GetDataSize());
        pIngredient->data.iCostOverride = __loadwordbytereverse(0, &pIngredient->data.iCostOverride);
    }
#else
    TESForm::AddChunk((CHUNK_ID)GetChunkID(), GetData(), GetDataSize());
#endif
    EffectItemList::Save();
    CloseForm();
}

// Name src: EXE. Args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0041B5B0 XB1.2.1 0x8212FA40 PC1.2 0x0041B370 PC1.1 0x0041A160 PC1.0 0x0041A2B0 XB1.0 ?.
bool MagicItemObject::Load(TESFile* apFile)
{
    LoadForm(apFile);
    for (SInt32 echunkid = apFile->GetTESChunk(); echunkid; echunkid = apFile->GetTESChunk())
    {
#ifdef VIBLIVION_OBSE
        bool more;
        if (MagicExtensions::ApplyEffectEntry(this, apFile, more)) {
            if (more) continue;
            break;
        }
#endif
        switch (echunkid)
        {
        case 'DIDE':
            {
                char* pMessage = (char*)_alloca(apFile->GetChunkSize());
                apFile->GetChunkData(pMessage, 0x200);
                SetFormEditorID(pMessage);
            }
            break;
        case 'DIFE':
#if OBLIVION_VERSION < OBLIVION_1_2_0214
            EffectItemList::Load(apFile, MagicItem::GetFullName());
#else
            // 1.2 change: effect load warnings name the item by its editor ID when it has one.
            EffectItemList::Load(apFile, GetFormEditorID() && *GetFormEditorID()
                ? GetFormEditorID() : static_cast<MagicItem*>(this)->GetFullName());
#endif
            break;
        case 'LLUF':
            TESFullName::LoadFullNameChunk(this, apFile);
            break;
        }
        LoadMagicItemChunk(apFile, (CHUNK_ID)echunkid);
        if (echunkid == GetChunkID())
        {
            memset(GetData(), 0, GetDataSize());
            apFile->GetChunkData(GetData(), GetDataSize());
        }
        if (!apFile->NextChunk())
            break;
    }
    if (!EffectItemList::ItemsInList())
        Warning("Magic Item (%08X) %s has no effects defined.", GetFormID(), this->GetFullName());
    return true;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0041B4F0 XB1.2.1 0x8212FCA0 PC1.2 0x0041B2B0 PC1.1 0x0041A0A0 PC1.0 0x0041A1F0 XB1.0 ?.
bool MagicItemObject::Compare(TESForm* apCompare)
{
    MagicItemObject* pmagicItem = dynamic_cast<MagicItemObject*>(apCompare);
    if (!pmagicItem)
        return true;
    else if (CompareAllComponents(apCompare))
        return true;
    else if (CompareMagicItemData(pmagicItem))
        return true;
    else
        return EffectItemList::Compare(pmagicItem) ? true : false;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0041B560 XB1.2.1 0x8212FD50 PC1.2 0x0041B320 PC1.1 0x0041A110 PC1.0 0x0041A260 XB1.0 ?.
void MagicItemObject::Copy(TESForm* apCopy)
{
    MagicItemObject* pmagicItem = dynamic_cast<MagicItemObject*>(apCopy);
    if (pmagicItem)
    {
        CopyAllComponents(apCopy);
        CopyMagicItemData(pmagicItem);
        EffectItemList::Copy(pmagicItem);
    }
}

