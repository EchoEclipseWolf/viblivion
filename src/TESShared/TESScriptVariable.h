// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/TESScriptVariable.h).
#ifndef TESSHARED_TESSCRIPTVARIABLE_H
#define TESSHARED_TESSCRIPTVARIABLE_H

#include "TESShared/BSSimpleList.h"
#include "TESShared/BSString.h"
#include "TESShared/GenericStack.h"
#include "TESShared/TESForm.h"
#include "TESShared/TESScript.h"
#include "Types.h"
#include "TESShared/TESConditionItem.h"
#include "TESShared/BSSimpleList.h"
#include "Types.h"

// A variable of a script (SLSD/SCVR).
// Type location src: OR PDB.
// CLASS ScriptVariable. Name src: OR PDB
struct ScriptVariable
{
    // FUNCTION PC1.2.1 0x00517A80 XB1.2.1 ? PC1.2 0x00517CE0 PC1.1 0x0050CD90 PC1.0 0x0050D230 XB1.0 ?.
    ScriptVariable();
    // Copy of another variable.
    // Args src: OR PDB.
    // FUNCTION PC1.2.1 0x00517AA0 XB1.2.1 ? PC1.2 0x00517D00 PC1.1 0x0050CDB0 PC1.0 0x0050D250 XB1.0 ?.
    ScriptVariable(ScriptVariable* apCopy);
    // Whether the variable differs in index, value, type or name.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00517B60 XB1.2.1 ? PC1.2 0x00517DC0 PC1.1 0x0050CE70 PC1.0 0x0050D310 XB1.0 ?.
    bool Compare(ScriptVariable* apCompare);
    // Reads the SLSD subrecord.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00517A50 XB1.2.1 ? PC1.2 0x00517CB0 PC1.1 0x0050CD60 PC1.0 0x0050D200 XB1.0 ?.
    void Load(TESFile* apFile);

    SCRIPT_LOCAL data;              // 00. Name src: OR PDB
    BSStringT<char> cName;          // 18. Name src: OR PDB
};

#endif // TESSHARED_TESSCRIPTVARIABLE_H
