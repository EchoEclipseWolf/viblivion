// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/TESObjectACTI.cpp).
#include "BSShared/BSFurnitureMarker.h"
#include <malloc.h>
#include "Oblivion/AI/Actor.h"
#include "Oblivion/AI/PlayerCharacter.h"
#include "TESShared/MessageHandler.h"
#include "TESShared/BSString.h"
#include "TESShared/ExtraDataList.h"
#include "TESShared/Magic/AlchemyItem.h"
#include "TESShared/Settings/Setting.h"
#include "TESShared/TESFile.h"
#include "TESShared/TESFlora.h"
#include "TESShared/TESFurniture.h"
#include "TESShared/TESObjectACTI.h"
#include "TESShared/TESObjectTREE.h"
#include "TESShared/TESScript.h"
#include "TESShared/TESSound.h"

// Harvest messages. Names unknown.

// FUNCTION PC1.2.1 0x004B3FF0 XB1.2.1 0x821E53B0 PC1.2 0x004B3D30 PC1.1 0x004AB6D0 PC1.0 0x004AB8C0 XB1.0 ?.
TESObjectACTI::~TESObjectACTI()
{
    TESForm::ClearData();
}

// FUNCTION PC1.2.1 0x004B4090 XB1.2.1 0x821E5980 PC1.2 0x004B3DD0 PC1.1 0x004AB760 PC1.0 0x004AB950 XB1.0 ?.
// FUNCTION PC1.2.1 0x004B4150 XB1.2.1 0x821E5350 PC1.2 0x004B3E90 PC1.1 0x004AB810 PC1.0 0x004ABA00 XB1.0 ?.

// FUNCTION PC1.2.1 0x004AE650 XB1.2.1 0x821DEC50 PC1.2 0x004AE360 PC1.1 0x004A6CA0 PC1.0 0x004A6E10 XB1.0 ?.
// FUNCTION PC1.2.1 0x004AE6E0 XB1.2.1 0x821DE308 PC1.2 0x004AE3F0 PC1.1 0x004A6D20 PC1.0 0x004A6E90 XB1.0 ?.

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004B3C90 XB1.2.1 0x821E5448 PC1.2 0x004B39D0 PC1.1 0x004AB380 PC1.0 0x004AB570 XB1.0 ?.
void TESObjectACTI::InitializeData()
{
    pSoundLoop = 0;
    TESForm::InitializeData();
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004B3D30 XB1.2.1 0x821E5458 PC1.2 0x004B3A70 PC1.1 0x004AB390 PC1.0 0x004AB580 XB1.0 ?.
void TESObjectACTI::InitItem()
{
    if (!GetInitialized())
    {
        TESScriptableForm::InitItem(this);
        UInt32 itempint = (UInt32)(uintptr_t)pSoundLoop;
        if (itempint)
        {
            AddCompileIndex(itempint, GetFile(-1));
            this->pSoundLoop = dynamic_cast<TESSound*>(TESForm::GetFormByNumericID(itempint));
            if (!pSoundLoop)
            {
                Warning("Could not find open sound (%08X) for activator '%s' (%08X).",
                             itempint, GetFormEditorID(), GetFormID());
            }
        }
        SetInitialized(1);
    }
}

// Name src: EXE. Args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004B3DD0 XB1.2.1 0x821E5510 PC1.2 0x004B3B10 PC1.1 0x004AB430 PC1.0 0x004AB620 XB1.0 ?.
bool TESObjectACTI::Load(TESFile* apFile)
{
    LoadForm(apFile);
    SetInitialized(0);
    for (SInt32 chunkid = apFile->GetTESChunk(); chunkid; chunkid = apFile->GetTESChunk())
    {
        switch (chunkid)
        {
        case 'IRCS':
            {
                UInt32 tempint = 0;
                apFile->GetChunkData(tempint);
                pFormScript = (Script*)(uintptr_t)tempint;
                TESScriptableForm::InitItem(this);
            }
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
        case 'MANS':
            {
                UInt32 tempint = 0;
                apFile->GetChunkData(tempint);
                pSoundLoop = (TESSound*)(uintptr_t)tempint;
            }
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
// FUNCTION PC1.2.1 0x004B3F10 XB1.2.1 0x821E56C8 PC1.2 0x004B3C50 PC1.1 0x004AB560 PC1.0 0x004AB750 XB1.0 ?.
void TESObjectACTI::Save()
{
    StartForm();
    TESFullName::Save();
    TESModel::Save(MODL_ID, MODB_ID, MODT_ID);
    TESScriptableForm::Save();
    if (pSoundLoop)
        TESForm::AddChunk(SNAM_ID, this->pSoundLoop->GetFormIDForSave());
    CloseForm();
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004B3F60 XB1.2.1 0x821E5790 PC1.2 0x004B3CA0 PC1.1 0x004AB5B0 PC1.0 0x004AB7A0 XB1.0 ?.
void TESObjectACTI::Copy(TESForm* apCopy)
{
    TESObjectACTI* acti = dynamic_cast<TESObjectACTI*>(apCopy);
    if (acti)
    {
        pSoundLoop = acti->pSoundLoop;
        CopyAllComponents(apCopy);
    }
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004B3FA0 XB1.2.1 0x821E5800 PC1.2 0x004B3CE0 PC1.1 0x004AB5F0 PC1.0 0x004AB7E0 XB1.0 ?.
bool TESObjectACTI::Compare(TESForm* apCompare)
{
    TESObjectACTI* pComp = dynamic_cast<TESObjectACTI*>(apCompare);
    if (!pComp)
        return true;
    else if (GetLoopingSound() != pComp->GetLoopingSound())
        return true;
    else
        return CompareAllComponents(pComp) ? true : false;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004B3CA0 XB1.2.1 0x821E5898 PC1.2 0x004B39E0 PC1.1 0x004AB640 PC1.0 0x004AB830 XB1.0 ?.
bool TESObjectACTI::Activate(TESObjectREFR* apItemActivated, TESObjectREFR* apActionRef,
                             bool abIdFlag, TESBoundObject* apObjecttoGet, SInt32 aicount)
{
    if (apActionRef && apActionRef->IsActor() && static_cast<Actor*>(apActionRef)->GetHorse())
        return false;
    if (apItemActivated->GetOwner() && apItemActivated->GetOwner() != apActionRef)
    {
        Actor* pActionActor = dynamic_cast<Actor*>(apActionRef);
        if (pActionActor)
            pActionActor->TrespassAlarm(apItemActivated, apItemActivated->GetOwner(), -1);
    }
    return true;
}

// FUNCTION PC1.2.1 0x004ADFA0 XB1.2.1 0x821DE300 PC1.2 0x004ADCC0 PC1.1 0x004A63C0 PC1.0 0x004A6530 XB1.0 ?.
// FUNCTION PC1.2.1 0x004ADFB0 XB1.2.1 0x821DE2F8 PC1.2 0x004ADCB0 PC1.1 0x004A63D0 PC1.0 0x004A6540 XB1.0 ?.
// FUNCTION PC1.2.1 0x004AE050 XB1.2.1 ? PC1.2 0x004ADD60 PC1.1 0x004A63E0 PC1.0 0x004A6550 XB1.0 ?.

// FUNCTION PC1.2.1 0x004B40A0 XB1.2.1 0x821E5288 PC1.2 0x004B3DE0 PC1.1 0x004AB770 PC1.0 0x004AB960 XB1.0 ?.
TESObjectACTI::TESObjectACTI()
{
    SetFormType(ACTI_ID);
    pSoundLoop = 0;
    TESForm::InitializeData();
    SetInitialized(1);
}
