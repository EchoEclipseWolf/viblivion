// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/TESModelTree.h).
#ifndef TESSHARED_TESMODELTREE_H
#define TESSHARED_TESMODELTREE_H

#include "TESShared/TESModel.h"

// SpeedTree model of a tree form.
// Type location src: FNV PDB.
// CLASS TESModelTree. Name src: EXE
class TESModelTree : public TESModel
{
public:
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x0046E080 XB1.2.1 ? PC1.2 F0x0046DF70 PC1.1 F0x004677A0 PC1.0 F0x00467420 XB1.0 ?.
    virtual void SetModel(const char* apModel);
};

#endif
