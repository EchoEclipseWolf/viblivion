// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/TESSigilStone.cpp).
#include <malloc.h>
#ifdef VIBLIVION_OBSE
#include "TESShared/Magic/MagicExtensions.h"
#endif
#include "TESShared/TESFile.h"
#include "TESShared/TESObjectMISC.h"
#include "TESShared/TESScript.h"
#include "TESShared/TESSigilStone.h"
#include <string.h>
#include "TESShared/TESContainer.h"
#include "TESShared/TESDataHandler.h"
#include "TESShared/TESLevItem.h"
#include "TESShared/TESLevSpell.h"
#include "TESShared/TESObjectREFR.h"

// FUNCTION PC1.2.1 0x004BB8A0 XB1.2.1 0x821EF670 PC1.2 0x004BB5D0 PC1.1 0x004B28D0 PC1.0 0x004B2A10 XB1.0 ?.
TESSigilStone::TESSigilStone()
{
    SetFormType(SGST_ID);
    TESForm::InitializeData();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x004BB780 XB1.2.1 ? PC1.2 F0x004AFD90 PC1.1 F0x004B27B0 PC1.0 F0x004A8350 XB1.0 ?.
void TESSigilStone::InitializeData()
{
    TESForm::InitializeData();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004BB790 XB1.2.1 0x821EF810 PC1.2 0x004BB4C0 PC1.1 0x004B27C0 PC1.0 0x004B2900 XB1.0 ?.
void TESSigilStone::ClearData()
{
    RemoveAllEffects();
    TESForm::ClearData();
}

// Name src: EXE. Args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004BBA30 XB1.2.1 0x821EF848 PC1.2 0x004BB760 PC1.1 0x004B2A30 PC1.0 0x004B2B70 XB1.0 ?.
bool TESSigilStone::Load(TESFile* apFile)
{
    if ((UInt8)apFile->GetTESForm() != SGST_ID)
        return false;
    LoadForm(apFile);
    SetInitialized(0);
    for (SInt32 chunkid = apFile->GetTESChunk(); chunkid; chunkid = apFile->GetTESChunk())
    {
#ifdef VIBLIVION_OBSE
        bool more;
        if (MagicExtensions::ApplyEffectEntry(this, apFile, more)) {
            if (more) continue;
            break;
        }
#endif
        switch (chunkid)
        {
        case 'ATAD':
            LoadData(apFile, 0, 0);
            break;
        case 'DIDE':
            {
                char* pMessage = (char*)_alloca(apFile->GetChunkSize());
                apFile->GetChunkData(pMessage, 0x200);
                SetFormEditorID(pMessage);
            }
            break;
        case 'IRCS':
            {
                UInt32 tempint = 0;
                apFile->GetChunkData(tempint);
                pFormScript = (Script*)(uintptr_t)tempint;
                TESScriptableForm::InitItem(this);
            }
            break;
        case 'LLUF':
            TESFullName::LoadFullNameChunk(this, apFile);
            break;
        case 'NOCI':
            TESTexture::LoadTextureChunk(this, apFile);
            break;
        case 'DIFE':
            EffectItemList::Load(apFile, GetFullName());
            break;
        case 'LDOM':
        case 'BDOM':
        case 'TDOM':
            TESModel::LoadModelChunk(this, apFile);
            break;
        }
        if (!apFile->NextChunk())
            break;
    }
    return true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004BB7B0 XB1.2.1 0x821EFA70 PC1.2 0x004BB4E0 PC1.1 0x004B27E0 PC1.0 0x004B2920 XB1.0 ?.
void TESSigilStone::Save()
{
    StartForm();
    TESFullName::Save();
    TESModel::Save(MODL_ID, MODB_ID, MODT_ID);
    TESTexture::Save(ICON_ID);
    TESScriptableForm::Save();
    EffectItemList::Save();
    SaveData(0, 0);
    CloseForm();
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004BB810 XB1.2.1 0x821EFB28 PC1.2 0x004BB540 PC1.1 0x004B2840 PC1.0 0x004B2980 XB1.0 ?.
void TESSigilStone::Copy(TESForm* apCopy)
{
    TESSigilStone* pSigilStone = dynamic_cast<TESSigilStone*>(apCopy);
    if (pSigilStone)
    {
        TESObjectMISC::Copy(apCopy);
        EffectItemList::Copy(pSigilStone);
    }
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004BB850 XB1.2.1 0x821EFB88 PC1.2 0x004BB580 PC1.1 0x004B2880 PC1.0 0x004B29C0 XB1.0 ?.
bool TESSigilStone::Compare(TESForm* apCompare)
{
    TESSigilStone* pcomp = dynamic_cast<TESSigilStone*>(apCompare);
    if (!pcomp)
        return true;
    else if (TESObjectMISC::Compare(pcomp))
        return true;
    else
        return EffectItemList::Compare(pcomp) ? true : false;
}

// FUNCTION PC1.2.1 0x004BB960 XB1.2.1 ? PC1.2 0x004BB690 PC1.1 0x004B2980 PC1.0 0x004B2AC0 XB1.0 ?.
TESSigilStone::~TESSigilStone()
{
    RemoveAllEffects();
    TESForm::ClearData();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004BB780 XB1.2.1 ? PC1.2 0x004AFD90 PC1.1 0x004B27B0 PC1.0 0x004A8350 XB1.0 ?.
void TESLevItem::InitializeData()
{
    TESForm::InitializeData();
}
