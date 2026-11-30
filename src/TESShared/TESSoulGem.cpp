// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/TESSoulGem.cpp).
#include <malloc.h>
#include "TESShared/Settings/Setting.h"
#include "TESShared/TESFile.h"
#include "TESShared/TESObjectMISC.h"
#include "TESShared/TESScript.h"
#include "TESShared/TESSigilStone.h"
#include "TESShared/TESSoulGem.h"
#include "TESShared/ExtraDataList.h"

// ---- settings this TU defines (initializer order) ----
// INIT PC1.2.1 0x009E2910 XB1.2.1 ? PC1.2 0x009E2630 PC1.1 0x009AC640 PC1.0 0x009A1B40 XB1.0 ?.
// DEST PC1.2.1 0x00A1B740 XB1.2.1 ? PC1.2 0x00A1B460 PC1.1 0x009F1C10 PC1.0 0x009E0590 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B35B3C XB1.2.1 ? PC1.2 0x00B35B3C PC1.1 0x00AF2DE0 PC1.0 0x00ADAD38 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> TESSoulGem::sSoulLevelNamePetty("sSoulLevelNamePetty", "Petty");
// INIT PC1.2.1 0x009E2930 XB1.2.1 ? PC1.2 0x009E2650 PC1.1 0x009AC660 PC1.0 0x009A1B60 XB1.0 ?.
// DEST PC1.2.1 0x00A1B750 XB1.2.1 ? PC1.2 0x00A1B470 PC1.1 0x009F1C20 PC1.0 0x009E05A0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B35B44 XB1.2.1 ? PC1.2 0x00B35B44 PC1.1 0x00AF2DB0 PC1.0 0x00ADAD40 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> TESSoulGem::iSoulLevelValuePetty("iSoulLevelValuePetty", 250);
// INIT PC1.2.1 0x009E2950 XB1.2.1 ? PC1.2 0x009E2670 PC1.1 0x009AC680 PC1.0 0x009A1B80 XB1.0 ?.
// DEST PC1.2.1 0x00A1B760 XB1.2.1 ? PC1.2 0x00A1B480 PC1.1 0x009F1C30 PC1.0 0x009E05B0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B35B4C XB1.2.1 ? PC1.2 0x00B35B4C PC1.1 0x00AF2DC0 PC1.0 0x00ADAD50 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> TESSoulGem::sSoulLevelNameLesser("sSoulLevelNameLesser", "Lesser");
// INIT PC1.2.1 0x009E2970 XB1.2.1 ? PC1.2 0x009E2690 PC1.1 0x009AC6A0 PC1.0 0x009A1BA0 XB1.0 ?.
// DEST PC1.2.1 0x00A1B770 XB1.2.1 ? PC1.2 0x00A1B490 PC1.1 0x009F1C40 PC1.0 0x009E05C0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B35B54 XB1.2.1 ? PC1.2 0x00B35B54 PC1.1 0x00AF2DD8 PC1.0 0x00ADAD48 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> TESSoulGem::iSoulLevelValueLesser("iSoulLevelValueLesser", 500);
// INIT PC1.2.1 0x009E2990 XB1.2.1 ? PC1.2 0x009E26B0 PC1.1 0x009AC6C0 PC1.0 0x009A1BC0 XB1.0 ?.
// DEST PC1.2.1 0x00A1B780 XB1.2.1 ? PC1.2 0x00A1B4A0 PC1.1 0x009F1C50 PC1.0 0x009E05D0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B35B5C XB1.2.1 ? PC1.2 0x00B35B5C PC1.1 0x00AF2D9C PC1.0 0x00ADAD58 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> TESSoulGem::sSoulLevelNameCommon("sSoulLevelNameCommon", "Common");
// INIT PC1.2.1 0x009E29B0 XB1.2.1 ? PC1.2 0x009E26D0 PC1.1 0x009AC6E0 PC1.0 0x009A1BE0 XB1.0 ?.
// DEST PC1.2.1 0x00A1B790 XB1.2.1 ? PC1.2 0x00A1B4B0 PC1.1 0x009F1C60 PC1.0 0x009E05E0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B35B64 XB1.2.1 ? PC1.2 0x00B35B64 PC1.1 0x00AF2DF4 PC1.0 0x00ADAD70 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> TESSoulGem::iSoulLevelValueCommon("iSoulLevelValueCommon", 1000);
// INIT PC1.2.1 0x009E29D0 XB1.2.1 ? PC1.2 0x009E26F0 PC1.1 0x009AC700 PC1.0 0x009A1C00 XB1.0 ?.
// DEST PC1.2.1 0x00A1B7A0 XB1.2.1 ? PC1.2 0x00A1B4C0 PC1.1 0x009F1C70 PC1.0 0x009E05F0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B35B6C XB1.2.1 ? PC1.2 0x00B35B6C PC1.1 0x00AF2D6C PC1.0 0x00ADAD68 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> TESSoulGem::sSoulLevelNameGreater("sSoulLevelNameGreater", "Greater");
// INIT PC1.2.1 0x009E29F0 XB1.2.1 ? PC1.2 0x009E2710 PC1.1 0x009AC720 PC1.0 0x009A1C20 XB1.0 ?.
// DEST PC1.2.1 0x00A1B7B0 XB1.2.1 ? PC1.2 0x00A1B4D0 PC1.1 0x009F1C80 PC1.0 0x009E0600 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B35B74 XB1.2.1 ? PC1.2 0x00B35B74 PC1.1 0x00AF2DC8 PC1.0 0x00ADAD30 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> TESSoulGem::iSoulLevelValueGreater("iSoulLevelValueGreater", 2000);
// INIT PC1.2.1 0x009E2A10 XB1.2.1 ? PC1.2 0x009E2730 PC1.1 0x009AC740 PC1.0 0x009A1C40 XB1.0 ?.
// DEST PC1.2.1 0x00A1B7C0 XB1.2.1 ? PC1.2 0x00A1B4E0 PC1.1 0x009F1C90 PC1.0 0x009E0610 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B35B7C XB1.2.1 ? PC1.2 0x00B35B7C PC1.1 0x00AF2D7C PC1.0 0x00ADAD60 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> TESSoulGem::sSoulLevelNameGrand("sSoulLevelNameGrand", "Grand");
// INIT PC1.2.1 0x009E2A30 XB1.2.1 ? PC1.2 0x009E2750 PC1.1 0x009AC760 PC1.0 0x009A1C60 XB1.0 ?.
// DEST PC1.2.1 0x00A1B7D0 XB1.2.1 ? PC1.2 0x00A1B4F0 PC1.1 0x009F1CA0 PC1.0 0x009E0620 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B35B84 XB1.2.1 ? PC1.2 0x00B35B84 PC1.1 0x00AF2DA4 PC1.0 0x00ADAD28 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> TESSoulGem::iSoulLevelValueGrand("iSoulLevelValueGrand", 3000);

// FUNCTION PC1.2.1 0x004BBBE0 XB1.2.1 0x821EFC28 PC1.2 0x004BB910 PC1.1 0x004B2BE0 PC1.0 0x004B2D20 XB1.0 ?.
TESSoulGem::~TESSoulGem()
{
    TESForm::ClearData();
}

// FUNCTION PC1.2.1 0x004BBD10 XB1.2.1 0x821EFC28 PC1.2 0x004BBA40 PC1.1 0x004B2FF0 PC1.0 0x004B3130 XB1.0 ?.
TESSoulGem::TESSoulGem()
{
    SetFormType(SLGM_ID);
    cCurrentSoul = 0;
    cSoulCapacity = 0;
    TESForm::InitializeData();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004BBC70 XB1.2.1 0x821EFD80 PC1.2 0x004BB9A0 PC1.1 0x004B2C60 PC1.0 0x004B2DA0 XB1.0 ?.
void TESSoulGem::InitializeData()
{
    cCurrentSoul = 0;
    cSoulCapacity = 0;
    TESForm::InitializeData();
}

// Name src: EXE. Args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004BBDC0 XB1.2.1 0x821EFD90 PC1.2 0x004BBAF0 PC1.1 0x004B2C70 PC1.0 0x004B2DB0 XB1.0 ?.
bool TESSoulGem::Load(TESFile* apFile)
{
    if ((UInt8)apFile->GetTESForm() != SLGM_ID)
        return false;
    LoadForm(apFile);
    SetInitialized(0);
    for (SInt32 chunkid = apFile->GetTESChunk(); chunkid; chunkid = apFile->GetTESChunk())
    {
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
        case 'LUOS':
            if (apFile->GetChunkSize() == 1)
                apFile->GetChunkData(&cCurrentSoul, 1);
            break;
        case 'PCLS':
            if (apFile->GetChunkSize() == 1)
                apFile->GetChunkData(&cSoulCapacity, 1);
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
// FUNCTION PC1.2.1 0x004BBC80 XB1.2.1 0x821EFFE8 PC1.2 0x004BB9B0 PC1.1 0x004B2E30 PC1.0 0x004B2F70 XB1.0 ?.
void TESSoulGem::Save()
{
    StartForm();
    TESFullName::Save();
    TESModel::Save(MODL_ID, MODB_ID, MODT_ID);
    TESTexture::Save(ICON_ID);
    TESScriptableForm::Save();
    // The value and weight components fill the DATA subrecord.
    SaveData(0, 0);
    AddChunk(SOUL_ID, &cCurrentSoul, 1);
    AddChunk(SLCP_ID, &cSoulCapacity, 1);
    CloseForm();
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004BBF90 XB1.2.1 0x821F00C0 PC1.2 0x004BBCC0 PC1.1 0x004B2EB0 PC1.0 0x004B2FF0 XB1.0 ?.
void TESSoulGem::Copy(TESForm* apCopy)
{
    TESSoulGem* psoulgem = dynamic_cast<TESSoulGem*>(apCopy);
    if (psoulgem)
    {
        TESObjectMISC::Copy(apCopy);
        SetSoul(psoulgem->GetSoul());
        SetSoulCapacity(psoulgem->GetSoulCapacity());
    }
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004BBFD0 XB1.2.1 0x821F0128 PC1.2 0x004BBD00 PC1.1 0x004B2EF0 PC1.0 0x004B3030 XB1.0 ?.
bool TESSoulGem::Compare(TESForm* apCompare)
{
    TESSoulGem* pcomp = dynamic_cast<TESSoulGem*>(apCompare);
    if (!pcomp)
        return true;
    else if (TESObjectMISC::Compare(pcomp))
        return true;
    else if (cCurrentSoul != pcomp->cCurrentSoul)
        return true;
    else
        return cSoulCapacity != pcomp->cSoulCapacity ? true : false;
}

// GLOBAL PC1.2.1 0x00B38D98 XB1.2.1 ? PC1.2 0x00B38D98 PC1.1 0x00AF77B0 PC1.0 0x00ADE810 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sNone;

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004BC020 XB1.2.1 ? PC1.2 0x004BBD50 PC1.1 0x004B2F40 PC1.0 0x004B3080 XB1.0 ?.
const char* TESSoulGem::GetSoulLevelName(SOUL_LEVEL aeVal)
{
    const char* pretval = 0;
    switch (aeVal)
    {
    case SOUL_NONE: pretval = sNone.String(); break;
    case SOUL_PETTY: pretval = TESSoulGem::sSoulLevelNamePetty.String(); break;
    case SOUL_LESSER: pretval = TESSoulGem::sSoulLevelNameLesser.String(); break;
    case SOUL_COMMON: pretval = TESSoulGem::sSoulLevelNameCommon.String(); break;
    case SOUL_GREATER: pretval = TESSoulGem::sSoulLevelNameGreater.String(); break;
    case SOUL_GRAND: pretval = TESSoulGem::sSoulLevelNameGrand.String(); break;
    }
    return pretval;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004BC070 XB1.2.1 0x821F01D0 PC1.2 0x004BBDA0 PC1.1 0x004B2F90 PC1.0 0x004B30D0 XB1.0 ?.
SInt32 TESSoulGem::GetSoulLevelValue(SOUL_LEVEL aeVal)
{
    SInt32 iretval = 0;
    switch (aeVal)
    {
    case SOUL_NONE: iretval = 0; break;
    case SOUL_PETTY: iretval = TESSoulGem::iSoulLevelValuePetty.uValue.i; break;
    case SOUL_LESSER: iretval = TESSoulGem::iSoulLevelValueLesser.uValue.i; break;
    case SOUL_COMMON: iretval = TESSoulGem::iSoulLevelValueCommon.uValue.i; break;
    case SOUL_GREATER: iretval = TESSoulGem::iSoulLevelValueGreater.uValue.i; break;
    case SOUL_GRAND: iretval = TESSoulGem::iSoulLevelValueGrand.uValue.i; break;
    }
    return iretval;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void TESSoulGem::SetSoulCapacity(SOUL_LEVEL aeCapacity)
{
    this->cSoulCapacity = aeCapacity;
}
