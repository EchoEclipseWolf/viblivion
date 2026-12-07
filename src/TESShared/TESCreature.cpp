// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/TESCreature.cpp).
#include <float.h>
#include <malloc.h>
#include "Oblivion/AI/BaseProcess.h"
#include "Oblivion/AI/Character.h"
#include "Oblivion/AI/CombatController.h"
#include "Oblivion/AI/Creature.h"
#include "Oblivion/AI/MiddleHighProcess.h"
#include "Oblivion/AI/MobileObject.h"
#include "Oblivion/AI/PlayerCharacter.h"
#include "TESShared/MessageHandler.h"
#include "SDK/BSMemory/MemoryHeap.h"
#include <stdlib.h>
#include <string.h>
#include "TESShared/InventoryChanges.h"
#include "TESShared/ModelLoader.h"
#include "TESShared/Package.h"
#include "TESShared/Settings/Setting.h"
#include "TESShared/TESCombatStyle.h"
#include "TESShared/TESCreature.h"
#include "TESShared/TESDataHandler.h"
#include "TESShared/TESDescription.h"
#include "TESShared/TESFile.h"
#include "TESShared/TESNPC.h"
#include "TESShared/TESObjectARMO.h"
#include "TESShared/TESObjectWEAP.h"
#include "TESShared/TESScript.h"
#include "TESShared/TESSound.h"
#if OBLIVION_VERSION < OBLIVION_1_2_0214
#include "TESShared/TESSaveLoadGame.h" // 1.0/1.1: InitDefaultWorn reads the save manager flag
#endif
#include <time.h>
#include "BSHavok/bhkRigidBody.h"
#include "BSHavok/bhkConvert.h"
#include <ctype.h>
#include "RHI/D3DXMath.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAVObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTPointerAllocator.h"
#include "Gamebryo2.0/CORELIBS/NiSystem/NiCriticalSection.h"
#include <hkbase/memory/hkThreadMemory.h>
#include <hkcollide/castutil/hkLinearCastInput.h>
#include <hkcollide/collector/pointcollector/hkAllCdPointCollector.h>
#include <hkdynamics/Phantom/hkShapePhantom.h>
#include <hkmath/linear/hkVector4.h>
#include <hkvisualize/hkDebugDisplay.h>
#include <intrin.h>
#include <math.h>
#include <mbstring.h>
#include <new>
#include "Oblivion/AI/Actor.h"
#include "Oblivion/AI/HighProcess.h"
#include "BSHavok/bhkRefObject.h"
#include "Oblivion/Magic/ActiveEffect.h"
#include "Oblivion/Magic/MagicProjectile.h"
#include "SDK/BSMemory/CriticalSection.h"
#include <stdexcept>
#include <stdio.h>
#include <string>
#include "TESShared/ActorValue.h"
#include "TESShared/BSSimpleList.h"
#include "TESShared/BSString.h"
#include "TESShared/DistantLODLoader.h"
#include "TESShared/ExtraDataList.h"
#include "TESShared/GamePlayFormulas.h"
#include "TESShared/Havok/TESTrapListener.h"
#include "TESShared/Magic/AlchemyItem.h"
#include "TESShared/TESActorBase.h"
#include "TESShared/TESAIForm.h"
#include "TESShared/TESContainer.h"
#include "TESShared/TESFaction.h"
#include "TESShared/TESFullName.h"
#include "TESShared/TESModel.h"
#include "TESShared/TESObjectAPPA.h"
#include "TESShared/TESObjectREFR.h"
#include "TESShared/TESObjectTREE.h"
#include "TESShared/TESSaveLoadGame.h"
#include "Types.h"
#include <vector>
#include <windows.h>
#include <xmmintrin.h>

// Damage per level of creatures whose level is relative to the player.
// GLOBAL PC1.2.1 0x00B3629C XB1.2.1 0x82A71274 PC1.2 0x00B3629C PC1.1 0x00AF44E4 PC1.0 0x00ADBBEC XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fCreatureCalcDamage;

// GLOBAL PC1.2.1 0x00B362A4 XB1.2.1 ? PC1.2 0x00B362A4 PC1.1 0x00AF44CC PC1.0 0x00ADBBD4 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fCreatureCalcCombat;

// GLOBAL PC1.2.1 0x00B362AC XB1.2.1 ? PC1.2 0x00B362AC PC1.1 0x00AF44C4 PC1.0 0x00ADBBCC XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fCreatureCalcMagic;

// GLOBAL PC1.2.1 0x00B362B4 XB1.2.1 ? PC1.2 0x00B362B4 PC1.1 0x00AF44FC PC1.0 0x00ADBC04 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fCreatureCalcStealth;

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0051CD40 XB1.2.1 ? PC1.2 0x0051CFA0 PC1.1 0x00511B90 PC1.0 0x00512110 XB1.0 ?.
TESCreature* TESCreature::GetSoundCreature()
{
    if (HasOwnCreatureSounds())
        return 0;
    return pSoundCreature;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0051CDC0 XB1.2.1 ? PC1.2 0x0051D020 PC1.1 0x00511C20 PC1.0 0x005121A0 XB1.0 ?.
CreatureSounds* TESCreature::GetCreatureSounds()
{
    if (HasOwnCreatureSounds())
        return pCreatureSounds;
    return 0;
}

// Name src: EXE. Args src: OR PDB.
// FUNCTION PC1.2.1 0x0051DD00 XB1.2.1 0x8226BDD8 PC1.2 0x0051DF60 PC1.1 0x00512F80 PC1.0 0x00513500 XB1.0 ?.
bool TESCreature::Load(TESFile* apFile)
{
    if ((UInt8)apFile->GetTESForm() != CREA_ID)
        return false;
    LoadForm(apFile);
    SetInitialized(0);
    SInt32 esoundtype = -1;
    for (SInt32 chunkid = apFile->GetTESChunk(); chunkid; chunkid = apFile->GetTESChunk())
    {
        switch (chunkid)
        {
        case 'ATAD':
            LoadData(apFile, &this->Data.eType, 6);
            break;
        case '1MAN':
            if (apFile->GetChunkSize())
            {
                char* pfilename = (char*)_alloca(apFile->GetChunkSize());
                apFile->GetChunkData(pfilename, 0);
                BloodDecalTexture.SetTextureName(pfilename);
            }
            break;
        case '0MAN':
            if (apFile->GetChunkSize())
            {
                char* pfilename = (char*)_alloca(apFile->GetChunkSize());
                apFile->GetChunkData(pfilename, 0);
                BloodSprayModel.SetModel(pfilename);
            }
            break;
        case 'DIKP':
            {
                UInt32 tempint = 0;
                apFile->GetChunkData(tempint);
                TESAIForm::AddPackage((TESPackage*)(uintptr_t)tempint);
            }
            break;
        case 'DIDE':
            {
                char* pMessage = (char*)_alloca(apFile->GetChunkSize());
                apFile->GetChunkData(pMessage, 0x200);
                SetFormEditorID(pMessage);
            }
            break;
        case 'LDOM':
        case 'BDOM':
        case 'TDOM':
            TESModel::LoadModelChunk(this, apFile);
            break;
        case 'IRCS':
            {
                UInt32 tempint = 0;
                apFile->GetChunkData(tempint);
                TESScriptableForm::pFormScript = (Script*)(uintptr_t)tempint;
                TESScriptableForm::InitItem(this);
            }
            break;
        case 'FDSC':
        case 'IDSC':
        {
            CreatureSounds* psounds = CreateCreatureSounds();
            if (psounds->LoadCreatureSound(apFile, (CREATURE_SOUND_TYPE)esoundtype, this))
                break;
            continue;
        }
        case 'LLUF':
            TESFullName::LoadFullNameChunk(this, apFile);
            break;
        case 'MANB':
            apFile->GetChunkData(fBaseScale);
            break;
        case 'MANI':
            {
                UInt32 tempint = 0;
                apFile->GetChunkData(tempint);
                TESActorBaseData::pDeathItem = (TESLevItem*)(uintptr_t)tempint;
            }
            break;
        case 'MANR':
            apFile->GetChunkData(&cHandReach, 1);
            break;
        case 'MANS':
            {
                struct { UInt32 formID; UInt32 rank; } kAIData;
                memset(&kAIData, 0, sizeof(kAIData));
                apFile->GetChunkData(&kAIData, 8);
                TESActorBaseData::SetFactionRank((TESFaction*)(uintptr_t)kAIData.formID, kAIData.rank);
            }
            break;
        case 'MANW':
            apFile->GetChunkData(fFootWeight);
            break;
        case 'MANT':
            apFile->GetChunkData(fTurnSpeed);
            break;
        case 'MANZ':
            {
                UInt32 tempint;
                apFile->GetChunkData(tempint);
                SetCombatStyle((TESCombatStyle*)(uintptr_t)tempint);
            }
            break;
        case 'OLPS':
            {
                UInt32 tempint = 0;
                apFile->GetChunkData(tempint);
                TESSpellList::AddSpell((TESForm*)(uintptr_t)tempint);
            }
            break;
        case 'RCSC':
            {
                UInt32 tempint = 0;
                apFile->GetChunkData(tempint);
                SetSoundCreature((TESCreature*)(uintptr_t)tempint);
            }
            break;
        case 'OTNC':
            {
                CONTAINER_OBJECT_FILE cfile;
                memset(&cfile, 0, sizeof(cfile));
                apFile->GetChunkData(&cfile, 8);
                TESContainer::SetContainerInitialized(0);
                TESContainer::AddObject(&cfile);
            }
            break;
        case 'SBCA':
            apFile->GetChunkData(&(TESActorBaseData::actorData), 0x10);
            break;
        case 'TDIA':
            {
                AIDATA kAIData;
                memset(&kAIData, 0, sizeof(kAIData));
                apFile->GetChunkData(&kAIData, 0xC);
                TESAIForm::SetAIData(&kAIData);
            }
            break;
        case 'TDSC':
            {
                SInt32 itemp;
                apFile->GetChunkData(itemp);
                esoundtype = itemp;
            }
            break;
        case 'ZFFK':
            TESAnimation::LoadAnimationChunk(this, apFile);
            break;
#if OBLIVION_VERSION >= OBLIVION_1_2_0214  // NIFT texture lists are new in 1.2
        case 'TFIN':
#endif
        case 'ZFIN':
            TESModelList::LoadModelListChunk(this, apFile);
            break;
        }
        if (!apFile->NextChunk())
            break;
    }
    return true;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0051CC00 XB1.2.1 ? PC1.2 0x0051CE60 PC1.1 0x00511A30 PC1.0 0x00511FC0 XB1.0 ?.
UInt8 TESCreature::GetCombatSkill()
{
    UInt8 cretval = Data.iCombat;
    if (GetMatchesPCLevel())
    {
        SInt16 slevel = GetLevel();
        if (slevel < 1)
            slevel = 1;
        return slevel * fCreatureCalcCombat.uValue.f + cretval;
    }
    return cretval;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0051CB80 XB1.2.1 ? PC1.2 0x0051CDE0 PC1.1 0x005119E0 PC1.0 0x00511F70 XB1.0 ?.
UInt8 TESCreature::GetMagicSkill()
{
    UInt8 skill = Data.iMagic;
    if (GetMatchesPCLevel())
    {
        SInt16 level = GetLevel();
        if (level < 1)
            level = 1;
        return level * fCreatureCalcMagic.uValue.f + skill;
    }
    return skill;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0051CB00 XB1.2.1 ? PC1.2 0x0051CD60 PC1.1 0x00511990 PC1.0 0x00511F20 XB1.0 ?.
UInt8 TESCreature::GetStealthSkill()
{
    UInt8 skill = Data.iStealth;
    if (GetMatchesPCLevel())
    {
        SInt16 level = GetLevel();
        if (level < 1)
            level = 1;
        return level * fCreatureCalcStealth.uValue.f + skill;
    }
    return skill;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0051C6B0 XB1.2.1 0x8226DA60 PC1.2 0x0051C910 PC1.1 0x005123C0 PC1.0 0x00512940 XB1.0 ?.
TESCombatStyle* TESCreature::GetCombatStyle()
{
    return pCombatStyle;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0051C6C0 XB1.2.1 0x8226DA68 PC1.2 0x0051C920 PC1.1 0x005123D0 PC1.0 0x00512950 XB1.0 ?.
void TESCreature::SetCombatStyle(TESCombatStyle* apCombatStyle)
{
    pCombatStyle = apCombatStyle;
    TESForm::AddChange(kModified_CombatStyle);
}

// FUNCTION PC1.2.1 0x0051EAA0 XB1.2.1 0x8226E3E0 PC1.2 0x0051ED00 PC1.1 0x00513A20 PC1.0 0x00513FA0 XB1.0 ?.
// FUNCTION PC1.2.1 0x0051ED00 XB1.2.1 0x8226B408 PC1.2 0x0051EF60 PC1.1 0x00513BA0 PC1.0 0x00514120 XB1.0 ?.

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0051C640 XB1.2.1 0x8226C480 PC1.2 0x0051C8A0 PC1.1 0x00511820 PC1.0 0x00511DB0 XB1.0 ?.
NiAVObject* TESCreature::Clone3D(TESObjectREFR* apRequester)
{
    return TESBoundObject::Clone3D(apRequester, false);
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0051EAB0 XB1.2.1 0x8226E3E8 PC1.2 0x0051ED10 PC1.1 0x00513960 PC1.0 0x00513EE0 XB1.0 ?.
// FUNCTION PC1.2.1 0x0051C6E0 XB1.2.1 0x8226E170 PC1.2 0x0051C940 PC1.1 0x005127E0 PC1.0 0x00512D60 XB1.0 ?.
UInt16 TESCreature::GetSaveSize(UInt32 aiFlags)
{
    UInt16 isize = TESActorBase::GetSaveSize(aiFlags); // 1.0/1.1: 16-bit accumulator
    if (aiFlags & CHANGE_CREATURE_SKILLS)
        isize += 3;
    if (aiFlags & kModified_CombatStyle)
        isize += 4;
    return isize;
}

// The creature flags live in TESActorBaseData::actorData.iActorBaseFlags (ACBS subrecord).

// FUNCTION PC1.2.1 0x0051EAC0 XB1.2.1 0x8226E330 PC1.2 0x0051ED20 PC1.1 0x005139C0 PC1.0 0x00513F40 XB1.0 ?.
// FUNCTION PC1.2.1 0x0051EAD0 XB1.2.1 0x8226E340 PC1.2 0x0051ED30 PC1.1 0x005139F0 PC1.0 0x00513F70 XB1.0 ?.
// FUNCTION PC1.2.1 0x0051EB10 XB1.2.1 0x8226E380 PC1.2 0x0051ED70 PC1.1 0x00513990 PC1.0 0x00513F10 XB1.0 ?.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0051C7B0 XB1.2.1 0x8226B900 PC1.2 0x0051CA10 PC1.1 0x00511770 PC1.0 0x00511D00 XB1.0 ?.
void TESCreature::InitializeData()
{
    Data.eType = kType_Creature;
    fTurnSpeed = 0.0f;
    pSoundCreature = 0;
    pCombatStyle = 0;
    Data.iSoul = 3;
    Data.iCombat = 50;
    Data.iMagic = 50;
    Data.iStealth = 50;
    cHandReach = 0x20;
    fFootWeight = 3.0f;
    fBaseScale = 1.0f;
    BloodSprayModel.InitializeDataComponent();
    BloodDecalTexture.InitializeDataComponent();
    TESForm::InitializeData();
    SetFlag(0x40, true);
    SetRunsInLow(false);
    iHealth = 50;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0051C860 XB1.2.1 0x8226B9F0 PC1.2 0x0051CAC0 PC1.1 0x00512920 PC1.0 0x00512EA0 XB1.0 ?.
void TESCreature::ClearData()
{
    if (TESActorBaseData::GetFlagBit(8))
    {
        CreatureSounds* sounds = pCreatureSounds;
        if (sounds)
            delete sounds;
        this->pSoundCreature = 0;
    }
    BloodSprayModel.ClearDataComponent();
    BloodDecalTexture.ClearDataComponent();
    TESForm::ClearData();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0051DAC0 XB1.2.1 0x8226BA90 PC1.2 0x0051DD20 PC1.1 0x00512980 PC1.0 0x00512F00 XB1.0 ?.
void TESCreature::Save()
{
    StartForm();
    TESFullName::Save();
    TESModel::Save(MODL_ID, MODB_ID, MODT_ID);
    TESSpellList::Save();
#if OBLIVION_VERSION >= OBLIVION_1_2_0214
    TESModelList::Save(NIFZ_ID, NIFT_ID);
#else
    TESModelList::Save(NIFZ_ID);
#endif
    TESActorBaseData::Save();
    SaveData(&Data.eType, 6);
    AddChunk(RNAM_ID, &cHandReach, 1);
    if (GetCombatStyle())
        AddChunk(ZNAM_ID, GetCombatStyle()->GetFormIDForSave());
    AddChunk(TNAM_ID, fTurnSpeed);
    AddChunk(BNAM_ID, fBaseScale);
    AddChunk(WNAM_ID, fFootWeight);
    if (!GetNoBloodSpray() && BloodSprayModel.cModel.Length())
        AddChunk(NAM0_ID, (const void*)this->BloodSprayModel.GetModel(), this->BloodSprayModel.cModel.Length() + 1);
    if (!GetNoBloodDecal() && BloodDecalTexture.GetTextureNameLength())
        AddChunk(NAM1_ID, (const void*)this->BloodDecalTexture.GetTextureName(), this->BloodDecalTexture.GetTextureNameLength() + 1);
    if (TESActorBaseData::GetFlagBit(8))
    {
        if (pSoundCreature)
            (this->pCreatureSounds)->Save();
    }
    else if (pSoundCreature)
        AddChunk(CSCR_ID, pSoundCreature->GetFormIDForSave());
    CloseForm();
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0051C8C0 XB1.2.1 0x8226C488 PC1.2 0x0051CB20 PC1.1 0x00512B90 PC1.0 0x00513110 XB1.0 ?.
void TESCreature::UnClone3D(TESObjectREFR* apRequester)
{
    char pfullPathFilename[0x104];
    for (BSSimpleList<const char*>* pcreatureFileList = &nifFilenames; pcreatureFileList && (!pcreatureFileList->IsEmpty()); pcreatureFileList = pcreatureFileList->m_pkNext)
    {
        // The models of the list sit next to the base model.
        strcpy(pfullPathFilename, GetModel());
        char* pslash = strrchr(pfullPathFilename, '\\');
        strcpy(pslash + 1, pcreatureFileList->m_item);
        pModelLoader->ReleaseFile(pfullPathFilename);
    }
    TESObject::UnClone3D(apRequester);
}

// Damage, scaled by the level when it is relative to the player's.
// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0051C980 XB1.2.1 0x8226C568 PC1.2 0x0051CBE0 PC1.1 0x00511830 PC1.0 0x00511DC0 XB1.0 ?.
UInt16 TESCreature::GetAttackDamage()
{
    UInt16 iretval;
    if (TESActorBaseData::GetMatchesPCLevel())
    {
        SInt16 slevel = TESActorBaseData::GetLevel();
        if (slevel < 1)
            slevel = 1;
        iretval = TESAttackDamageForm::GetAttackDamage();
        float fretval = fCreatureCalcDamage.uValue.f * slevel + iretval;
        iretval = (UInt16)fretval;
    }
    else
        iretval = TESAttackDamageForm::GetAttackDamage();
    return iretval;
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x0051CD60 XB1.2.1 0x8226CA20 PC1.2 0x0051CFC0 PC1.1 0x00511BB0 PC1.0 0x00512130 XB1.0 ?.
void TESCreature::SetSoundCreature(TESCreature* apCreature)
{
    if (HasOwnCreatureSounds())
    {
        if (apCreature)
        {
            CreatureSounds* sounds = pCreatureSounds;
            if (sounds)
                delete sounds;
            SetFlag(0x100, false);
            this->pSoundCreature = apCreature;
        }
    }
    else
    {
        pSoundCreature = apCreature;
    }
}

// Scaled by the level with the PC level offset flag.
// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0051CA10 XB1.2.1 0x8226C618 PC1.2 0x0051CC70 PC1.1 0x005118A0 PC1.0 0x00511E30 XB1.0 ?.
UInt32 TESCreature::GetFormHealth()
{
    UInt16 iretval;
    if (TESActorBaseData::GetFlagBit(7))
    {
        SInt16 slevel = GetLevel();
        if (slevel < 1)
            slevel = 1;
        iretval = iHealth * slevel;
    }
    else
        iretval = (UInt16)this->iHealth;
    return (UInt16)iretval;
}

// FUNCTION PC1.2.1 0x0051E9A0 XB1.2.1 0x8226B808 PC1.2 0x0051EC00 PC1.1 0x00513860 PC1.0 0x00513DE0 XB1.0 ?.
TESCreature::~TESCreature()
{
    ClearData();
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0051CA50 XB1.2.1 0x8226C680 PC1.2 0x0051CCB0 PC1.1 0x005118E0 PC1.0 0x00511E70 XB1.0 ?.
SOUL_LEVEL TESCreature::GetSoul()
{
    UInt32 eretval = Data.iSoul;
    if (GetMatchesPCLevel())
    {
        SInt16 slevel = GetLevel();
        if (slevel <= 1)
            return SOUL_PETTY;
        if (slevel < 7)
            return SOUL_LESSER;
        if (slevel < 13)
            return SOUL_COMMON;
        return (SOUL_LEVEL)((slevel >= 18) + 4);
    }
    return (SOUL_LEVEL)eretval;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0051CAA0 XB1.2.1 0x8226C728 PC1.2 0x0051CD00 PC1.1 0x00511930 PC1.0 0x00511EC0 XB1.0 ?.
UInt16 TESCreature::GetSpellPoints()
{
    UInt16 sretval = actorData.usSpellPoints;
    if (TESActorBaseData::GetFlagBit(7))
    {
        SInt16 slevel = GetLevel();
        if (slevel < 1)
            slevel = 1;
        sretval *= slevel;
    }
    return sretval;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0051CAD0 XB1.2.1 0x8226C7A0 PC1.2 0x0051CD30 PC1.1 0x00511960 PC1.0 0x00511EF0 XB1.0 ?.
UInt16 TESCreature::GetFatigue()
{
    UInt16 sretval = actorData.usFatigue;
    if (TESActorBaseData::GetFlagBit(7))
    {
        SInt16 slevel = GetLevel();
        if (slevel < 1)
            slevel = 1;
        sretval *= slevel;
    }
    return sretval;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0051CC80 XB1.2.1 0x8226C818 PC1.2 0x0051CEE0 PC1.1 0x00511A80 PC1.0 0x00512010 XB1.0 ?.
bool TESCreature::GetNoBloodSpray()
{
    return TESActorBaseData::GetFlagBit(11);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0051CC90 XB1.2.1 0x8226C828 PC1.2 0x0051CEF0 PC1.1 0x00511A90 PC1.0 0x00512020 XB1.0 ?.
void TESCreature::SetNoBloodSpray(bool abVal)
{
    TESActorBaseData::SetFlag(0x800, abVal);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0051CCC0 XB1.2.1 0x8226C860 PC1.2 0x0051CF20 PC1.1 0x00511AC0 PC1.0 0x00512050 XB1.0 ?.
bool TESCreature::GetNoBloodDecal()
{
    return TESActorBaseData::GetFlagBit(12);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0051CCD0 XB1.2.1 0x8226C870 PC1.2 0x0051CF30 PC1.1 0x00511AD0 PC1.0 0x00512060 XB1.0 ?.
void TESCreature::SetNoBloodDecal(bool abVal)
{
    TESActorBaseData::SetFlag(0x1000, abVal);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0051E1E0 XB1.2.1 0x8226C8A8 PC1.2 0x0051E440 PC1.1 0x00512C40 PC1.0 0x005131C0 XB1.0 ?.
const char* TESCreature::GetBloodDecalTexture()
{
    const char* result = 0;
    if (!GetNoBloodDecal())
    {
        const char* pfilename = BloodDecalTexture.GetTextureName();
        result = pfilename;
        if (!(pfilename && *pfilename))
            result = TESActorBaseData::GetBloodDecalTexture();
    }
    return result;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0051E220 XB1.2.1 0x8226C930 PC1.2 0x0051E480 PC1.1 0x00513430 PC1.0 0x005139B0 XB1.0 ?.
void TESCreature::SetBloodDecalTexture(const char* apFile)
{
    BloodDecalTexture.TextureName.Set(apFile, 0);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0051C650 XB1.2.1 0x8226C940 PC1.2 0x0051C8B0 PC1.1 0x00511B00 PC1.0 0x00512090 XB1.0 ?.
const char* TESCreature::GetBloodSprayModel()
{
    const char* result = 0;
    if (!GetNoBloodSpray())
    {
        const char* pfilename = BloodSprayModel.GetModel();
        if (pfilename && *pfilename)
            result = pfilename;
        else
            result = TESActorBaseData::GetBloodSprayModel();
    }
    return result;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0051C690 XB1.2.1 0x8226C9C8 PC1.2 0x0051C8F0 PC1.1 0x00511B40 PC1.0 0x005120D0 XB1.0 ?.
void TESCreature::SetBloodSprayModel(const char* apFile)
{
    BloodSprayModel.SetModel(apFile);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0051CD00 XB1.2.1 0x8226C9E0 PC1.2 0x0051CF60 PC1.1 0x00511B50 PC1.0 0x005120E0 XB1.0 ?.
bool TESCreature::GetNoLeftArm()
{
    return TESActorBaseData::GetFlagBit(17);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0051CD10 XB1.2.1 0x8226C9F0 PC1.2 0x0051CF70 PC1.1 0x00511B60 PC1.0 0x005120F0 XB1.0 ?.
bool TESCreature::GetNoRightArm()
{
    return TESActorBaseData::GetFlagBit(16);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0051CD20 XB1.2.1 0x8226CA00 PC1.2 0x0051CF80 PC1.1 0x00511B70 PC1.0 0x0051BE40 XB1.0 ?.
bool TESCreature::GetNoHead()
{
    return TESActorBaseData::GetFlagBit(15);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0051CD30 XB1.2.1 0x8226CA10 PC1.2 0x0051CF90 PC1.1 0x00511B80 PC1.0 0x00512100 XB1.0 ?.
bool TESCreature::GetNoShadow()
{
    return TESActorBaseData::GetFlagBit(19);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0051CDE0 XB1.2.1 0x8226CAA0 PC1.2 0x0051D040 PC1.1 0x00511C40 PC1.0 0x005121C0 XB1.0 ?.
CreatureSounds* TESCreature::CreateCreatureSounds()
{
    if (!HasOwnCreatureSounds() || !pSoundCreature)
    {
        SetFlag(0x100, true);
        this->pCreatureSounds = new CreatureSounds;
    }
    return pCreatureSounds;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0051CE70 XB1.2.1 0x8226CBB8 PC1.2 0x0051D0D0 PC1.1 0x00511CD0 PC1.0 0x00512250 XB1.0 ?.
const char* TESCreature::PickCreatureSoundFile(CREATURE_SOUND_TYPE aeType)
{
    TESCreature* pcrea = this;
    while (!pcrea->HasOwnCreatureSounds())
    {
        pcrea = pcrea->HasOwnCreatureSounds() ? 0 : pcrea->pSoundCreature;
        if (!pcrea)
            return 0;
    }
    CreatureSounds* psounds = pcrea->HasOwnCreatureSounds() ? pcrea->pCreatureSounds : 0;
    if (psounds)
        return psounds->PickCreatureSoundFile(aeType);
    return 0;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0051CEC0 XB1.2.1 0x8226CBB8 PC1.2 0x0051D120 PC1.1 0x00511D20 PC1.0 0x005122A0 XB1.0 ?.
const TESSound* TESCreature::PickCreatureSound(CREATURE_SOUND_TYPE aeType)
{
    TESCreature* pcrea = this;
    while (!pcrea->HasOwnCreatureSounds())
    {
        pcrea = pcrea->HasOwnCreatureSounds() ? 0 : pcrea->pSoundCreature;
        if (!pcrea)
            return 0;
    }
    CreatureSounds* psounds = pcrea->HasOwnCreatureSounds() ? pcrea->pCreatureSounds : 0;
    if (psounds)
        return psounds->PickCreatureSound(aeType);
    return 0;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0051CF10 XB1.2.1 0x8226CCE0 PC1.2 0x0051D170 PC1.1 0x00511D70 PC1.0 0x005122F0 XB1.0 ?.
void TESCreature::InitItem()
{
    if (TESForm::GetInitialized())
        return;
    TESScriptableForm::InitItem(this);
    TESContainer::InitItem(this);
    TESSpellList::InitItem(this);
    TESAIForm::InitItem(this);
    TESActorBaseData::InitItem(this);
    if (TESActorBaseData::actorData.iActorBaseFlags & 1)
        TESActorBaseData::actorData.iActorBaseFlags &= 0xFFFBFF8F;
    UInt32 tempint;
    if (!TESActorBaseData::GetFlagBit(8) && (tempint = (UInt32)(uintptr_t)pSoundCreature) != 0)
    {
        AddCompileIndex(tempint, GetFile(-1));
        this->pSoundCreature = dynamic_cast<TESCreature*>(TESForm::GetFormByNumericID(tempint));
        if (!pSoundCreature)
        {
            Warning("Sound Creature (%08X) not found in InitItem for Creature (%08X) '%s'.",
                         tempint, (GetFormID()), GetFormEditorID());
        }
    }
    if (GetCombatStyle() && (tempint = (UInt32)(uintptr_t)GetCombatStyle()) != 0)
    {
        AddCompileIndex(tempint, GetFile(-1));
        TESCombatStyle* pcombatStyle = dynamic_cast<TESCombatStyle*>(TESForm::GetFormByNumericID(tempint));
        if (pcombatStyle)
            SetCombatStyle(pcombatStyle);
        else
        {
            Warning("Combat Style (%08X) not found in InitItem for Creature (%08X) '%s'.",
                         tempint, (GetFormID()), GetFormEditorID());
        }
    }
    if (Data.iSoul > 6)
        Data.iSoul = 3;
    if (static_cast<TESHealthForm*>(this)->GetFormHealth() <= 0)
        SetStartsDead(1);
#if OBLIVION_VERSION >= OBLIVION_1_2_0214
    else
        SetStartsDead(0);
#endif
    SetInitialized(1);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0051D0D0 XB1.2.1 0x8226CEF8 PC1.2 0x0051D330 PC1.1 0x00511F10 PC1.0 0x00512490 XB1.0 ?.
void TESCreature::Copy(TESForm* apCopy)
{
    TESCreature* creature = dynamic_cast<TESCreature*>(apCopy);
    if (!creature)
        return;
    if (TESActorBaseData::GetFlagBit(8))
    {
        CreatureSounds* sounds = pCreatureSounds;
        if (sounds)
            delete sounds;
    }
    this->pSoundCreature = 0;
    TESSpellList::CopyComponent(apCopy);
    TESActorBaseData::CopyComponent(apCopy);
    TESHealthForm::CopyComponent(apCopy);
    TESAttributes::CopyComponent(apCopy);
    TESFullName::CopyComponent(apCopy);
    TESModel::CopyComponent(apCopy);
    TESModelList::CopyComponent(apCopy);
    *GetData() = *creature->GetData();
    TESActorBaseData::actorData.iActorBaseFlags = creature->TESActorBaseData::actorData.iActorBaseFlags;
    cHandReach = creature->cHandReach;
    fTurnSpeed = creature->fTurnSpeed;
    fBaseScale = creature->fBaseScale;
    fFootWeight = creature->fFootWeight;
    (&BloodSprayModel)->CopyComponent(&creature->BloodSprayModel);
    BaseFormComponent* texture = &BloodDecalTexture;
    texture->CopyComponent(&creature->BloodDecalTexture);
    if (creature->TESActorBaseData::GetFlagBit(8) && creature->pSoundCreature)
    {
        CreatureSounds* sounds = CreateCreatureSounds();
        sounds->Copy(creature->TESActorBaseData::GetFlagBit(8) ? creature->pCreatureSounds : 0);
    }
    else
        SetSoundCreature(creature->TESActorBaseData::GetFlagBit(8) ? 0 : creature->pSoundCreature);
    SetCombatStyle(creature->GetCombatStyle());
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0051D270 XB1.2.1 0x8226D0D8 PC1.2 0x0051D4D0 PC1.1 0x005120B0 PC1.0 0x00512630 XB1.0 ?.
bool TESCreature::Compare(TESForm* apCompare)
{
    TESCreature* pComp = dynamic_cast<TESCreature*>(apCompare);
    if (!pComp)
        return true;
    if (CompareAllComponents(pComp))
        return true;
    if (memcmp(&Data.eType, &pComp->Data.eType, 6))
        return true;
    if (cHandReach != pComp->cHandReach)
        return true;
    if (fTurnSpeed != pComp->fTurnSpeed)
        return true;
    if (fBaseScale != pComp->fBaseScale)
        return true;
    if (fFootWeight != pComp->fFootWeight)
        return true;
    BaseFormComponent* model = &BloodSprayModel;
    if (model->CompareComponent(&pComp->BloodSprayModel))
        return true;
    BaseFormComponent* texture = &BloodDecalTexture;
    if (texture->CompareComponent(&pComp->BloodDecalTexture))
        return true;
    if (GetCombatStyle() != pComp->GetCombatStyle())
        return true;
    if (TESActorBaseData::GetFlagBit(8))
    {
        CreatureSounds* psounds = GetCreatureSounds();
        CreatureSounds* pcompsounds = pComp->GetCreatureSounds();
        if (psounds)
        {
            if (!pcompsounds)
                return true;
            if (psounds->Compare(pcompsounds))
                return true;
        }
        else if (pcompsounds)
            return true;
    }
    else if (GetSoundCreature() != pComp->GetSoundCreature())
        return true;
    return false;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0051D540 XB1.2.1 0x8226D7D8 PC1.2 0x0051D7A0 PC1.1 0x00512300 PC1.0 0x00512880 XB1.0 ?.
SInt32 TESCreature::GetActorValue(ActorValue::Index aiWhich)
{
    if (ActorValue::IsCombatSkill(aiWhich))
        return GetCombatSkill();
    if (ActorValue::IsMagicSkill(aiWhich))
        return GetMagicSkill();
    if (ActorValue::IsStealthSkill(aiWhich))
        return GetStealthSkill();
    return TESActorBase::GetActorValue(aiWhich);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0051D590 XB1.2.1 0x8226D9E0 PC1.2 0x0051D7F0 PC1.1 0x00512350 PC1.0 0x005128D0 XB1.0 ?.
void TESCreature::SetActorValue(ActorValue::Index aiWhich, SInt32 aiValue)
{
    if (ActorValue::IsCombatSkill(aiWhich))
    {
        Data.iCombat = aiValue;
        TESForm::AddChange(CHANGE_CREATURE_SKILLS);
    }
    else if (ActorValue::IsMagicSkill(aiWhich))
    {
        Data.iMagic = aiValue;
        TESForm::AddChange(CHANGE_CREATURE_SKILLS);
    }
    else if (ActorValue::IsStealthSkill(aiWhich))
    {
        Data.iStealth = aiValue;
        TESForm::AddChange(CHANGE_CREATURE_SKILLS);
    }
    else
        TESActorBase::SetActorValue(aiWhich, aiValue);
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0051EB40 XB1.2.1 0x8226E3C0 PC1.2 0x0051EDA0 PC1.1 0x00513A00 PC1.0 0x00513F80 XB1.0 ?.
// FUNCTION PC1.2.1 0x0051DA50 XB1.2.1 0x8226E1D0 PC1.2 0x0051DCB0 PC1.1 0x00512810 PC1.0 0x00512D90 XB1.0 ?.
void TESCreature::SaveGame(UInt32 aiFlags)
{
    TESActorBase::SaveGame(aiFlags);
    if (aiFlags & CHANGE_CREATURE_SKILLS)
    {
        SaveGameData(&Data.iCombat, 1);
        SaveGameData(&Data.iMagic, 1);
        SaveGameData(&Data.iStealth, 1);
    }
    if (aiFlags & kModified_CombatStyle)
    {
        UInt32 icombatstyleID = pCombatStyle->GetFormID();
        SaveNumericID(&icombatstyleID, 4);
    }
}

// FUNCTION PC1.2.1 0x0051EB50 XB1.2.1 0x8226E328 PC1.2 0x0051EDB0 PC1.1 0x005139A0 PC1.0 0x00513F20 XB1.0 ?.
// FUNCTION PC1.2.1 0x0051EB60 XB1.2.1 0x8226E390 PC1.2 0x0051EDC0 PC1.1 0x00513970 PC1.0 0x00513EF0 XB1.0 ?.
// FUNCTION PC1.2.1 0x0051EB70 XB1.2.1 0x8226E3B8 PC1.2 0x0051EDD0 PC1.1 0x005139D0 PC1.0 0x00513F50 XB1.0 ?.
// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0051EAE0 XB1.2.1 0x8226E348 PC1.2 0x0051ED40 PC1.1 0x00513980 PC1.0 0x00513F00 XB1.0 ?.
// FUNCTION PC1.2.1 0x0051C710 XB1.2.1 0x8226E258 PC1.2 0x0051C970 PC1.1 0x00512880 PC1.0 0x00512E00 XB1.0 ?.
void TESCreature::LoadGame(UInt32 aiFlags, UInt32 aiCurrentFlags)
{
    TESActorBase::LoadGame(aiFlags, aiCurrentFlags);
    if (aiFlags & CHANGE_CREATURE_SKILLS)
    {
        LoadGameData(&Data.iCombat, 1);
        LoadGameData(&Data.iMagic, 1);
        LoadGameData(&Data.iStealth, 1);
    }
    if (aiFlags & kModified_CombatStyle)
    {
        UInt32 icombatstyleID;
        LoadNumericID(&icombatstyleID, 4);
        TESCombatStyle* pcombatstyle = dynamic_cast<TESCombatStyle*>(TESForm::GetFormByNumericID(icombatstyleID));
        if (pcombatstyle)
            pCombatStyle = pcombatstyle;
    }
}

// Form ID of the creature faction.
// GLOBAL PC1.2.1 0x00B36298 XB1.2.1 ? PC1.2 0x00B36298 PC1.1 0x00AF4498 PC1.0 0x00ADBBA0 XB1.0 ?. Name src: OR PDB
TESFaction* pCreatureFaction;

// FUNCTION PC1.2.1 0x0051EAF0 XB1.2.1 0x8226E368 PC1.2 0x0051ED50 PC1.1 0x005139E0 PC1.0 0x00513F60 XB1.0 ?.
// FUNCTION PC1.2.1 0x0051EB00 XB1.2.1 0x8226E378 PC1.2 0x0051ED60 PC1.1 0x00513A10 PC1.0 0x00513F90 XB1.0 ?.
// FUNCTION PC1.2.1 0x0051EB20 XB1.2.1 0x8226E3B0 PC1.2 0x0051ED80 PC1.1 0x005139B0 PC1.0 0x00513F30 XB1.0 ?.
// FUNCTION PC1.2.1 0x0051EB80 XB1.2.1 0x8226B218 PC1.2 0x0051EDE0 PC1.1 0x00513A30 PC1.0 0x00513FB0 XB1.0 ?.
TESCreature::TESCreature()
{
    SetFormType(CREA_ID);
    TESCreature::InitializeData();
    TESAIForm::SetResponsibility(50);
    TESAIForm::SetAggression(70);
    TESAIForm::SetConfidence(50);
    TESAIForm::SetEnergy(50);
    TESAttributes::SetPersonality(50);
    TESActorBaseData::SetFlag(0x4000, true);
    if (!pDataHandler->GetSaveLoad())
        TESActorBaseData::SetFactionRank(pCreatureFaction, 0);
}

// Activation messages.
// GLOBAL PC1.2.1 0x00B37300 XB1.2.1 ? PC1.2 0x00B37300 PC1.1 0x00AF6298 PC1.0 0x00ADD420 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sActivateCreatureCalmed;

// GLOBAL PC1.2.1 0x00B38DC8 XB1.2.1 ? PC1.2 0x00B38DC8 PC1.1 0x00AF7BE0 PC1.0 0x00ADEC00 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sCreaturesDontYield;

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0051D600 XB1.2.1 0x8226DA78 PC1.2 0x0051D860 PC1.1 0x005123F0 PC1.0 0x00512970 XB1.0 ?.
bool TESCreature::Activate(TESObjectREFR* apItemActivated, TESObjectREFR* apActionRef, bool abIdFlag, TESBoundObject* apObjecttoGet, SInt32 aicount)
{
    Actor* pactionActor;
    Actor* pactor = dynamic_cast<Actor*>(apActionRef);
    pactionActor = dynamic_cast<Actor*>(apItemActivated);
    if (!pactionActor || !pactor)
        return false;
    if (pactionActor->IsInCombat(true) && pactor == pPlayer)
    {
        if (pactionActor->GetCombatController() && pactionActor->GetCombatController()->GetStrategy() == CombatController::CALMED)
        {
            char string[200];
            strcpy(string, sActivateCreatureCalmed.String());
            Interface::ShowText(string, 0, 1, -1.0f);
            return false;
        }
        if (appMain->GetControls()->GetUserAction(UACTN_BLOCK, TF_NORMAL))
            Interface::ShowText(sCreaturesDontYield.String(), 0, 1, -1.0f);
        return false;
    }
    if (pactionActor->IsDead(false))
    {
        if (pactor == pPlayer)
        {
            Interface::CreateContainerMenu(apItemActivated, 0, 1, 0);
            return true;
        }
        TESBoundObject* item = apObjecttoGet;
        if (item && !dynamic_cast<TESNPC*>(item))
        {
            apItemActivated->RemoveItem(item, 0, aicount, 0, 0, pactor, 0, 0, 1, 0);
            return true;
        }
    }
    else
    {
        if (pactor != pPlayer)
        {
            if (AiFormulas::WantsEngageCombat(pactor->GetDisposition(pactionActor), 0, pactor->GetActorValue(ActorValue::AGGRESSION),
                             pactor->GetDistanceFromReference(pactionActor), 0, 0, 0, 0x64) > 0)
            {
                pactor->GetCurrentAIProcess()->EnterCombat(pactor, pactionActor, 1, 0, 0, 1, 0, 0, 0, 1);
                return true;
            }
        }
        if (Data.eType == 4)
        {
            Actor* prider = pactionActor->GetRider();
            if (prider)
            {
                if (prider->IsDead(false))
                    prider->GetOffHorseQuick();
                else
                {
                    if (prider->GetCurrentAIProcess() && prider->GetCurrentAIProcess()->GetPackageThatIsRunning() && prider->GetCurrentAIProcess()->GetPackageThatIsRunning()->GetPackType() == 0x16)
                        prider->EndInterruptPackage();
                }
                if (pactor == pPlayer && !prider->IsDead(false) && prider != pPlayer
                    && prider->GetCurrentAIProcess()->GetSitSleepState() == SIT_SLEEP_IS_SITTING)
                {
                    prider->Activate(pPlayer, 0, 0, 1);
                    return true;
                }
            }
            if (pactor->GetHorse())
            {
                Actor* horse = pactor->GetHorse();
                if (!horse->IsMountPointClear())
                    horse->InitiateClearMountPositionPackage();
                pactor->InitiateDisMountHorsePackage();
                return true;
            }
            if (!(pactionActor->GetRider() && pactionActor->GetRider()->GetCurrentAIProcess() && pactionActor->GetRider()->GetCurrentAIProcess()->GetSitSleepState())
                && !pactor->IsOverEncumbered() && !pactor->IsParalyzed() && !pactor->IsKnockedOut())
            {
                if (pactionActor->GetRider() && pactionActor->GetRider() != pactor)
                    pactionActor->GetRider()->SetHorse(0);
                if (!pactionActor->IsMountPointClear())
                    pactionActor->InitiateClearMountPositionPackage();
                else
                    pactionActor->InitiateDoNothingPackage();
                pactor->InitiateMountHorsePackage(dynamic_cast<Creature*>(pactionActor));
                return true;
            }
        }
        else if (pactor->GetCurrentPackage() && pactor->GetCurrentPackage()->GetPackType() != 1)
            pactor->GetCurrentAIProcess()->AddToProcedureIndexRunning(pactor, 1);
    }
    return true;
}

extern SettingT<GameSettingCollection> fCombatSoundWeaponPct;
extern SettingT<GameSettingCollection> fCombatSoundArmorPct;
extern SettingT<GameSettingCollection> fCombatSoundFleshPct;

// INIT PC1.2.1 0x009E3B10 XB1.2.1 0x829E5430 PC1.2 0x009E3830 PC1.1 0x009B03B0 PC1.0 0x009A3910 XB1.0 ?.
// DEST PC1.2.1 0x00A1C150 XB1.2.1 0x82A19708 PC1.2 0x00A1BE70 PC1.1 0x009F2140 PC1.0 0x009E0AC0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3629C XB1.2.1 0x82A71274 PC1.2 0x00B3629C PC1.1 0x00AF44E4 PC1.0 0x00ADBBEC XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fCreatureCalcDamage("fCreatureCalcDamage", 1.0f);
// INIT PC1.2.1 0x009E3B40 XB1.2.1 0x829E5470 PC1.2 0x009E3860 PC1.1 0x009B03D0 PC1.0 0x009A3930 XB1.0 ?.
// DEST PC1.2.1 0x00A1C160 XB1.2.1 0x82A19718 PC1.2 0x00A1BE80 PC1.1 0x009F2150 PC1.0 0x009E0AD0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B362A4 XB1.2.1 ? PC1.2 0x00B362A4 PC1.1 0x00AF44CC PC1.0 0x00ADBBD4 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fCreatureCalcCombat("fCreatureCalcCombat", 2.0f);
// INIT PC1.2.1 0x009E3B70 XB1.2.1 0x829E54B0 PC1.2 0x009E3890 PC1.1 0x009B03F0 PC1.0 0x009A3950 XB1.0 ?.
// DEST PC1.2.1 0x00A1C170 XB1.2.1 0x82A19728 PC1.2 0x00A1BE90 PC1.1 0x009F2160 PC1.0 0x009E0AE0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B362AC XB1.2.1 ? PC1.2 0x00B362AC PC1.1 0x00AF44C4 PC1.0 0x00ADBBCC XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fCreatureCalcMagic("fCreatureCalcMagic", 2.0f);
// INIT PC1.2.1 0x009E3BA0 XB1.2.1 0x829E54F0 PC1.2 0x009E38C0 PC1.1 0x009B0410 PC1.0 0x009A3970 XB1.0 ?.
// DEST PC1.2.1 0x00A1C180 XB1.2.1 0x82A19738 PC1.2 0x00A1BEA0 PC1.1 0x009F2170 PC1.0 0x009E0AF0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B362B4 XB1.2.1 ? PC1.2 0x00B362B4 PC1.1 0x00AF44FC PC1.0 0x00ADBC04 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fCreatureCalcStealth("fCreatureCalcStealth", 2.0f);

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0051D4C0 XB1.2.1 0x8226D6D8 PC1.2 0x0051D720 PC1.1 0x00512280 PC1.0 0x00512800 XB1.0 ?.
bool TESCreature::CanWearItem(TESForm* apItem)
{
    if (!GetUseWeaponShield())
        return false;
    switch (apItem->GetFormType())
    {
    case ARMO_ID:
    {
        TESObjectARMO* pArmor = dynamic_cast<TESObjectARMO*>(apItem);
        if (pArmor && pArmor->FillsBipedSlot(BO_SHIELD, false))
            return true;
        return false;
    }
    case LIGH_ID:
    case WEAP_ID:
    case AMMO_ID:
        return true;
    }
    return false;
}

// Lets a middle-high process take over the items of a mobile reference.
// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0051D460 XB1.2.1 ? PC1.2 0x0051D6C0 PC1.1 0x00512220 PC1.0 0x005127A0 XB1.0 ?.
void TESCreature::InitWorn(TESObjectREFR* apRef)
{
    MobileObject* pmob = dynamic_cast<MobileObject*>(apRef);
    if (!pmob || !pmob->GetCurrentAIProcess())
        return;
    MiddleHighProcess* pmiddleHighProcess = dynamic_cast<MiddleHighProcess*>(pmob->GetCurrentAIProcess());
    if (pmiddleHighProcess)
        pmiddleHighProcess->RemoveAndAttachItems(pmob);
}


// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0051E240 XB1.2.1 0x8226D2B8 PC1.2 0x0051E4A0 PC1.1 0x00512C80 PC1.0 0x00513200 XB1.0 ?.
void TESCreature::InitDefaultWorn(TESObjectREFR* apRef, bool abArmor, bool abWeapon, bool abAllowChanges)
{
#if OBLIVION_VERSION < OBLIVION_1_2_0214 // 1.0/1.1: flag in the save manager, not per thread
    UInt8 bresetallow = pSaveLoadGame->m_bAllowChanges;
#else
    UInt8 bresetallow = TLS_BYTE(0x185);
#endif
    if (!abAllowChanges)
#if OBLIVION_VERSION < OBLIVION_1_2_0214 // 1.0/1.1: flag in the save manager, not per thread
        pSaveLoadGame->m_bAllowChanges = 0;
#else
        TLS_BYTE(0x185) = 0;
#endif
    BaseProcess* pProcess;
    if (!abWeapon && apRef->IsActor() && (pProcess = ((Actor*)apRef)->GetCurrentAIProcess()) && pProcess->IsCurrentWeaponBow())
        apRef->RemoveWeapon();
    InventoryChanges* inv = InventoryChanges::GetInventoryChanges(apRef, (TESContainer*)this);
    inv->RemoveAllObjectsWorn(true);
    Actor* pactor = dynamic_cast<Actor*>(apRef);
    if (pactor && (pProcess = pactor->GetCurrentAIProcess()) != 0)
    {
        pProcess->SetCurrentAmmo(0);
        pactor->GetCurrentAIProcess()->SetCurrentShield(0);
        pactor->GetCurrentAIProcess()->SetCurrentTorch(0);
        pactor->GetCurrentAIProcess()->SetCurrentWeapon(0, 0);
    }
    ItemChange* pshield = 0;
    ItemChange* pweapon = 0;
    ItemChange* pammo = 0;
    if (abArmor)
        pshield = inv->GetBestArmor(this, BO_SHIELD, true);
    float fval = 0.0f;
    if (abWeapon)
    {
        pweapon = inv->GetBestWeapon(this, fval, (WEAPON_TYPE)((UInt32)-1), 1);
        if (pweapon && pweapon->GetContainerObject())
        {
            TESObjectWEAP* pweaponObject = dynamic_cast<TESObjectWEAP*>((TESBoundObject*)pweapon->GetContainerObject());
            if (pweaponObject && pweaponObject->GetWeaponType() == WEAPON_MARKSMAN_BOW)
                pammo = inv->GetBestAmmo(this, true);
        }
    }
    if (pshield && CanWearItem(pshield->GetContainerObject()) && !apRef->WearingObject(pshield->GetContainerObject()))
        apRef->AddWornItem(pshield->GetContainerObject(), 1, 0, 0);
    if (pweapon && CanWearItem(pweapon->GetContainerObject()) && !apRef->WearingObject(pweapon->GetContainerObject()))
    {
        apRef->AddWornItem(pweapon->GetContainerObject(), 1, 0, 0);
        if (pammo && !apRef->WearingObject(pammo->GetContainerObject()))
        {
            ExtraDataList* pextra = 0;
            if (pammo->pExtraObjectList)
                pextra = pammo->pExtraObjectList->m_item;
            apRef->AddWornItem(pammo->GetContainerObject(), pammo->GetCount(), pextra, 0);
        }
        if (pactor && pactor->GetCurrentAIProcess() && !pactor->GetCurrentAIProcess()->GetSheathedWeaponBone(0) && !pactor->GetActorType())
        {
            pactor->GetCurrentAIProcess()->SetWantWeaponDrawn(1);
            if (pactor->IsDead(false))
                pactor->GetCurrentAIProcess()->SetWeaponDrawn(1);
        }
    }
    if (pshield)
        delete pshield;
    if (pweapon)
        delete pweapon;
    if (pammo)
        delete pammo;
#if OBLIVION_VERSION < OBLIVION_1_2_0214 // 1.0/1.1: flag in the save manager, not per thread
    pSaveLoadGame->m_bAllowChanges = bresetallow;
#else
    TLS_BYTE(0x185) = bresetallow;
#endif
    if (pactor && pactor->GetCurrentAIProcess())
        pactor->CastPermanentMagic(true);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void TESActorBaseData::SetRunsInLow(bool abSet)
{
    SetFlag(0x200, !abSet);
}
