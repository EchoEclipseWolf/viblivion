// File src: OR PDB (W:/Altar/Oblivion/Sources/BSHavok/bhkCharacterStateFlying.h).
#ifndef BSHAVOK_BHKCHARACTERSTATEFLYING_H
#define BSHAVOK_BHKCHARACTERSTATEFLYING_H

#include "BSHavok/bhkCharacterState.h"
#include "Types.h"

// Type location src: OR PDB.
// CLASS bhkCharacterStateFlying. Name src: EXE
class bhkCharacterStateFlying : public bhkCharacterState
{
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x0073DAA0 XB1.2.1 ? PC1.2 F0x00909940 PC1.1 F0x00418600 PC1.0 F0x008A6780 XB1.0 ?.
    virtual hkCharacterStateType getType() const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bhkCharacterStateFlying() {}
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x008CF190 XB1.2.1 0x827E5048 PC1.2 0x00727460 PC1.1 0x007A30C0 PC1.0 0x007A3220 XB1.0 ?.
    virtual void Update(bhkCharacterController& arInput);
};

#endif
