// File src: OR PDB (W:/Altar/Oblivion/Sources/BSHavok/bhkCharacterState.h).
#ifndef BSHAVOK_BHKCHARACTERSTATE_H
#define BSHAVOK_BHKCHARACTERSTATE_H

#include <hkutilities/charactercontrol/statemachine/hkCharacterState.h>
#include <hkutilities/charactercontrol/statemachine/hkCharacterStateManager.h>
#include "Types.h"

class bhkCharacterController;

// Type location src: FNV PDB.
// CLASS bhkCharacterState. Name src: OR PDB
class bhkCharacterState : public hkCharacterState
{
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bhkCharacterState() {}
    // Game-side update of the controller (vtable slot 6, after hkCharacterState::update).
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    virtual void Update(bhkCharacterController& arInput) {}
};

#endif
