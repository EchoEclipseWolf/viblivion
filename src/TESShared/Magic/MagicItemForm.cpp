// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/Magic/MagicItemForm.cpp).
#include <malloc.h>
#ifdef VIBLIVION_OBSE
#include "TESShared/Magic/MagicExtensions.h"
#endif
#include "TESShared/MessageHandler.h"
#include <string.h>
#include "TESShared/Magic/MagicItemForm.h"
#include "TESShared/Magic/MagicItemObject.h"
#ifdef XENON
#include "TESShared/Magic/SpellItem.h"
#include "TESShared/Magic/EnchantmentItem.h"
#endif
#include "TESShared/TESFile.h"

// FUNCTION PC1.2.1 0x00418E90 XB1.2.1 ? PC1.2 0x00418D50 PC1.1 0x00417C90 PC1.0 0x00417EC0 XB1.0 ?.
// FUNCTION PC1.2.1 0x004194E0 XB1.2.1 0x8212C578 PC1.2 0x00419360 PC1.1 0x00418290 PC1.0 0x00418450 XB1.0 ?.
MagicItemForm::MagicItemForm()
{
}

// FUNCTION PC1.2.1 0x00419550 XB1.2.1 0x8212C620 PC1.2 0x004193D0 PC1.1 0x004182F0 PC1.0 0x004184B0 XB1.0 ?.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0041B1B0 XB1.2.1 0x8212F4A0 PC1.2 0x0041AF70 PC1.1 0x00419DD0 PC1.0 0x00419F20 XB1.0 ?.
void MagicItemForm::Save()
{
    StartForm();
    TESFullName::Save();
    SaveMagicItemComponents();
#ifdef XENON
    // The Xbox writes the data block little-endian: swap it around the chunk write.
    SpellItem* pSpell = dynamic_cast<SpellItem*>(this);
    EnchantmentItem* pEnchantment = dynamic_cast<EnchantmentItem*>(this);
    if (pSpell)
    {
        UInt32* puiData = (UInt32*)&pSpell->data;
        puiData[0] = __loadwordbytereverse(0, puiData + 0);
        puiData[1] = __loadwordbytereverse(0, puiData + 1);
        puiData[2] = __loadwordbytereverse(0, puiData + 2);
        TESForm::AddChunk((CHUNK_ID)GetChunkID(), puiData, GetDataSize());
        puiData[0] = __loadwordbytereverse(0, puiData + 0);
        puiData[1] = __loadwordbytereverse(0, puiData + 1);
        puiData[2] = __loadwordbytereverse(0, puiData + 2);
    }
    else if (pEnchantment)
    {
        UInt32* puiData = (UInt32*)&pEnchantment->data;
        puiData[0] = __loadwordbytereverse(0, puiData + 0);
        puiData[1] = __loadwordbytereverse(0, puiData + 1);
        puiData[2] = __loadwordbytereverse(0, puiData + 2);
        TESForm::AddChunk((CHUNK_ID)GetChunkID(), puiData, GetDataSize());
        puiData[0] = __loadwordbytereverse(0, puiData + 0);
        puiData[1] = __loadwordbytereverse(0, puiData + 1);
        puiData[2] = __loadwordbytereverse(0, puiData + 2);
    }
#else
    TESForm::AddChunk((CHUNK_ID)GetChunkID(), GetData(), GetDataSize());
#endif
    EffectItemList::Save();
    CloseForm();
}

// Name src: EXE. Args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0041B2D0 XB1.2.1 0x8212F5C0 PC1.2 0x0041B090 PC1.1 0x00419EE0 PC1.0 0x0041A030 XB1.0 ?.
bool MagicItemForm::Load(TESFile* apFile)
{
    LoadForm(apFile);
    for (UInt32 echunkid = apFile->GetTESChunk(); echunkid; echunkid = apFile->GetTESChunk())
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
// FUNCTION PC1.2.1 0x0041B210 XB1.2.1 0x8212F820 PC1.2 0x0041AFD0 PC1.1 0x00419E20 PC1.0 0x00419F70 XB1.0 ?.
bool MagicItemForm::Compare(TESForm* apCompare)
{
    MagicItemForm* pmagicItem = dynamic_cast<MagicItemForm*>(apCompare);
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
// FUNCTION PC1.2.1 0x0041B280 XB1.2.1 0x8212F8D0 PC1.2 0x0041B040 PC1.1 0x00419E90 PC1.0 0x00419FE0 XB1.0 ?.
void MagicItemForm::Copy(TESForm* apCopy)
{
    MagicItemForm* pmagicItem = dynamic_cast<MagicItemForm*>(apCopy);
    if (pmagicItem)
    {
        CopyAllComponents(apCopy);
        CopyMagicItemData(pmagicItem);
        EffectItemList::Copy(pmagicItem);
    }
}

