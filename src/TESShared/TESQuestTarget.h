// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/TESQuestTarget.h).
#ifndef TESSHARED_TESQUESTTARGET_H
#define TESSHARED_TESQUESTTARGET_H

#include "TESShared/TESCondition.h"
#include "TESShared/TESForm.h"
#include "TESShared/TESFullName.h"
#include "TESShared/TESIcon.h"
#include "TESShared/TESQuest.h"
#include "TESShared/TESScript.h"
#include "TESShared/TESScriptableForm.h"

class TESObjectREFR;

class TESFile;

// A quest target. Only the save function is known.
// Type location src: OR PDB.
// CLASS TESQuestTarget. Name src: OR PDB
class TESQuestTarget
{
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetClosestLoadDoor(TESObjectREFR* a);
    // FUNCTION PC1.2.1 0x0052B310 XB1.2.1 ? PC1.2 0x0052B040 PC1.1 0x0051FE30 PC1.0 0x00520290 XB1.0 ?.
    TESQuestTarget();
    // FUNCTION PC1.2.1 0x0052B330 XB1.2.1 ? PC1.2 0x0052B060 PC1.1 0x0051FE50 PC1.0 0x005202B0 XB1.0 ?.
    ~TESQuestTarget();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0052B3F0 XB1.2.1 ? PC1.2 0x0052B120 PC1.1 0x0051FF10 PC1.0 0x00520370 XB1.0 ?.
    void Load(TESFile* apFile);
    // Writes the target subrecords; empty in the game.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x0060D0A0 XB1.2.1 ? PC1.2 F0x009569D0 PC1.1 F0x005287E0 PC1.0 F0x00463110 XB1.0 ?.
    void Save();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0052B340 XB1.2.1 ? PC1.2 0x0052B070 PC1.1 0x0051FE60 PC1.0 0x005202C0 XB1.0 ?.
    void InitItem(TESForm* apOwner);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0052B440 XB1.2.1 0x8227DBA0 PC1.2 0x0052B170 PC1.1 0x0051FF70 PC1.0 0x005203D0 XB1.0 ?.
    TESObjectREFR* GetReference(bool arg);
    // Whether the compass marker ignores locked doors (QSTA flag 1).
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x0068CA20 XB1.2.1 ? PC1.2 F0x0068C400 PC1.1 F0x0051FF60 PC1.0 F0x005203C0 XB1.0 ?.
    bool GetIgnoreLocks();

protected:
    UInt8 cFlags;                    // 00 QSTA. Name src: OR PDB
public:
    UInt8 pad01[3];                 // 01. Name src: inferred
protected:
    TESCondition objConditions;        // 04. Name src: OR PDB
    TESObjectREFR* m_pTargetRef;                  // 0C QSTA form ID, a form after fixup. Name src: OR PDB
    TESObjectREFR* m_pClosestLoadDoor;             // 10. Name src: OR PDB
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    TESCondition* GetConditions() { return &this->objConditions; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    TESObjectREFR* GetClosestLoadDoor() { return m_pClosestLoadDoor; }
};

#endif
