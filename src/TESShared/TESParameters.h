// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/TESParameters.h).
#ifndef TESSHARED_TESPARAMETERS_H
#define TESSHARED_TESPARAMETERS_H

#include "TESShared/BSSimpleList.h"
#include "TESShared/BSString.h"
#include "TESShared/TESCondition.h"
#include "TESShared/TESForm.h"
#include "TESShared/TESConditionItem.h"

// Queries on the parameters of script commands.
// Type location src: OR PDB.
// CLASS TESParameters. Name src: OR PDB
class TESParameters
{
public:
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0056B1D0 XB1.2.1 ? PC1.2 0x0056B150 PC1.1 0x0055E920 PC1.0 0x0055EF70 XB1.0 ?.
    static bool GetParamIsReference(UInt32 aiFunction, UInt32 aiParam);
    // Script of the form (or the reference's base form) held in a parameter.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0056B220 XB1.2.1 0x822C4F80 PC1.2 0x0056B1A0 PC1.1 0x0055E960 PC1.0 0x0055EFB0 XB1.0 ?.
    static Script* GetScriptFromParam(UInt32 aiParam, FUNCTION_DATA* apFuncData);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0056B170 XB1.2.1 ? PC1.2 0x0056B0F0 PC1.1 0x0055E8C0 PC1.0 0x0055EF10 XB1.0 ?.
    static UInt32 GetParamCount(UInt32 aiFunction);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0056B190 XB1.2.1 ? PC1.2 0x0056B110 PC1.1 0x0055E8E0 PC1.0 0x0055EF30 XB1.0 ?.
    static bool GetParamIsTESForm(UInt32 aiFunction, UInt32 aiParam);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static bool GetParamIsScriptVariable(UInt32 aiFunction, UInt32 aiParam);
    // Converts the form parameters of a call to load order ids, or back.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0056B2E0 XB1.2.1 0x822C4B48 PC1.2 0x0056B260 PC1.1 0x0055EA10 PC1.0 0x0055F060 XB1.0 ?.
    static void InitItem(TESForm* apOwner, FUNCTION_DATA* apCall, bool abFirstPass);
};

#endif // TESSHARED_TESPARAMETERS_H
