// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/TESChildCell.h).
#ifndef TESSHARED_TESCHILDCELL_H
#define TESSHARED_TESCHILDCELL_H

#include "Types.h"

class TESObjectCELL;

// Interface of objects that live in a cell.
// Type location src: OR PDB.
// CLASS TESChildCell. Name src: EXE
class TESChildCell
{
public:
    virtual TESObjectCELL* GetSaveParentCell() = 0;              // 00
};

#endif
