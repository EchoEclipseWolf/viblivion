// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/FileIO/BSSearchPath.h).
#ifndef GAMEBRYO_BSSEARCHPATH_H
#define GAMEBRYO_BSSEARCHPATH_H

#include "Gamebryo2.0/CORELIBS/NiSystem/NiSearchPath.h"

// Bethesda search-path specialization: it yields only the explicitly stored
// file path, and only once after each Reset().
// Type location src: OR PDB.
// CLASS BSSearchPath. Name src: EXE
class BSSearchPath : public NiSearchPath
{
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static void InitCallback();
    // Allocates and constructs a search path.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00430D60 XB1.2.1 0x821483B0 PC1.2 0x00430AA0 PC1.1 0x00431170 PC1.0 0x00431220 XB1.0 ?.
    static NiSearchPath* GetBSSearchPath();
    // Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
    // FUNCTION PC1.2.1 0x00430D30 XB1.2.1 0x82148368 PC1.2 0x00430A70 PC1.1 0x00431140 PC1.0 0x004311F0 XB1.0 ?.
    virtual bool GetNextSearchPath(char* apPath, UInt32 uiStringLen);
    // Slot 3, introduced here; always true.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x006FDFF0 XB1.2.1 ? PC1.2 F0x00986350 PC1.1 F0x00905740 PC1.0 F0x00905580 XB1.0 ?.
    virtual bool Access(char* apFile);
};

#endif
