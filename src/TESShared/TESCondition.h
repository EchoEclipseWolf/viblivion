// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/TESCondition.h).
#ifndef TESSHARED_TESCONDITION_H
#define TESSHARED_TESCONDITION_H

#include "TESShared/BSSimpleList.h"
#include "Types.h"
#include "TESShared/TESConditionDef.h"

class TESConditionItem;
class TESGlobal;

// A script or condition function and its two parameters.
// Type location src: inferred.
// CLASS FUNCTION_DATA. Name src: OR PDB
struct FUNCTION_DATA
{
    UInt16 iFunction;       // 00. Name src: OR PDB
    UInt16 pad02;           // 02. Name src: inferred
    void* pParam[2];        // 04. Name src: OR PDB
};

class TESForm;
class TESFile;
class TESObjectREFR;
// The CTDA subrecord data of a condition.
// Type location src: inferred.
// CLASS CONDITION_ITEM_DATA. Name src: OR PDB
struct CONDITION_ITEM_DATA
{
    char iFlags;                // 00 4: compare against a global. Name src: OR PDB
    union
    {
        TESGlobal* pGlobal;     // 04. Name src: OR PDB
        float fValue;           // 04. Name src: OR PDB
    };
    FUNCTION_DATA FunctionData; // 08. Name src: OR PDB
    bool bOldVariableData;      // 14. Name src: OR PDB
};

// List of conditions (CTDA) of a form.
// Type location src: OR PDB.
// CLASS TESCondition. Name src: OR PDB
class TESCondition
{
    friend class TESTopicInfo;
public:
    // GLOBAL PC1.2.1 0x00B12B4C XB1.2.1 ? PC1.2 0x00B12B4C PC1.1 0x00AD3794 PC1.0 0x00ABE1A4 XB1.0 ?. Name src: OR PDB
    static const char* ComparisonConditionSymbols[6];
    // Compares two values with a condition operator.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0056A3B0 XB1.2.1 ? PC1.2 0x0056A330 PC1.1 0x0055DB20 PC1.0 0x0055E170 XB1.0 ?.
    static bool CheckValue(ENUM_COMPARISON_CONDITION aiCondition, float afVal1, float afVal2);
    // Shared empty-list constructor.
    // FUNCTION PC1.2.1 0x00434920 XB1.2.1 ? PC1.2 0x00568E90 PC1.1 F0x0055C6E0 PC1.0 F0x0055CD30 XB1.0 ?.
    TESCondition();
    // FUNCTION PC1.2.1 0x0056A7A0 XB1.2.1 ? PC1.2 0x0056A720 PC1.1 0x0055DF40 PC1.0 0x0055E590 XB1.0 ?.
    ~TESCondition();
    // Resolves the form references of the conditions after loading.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0056A480 XB1.2.1 0x822C3E28 PC1.2 0x0056A400 PC1.1 0x0055DBF0 PC1.0 0x0055E240 XB1.0 ?.
    void InitItem(TESForm* apOwner);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0056A850 XB1.2.1 0x822C3EA8 PC1.2 0x0056A7D0 PC1.1 0x0055DFE0 PC1.0 0x0055E630 XB1.0 ?.
    void Copy(TESCondition* apCopy);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0056A750 XB1.2.1 ? PC1.2 0x0056A6D0 PC1.1 0x0055DEE0 PC1.0 0x0055E530 XB1.0 ?.
    void ClearAllConditionItems();
    // Writes the CTDA subrecords.
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0056A450 XB1.2.1 0x822C3C88 PC1.2 0x0056A3D0 PC1.1 0x0055DBC0 PC1.0 0x0055E210 XB1.0 ?.
    void Save();
    // Reads one condition subrecord and adds it.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0056A7B0 XB1.2.1 0x822C3CF8 PC1.2 0x0056A730 PC1.1 0x0055DF50 PC1.0 0x0055E5A0 XB1.0 ?.
    void Load(TESFile* apFile);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void AddConditionItem(TESConditionItem* apCondItem);
    // Returns true when the lists differ.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0056A4B0 XB1.2.1 ? PC1.2 0x0056A430 PC1.1 0x0055DC20 PC1.0 0x0055E270 XB1.0 ?.
    bool Compare(TESCondition* other);
    // Evaluates the condition list.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0056A510 XB1.2.1 0x822C40B0 PC1.2 0x0056A490 PC1.1 0x0055DC90 PC1.0 0x0055E2E0 XB1.0 ?.
    bool IsTrue(TESObjectREFR* apActionRef, TESObjectREFR* apTargetRef, bool& abDispositionFailure, TESCondition* abEssentialPropertiesOnly);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0056A950 XB1.2.1 ? PC1.2 0x0056A8D0 PC1.1 0x0055E0D0 PC1.0 0x0055E720 XB1.0 ?.
    bool IsTrue(TESObjectREFR* apActionRef, TESObjectREFR* apTargetRef);

private:
    BSSimpleList<TESConditionItem*> listConditions; // 00. Name src: OR PDB
};

#endif
