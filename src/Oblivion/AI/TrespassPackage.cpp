// File src: OR PDB (W:/Altar/Oblivion/Sources/Oblivion/AI/TrespassPackage.cpp).
#include <float.h>
#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint3.h"
#include <malloc.h>
#include "Oblivion/AI/Actor.h"
#include "Oblivion/AI/BaseProcess.h"
#include "Oblivion/AI/PlayerCharacter.h"
#include "Oblivion/AI/TrespassPackage.h"
#include "Oblivion/AI/ProcessLists.h"
#include "TESShared/MessageHandler.h"
#include "SDK/BSMemory/MemoryHeap.h"
#include <stdlib.h>
#include "TESShared/Animation.h"
#include "TESShared/Magic/MagicItem.h"
#include "TESShared/Package.h"
#include "TESShared/PackageLocation.h"
#include "TESShared/PackageTarget.h"
#include "TESShared/TESAIForm.h"
#include "TESShared/TESCombatStyle.h"
#include "TESShared/TESDataHandler.h"
#include "TESShared/TESFile.h"
#include "TESShared/TESSaveLoadGame.h"
#include "TESShared/TESTopic.h"
#include <time.h>

// FUNCTION PC1.2.1 0x0067D300 XB1.2.1 ? PC1.2 0x0067CCE0 PC1.1 0x00667180 PC1.0 0x00667290 XB1.0 ?.
TrespassPackage::TrespassPackage() : fwarningtimer(0.0f), iwarning(0), pOwner(0), pObjectOwned(0)
{
    iCrimeNumber = 0xFFFFFFFF;
    iwarninglevel = 1;
}

// Args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0067D3A0 XB1.2.1 0x82432828 PC1.2 0x0067CD80 PC1.1 0x00667390 PC1.0 0x006674A0 XB1.0 ?.
TrespassPackage::TrespassPackage(Actor* apCriminal, TESForm* apOwner, TESForm* apObjectTrespassed, SInt32 aiwarninglevel) : fwarningtimer(0.0f), iwarning(0), pOwner(apOwner), pObjectOwned(apObjectTrespassed)
{
    SetPackType(PTYPE_TRESPASS);
    SetMustReachLocation(true);
    SetMustComplete(true);
    PackageLocation* ploc = new PackageLocation;
    ploc->SetLocType(PLT_REFERENCE);
    ploc->SetLocReference(apCriminal);
    SetPackageLocation(ploc);
    delete ploc;
    PackageTarget* pnew = new PackageTarget;
    SetPackageTarget(pnew);
    delete pnew;
    ePROCEDURE_TYPE = PACKAGE_PROCEDURE_TRESPASS;
    pPackTarg->SetTargType(PTT_REFERENCE);
    this->pPackTarg->SetTargReference(apCriminal);
    pPackTarg->SetTargValue(0x80);
    iCrimeNumber = 0xFFFFFFFF;
    iwarninglevel = aiwarninglevel;
    iNumberActors = 0;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0067D330 XB1.2.1 ? PC1.2 0x0067CD10 PC1.1 0x006671C0 PC1.0 0x006672D0 XB1.0 ?.
void TrespassPackage::ModWarning(SInt32 ainumb)
{
    iwarning += ainumb;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0067D4F0 XB1.2.1 0x824329B8 PC1.2 0x0067CED0 PC1.1 0x006671D0 PC1.0 0x006672E0 XB1.0 ?.
UInt16 TrespassPackage::GetSaveSize()
{
    UInt16 result = TESPackage::GetSaveSize() + 0xC;
    if (pSaveLoadGame->GetCurrentVersion() >= 0x6C)
        return result + 0x10;
    return result + 8;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0067D510 XB1.2.1 0x82432A10 PC1.2 0x0067CEF0 PC1.1 0x00667200 PC1.0 0x00667310 XB1.0 ?.
void TrespassPackage::SaveGame()
{
    TESPackage::SaveGame();
    SaveGameData(&fwarningtimer, 4);
    SaveGameData(&iwarning, 4);
    SaveGameData(&iCrimeNumber, 4);
    if (pSaveLoadGame->GetCurrentVersion() >= 0x6C)
    {
        SaveGameData(&iwarninglevel, 4);
        SaveGameData(&iNumberActors, 4);
    }
    UInt32 iownerID = 0;
    if (pOwner)
        iownerID = pOwner->GetFormID();
    SaveNumericID(&iownerID, 4);
    UInt32 iobjectOwnedID = 0;
    if (pObjectOwned)
        iobjectOwnedID = pObjectOwned->GetFormID();
    SaveNumericID(&iobjectOwnedID, 4);
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0067D5C0 XB1.2.1 0x82432AF8 PC1.2 0x0067CFA0 PC1.1 0x006672B0 PC1.0 0x006673C0 XB1.0 ?.
void TrespassPackage::LoadGame()
{
    TESPackage::LoadGame();
    LoadGameData(&fwarningtimer, 4);
    LoadGameData(&iwarning, 4);
    LoadGameData(&iCrimeNumber, 4);
    if (pSaveLoadGame->GetCurrentVersion() >= 0x6C)
    {
        LoadGameData(&iwarninglevel, 4);
        LoadGameData(&iNumberActors, 4);
    }
    UInt32 iownerID;
    LoadNumericID(&iownerID, 4);
    pOwner = (TESForm*)(uintptr_t)iownerID;
    UInt32 iobjectOwnedID;
    LoadNumericID(&iobjectOwnedID, 4);
    pObjectOwned = (TESForm*)(uintptr_t)iobjectOwnedID;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0067D340 XB1.2.1 0x82432BC0 PC1.2 0x0067CD20 PC1.1 0x00667340 PC1.0 0x00667450 XB1.0 ?.
void TrespassPackage::InitLoadGame()
{
    TESPackage::InitLoadGame();
    UInt32 iownerID = (UInt32)(uintptr_t)pOwner;
    if (iownerID)
        pOwner = TESForm::GetFormByNumericID(iownerID);
    UInt32 iobjectOwnedID = (UInt32)(uintptr_t)pObjectOwned;
    if (iobjectOwnedID)
        pObjectOwned = TESForm::GetFormByNumericID(iobjectOwnedID);
}
