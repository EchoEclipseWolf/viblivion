// File src: OR PDB (W:/Altar/Oblivion/Sources/Oblivion/AI/TrespassPackage.h).
#ifndef OBLIVION_TRESPASSPACKAGE_H
#define OBLIVION_TRESPASSPACKAGE_H

#include "TESShared/BSSimpleList.h"
#include "TESShared/Package.h"
#include "TESShared/TESCondition.h"
#include "TESShared/TESForm.h"

class TESForm;
class TESObjectREFR;

// Package of a guard confronting a trespasser.
// Type location src: OR PDB.
// CLASS TrespassPackage. Name src: EXE
class TrespassPackage : public TESPackage
{
    friend class MiddleHighProcess;
    friend class Actor;
    friend class Character;
    friend class HighProcess;
public:
    // FUNCTION PC1.2.1 0x0067D300 XB1.2.1 ? PC1.2 0x0067CCE0 PC1.1 0x00667180 PC1.0 0x00667290 XB1.0 ?.
    TrespassPackage();
    // Args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0067D3A0 XB1.2.1 0x82432828 PC1.2 0x0067CD80 PC1.1 0x00667390 PC1.0 0x006674A0 XB1.0 ?.
    TrespassPackage(Actor* apCriminal, TESForm* apOwner, TESForm* apObjectTrespassed, SInt32 aiwarninglevel);
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 0x006671B0 PC1.0 0x006672C0 XB1.0 ? TrespassPackage::~TrespassPackage.
    virtual ~TrespassPackage() {}
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0067D4F0 XB1.2.1 0x824329B8 PC1.2 0x0067CED0 PC1.1 0x006671D0 PC1.0 0x006672E0 XB1.0 ?.
    virtual UInt16 GetSaveSize();                           // 37
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0067D510 XB1.2.1 0x82432A10 PC1.2 0x0067CEF0 PC1.1 0x00667200 PC1.0 0x00667310 XB1.0 ?.
    virtual void SaveGame();                                // 38
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0067D5C0 XB1.2.1 0x82432AF8 PC1.2 0x0067CFA0 PC1.1 0x006672B0 PC1.0 0x006673C0 XB1.0 ?.
    virtual void LoadGame();                                // 39
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0067D340 XB1.2.1 0x82432BC0 PC1.2 0x0067CD20 PC1.1 0x00667340 PC1.0 0x00667450 XB1.0 ?.
    virtual void InitLoadGame();                            // 3A

    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0067D330 XB1.2.1 ? PC1.2 0x0067CD10 PC1.1 0x006671C0 PC1.0 0x006672D0 XB1.0 ?.
    void ModWarning(SInt32 value);

    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void ModWarningTimer(float aftime) { fwarningtimer += aftime; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void ModNumberActors(SInt32 aiDelta) { iNumberActors += aiDelta; }

private:
    float fwarningtimer;                    // 3C. Name src: OR PDB
    SInt32 iwarning;                   // 40. Name src: OR PDB
    TESForm* pOwner;                 // 44 form ID until resolved by Unk_3A. Name src: OR PDB
    TESForm* pObjectOwned;                 // 48 form ID until resolved by Unk_3A. Name src: OR PDB
    SInt32 iCrimeNumber;                   // 4C. Name src: OR PDB
    SInt32 iwarninglevel;                   // 50 saved from version 0x6C. Name src: OR PDB
    SInt32 iNumberActors;                   // 54 saved from version 0x6C. Name src: OR PDB
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    SInt32 GetNumberActors();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    SInt32 GetCrimeNumber() { return iCrimeNumber; }
public:
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    SInt32 GetWarningMaxLevel() { return iwarninglevel; }
public:
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    float GetWarningTimer() { return fwarningtimer; }
public:
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    SInt32 GetWarning() { return iwarning; }
};

#endif
