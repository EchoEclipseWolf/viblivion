// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/TESConditionItem.h).
#ifndef TESSHARED_TESCONDITIONITEM_H
#define TESSHARED_TESCONDITIONITEM_H

#include "TESShared/TESCondition.h"
#include "Types.h"
#include "TESShared/TESConditionDef.h"

class TESForm;

class TESFile;

// One condition (CTDA).
// Type location src: OR PDB.
// CLASS TESConditionItem. Name src: OR PDB
class TESConditionItem
{
public:
    // Evaluates the condition for a reference and a target.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0056AC50 XB1.2.1 0x822C44B8 PC1.2 0x0056ABD0 PC1.1 0x0055E140 PC1.0 0x0055E790 XB1.0 ?.
    bool IsTrue(class TESObjectREFR* apActionRef, class TESObjectREFR* apTargetRef, bool& abDispositionFailure);
    // Name src: OR PDB
    bool IsTrue(TESObjectREFR*, TESObjectREFR*);
    // Empty in the game.
    // FUNCTION PC1.2.1 F0x0060D0A0 XB1.2.1 ? PC1.2 F0x009569D0 PC1.1 F0x005287E0 PC1.0 F0x00463110 XB1.0 ?.
    ~TESConditionItem();
    // FUNCTION PC1.2.1 0x0056AE00 XB1.2.1 ? PC1.2 0x0056AD80 PC1.1 0x0055E560 PC1.0 0x0055EBB0 XB1.0 ?.
    TESConditionItem();
    // Sets the condition function and clears its parameters.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0056A9C0 XB1.2.1 ? PC1.2 0x0056A940 PC1.1 0x0055E330 PC1.0 0x0055E980 XB1.0 ?.
    void SetConditionFunction(SCRIPT_OUTPUT aiFunc);
    // Reads a CTDT or CTDA subrecord.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0056A970 XB1.2.1 ? PC1.2 0x0056A8F0 PC1.1 0x0055E2E0 PC1.0 0x0055E930 XB1.0 ?.
    void Load(TESFile* file);
    // Writes the CTDA subrecord.
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0056AD60 XB1.2.1 0x822C46D8 PC1.2 0x0056ACE0 PC1.1 0x0055E240 PC1.0 0x0055E890 XB1.0 ?.
    void Save();
    // Resolves the form references after loading.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0056AE20 XB1.2.1 0x822C4820 PC1.2 0x0056ADA0 PC1.1 0x0055E590 PC1.0 0x0055EBE0 XB1.0 ?.
    void InitItem(TESForm* apOwner);
    // Returns true when the conditions differ.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0056ABB0 XB1.2.1 ? PC1.2 0x0056AB30 PC1.1 0x0055E120 PC1.0 0x0055E770 XB1.0 ?.
    bool Compare(TESConditionItem* other);
    // Copies the condition data.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0056AB80 XB1.2.1 ? PC1.2 0x0056AB00 PC1.1 0x0055E0F0 PC1.0 0x0055E740 XB1.0 ?.
    void Copy(TESConditionItem* apCopy);

    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool GetOr();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool GetTargetCheck();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool GetValueIsGlobal();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    ENUM_COMPARISON_CONDITION GetComparisonCondition();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    SCRIPT_OUTPUT GetConditionFunction() { return (SCRIPT_OUTPUT)Data.FunctionData.iFunction; }
private:
    CONDITION_ITEM_DATA Data;      // 00. Name src: OR PDB
public:
    void SetDefaultDataForFunction(SCRIPT_OUTPUT function);
protected:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    CONDITION_ITEM_DATA* GetData() { return &Data; }
};

#endif
