// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/TESLevSpell.cpp).
#include "Gamebryo2.0/CORELIBS/NiMain/NiNode.h"
#include <malloc.h>
#include "Oblivion/AI/Actor.h"
#include "Oblivion/AI/PlayerCharacter.h"
#include "TESShared/MessageHandler.h"
#include <string.h>
#include "TESShared/Magic/EffectItemList.h"
#include "TESShared/Magic/MagicItem.h"
#include "TESShared/Magic/MagicSystem.h"
#include "TESShared/Magic/SpellItem.h"
#include "TESShared/TESActorBase.h"
#include "TESShared/TESContainer.h"
#include "TESShared/TESDataHandler.h"
#include "TESShared/TESFile.h"
#include "TESShared/TESLevItem.h"
#include "TESShared/TESLevSpell.h"
#include "TESShared/TESObjectREFR.h"
#include "TESShared/TESObjectTREE.h"
#include "TESShared/TESSaveLoadGame.h"

// FUNCTION PC1.2.1 0x004B0310 XB1.2.1 0x821E0820 PC1.2 0x004B0020 PC1.1 0x004A8450 PC1.0 0x004A8670 XB1.0 ?.
TESLevSpell::~TESLevSpell()
{
    TESForm::ClearData();
}

// FUNCTION PC1.2.1 0x004B0400 XB1.2.1 ? PC1.2 0x004B0110 PC1.1 0x004A83E0 PC1.0 0x004A8600 XB1.0 ?.
TESLevSpell::TESLevSpell()
{
    SetFormType(LVSP_ID);
    SetInitialized(1);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x004B0140 XB1.2.1 ? PC1.2 F0x004B01B0 PC1.1 F0x004A84C0 PC1.0 F0x004A86E0 XB1.0 ?.
void TESLevSpell::Save()
{
    StartForm();
    TESLeveledList::Save();
    CloseForm();
}

// Name src: EXE. Args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004B04A0 XB1.2.1 0x821E0908 PC1.2 0x004B01D0 PC1.1 0x004A84E0 PC1.0 0x004A8700 XB1.0 ?.
bool TESLevSpell::Load(TESFile* apFile)
{
    if ((UInt8)apFile->GetTESForm() != LVSP_ID)
        return false;
    LoadForm(apFile);
    do
    {
        switch ((SInt32)apFile->GetTESChunk())
        {
        case 'DLVL':
            {
                UInt8 cdata = 0;
                apFile->GetChunkData(&cdata, 0);
                if (cdata & 0x80)
                    SetCalcAllBelow(true);
                else
                    SetCalcAllBelow(false);
                cdata &= 0x7F;
                SetChanceNone(cdata);
            }
            break;
        case 'DIDE':
            {
                char* pMessage = (char*)_alloca(apFile->GetChunkSize());
                apFile->GetChunkData(pMessage, 0x200);
                SetFormEditorID(pMessage);
            }
            break;
        case 'FLVL':
            apFile->GetChunkData(&this->TESLeveledList::cLLFlags, 0);
            break;
        case 'OLVL':
            {
                LEVELED_OBJECT::ReadWriteData fileLevObjReadWrite;
                memset(&fileLevObjReadWrite, 0, sizeof(fileLevObjReadWrite));
                fileLevObjReadWrite.sCount = 1;
                apFile->GetChunkData(&fileLevObjReadWrite, 0xC);
                AddLeveledObject(fileLevObjReadWrite.sLevel, fileLevObjReadWrite.sCount, (TESForm*)(uintptr_t)fileLevObjReadWrite.pForm);
            }
            break;
        }
    } while (apFile->NextChunk());
    SetInitialized(0);
    return true;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004B0390 XB1.2.1 0x821E0AF8 PC1.2 0x004B00A0 PC1.1 0x004A8610 PC1.0 0x004A8830 XB1.0 ?.
void TESLevSpell::Copy(TESForm* apCopy)
{
    TESLevSpell* pllcopy = dynamic_cast<TESLevSpell*>(apCopy);
    if (pllcopy)
        CopyAllComponents(apCopy);
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004B03C0 XB1.2.1 0x821E0B60 PC1.2 0x004B00D0 PC1.1 0x004A8640 PC1.0 0x004A8860 XB1.0 ?.
bool TESLevSpell::Compare(TESForm* apCompare)
{
    TESLevSpell* pcomp = dynamic_cast<TESLevSpell*>(apCompare);
    if (!pcomp)
        return true;
    return CompareAllComponents(pcomp) ? true : false;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x004B02D0 XB1.2.1 ? PC1.2 F0x004B0310 PC1.1 F0x004A8680 PC1.0 F0x004A8530 XB1.0 ?.
void TESLevSpell::InitItem()
{
    if (!GetInitialized())
    {
        TESLeveledList::InitItem(this);
        SetInitialized(1);
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004B05E0 XB1.2.1 0x821E0BE8 PC1.2 0x004B0340 PC1.1 0x004A86D0 PC1.0 0x004A88C0 XB1.0 ?.
void TESLevSpell::CalculateCurrentForm(MagicSystem::School aeSchool, UInt16 asLevel, TESForm*& apOutForm, UInt16& asOutCount, bool abRecurse)
{
    apOutForm = 0;
    asOutCount = 0;
    UInt8 chancenone = GetChanceNone();
    if (chancenone > 0)
    {
        int rnone = Random();
        if (rnone % 100 < chancenone)
            return;
    }
    int bestLevel = 0;
    int ivalidcount = 1;
    BSSimpleList<LEVELED_OBJECT*>* pfirstvalid = 0;
    for (BSSimpleList<LEVELED_OBJECT*>* plist = &(TESLeveledList::leveledList); plist; plist = plist->m_pkNext)
    {
        if (!plist->GetItem())
            break;
        LEVELED_OBJECT* pdata = plist->m_item;
        MagicItem* pmagicItem = dynamic_cast<MagicItem*>(pdata->pForm);
        int ithislevel = pdata->sLevel;
        if (ithislevel > asLevel)
            break;
        if (pmagicItem && MagicSystem::MagicSkillToSchool(pmagicItem->GetAssociatedSkill()) != aeSchool)
            break;
        if (ithislevel > bestLevel && (!bestLevel || !GetCalcAllBelow()))
        {
            ivalidcount = 1;
            pfirstvalid = plist;
            bestLevel = ithislevel;
        }
        else
            ivalidcount++;
    }
    if (!pfirstvalid)
        return;
    int ishift = Random() % ivalidcount;
    BSSimpleList<LEVELED_OBJECT*>* plist = pfirstvalid;
    while (ishift)
    {
        plist = plist->m_pkNext;
        ishift--;
        if (!plist)
            return;
    }
    LEVELED_OBJECT* pdata = plist->m_item;
    TESForm* poutform = pdata->pForm;
    UInt16 soutcount = pdata->sCount;
    TESLevSpell* plevlist = dynamic_cast<TESLevSpell*>(poutform);
    if (plevlist && abRecurse)
    {
        TESForm* psubform = 0;
        UInt16 ssubcount = 0;
        plevlist->CalculateCurrentForm(aeSchool, asLevel, psubform, ssubcount, abRecurse);
        poutform = psubform;
        soutcount = ssubcount * soutcount;
    }
    apOutForm = poutform;
    asOutCount = soutcount;
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x004B0770 XB1.2.1 0x821E0DE0 PC1.2 0x004B04D0 PC1.1 0x004A8850 PC1.0 0x004A8A40 XB1.0 ?.
SpellItem* TESLevSpell::GetLeveledSpell(MagicSystem::School aeSchool, SInt16 asLevel)
{
    SpellItem* pResult = NULL;
    TESForm* presultForm = pResult;
    UInt16 scount;
    CalculateCurrentForm(aeSchool, asLevel, presultForm, scount, true);
    if (presultForm)
        pResult = dynamic_cast<SpellItem*>(presultForm);
    return pResult;
}

// Resolves the leveled list into a list of spells.
// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004B07C0 XB1.2.1 0x821E0E68 PC1.2 0x004B0520 PC1.1 0x004A88A0 PC1.0 0x004A8A90 XB1.0 ?.
BSSimpleList<SpellItem*>* TESLevSpell::GetLeveledSpells(MagicSystem::School aeSchool, SInt16 asLevel)
{
    BSSimpleList<SpellItem*>* presultingList = 0;
    if (TESLeveledList::GetUseAll())
    {
        BSSimpleList<LEVELED_OBJECT*>* pobjects = &(TESLeveledList::leveledList);
        while (pobjects)
        {
            LEVELED_OBJECT* pobject = pobjects->m_item;
            if (pobject)
            {
                if (!presultingList)
                    presultingList = new BSSimpleList<SpellItem*>;
                SpellItem* pspell = dynamic_cast<SpellItem*>(pobject->pForm);
                if (pspell)
                    presultingList->AddHead(pspell);
                else
                {
                    TESLevSpell* plevSpell = dynamic_cast<TESLevSpell*>(pobject->pForm);
                    if (plevSpell)
                    {
                        SpellItem* pitem = plevSpell->GetLeveledSpell(aeSchool, asLevel);
                        if (pitem)
                            presultingList->AddHead(pitem);
                    }
                }
            }
            pobjects = pobjects->m_pkNext;
        }
    }
    else
    {
        SpellItem* pspell = GetLeveledSpell(aeSchool, asLevel);
        if (pspell)
        {
            presultingList = new BSSimpleList<SpellItem*>;
            presultingList->AddHead(pspell);
        }
    }
    return presultingList;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004B0920 XB1.2.1 0x821E0FF0 PC1.2 0x004B0680 PC1.1 0x004A8A00 PC1.0 0x004A8BF0 XB1.0 ?.
BSSimpleList<SpellItem*>* TESLevSpell::GetLeveledSpells(Actor* apCaster)
{
    BSSimpleList<SpellItem*>* presultingList = 0;
    for (SInt32 emagicSchool = 0; emagicSchool < 6; emagicSchool++)
    {
        BSSimpleList<SpellItem*>* phead = GetLeveledSpells((MagicSystem::School)emagicSchool, apCaster->GetActorValue(MagicSystem::MagicSchoolToSkill((MagicSystem::School)emagicSchool)));
        BSSimpleList<SpellItem*>* plist = phead;
        if (phead)
        {
            for (; phead; phead = phead->m_pkNext)
            {
                SpellItem* pspell = phead->m_item;
                if (pspell)
                {
                    bool bAdd;
                    if (!presultingList)
                    {
                        presultingList = new BSSimpleList<SpellItem*>;
                        bAdd = true;
                    }
                    else
                        bAdd = !presultingList->IsInList(pspell);
                    if (bAdd)
                        presultingList->AddHead(pspell);
                }
            }
            plist->RemoveAll();
        }
        delete plist;
    }
    return presultingList;
}

// Shared with TESLevSpell.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004B0140 XB1.2.1 0x821E08C8 PC1.2 0x004B01B0 PC1.1 0x004A84C0 PC1.0 0x004A86E0 XB1.0 ?.
void TESLevItem::Save()
{
    StartForm();
    TESLeveledList::Save();
    CloseForm();
}

// Shared with TESLevSpell.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004B02D0 XB1.2.1 0x821E07C0 PC1.2 0x004B0310 PC1.1 0x004A8680 PC1.0 0x004A8530 XB1.0 ?.
void TESLevItem::InitItem()
{
    if (!GetInitialized())
    {
        TESLeveledList::InitItem(this);
        SetInitialized(1);
    }
}
