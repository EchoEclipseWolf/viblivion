// File src: OR PDB (W:/Altar/Oblivion/Sources/Oblivion/AI/AlarmPackage.h).
#ifndef GAME_CRIME_H
#define GAME_CRIME_H

#include "TESShared/BSSimpleList.h"
#include "TESShared/Package.h"
#include "TESShared/TESCondition.h"
#include "TESShared/TESForm.h"
#include "Types.h"

class TESBoundObject;

class Actor;
class TESForm;
class TESObjectREFR;

// A reported crime, kept by the process manager. Only the members used so far
// are declared.
// Type location src: OR PDB.
// CLASS Crime. Name src: OR PDB
class Crime
{
    friend class Character;
    friend class HighProcess;
    friend class ProcessLists;
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetOwnershipCrime(TESForm* a) { pOwnership = a; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    TESForm* GetOwnershipCrime() { return pOwnership; }
    // Args src: OR PDB.
    // FUNCTION PC1.2.1 0x006070B0 XB1.2.1 ? PC1.2 0x00606EF0 PC1.1 0x005F6570 PC1.0 0x005F6660 XB1.0 ?.
    Crime(TESPackage::CRIME_TYPE type, TESObjectREFR* victim, Actor* criminal, TESBoundObject* apObject, SInt32 aiNumber, TESForm* owner);
    // Empty crime read from a save game.
    // FUNCTION PC1.2.1 0x00605E50 XB1.2.1 ? PC1.2 0x00605C90 PC1.1 0x005F6540 PC1.0 0x005F6630 XB1.0 ?.
    Crime();
    // FUNCTION PC1.2.1 0x00605E80 XB1.2.1 0x823A1F40 PC1.2 0x00605CC0 PC1.1 0x005F65D0 PC1.0 0x005F66C0 XB1.0 ?.
    ~Crime();
    // Names unknown.
    // Returns the disposition change for a witness.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00605F60 XB1.2.1 0x82395AD8 PC1.2 0x00605DA0 PC1.1 0x005F62F0 PC1.0 0x005F63E0 XB1.0 ?.
    SInt32 GetDispositionModforCrime(Actor* apactor, bool abPersonal);
    // Whether a witness with the given disposition reports the crime.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00605E20 XB1.2.1 0x823958F8 PC1.2 0x00605C60 PC1.1 0x005F62D0 PC1.0 0x005F63C0 XB1.0 ?.
    bool DoesActorCareAboutCrime(SInt32 aidisp, Actor* apactor);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00605F00 XB1.2.1 ? PC1.2 0x00605D40 PC1.1 0x005F6630 PC1.0 0x005F6720 XB1.0 ?.
    void AddtoActorKnowList(Actor* apActor);
    // Returns the number of witnesses.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00605F30 XB1.2.1 0x82395A78 PC1.2 0x00605D70 PC1.1 0x005F66E0 PC1.0 0x005F67D0 XB1.0 ?.
    SInt32 GetRefCount();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00605ED0 XB1.2.1 ? PC1.2 0x00605D10 PC1.1 0x005F6600 PC1.0 0x005F66F0 XB1.0 ?.
    bool DoesActorKnowaboutCrime(Actor* apActor);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00607110 XB1.2.1 ? PC1.2 0x00606F50 PC1.1 0x005F6660 PC1.0 0x005F6750 XB1.0 ?.
    void RemoveActorKnowList(Actor* apActor);
    // Lowers the disposition of every witness that is not a guard toward the criminal.
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00607120 XB1.2.1 0x82395980 PC1.2 0x00606F60 PC1.1 0x005F6670 PC1.0 0x005F6760 XB1.0 ?.
    void ModActorKnowListDispositionBack();
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00606140 XB1.2.1 0x82395D88 PC1.2 0x00605F80 PC1.1 0x005F64B0 PC1.0 0x005F65A0 XB1.0 ?.
    float GetCrimeGoldAmount();
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x006061F0 XB1.2.1 0x82395EC0 PC1.2 0x00606030 PC1.1 0x005F6710 PC1.0 0x005F6800 XB1.0 ?.
    UInt16 GetSaveSize();
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x006062B0 XB1.2.1 0x82395F90 PC1.2 0x006060F0 PC1.1 0x005F67C0 PC1.0 0x005F68B0 XB1.0 ?.
    void SaveGame();
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00606520 XB1.2.1 0x82396230 PC1.2 0x00606360 PC1.1 0x005F6A30 PC1.0 0x005F6B20 XB1.0 ?.
    void LoadGame();
    // Resolves the form IDs after a load.
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x006071A0 XB1.2.1 ? PC1.2 0x00606FE0 PC1.1 0x005F6D30 PC1.0 0x005F6E20 XB1.0 ?.
    void InitLoadGame();

    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    TESObjectREFR* GetCrimeTarget() { return pcrimetarget; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    Actor* GetCriminal() { return pcriminal; }

private:
    SInt32 iRefCount;                   // 00. Name src: OR PDB
    TESPackage::CRIME_TYPE ecrime;                    // 04. Name src: OR PDB
    TESObjectREFR* pcrimetarget;          // 08. Name src: OR PDB
    Actor* pcriminal;                // 0C. Name src: OR PDB
    bool breported;                     // 10. Name src: OR PDB
    bool bgoldadded;                     // 11. Name src: OR PDB
public:
    UInt8 pad12[2];                 // 12. Name src: inferred
private:
    TESBoundObject* pObjectStolen;                   // 14. Name src: OR PDB
    SInt32 inumberstolen;                   // 18. Name src: OR PDB
    BSSimpleList<Actor*> pActorsknowofCrime; // 1C. Name src: OR PDB
    TESForm* pOwnership;                 // 24. Name src: OR PDB
    SInt32 iCrimeNumber;                      // 28. Name src: OR PDB
    bool bguardrespond;                     // 2C. Name src: OR PDB
public:
    UInt8 pad2D[3];                 // 2D. Name src: inferred
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    SInt32 GetCrimeNumber() { return iCrimeNumber; }
    // Numbers the crime after the matching ones already listed.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetCrimeNumber();
public:
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool GetGuardResponding() { return bguardrespond; }
public:
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool GetReportedflag() { return breported; }
public:
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    TESPackage::CRIME_TYPE GetCrimeType() { return ecrime; }
};

// Package of a guard reacting to a crime.
// Type location src: OR PDB.
// CLASS AlarmPackage. Name src: EXE
class AlarmPackage : public TESPackage
{
public:
    // FUNCTION PC1.2.1 0x00606860 XB1.2.1 ? PC1.2 0x006066A0 PC1.1 0x005F6E50 PC1.0 0x005F6F40 XB1.0 ?.
    AlarmPackage();
    // Args src: OR PDB.
    // FUNCTION PC1.2.1 0x006068D0 XB1.2.1 ? PC1.2 0x00606710 PC1.1 0x005F6ED0 PC1.0 0x005F6FC0 XB1.0 ?.
    AlarmPackage(Crime* crime);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00606AD0 XB1.2.1 ? PC1.2 0x00606910 PC1.1 0x005F6FE0 PC1.0 0x005F70D0 XB1.0 ?.
    bool IsCrimeInList(Crime* apCrime);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00606B00 XB1.2.1 ? PC1.2 0x00606940 PC1.1 0x005F7010 PC1.0 0x005F7100 XB1.0 ?.
    void AddCrime(Crime* apcrime);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00606B50 XB1.2.1 ? PC1.2 0x00606990 PC1.1 0x005F7020 PC1.0 0x005F7110 XB1.0 ?.
    void RemoveCrime(Crime* apCrime, Actor* apOther);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00606A20 XB1.2.1 0x82396750 PC1.2 0x00606860 PC1.1 0x005F6F80 PC1.0 0x005F7070 XB1.0 ?.
    virtual void Copy(TESForm* apCopy);
    // FUNCTION PC1.2.1 0x00606960 XB1.2.1 ? PC1.2 0x006067A0 PC1.1 0x005F6F50 PC1.0 0x005F7040 XB1.0 ?.
    virtual ~AlarmPackage();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00606B80 XB1.2.1 0x823967E8 PC1.2 0x006069C0 PC1.1 0x005F7050 PC1.0 0x005F7140 XB1.0 ?.
    virtual UInt16 GetSaveSize();                           // 37
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00606C50 XB1.2.1 0x823968C0 PC1.2 0x00606A90 PC1.1 0x005F7120 PC1.0 0x005F7210 XB1.0 ?.
    virtual void SaveGame();                                // 38
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00606E10 XB1.2.1 0x82396AF0 PC1.2 0x00606C50 PC1.1 0x005F72E0 PC1.0 0x005F73D0 XB1.0 ?.
    virtual void LoadGame();                                // 39

private:
    BSSimpleList<Crime*>* pCrimeList;     // 3C. Name src: OR PDB
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    BSSimpleList<Crime*>* GetCrimeList() { return pCrimeList; }
};

#endif
