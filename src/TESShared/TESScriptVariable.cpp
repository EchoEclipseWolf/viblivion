// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/TESScriptVariable.cpp).
#include <intrin.h>
#include "TESShared/TESFile.h"
#include "TESShared/TESScript.h"

// FUNCTION PC1.2.1 0x00517A80 XB1.2.1 ? PC1.2 0x00517CE0 PC1.1 0x0050CD90 PC1.0 0x0050D230 XB1.0 ?.
ScriptVariable::ScriptVariable()
{
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00517B60 XB1.2.1 ? PC1.2 0x00517DC0 PC1.1 0x0050CE70 PC1.0 0x0050D310 XB1.0 ?.
bool ScriptVariable::Compare(ScriptVariable* apCompare)
{
    if (!apCompare)
        return true;
    if (data.bIsInteger != apCompare->data.bIsInteger)
        return true;
    if (data.uiID != apCompare->data.uiID)
        return true;
    if (data.fValue != apCompare->data.fValue)
        return true;
    return cName != apCompare->cName ? true : false;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00517A50 XB1.2.1 ? PC1.2 0x00517CB0 PC1.1 0x0050CD60 PC1.0 0x0050D200 XB1.0 ?.
void ScriptVariable::Load(TESFile* apFile)
{
    if (apFile && apFile->GetTESChunk() == 'DSLS')
        apFile->GetChunkData(this, 0x18);
}

// Args src: OR PDB.
// FUNCTION PC1.2.1 0x00517AA0 XB1.2.1 ? PC1.2 0x00517D00 PC1.1 0x0050CDB0 PC1.0 0x0050D250 XB1.0 ?.
ScriptVariable::ScriptVariable(ScriptVariable* apCopy)
{
    data.uiID = apCopy->data.uiID;
    data.fValue = apCopy->data.fValue;
    data.bIsInteger = apCopy->data.bIsInteger;
    cName.Set(apCopy->cName.m_data, 0);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00517B20 XB1.2.1 ? PC1.2 0x00517D80 PC1.1 0x0050CE30 PC1.0 0x0050D2D0 XB1.0 ?.
bool BSStringT<char>::operator!=(const BSStringT<char>& other) const
{
    return CompareI(other.m_data) != 0;
}
