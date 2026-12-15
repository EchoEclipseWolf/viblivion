// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/TESFlora.cpp).
#include <intrin.h>
#include <malloc.h>
#include "Oblivion/AI/Actor.h"
#include "Oblivion/AI/PlayerCharacter.h"
#include "Oblivion/Misc/calendar.h"
#include "TESShared/MessageHandler.h"
#include "TESShared/BSString.h"
#include "TESShared/ExtraDataList.h"
#include "TESShared/Magic/AlchemyItem.h"
#include "TESShared/Settings/Setting.h"
#include "TESShared/TESFile.h"
#include "TESShared/TESFlora.h"
#include "TESShared/TESObjectACTI.h"
#include "TESShared/TESObjectTREE.h"
#include "TESShared/TESScript.h"
#include "TESShared/TESSound.h"
#include "Oblivion/Interface/InterfaceManager.h"

// Harvest messages.
// INIT PC1.2.1 0x009E1250 XB1.2.1 0x829E28D8 PC1.2 0x009E0F70 PC1.1 0x009A9A10 PC1.0 0x0099FF90 XB1.0 ?.
// DEST PC1.2.1 0x00A1AE50 XB1.2.1 0x82A18B18 PC1.2 0x00A1AB70 PC1.1 0x009F1530 PC1.0 0x009DFEB0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B35820 XB1.2.1 ? PC1.2 0x00B35820 PC1.1 0x00AF1FB0 PC1.0 0x00ADA378 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> TESFlora::sFloraSuccessMessage("sFloraSuccessMessage", "You successfully harvest %s.");

// INIT PC1.2.1 0x009E1270 XB1.2.1 0x829E2918 PC1.2 0x009E0F90 PC1.1 0x009A9A30 PC1.0 0x0099FFB0 XB1.0 ?.
// DEST PC1.2.1 0x00A1AE60 XB1.2.1 0x82A18B28 PC1.2 0x00A1AB80 PC1.1 0x009F1540 PC1.0 0x009DFEC0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B35828 XB1.2.1 ? PC1.2 0x00B35828 PC1.1 0x00AF1F98 PC1.0 0x00ADA360 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> TESFlora::sFloraFailureMessage("sFloraFailureMessage", "You find nothing of use.");

// FUNCTION PC1.2.1 0x004ADE70 XB1.2.1 0x821DD9D8 PC1.2 0x004ADB80 PC1.1 0x004A6100 PC1.0 0x004A6270 XB1.0 ?.
TESFlora::~TESFlora()
{
    TESForm::ClearData();
}

// FUNCTION PC1.2.1 0x004ADFC0 XB1.2.1 ? PC1.2 0x004ADCD0 PC1.1 0x004A6080 PC1.0 0x004A61F0 XB1.0 ?.
TESFlora::TESFlora()
{
    SetFormType(FLOR_ID);
    SetInitialized(1);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004AE070 XB1.2.1 0x821DDA68 PC1.2 0x004ADD80 PC1.1 0x004A6170 PC1.0 0x004A62E0 XB1.0 ?.
void TESFlora::InitItem()
{
    if (!GetInitialized())
    {
        TESObjectACTI::InitItem();
        TESProduceForm::InitItem(this);
        SetInitialized(1);
    }
}

// Name src: EXE. Args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004AE0A0 XB1.2.1 0x821DDB40 PC1.2 0x004ADDB0 PC1.1 0x004A61A0 PC1.0 0x004A6310 XB1.0 ?.
bool TESFlora::Load(TESFile* apFile)
{
    TESObjectACTI::LoadForm(apFile);
    SetInitialized(0);
    for (SInt32 chunkid = apFile->GetTESChunk(); chunkid; chunkid = apFile->GetTESChunk())
    {
        switch (chunkid)
        {
        case 'CPFP':
            {
                UInt8 tempChances[4];
                apFile->GetChunkData(tempChances, 4);
                SetAllProductionChances(tempChances);
            }
            break;
        case 'GIFP':
            {
                UInt32 tempint = 0;
                apFile->GetChunkData(tempint);
                pFormIngredient = (IngredientItem*)(uintptr_t)tempint;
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
// FUNCTION PC1.2.1 0x004ADEF0 XB1.2.1 0x821DDD48 PC1.2 0x004ADC00 PC1.1 0x004A6310 PC1.0 0x004A6480 XB1.0 ?.
void TESFlora::Save()
{
    StartForm();
    TESFullName::Save();
    TESModel::Save(MODL_ID, MODB_ID, MODT_ID);
    TESScriptableForm::Save();
    TESProduceForm::Save();
    CloseForm();
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004ADF30 XB1.2.1 0x821DDE20 PC1.2 0x004ADC40 PC1.1 0x004A6350 PC1.0 0x004A64C0 XB1.0 ?.
void TESFlora::Copy(TESForm* apCopy)
{
    TESFlora* pcopy = dynamic_cast<TESFlora*>(apCopy);
    if (pcopy)
        CopyAllComponents(apCopy);
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004ADF60 XB1.2.1 0x821DDE88 PC1.2 0x004ADC70 PC1.1 0x004A6380 PC1.0 0x004A64F0 XB1.0 ?.
bool TESFlora::Compare(TESForm* apCompare)
{
    TESFlora* pcomp = dynamic_cast<TESFlora*>(apCompare);
    if (!pcomp)
        return true;
    return CompareAllComponents(pcomp) ? true : false;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004AE220 XB1.2.1 0x821DDF10 PC1.2 0x004ADF30 PC1.1 0x004A6400 PC1.0 0x004A6570 XB1.0 ?.
bool TESFlora::Activate(TESObjectREFR* apItemActivated, TESObjectREFR* apActionRef,
                        bool abIdFlag, TESBoundObject* apObjectToGet, SInt32 aiCount)
{
    Actor* pactor = dynamic_cast<Actor*>(apActionRef);
    if (!apItemActivated || !pactor)
        return true;
    bool bsuccess = false;
    if (!apItemActivated->GetEmpty() && GetFormIngredient())
    {
        UInt8 chance = GetProductionChance(appCalendar.GetSeason());
        if (chance > 0 && Random() % 100 < chance)
            bsuccess = true;
    }
    if (bsuccess)
    {
        IngredientItem* pingr = this->GetFormIngredient();
        TESScriptableForm* pSF = dynamic_cast<TESScriptableForm*>(static_cast<TESForm*>(pingr));
        Script* pScript = pSF ? pSF->GetFormScript() : 0;
        ExtraDataList* pExtra = 0;
        if (pScript)
        {
            pExtra = new ExtraDataList;
            pExtra->SetCount(1);
            if (pExtra && !pExtra->GetScript())
            {
                pExtra->SetScript(pScript);
                pExtra->SetScriptLocals(pExtra->GetScript()->CloneLocals());
                TESObjectREFR* pref = new TESObjectREFR;
                pScript->Run(pref, pExtra->GetScriptLocals(), 0, 0);
            }
            pactor->AddObjecttoContainer(pingr, pExtra, 1);
        }
        else
            pactor->AddBoundObjectItem(pingr, pExtra, 1);
        if (pactor == pPlayer)
        {
            BSStringT<char> tempstring;
            const char* name = pingr->GetFullName();
            tempstring.SPrintF(TESFlora::sFloraSuccessMessage.uValue.str, name);
            Interface::ShowText(tempstring.m_data, 0, 1, 5.0f,
                                {sFloraSuccessMessage.Key(), apItemActivated->GetFormID(), pingr->GetFormID(), name});
            if (appMain->GetAudioManager())
            {
                TESGameSoundHandle* sound = appMain->GetAudioManager()->GetSoundHandleByEditorName("ITMPickupOrganic", 0x121, true);
                if (sound)
                {
                    sound->Play(false);
                    delete sound;
                }
            }
        }
    }
    else if (pactor == pPlayer)
    {
        Interface::ShowText(TESFlora::sFloraFailureMessage.uValue.str, 0, 1, 5.0f,
                            {sFloraFailureMessage.Key(), apItemActivated->GetFormID()});
        InterfaceManager::PlayMenuSound(MENU_SOUND_NOTHING_HARVESTED);
    }
    apItemActivated->SetEmpty(true);
    return true;
}
