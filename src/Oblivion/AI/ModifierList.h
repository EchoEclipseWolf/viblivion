// File src: OR PDB (W:/Altar/Oblivion/Sources/Oblivion/AI/ModifierList.h).
#ifndef TESSHARED_MODIFIERLIST_H
#define TESSHARED_MODIFIERLIST_H

#include "TESShared/BSSimpleList.h"
#include "Types.h"

// An actor value and its modifier.
// Type location src: FNV PDB.
// CLASS Modifier. Name src: OR PDB
class Modifier
{
public:
    // Name src: OR PDB
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    Modifier(char acKey, float afValue) : cKey(acKey) { SetValue(afValue); }
    // Name src: OR PDB
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    Modifier(Modifier* apModifier) : cKey(apModifier->cKey), fValue(apModifier->fValue) {}
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    float GetValue() { return fValue; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    char GetKey() { return cKey; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetKey(char acKey) { cKey = acKey; }
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x0067EC70 XB1.2.1 ? PC1.2 F0x0067E650 PC1.1 F0x006E0950 PC1.0 F0x00668B20 XB1.0 ?.
    void SetValue(float afValue);

private:
    char cKey;      // 00 Name src: OR PDB. Name src: OR PDB
public:
    UInt8 pad01[3]; // 01. Name src: inferred
private:
    float fValue;   // 04 Name src: OR PDB. Name src: OR PDB
};

// Fixed slots for the actor values ModifierList keeps out of its list, owned at 10.
// Type location src: OR PDB.
// CLASS FastModifierCollection. Name src: OR PDB
class FastModifierCollection
{
public:
    // FUNCTION PC1.2.1 0x0065BCA0 XB1.2.1 ? PC1.2 0x0065B7D0 PC1.1 0x00647380 PC1.0 0x00647590 XB1.0 ?.
    FastModifierCollection();
    // FUNCTION PC1.2.1 0x0065BCE0 XB1.2.1 0x8240A478 PC1.2 0x0065B810 PC1.1 0x006473C0 PC1.0 0x006475D0 XB1.0 ?.
    ~FastModifierCollection();

    Modifier* pHealthModifier;             // 00. Name src: OR PDB
    Modifier* pEncumbranceModifier;        // 04. Name src: OR PDB
    Modifier* pMagickaMultiplierModifier;  // 08. Name src: OR PDB
    Modifier* pParalysisModifier;          // 0C. Name src: OR PDB
    Modifier* pResponsibilityModifier;     // 10. Name src: OR PDB
    Modifier* pSilenceModifier;            // 14. Name src: OR PDB
    Modifier* pPersonalityModifier;        // 18. Name src: OR PDB
    Modifier* pWaterWalkingModifier;       // 1C. Name src: OR PDB
    Modifier* pChameleonModifier;          // 20. Name src: OR PDB
    Modifier* pInvisibilityModifier;       // 24. Name src: OR PDB
    Modifier* pNightEyeBonusModifier;      // 28. Name src: OR PDB
    Modifier* pAggressionModifier;         // 2C. Name src: OR PDB
    Modifier* pAcrobaticsModifier;         // 30. Name src: OR PDB
    Modifier* pEnduranceModifier;          // 34. Name src: OR PDB
    Modifier* pLuckModifier;               // 38. Name src: OR PDB
    Modifier* pStrengthModifier;           // 3C. Name src: OR PDB
    Modifier* pSpeedModifier;              // 40. Name src: OR PDB
    Modifier* pAthleticsModifier;          // 44. Name src: OR PDB
};

// Actor value modifiers, shared by actors (saved with their changes) and base actors
// (saved with kModified_BaseModifiers).
// Type location src: OR PDB.
// CLASS ModifierList. Name src: OR PDB
class ModifierList
{
public:
    // Enum src: OR PDB.
    // Type location src: OR PDB.
    enum ClampStyle
    {
        LE_ZERO = 0,
        NO_CLAMP = 1,
    };
    // FUNCTION PC1.2.1 0x0065BE10 XB1.2.1 0x82408548 PC1.2 0x0065B940 PC1.1 0x006474F0 PC1.0 0x00647700 XB1.0 ?.
    ModifierList();
    // FUNCTION PC1.2.1 0x0065CCC0 XB1.2.1 ? PC1.2 0x0065C770 PC1.1 0x006482C0 PC1.0 0x00648550 XB1.0 ?.
    ~ModifierList();
    // Adds to a modifier value, which stays at or below zero unless allowed.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0065BC70 XB1.2.1 ? PC1.2 0x0065B7A0 PC1.1 0x00647300 PC1.0 0x00647510 XB1.0 ?.
    static float ModifyAndClamp(float asValue, float asModifier, ModifierList::ClampStyle allowPositive);
    // Name src: OR PDB
    static SInt16 ModifyAndClamp(SInt16, SInt16, ModifierList::ClampStyle);
    // Adds to the modifier of an actor value.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0065CA60 XB1.2.1 0x82409728 PC1.2 0x0065C510 PC1.1 0x00648080 PC1.0 0x006482A0 XB1.0 ?.
    void AdjustModifier(char avCode, float amount, ModifierList::ClampStyle allowPositive);
    // Returns the save size of the modifiers.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0065C520 XB1.2.1 ? PC1.2 0x0065C050 PC1.1 0x00647BC0 PC1.0 0x00647DD0 XB1.0 ?.
    UInt16 GetSaveSize();
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0065C6A0 XB1.2.1 0x82408668 PC1.2 0x0065C150 PC1.1 0x00647CD0 PC1.0 0x00647EF0 XB1.0 ?.
    void DeleteAllModifiers();
    // Clears the modifiers. Same function as ModifierList::Revert.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0065CC90 XB1.2.1 0x8240A420 PC1.2 0x0065C740 PC1.1 0x006482A0 PC1.0 0x00648530 XB1.0 ?.
    void Revert();
    // Writes the modifiers to the save.
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0065C270 XB1.2.1 0x82409BF8 PC1.2 0x0065BDA0 PC1.1 0x00647910 PC1.0 0x00647B20 XB1.0 ?.
    void SaveGame();
    // Reads the modifiers from the save.
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0065CBB0 XB1.2.1 0x8240A020 PC1.2 0x0065C660 PC1.1 0x006481C0 PC1.0 0x00648450 XB1.0 ?.
    void LoadGame();
    // Replaces the modifiers with copies of another list's.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0065CD10 XB1.2.1 0x82408700 PC1.2 0x0065C7C0 PC1.1 0x00648310 PC1.0 0x006485A0 XB1.0 ?.
    void SetAllModifiers(ModifierList* apSource);

private:
    // Finds the entry of an actor value.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0065C010 XB1.2.1 ? PC1.2 0x0065BB40 PC1.1 0x00647710 PC1.0 0x00647920 XB1.0 ?.
    Modifier* GetModifierItem(char acKey);
public:
    // Returns the modifier of an actor value, or 0.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0065CB80 XB1.2.1 0x824098C0 PC1.2 0x0065C630 PC1.1 0x006481A0 PC1.0 0x00648430 XB1.0 ?.
    float GetModifier(char avCode);
    // Adds, updates or removes the entry of an actor value.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0065CB00 XB1.2.1 0x82409800 PC1.2 0x0065C5B0 PC1.1 0x00648120 PC1.0 0x006483B0 XB1.0 ?.
    void SetModifier(char avCode, float value);
private:
    // Writes one entry to the save; false without one.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0065C220 XB1.2.1 0x82409B98 PC1.2 0x0065BD50 PC1.1 0x00647330 PC1.0 0x00647540 XB1.0 ?.
    bool WriteModifier(Modifier* apModifier);
public:
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0065C8F0 XB1.2.1 0x824090D0 PC1.2 0x0065C3A0 PC1.1 0x00647F10 PC1.0 0x00648130 XB1.0 ?.
    void AddModifier(Modifier* apModifier);
    // Removes an entry and frees it.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0065C9B0 XB1.2.1 0x82409500 PC1.2 0x0065C460 PC1.1 0x00647FD0 PC1.0 0x006481F0 XB1.0 ?.
    void DeleteModifier(Modifier* entry);
private:
    // Frees the pFastModifiers entry of an actor value, and the pFastModifiers once it is empty.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0065BE70 XB1.2.1 0x82409228 PC1.2 0x0065B9A0 PC1.1 0x00647550 PC1.0 0x00647760 XB1.0 ?.
    void DeleteFastModifier(char acKey);
    // Frees an pFastModifiers entry and clears it.
    // Stores an entry in the pFastModifiers slot of its actor value.
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x0065C710 XB1.2.1 0x82408DD0 PC1.2 0x0065C1C0 PC1.1 0x00647D30 PC1.0 0x00647F50 XB1.0 ?.
    void AddFastModifier(char acKey, Modifier* apEntry);
public:
private:
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0065BC40 XB1.2.1 ? PC1.2 0x0065B770 PC1.1 0x006472D0 PC1.0 0x006474E0 XB1.0 ?.
    void DeleteModifier(Modifier** apModifier);
public:

    BSSimpleList<Modifier*> entries;   // 00. Name src: inferred
private:
    Modifier* pMagickaModifier;        // 08. Name src: OR PDB
    Modifier* pFatigueModifier;        // 0C. Name src: OR PDB
    FastModifierCollection* pFastModifiers;   // 10. Name src: OR PDB
};

#endif
