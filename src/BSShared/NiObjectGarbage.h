// File src: OR PDB (W:/Altar/Oblivion/Sources/BSShared/NiObjectGarbage.h).
#ifndef BSSHARED_NIOBJECTGARBAGE_H
#define BSSHARED_NIOBJECTGARBAGE_H

#include "Types.h"

class NiObject;
class NiRefObject;
class NiCriticalSection;
template <class T> class NiPointer;
template <class T> class NiTArray;

// Type location src: OR PDB.
// CLASS NiObjectGarbage. Name src: OR PDB
class NiObjectGarbage
{
protected:
    // GLOBAL PC1.2.1 0x00B3F400 XB1.2.1 ? PC1.2 0x00B9E680 PC1.1 - PC1.0 - XB1.0 ?. Name src: OR PDB
    static NiCriticalSection CritSec;
    // GLOBAL PC1.2.1 0x00B252E8 XB1.2.1 ? PC1.2 0x00B264B4 PC1.1 - PC1.0 - XB1.0 ?. Name src: OR PDB
    static NiTArray<NiPointer<NiRefObject> > ObjectGarbageA;
#ifdef XENON
    // GLOBAL PC1.2.1 ? XB1.2.1 0x82A4D92C PC1.2 - PC1.1 - PC1.0 - XB1.0 ? (Xbox). Release budget in ms per Update. Name src: OR PDB
    static int iMaxTime;
#endif
public:
    // Releases the objects parked for deferred deletion, keeping a small buffer.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x006F96B0 XB1.2.1 0x825A3F20 PC1.2 0x007B2340 PC1.1 - PC1.0 - XB1.0 ?.
    static void ClearAll();
    // Parks a reference to the object until the next ClearAll.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x006F9710 XB1.2.1 0x825A3FB8 PC1.2 0x007B23A0 PC1.1 - PC1.0 - XB1.0 ?.
    static void Add(NiRefObject* apObject);
#ifdef XENON
    // Releases parked objects from the end until the frame budget runs out. Xbox only.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 - XB1.2.1 0x825A3DF8 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    static void Update();
#endif
protected:
    // Shrinks the garbage array back to 100 slots.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 - PC1.0 - XB1.0 ?.
    static void ResetSize();
};

#endif
