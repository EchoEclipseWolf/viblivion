// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/TESIdleManager.h).
#ifndef TESSHARED_TESIDLEMANAGER_H
#define TESSHARED_TESIDLEMANAGER_H

#include "TESShared/NiFormArray.h"
#include "TESShared/BSTCaseInsensitiveStringMap.h"
#include "BSShared/BSTPersistentList.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiGeometry.h"
#include "TESShared/FaceGen/BSFaceGenModel.h"
#include "SDK/BSMemory/MemoryHeap.h"
#include "TESShared/BSString.h"
#include "TESShared/TESCondition.h"
#include "TESShared/TESForm.h"
#include "TESShared/TESModelAnim.h"
#include "TESShared/Animation.h"

// Top-level idles, one array per animation group.
// Type location src: OR PDB.
// CLASS TESIdleManager. Name src: OR PDB
class TESIdleManager
{
public:
    // FUNCTION PC1.2.1 0x00521950 XB1.2.1 ? PC1.2 0x00521B80 PC1.1 0x00516710 PC1.0 0x00516CA0 XB1.0 ?.
    TESIdleManager();
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00521370 XB1.2.1 0x82271860 PC1.2 0x005215A0 PC1.1 0x00516260 PC1.0 0x005167F0 XB1.0 ?.
    static void GetIdleDirName(const char* apInDir, BSStringT<char>& apOutDir);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00520FA0 XB1.2.1 0x82271190 PC1.2 0x005211D0 PC1.1 0x00515DF0 PC1.0 0x00516360 XB1.0 ?.
    void InitRootIdleArrays();
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00520EB0 XB1.2.1 0x822710E0 PC1.2 0x005210E0 PC1.1 0x00515D50 PC1.0 0x005162C0 XB1.0 ?.
    static void InitIdle(TESIdleForm* apIdle);
    // FUNCTION PC1.2.1 0x005219B0 XB1.2.1 ? PC1.2 0x00521BE0 PC1.1 0x005168A0 PC1.0 0x00516E30 XB1.0 ?.
    ~TESIdleManager();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005210A0 XB1.2.1 0x822714B8 PC1.2 0x005212D0 PC1.1 0x00515EF0 PC1.0 0x00516460 XB1.0 ?.
    void DestroyRootIdleArrayForms();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005217E0 XB1.2.1 0x822712A8 PC1.2 0x00521A10 PC1.1 0x00516760 PC1.0 0x00516CF0 XB1.0 ?.
    void DestroyRootIdleArrays();
protected:
    BSTCaseInsensitiveStringMap<IDLE_ANIM_ROOT*> IdleArrayMap; // 00. Name src: OR PDB

public:
    // Array that holds a top-level idle.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00520F00 XB1.2.1 ? PC1.2 0x00521130 PC1.1 0x00515DA0 PC1.0 0x00516310 XB1.0 ?.
    static void SetUsedItem(TESObject* apObject);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00520F20 XB1.2.1 ? PC1.2 0x00521150 PC1.1 0x00515DC0 PC1.0 0x00516330 XB1.0 ?.
    static void SetUsedItemLevel(SInt32 aiLevel);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00520F10 XB1.2.1 ? PC1.2 0x00521140 PC1.1 0x00515DB0 PC1.0 0x00516320 XB1.0 ?.
    static SInt32 GetUsedItemLevel();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00520F30 XB1.2.1 ? PC1.2 0x00521160 PC1.1 0x00515DD0 PC1.0 0x00516340 XB1.0 ?.
    static bool GetUsedItemActivate();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00520F40 XB1.2.1 ? PC1.2 0x00521170 PC1.1 0x00515DE0 PC1.0 0x00516350 XB1.0 ?.
    static void SetUsedItemActivate(bool abactive);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00521730 XB1.2.1 ? PC1.2 0x00521960 PC1.1 0x005163F0 PC1.0 0x00516980 XB1.0 ?.
    NiFormArray* GetRootIdleArray(TESForm* apForm);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiFormArray* GetRootIdleArray(const char* apIdleDir);
    // Array for the animation group of an idle.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x005216A0 XB1.2.1 ? PC1.2 0x005218D0 PC1.1 0x00516690 PC1.0 0x00516C20 XB1.0 ?.
    NiFormArray* AddRootIdleArray(TESForm* apForm);
    // Picks the idle an actor should play.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00521450 XB1.2.1 0x82271950 PC1.2 0x00521680 PC1.1 0x00516490 PC1.0 0x00516A20 XB1.0 ?.
    TESIdleForm* GetIdleToPlay(TESObjectREFR* apActor, TESObjectREFR* apTargetRef);
    // KF file list of the idle directory holding a path.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00521190 XB1.2.1 0x82271780 PC1.2 0x005213C0 PC1.1 0x00515FE0 PC1.0 0x00516550 XB1.0 ?.
    BSSimpleList<const char*>* GetRootFilenameList(const char* apIdleDir);
    // Array for an animation group name.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x005215C0 XB1.2.1 0x82271628 PC1.2 0x005217F0 PC1.1 0x005165C0 PC1.0 0x00516B50 XB1.0 ?.
    NiFormArray* AddRootIdleArray(const char* apIdleDir);

protected:
    // GLOBAL PC1.2.1 0x00B362C4 XB1.2.1 ? PC1.2 0x00B362C4 PC1.1 0x00AF467C PC1.0 0x00ADBC7C XB1.0 ?. Name src: OR PDB
    static TESObject* pUsedItem;
    // GLOBAL PC1.2.1 0x00B10A6C XB1.2.1 ? PC1.2 0x00B10A6C PC1.1 0x00AD1A3C PC1.0 0x00ABC43C XB1.0 ?. Name src: OR PDB
    static SInt32 iUsedItemLevel;
    // GLOBAL PC1.2.1 0x00B362C8 XB1.2.1 ? PC1.2 0x00B362C8 PC1.1 0x00AF4680 PC1.0 0x00ADBC80 XB1.0 ?. Name src: OR PDB
    static bool bActivate;
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00520EF0 XB1.2.1 ? PC1.2 0x00521120 PC1.1 0x00515D90 PC1.0 0x00516300 XB1.0 ?.
    static TESForm* GetUsedItem();
};

#endif // TESSHARED_TESIDLEMANAGER_H
