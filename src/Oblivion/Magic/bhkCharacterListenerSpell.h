// File src: OR PDB (W:/Altar/Oblivion/Sources/Oblivion/Magic/bhkCharacterListenerSpell.h).
#ifndef OBLIVION_BHKCHARACTERLISTENERSPELL_H
#define OBLIVION_BHKCHARACTERLISTENERSPELL_H

#include "BSHavok/bhkCharacterController.h"
#include "SDK/BSMemory/MemoryHeap.h"
#include "Types.h"

class MagicProjectile;

// Type location src: OR PDB.
// CLASS bhkCharacterListenerSpell. Name src: EXE
class bhkCharacterListenerSpell : public bhkCharacterController
{
public:
    // Args src: FNV PDB.
    // FUNCTION PC1.2.1 F0x0060D920 XB1.2.1 ? PC1.2 F0x006ECD60 PC1.1 F0x006788B0 PC1.0 F0x005FD5B0 XB1.0 ?.
    bhkCharacterListenerSpell(bhkCharacterControllerCinfo* arInfo, MagicProjectile* apProjectile);
    // Handles a spell contact event.
    // Overrides bhkCharacterListener::contactPointAddedCallback once the controller models its listener base.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0068F450 XB1.2.1 0x82447AD0 PC1.2 0x0068F000 PC1.1 0x00678A40 PC1.0 0x00678C80 XB1.0 ?.
    virtual void contactPointAddedCallback(const hkRootCdPoint& point);
    // Listener overrides (vtable at +1F0). The constraint pass is the one bhkCharacterListenerSpell shares; the
    // contact-removed and interaction callbacks are the shared empty stubs.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x0060DBF0 XB1.2.1 ? PC1.2 F0x0068EE90 PC1.1 F0x006788F0 PC1.0 F0x00678B30 XB1.0 ?.
    virtual void processConstraintsCallback(const hkArray<hkRootCdPoint>& arManifold, hkSimplexSolverInput& arInput);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x0068F970 XB1.2.1 ? PC1.2 F0x0060CEB0 PC1.1 F0x004C06E0 PC1.0 F0x00465800 XB1.0 ?.
    virtual void contactPointRemovedCallback(const hkRootCdPoint& arPoint);
private:
    // Reference owning a contact body. Name src: OR PDB
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    class TESObjectREFR* GetObjectREFR(const hkCollidable* apCollidable);
    MagicProjectile* pProj; // 3D0. Name src: OR PDB
};

#endif
