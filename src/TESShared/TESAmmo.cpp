// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/TESAmmo.cpp).
#include "BSHavok/bhkRigidBody.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiNode.h"
#include <malloc.h>
#include "TESShared/MessageHandler.h"
#include <string.h>
#include "TESShared/BSString.h"
#include "TESShared/Magic/EnchantmentItem.h"
#include "TESShared/Magic/MagicSystem.h"
#include "TESShared/Settings/Setting.h"
#include "TESShared/TESAmmo.h"
#include "TESShared/TESFile.h"
#include "TESShared/TESObjectREFR.h"
#include "TESShared/TESObjectWEAP.h"
#include "TESShared/TESObjectMISC.h"

// INIT PC1.2.1 0x009E0710 XB1.2.1 ? PC1.2 0x009E0430 PC1.1 0x009A8DD0 PC1.0 0x0099F350 XB1.0 ?.
// DEST PC1.2.1 0x00A1AA40 XB1.2.1 ? PC1.2 0x00A1A760 PC1.1 0x009F1120 PC1.0 0x009DFAA0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B35588 XB1.2.1 ? PC1.2 0x00B35588 PC1.1 0x00AF1C04 PC1.0 0x00AD9FEC XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> iMaxArrowsInQuiver("iMaxArrowsInQuiver", 20);

// FUNCTION PC1.2.1 0x004A92F0 XB1.2.1 0x821D9850 PC1.2 0x004A9060 PC1.1 0x004A1AB0 PC1.0 0x004A1C00 XB1.0 ?.
TESAmmo::~TESAmmo()
{
    TESForm::ClearData();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004A8FE0 XB1.2.1 0x821D9958 PC1.2 0x004A8D50 PC1.1 0x004A1740 PC1.0 0x004A1890 XB1.0 ?.
void TESAmmo::InitializeData()
{
    memset(&data, 0, sizeof(data));
    TESForm::InitializeData();
    SetCastingType(MagicSystem::WHEN_STRIKES);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004A9000 XB1.2.1 0x821D9998 PC1.2 0x004A8D70 PC1.1 0x004A1760 PC1.0 0x004A18B0 XB1.0 ?.
void TESAmmo::InitItem()
{
    if (!GetInitialized())
    {
        TESEnchantableForm::InitItem(this);
        SetInitialized(1);
    }
}

// Name src: EXE. Args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004A9030 XB1.2.1 0x821D99E8 PC1.2 0x004A8DA0 PC1.1 0x004A1790 PC1.0 0x004A18E0 XB1.0 ?.
bool TESAmmo::Load(TESFile* apFile)
{
    if ((UInt8)apFile->GetTESForm() != AMMO_ID)
        return false;
    LoadForm(apFile);
    SetInitialized(0);
    for (SInt32 chunkid = apFile->GetTESChunk(); chunkid; chunkid = apFile->GetTESChunk())
    {
        switch (chunkid)
        {
        case 'ATAD':
            LoadData(apFile, &data, 8);
            break;
        case 'DIDE':
            {
                char* pMessage = (char*)_alloca(apFile->GetChunkSize());
                apFile->GetChunkData(pMessage, 0x200);
                SetFormEditorID(pMessage);
            }
            break;
        case 'LLUF':
            TESFullName::LoadFullNameChunk(this, apFile);
            break;
        case 'MANE':
            {
                UInt32 tempint = 0;
                apFile->GetChunkData(tempint);
                SetFormEnchanting((EnchantmentItem*)(uintptr_t)tempint);
            }
            break;
        case 'MANA':
            {
                UInt16 stempval = 0;
                apFile->GetChunkData(stempval);
                iAmountofEnchantment = stempval;
            }
            break;
        case 'NOCI':
            TESTexture::LoadTextureChunk(this, apFile);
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
// FUNCTION PC1.2.1 0x004A8F00 XB1.2.1 0x821D9C18 PC1.2 0x004A8C70 PC1.1 0x004A1920 PC1.0 0x004A1A70 XB1.0 ?.
void TESAmmo::Save()
{
    StartForm();
    TESFullName::Save();
    TESModel::Save(MODL_ID, MODB_ID, MODT_ID);
    TESTexture::Save(ICON_ID);
    TESEnchantableForm::Save();
    SaveData(&data, sizeof(data));
    CloseForm();
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004A91D0 XB1.2.1 0x821D9CA0 PC1.2 0x004A8F40 PC1.1 0x004A1980 PC1.0 0x004A1AD0 XB1.0 ?.
void TESAmmo::Copy(TESForm* apCopy)
{
    TESAmmo* pCopy = dynamic_cast<TESAmmo*>(apCopy);
    if (pCopy)
    {
        CopyAllComponents(apCopy);
        data = pCopy->data;
        SetFormType(pCopy->GetFormType());
    }
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004A9220 XB1.2.1 0x821D9D18 PC1.2 0x004A8F90 PC1.1 0x004A19D0 PC1.0 0x004A1B20 XB1.0 ?.
bool TESAmmo::Compare(TESForm* apCompare)
{
    TESAmmo* pComp = dynamic_cast<TESAmmo*>(apCompare);
    if (!pComp)
        return true;
    else if (CompareAllComponents(pComp))
        return true;
    else
        return memcmp(&data, &pComp->data, sizeof(data)) ? true : false;
}

// Hides the arrows in the quiver model beyond the stack count.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004A9560 XB1.2.1 0x821D9DD0 PC1.2 0x004A92D0 PC1.1 0x004A1BE0 PC1.0 0x004A1D30 XB1.0 ?.
NiAVObject* TESAmmo::Clone3D(TESObjectREFR* pRequester, bool deepCopy)
{
    NiNode* root = (NiNode*)TESBoundObject::Clone3D(pRequester, deepCopy);
    SInt32 icount = pRequester ? pRequester->GetExtra()->GetCount() : 1;
    if (root && icount < iMaxArrowsInQuiver.uValue.i)
    {
        if (icount == 1)
        {
            NiAVObject* pobj = root->GetObjectByName("ArrowQuiver");
            if (pobj)
                pobj->GetParent()->DetachChild(pobj);
            bhkRigidBody::RemoveAllActionConstraints(root);
        }
        else
        {
            for (SInt32 n = icount; root && n < iMaxArrowsInQuiver.uValue.i; n++)
            {
                BSStringT<char> arrowName;
                arrowName.SPrintF("Arrow%d", n);
                NiAVObject* pchild = root->GetObjectByName(arrowName.m_data);
                if (pchild)
                    pchild->GetParent()->DetachChild(pchild);
            }
        }
    }
    return root;
}

// Name src: EXE. Args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004A9410 XB1.2.1 0x821DA028 PC1.2 0x004A9160 PC1.1 0x004A1BB0 PC1.0 0x004A1D00 XB1.0 ?.
// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004A8F60 XB1.2.1 ? PC1.2 0x004A8CD0 PC1.1 0x004A1A30 PC1.0 0x004A1B80 XB1.0 ?.
UInt16 TESAmmo::GetSaveSize(UInt32 aiFlags)
{
    UInt16 isize = TESForm::GetSaveSize(aiFlags);
    isize = static_cast<UInt16>(isize + TESValueForm::GetSaveSize(aiFlags));
    return isize;
}

// Name src: EXE. Args src: OR PDB.
// FUNCTION PC1.2.1 0x004A93F0 XB1.2.1 0x821DA038 PC1.2 0x004A9180 PC1.1 0x004A1BC0 PC1.0 0x004A1D10 XB1.0 ?.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004A8F90 XB1.2.1 0x821D9F40 PC1.2 0x004A8D00 PC1.1 0x004A1A60 PC1.0 0x004A1BB0 XB1.0 ?.
void TESAmmo::SaveGame(UInt32 aiFlags)
{
    TESForm::SaveGame(aiFlags);
    TESValueForm::SaveGame(aiFlags);
}

// Name src: EXE. Args src: OR PDB.
// FUNCTION PC1.2.1 0x004A9420 XB1.2.1 0x821DA030 PC1.2 0x004A9170 PC1.1 0x004A1BD0 PC1.0 0x004A1D20 XB1.0 ?.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004A8FB0 XB1.2.1 0x821D9FA0 PC1.2 0x004A8D20 PC1.1 0x004A1A80 PC1.0 0x004A1BD0 XB1.0 ?.
void TESAmmo::LoadGame(UInt32 aiFlags, UInt32 aiCurrentFlags)
{
    TESForm::LoadGame(aiFlags, aiCurrentFlags);
    TESValueForm::LoadGame(aiFlags, aiCurrentFlags);
}


// FUNCTION PC1.2.1 0x004A9430 XB1.2.1 0x821D96A0 PC1.2 0x004A91A0 PC1.1 0x004A1D30 PC1.0 0x004A1E80 XB1.0 ?.
TESAmmo::TESAmmo()
{
    SetFormType(AMMO_ID);
    memset(&data, 0, sizeof(data));
    TESForm::InitializeData();
    SetCastingType(MagicSystem::WHEN_STRIKES);
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004B4560 XB1.2.1 ? PC1.2 0x004B9320 PC1.1 0x004ABDF0 PC1.0 F0x004ABFE0 XB1.0 ?.
UInt16 TESObjectMISC::GetSaveSize(UInt32 aiFlags)
{
    UInt16 isize = TESForm::GetSaveSize(aiFlags);
    isize = static_cast<UInt16>(isize + TESValueForm::GetSaveSize(aiFlags));
    return isize;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004B95B0 XB1.2.1 0x821E6438 PC1.2 0x004B42A0 PC1.1 0x004B0AB0 PC1.0 0x004B0C20 XB1.0 ?.
void TESObjectMISC::SaveGame(UInt32 aiFlags)
{
    TESForm::SaveGame(aiFlags);
    TESValueForm::SaveGame(aiFlags);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004B95D0 XB1.2.1 0x821E6498 PC1.2 0x004B42C0 PC1.1 0x004ABE20 PC1.0 0x004B0C40 XB1.0 ?.
void TESObjectMISC::LoadGame(UInt32 aiFlags, UInt32 aiCurrentFlags)
{
    TESForm::LoadGame(aiFlags, aiCurrentFlags);
    TESValueForm::LoadGame(aiFlags, aiCurrentFlags);
}
