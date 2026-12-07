// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/CreatureSounds.cpp).
#include "BSShared/BSAssert.h"
#include <float.h>
#include <malloc.h>
#include "Oblivion/AI/BaseProcess.h"
#include "Oblivion/AI/Character.h"
#include "Oblivion/AI/CombatController.h"
#include "Oblivion/AI/Creature.h"
#include "Oblivion/AI/PlayerCharacter.h"
#include "TESShared/MessageHandler.h"
#include "SDK/BSMemory/MemoryHeap.h"
#include <stdlib.h>
#include <string.h>
#include "TESShared/ModelLoader.h"
#include "TESShared/Package.h"
#include "TESShared/Settings/Setting.h"
#include "TESShared/TESActorBase.h"
#include "TESShared/TESActorBaseData.h"
#include "TESShared/TESAmmo.h"
#include "TESShared/TESCombatStyle.h"
#include "TESShared/TESCreature.h"
#include "TESShared/TESDescription.h"
#include "TESShared/TESFile.h"
#include "TESShared/TESObjectARMO.h"
#include "TESShared/TESObjectCLOT.h"
#include "TESShared/TESObjectREFR.h"
#include "TESShared/TESObjectWEAP.h"
#include "TESShared/TESSaveLoadGame.h"
#include "TESShared/TESScript.h"
#include "TESShared/TESSound.h"
#include <time.h>
#include "TESShared/GlobalFunc.h"

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00519700 XB1.2.1 0x82267B28 PC1.2 0x00519960 PC1.1 0x0050E950 PC1.0 0x0050EE70 XB1.0 ?.
void CreatureSounds::Save()
{
    for (SInt32 i = 0; i < 10; i++)
    {
        BSSimpleList<CREATURE_SOUND*>* plist = GetCreatureSoundList((CREATURE_SOUND_TYPE)i);
        if (plist && (!plist->IsEmpty()))
        {
            TESForm::AddChunk(CSDT_ID, static_cast<UInt32>(i));
            while (plist->m_pkNext || plist->m_item)
            {
                CREATURE_SOUND* pdata = plist->m_item;
                UInt32 tempint = 0;
                if (pdata->pSound)
                    tempint = pdata->pSound->GetFormIDForSave();
                TESForm::AddChunk(CSDI_ID, tempint);
                TESForm::AddChunk(CSDC_ID, &pdata->iChance, 1);
                plist = plist->m_pkNext;
                if (!plist)
                    break;
            }
        }
    }
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00519780 XB1.2.1 ? PC1.2 0x005199E0 PC1.1 0x0050E9D0 PC1.0 0x0050EEF0 XB1.0 ?.
bool CreatureSounds::Compare(CreatureSounds* apCompare)
{
    if (!apCompare)
        return true;
    for (char i = 0; i < 10; i++)
    {
        BSSimpleList<CREATURE_SOUND*>* plist = GetCreatureSoundList((CREATURE_SOUND_TYPE)i);
        BSSimpleList<CREATURE_SOUND*>* pcomplist = apCompare->GetCreatureSoundList((CREATURE_SOUND_TYPE)i);
        for (; plist; plist = plist->m_pkNext, pcomplist = pcomplist->m_pkNext)
        {
            if (plist->IsEmpty())
                return true;
            if (!pcomplist || (pcomplist->IsEmpty()))
                return true;
            if (plist->m_item->iChance != pcomplist->m_item->iChance || plist->m_item->pSound != pcomplist->m_item->pSound)
                return true;
        }
        if (pcomplist)
            return true;
    }
    return false;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00519880 XB1.2.1 0x82268040 PC1.2 0x00519AE0 PC1.1 0x0050EAF0 PC1.0 0x0050F010 XB1.0 ?.
void CreatureSounds::AddCreatureSound(CREATURE_SOUND* apSound, CREATURE_SOUND_TYPE aeType)
{
    if (!apSound || aeType < CREA_SOUND_LEFT || aeType >= CREA_SOUND_COUNT)
        return;
    if (!pSoundListArray[aeType])
        this->pSoundListArray[aeType] = new BSSimpleList<CREATURE_SOUND*>;
    BSSimpleList<CREATURE_SOUND*>* plist = pSoundListArray[aeType];
    BSSimpleList<CREATURE_SOUND*>* plastlist = 0;
    while (plist)
    {
        if ((plist->IsEmpty()) || plist->m_item->iChance > apSound->iChance)
        {
            plist->AddHead(apSound);
            return;
        }
        plastlist = plist;
        plist = plist->m_pkNext;
    }
    if (!plastlist)
        BS_ASSERT_FAIL("C:\\Projects\\tes4\\TES Shared\\CreatureSounds.cpp", 343);
    else
        plastlist->Append(apSound);
}


// FUNCTION PC1.2.1 0x00519B40 XB1.2.1 0x82268040 PC1.2 0x00519DA0 PC1.1 0x0050EDE0 PC1.0 0x0050F320 XB1.0 ?.
CreatureSounds::~CreatureSounds()
{
    for (UInt16 i = 0; i < 10; i++)
        FreeCreatureSoundList((CREATURE_SOUND_TYPE)i);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00519960 XB1.2.1 0x82267C48 PC1.2 0x00519BC0 PC1.1 0x0050EC70 PC1.0 0x0050F1B0 XB1.0 ?.
bool CreatureSounds::LoadCreatureSound(TESFile* apFile, CREATURE_SOUND_TYPE aeType, TESCreature* apOwner)
{
    bool bSuccess = false;
    if (apFile)
    {
        CREATURE_SOUND* pdata = 0;
        if (apFile->GetTESChunk() == 'IDSC')
        {
            UInt32 tempint = 0;
            apFile->GetChunkData(tempint);
            pdata = (CREATURE_SOUND*)FormHeap_Allocate(sizeof(CREATURE_SOUND));
            if (tempint)
            {
                TESForm::AddCompileIndex(tempint, apFile);
                pdata->pSound = dynamic_cast<TESSound*>(TESForm::GetFormByNumericID(tempint));
                if (!pdata->pSound)
                    Warning("Unable to find CreatureSound ID (%08X) for creature '%s' (%08X).", tempint,
                        apOwner->GetFormEditorID(), apOwner->GetFormID());
            }
            else
                pdata->pSound = 0;
            apFile->NextChunk();
        }
        else if (apFile->GetTESChunk() == 'FDSC')
        {
            char tempbuff[0x104];
            apFile->GetChunkData(tempbuff, 0x104);
            pdata = (CREATURE_SOUND*)FormHeap_Allocate(sizeof(CREATURE_SOUND));
            pdata->pSound = TESSound::FindSoundByFilename(tempbuff);
            apFile->NextChunk();
        }
        if (pdata)
        {
            if (apFile->GetTESChunk() == 'CDSC')
            {
                apFile->GetChunkData(&pdata->iChance, 1);
                AddCreatureSound(pdata, aeType);
                bSuccess = true;
            }
            else
                delete pdata;
        }
    }
    return bSuccess;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00519B70 XB1.2.1 0x822682A8 PC1.2 0x00519DD0 PC1.1 0x0050EE00 PC1.0 0x0050F340 XB1.0 ?.
void CreatureSounds::Copy(CreatureSounds* apCopy)
{
    for (char i = 0; i < 10; i++)
        FreeCreatureSoundList((CREATURE_SOUND_TYPE)i);
    if (apCopy)
    {
        for (UInt8 type = 0; type < 10; type++)
        {
            for (BSSimpleList<CREATURE_SOUND*>* plist = apCopy->GetCreatureSoundList((CREATURE_SOUND_TYPE)type); plist; plist = plist->m_pkNext)
            {
                if (plist->IsEmpty())
                    break;
                CREATURE_SOUND* pdata = plist->m_item;
                CREATURE_SOUND* pnewdata = new CREATURE_SOUND;
                CopyCreatureSound(pnewdata, pdata);
                AddCreatureSound(pnewdata, (CREATURE_SOUND_TYPE)type);
            }
        }
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void CreatureSounds::CopyCreatureSound(CREATURE_SOUND* apCopyTo, CREATURE_SOUND* apCopyFrom)
{
    if (apCopyTo && apCopyFrom)
    {
        apCopyTo->pSound = apCopyFrom->pSound;
        apCopyTo->iChance = apCopyFrom->iChance;
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00519810 XB1.2.1 0x82267E60 PC1.2 0x00519A70 PC1.1 0x0050EA70 PC1.0 0x0050EF90 XB1.0 ?.
void CreatureSounds::FreeCreatureSoundList(CREATURE_SOUND_TYPE aeType)
{
    BSSimpleList<CREATURE_SOUND*>* plist = GetCreatureSoundList(aeType);
    if (plist)
    {
        for (;;)
        {
            if (!plist)
                break;
            if (plist->IsEmpty())
                break;
            delete plist->m_item;
            plist->RemoveHead();
        }
    }
    delete pSoundListArray[aeType];
    this->pSoundListArray[aeType] = 0;
}


// Defined outside TESCreature.cpp so its callers there keep the new-expression unwind frame.
// FUNCTION PC1.2.1 0x005196D0 XB1.2.1 ? PC1.2 0x00519930 PC1.1 0x0050E920 PC1.0 0x0050EDE0 XB1.0 ?.
CreatureSounds::CreatureSounds()
{
    memset(pSoundListArray, 0, sizeof(pSoundListArray));
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00519AD0 XB1.2.1 0x822682A8 PC1.2 0x00519D30 PC1.1 0x0050EB80 PC1.0 0x0050F0C0 XB1.0 ?.
const char* CreatureSounds::PickCreatureSoundFile(CREATURE_SOUND_TYPE aeType)
{
    const char* pretfile = 0;
    for (BSSimpleList<CREATURE_SOUND*>* plist = GetCreatureSoundList(aeType); plist; plist = plist->m_pkNext)
    {
        if (plist->IsEmpty())
            break;
        if (pretfile)
            break;
        CREATURE_SOUND* pdata = plist->m_item;
        if (pdata->pSound)
        {
            if (Random() % 100 < pdata->iChance)
            {
                const char* pFile = ((TESSound*)pdata->pSound)->GetSoundFile();
                pretfile = pFile;
            }
        }
    }
    return pretfile;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00519900 XB1.2.1 ? PC1.2 0x00519B60 PC1.1 0x0050EC00 PC1.0 0x0050F140 XB1.0 ?.
const TESSound* CreatureSounds::PickCreatureSound(CREATURE_SOUND_TYPE aeType)
{
    const TESSound* presult = 0;
    for (BSSimpleList<CREATURE_SOUND*>* plist = GetCreatureSoundList(aeType); plist; plist = plist->m_pkNext)
    {
        if (plist->IsEmpty())
            break;
        if (presult)
            break;
        CREATURE_SOUND* pdata = plist->m_item;
        if (pdata->pSound)
        {
            if (Random() % 100 < pdata->iChance)
                presult = pdata->pSound;
        }
    }
    return presult;
}
