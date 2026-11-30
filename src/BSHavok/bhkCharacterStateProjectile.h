// File src: OR PDB (W:/Altar/Oblivion/Sources/BSHavok/bhkCharacterStateProjectile.h).
#ifndef BSHAVOK_BHKCHARACTERSTATEPROJECTILE_H
#define BSHAVOK_BHKCHARACTERSTATEPROJECTILE_H

#include "BSHavok/bhkCharacterState.h"
#include "Types.h"

// Type location src: OR PDB.
// CLASS bhkCharacterStateProjectile. Name src: EXE
class bhkCharacterStateProjectile : public bhkCharacterState
{
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x007AFE90 XB1.2.1 ? PC1.2 F0x007BEA10 PC1.1 F0x00417FB0 PC1.0 F0x00803500 XB1.0 ?.
    virtual hkCharacterStateType getType() const;
    // FUNCTION PC1.2.1 F0x008CFA50 XB1.2.1 ? PC1.2 F0x007279A0 PC1.1 F0x007A35A0 PC1.0 F0x0071AB30 XB1.0 ?.
    bhkCharacterStateProjectile();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x008CF3B0 XB1.2.1 0x827E52E8 PC1.2 0x00727680 PC1.1 0x007A32B0 PC1.0 0x007A3410 XB1.0 ?.
    virtual void Update(bhkCharacterController& arInput);
};

#endif
