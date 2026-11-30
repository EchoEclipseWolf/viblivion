// File src: OR PDB (W:/Altar/Oblivion/Sources/BSHavok/bhkMemory.h).
#ifndef BSHAVOK_BHKMEMORY_H
#define BSHAVOK_BHKMEMORY_H

#include <hkbase/memory/hkMemory.h>
#include "Types.h"

// Type location src: inferred.
// CLASS bhkMemory. Name src: EXE
class bhkMemory : public hkMemory
{
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x0068F970 XB1.2.1 ? PC1.2 F0x0060CEB0 PC1.1 F0x004C06E0 PC1.0 F0x00465800 XB1.0 ?.
    virtual void printStatistics(hkOstream* apStream);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x0068F970 XB1.2.1 ? PC1.2 F0x0060CEB0 PC1.1 F0x004C06E0 PC1.0 F0x00465800 XB1.0 ?.
    virtual void getStatSynopsis(hkMemoryStatistics* apStats);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x00889650 XB1.2.1 ? PC1.2 F0x006E1A50 PC1.1 F0x006F43D0 PC1.0 F0x006F4590 XB1.0 ?.
    virtual void* allocate(int aiBytes, HK_MEMORY_CLASS aeClass);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x00889630 XB1.2.1 ? PC1.2 F0x006E1A80 PC1.1 F0x006F43B0 PC1.0 F0x006F45F0 XB1.0 ?.
    virtual void deallocate(void* apData);
    // Name src: EXE.
    // FUNCTION PC1.2.1 F0x00889450 XB1.2.1 ? PC1.2 F0x006E2920 PC1.1 F0x006F41D0 PC1.0 F0x006F43F0 XB1.0 ?.
    virtual void* alignedAllocate(int aiAlign, int aiBytes, HK_MEMORY_CLASS aeClass);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00889630 XB1.2.1 ? PC1.2 0x006E1A80 PC1.1 0x006F43B0 PC1.0 0x006F45F0 XB1.0 ?.
    virtual void alignedDeallocate(void* apData);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00889650 XB1.2.1 ? PC1.2 0x006E1A50 PC1.1 0x006F43D0 PC1.0 0x006F4590 XB1.0 ?.
    virtual void* allocateChunk(int aiBytes, HK_MEMORY_CLASS aeClass);
    // Name src: EXE.
    // FUNCTION PC1.2.1 0x00889680 XB1.2.1 ? PC1.2 0x006E1AD0 PC1.1 0x006F4400 PC1.0 0x006F4610 XB1.0 ?.
    virtual void deallocateChunk(void* apData, int aiBytes, HK_MEMORY_CLASS aeClass);
};

#endif
