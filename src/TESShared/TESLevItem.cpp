// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/TESLevItem.cpp).
#include "Gamebryo2.0/CORELIBS/NiMain/NiNode.h"
#include <malloc.h>
#include "Oblivion/AI/PlayerCharacter.h"
#include "TESShared/MessageHandler.h"
#include <string.h>
#include "TESShared/Settings/Setting.h"
#include "TESShared/TESActorBase.h"
#include "TESShared/TESContainer.h"
#include "TESShared/TESDataHandler.h"
#include "TESShared/TESFile.h"
#include "TESShared/TESLevCreature.h"
#include "TESShared/TESLevItem.h"
#include "TESShared/TESLevSpell.h"
#include "TESShared/TESObjectREFR.h"
#include "TESShared/TESSaveLoadGame.h"

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004B0300 XB1.2.1 0x821E0810 PC1.2 0x004B0010 PC1.1 0x004A8340 PC1.0 0x004A8560 XB1.0 ?.
SInt32 TESLevItem::GetMaxLevelDifference()
{
    return TESLevItem::iLevItemLevelDifferenceMax.uValue.u;
}

// FUNCTION PC1.2.1 0x004AFFC0 XB1.2.1 ? PC1.2 0x004AFD10 PC1.1 0x004A8100 PC1.0 0x004A82E0 XB1.0 ?.
TESLevItem::~TESLevItem()
{
    TESForm::ClearData();
}

// FUNCTION PC1.2.1 0x004B0120 XB1.2.1 0x821E03D8 PC1.2 0x004AFE80 PC1.1 0x004A83C0 PC1.0 0x004A85E0 XB1.0 ?.

// FUNCTION PC1.2.1 0x004B0480 XB1.2.1 0x821E03D8 PC1.2 0x004B0190 PC1.1 0x004A86B0 PC1.0 0x004A88A0 XB1.0 ?.

// FUNCTION PC1.2.1 0x004AF6C0 XB1.2.1 0x821DF698 PC1.2 0x004AF410 PC1.1 0x004A79E0 PC1.0 0x004A7BA0 XB1.0 ?.

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004B0040 XB1.2.1 0x821E06D0 PC1.2 0x004AFDA0 PC1.1 0x004A82D0 PC1.0 0x004A84C0 XB1.0 ?.
void TESLevItem::Copy(TESForm* apCopy)
{
    TESLevItem* pllcopy = dynamic_cast<TESLevItem*>(apCopy);
    if (pllcopy)
        CopyAllComponents(apCopy);
}

// FUNCTION PC1.2.1 0x004B00B0 XB1.2.1 ? PC1.2 0x004AFE10 PC1.1 0x004A8350 PC1.0 0x004A8570 XB1.0 ?.
TESLevItem::TESLevItem()
{
    SetFormType(LVLI_ID);
    TESForm::InitializeData();
}

// Name src: EXE. Args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004B0160 XB1.2.1 0x821E0488 PC1.2 0x004AFEA0 PC1.1 0x004A8170 PC1.0 0x004A8360 XB1.0 ?.
bool TESLevItem::Load(TESFile* apFile)
{
    if ((UInt8)apFile->GetTESForm() != LVLI_ID)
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
        case 'ATAD':
            {
                UInt8 cflags = 0;
                LoadData(apFile, &cflags, 1);
                SetMultCalc(cflags != 0);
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

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004B0070 XB1.2.1 0x821E0738 PC1.2 0x004AFDD0 PC1.1 0x004A8300 PC1.0 0x004A84F0 XB1.0 ?.
bool TESLevItem::Compare(TESForm* apCompare)
{
    TESLevItem* pcomp = dynamic_cast<TESLevItem*>(apCompare);
    if (!pcomp)
        return true;
    return CompareAllComponents(pcomp) ? true : false;
}

// Game settings defined in this file.
// INIT PC1.2.1 0x009E2210 XB1.2.1 0x829E3DD8 PC1.2 0x009E1F30 PC1.1 0x009AAB70 PC1.0 0x009A0CD0 XB1.0 ?.
// DEST PC1.2.1 0x00A1B3B0 XB1.2.1 0x82A19058 PC1.2 0x00A1B0D0 PC1.1 0x009F1A70 PC1.0 0x009E03F0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B35AB8 XB1.2.1 0x82A70FDC PC1.2 0x00B35AB8 PC1.1 0x00AF2400 PC1.0 0x00ADA6E0 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> TESLevItem::iLevItemLevelDifferenceMax("iLevItemLevelDifferenceMax", 0);
