// File src: OR PDB (W:/Altar/Oblivion/Sources/BSHavok/bhkCharacterStateInAir.h).
#ifndef BSHAVOK_BHKCHARACTERSTATEINAIR_H
#define BSHAVOK_BHKCHARACTERSTATEINAIR_H

#include "BSHavok/bhkCharacterState.h"
#include "Types.h"

// Type location src: OR PDB.
// CLASS bhkCharacterStateInAir. Name src: EXE
class bhkCharacterStateInAir : public bhkCharacterState
{
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x008CF6B0 XB1.2.1 ? PC1.2 F0x008D4DD0 PC1.1 F0x00759B60 PC1.0 F0x00800FA0 XB1.0 ?.
    virtual hkCharacterStateType getType() const;
    // FUNCTION PC1.2.1 F0x008CFA50 XB1.2.1 ? PC1.2 F0x007279A0 PC1.1 F0x007A35A0 PC1.0 F0x0071AB30 XB1.0 ?.
    bhkCharacterStateInAir();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x008CF6E0 XB1.2.1 0x828024C8 PC1.2 0x007279D0 PC1.1 0x007A35D0 PC1.0 0x007A3700 XB1.0 ?.
    virtual void Update(bhkCharacterController& arInput);
protected:
    float fMaxVelocityDelta;                    // 08 maximum velocity change. Name src: OR PDB
};

#endif
