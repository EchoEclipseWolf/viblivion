// File src: OR PDB (W:/Altar/Oblivion/Sources/BSHavok/bhkCharacterStateJumping.h).
#ifndef BSHAVOK_BHKCHARACTERSTATEJUMPING_H
#define BSHAVOK_BHKCHARACTERSTATEJUMPING_H

#include "BSHavok/bhkCharacterState.h"
#include "Types.h"

// Type location src: OR PDB.
// CLASS bhkCharacterStateJumping. Name src: EXE
class bhkCharacterStateJumping : public bhkCharacterState
{
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x0091FEA0 XB1.2.1 ? PC1.2 F0x0060E1E0 PC1.1 F0x00818790 PC1.0 F0x0063A1D0 XB1.0 ?.
    virtual hkCharacterStateType getType() const;
    // FUNCTION PC1.2.1 F0x008CFA50 XB1.2.1 ? PC1.2 F0x007279A0 PC1.1 F0x007A35A0 PC1.0 F0x0071AB30 XB1.0 ?.
    bhkCharacterStateJumping();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x008CFA80 XB1.2.1 0x827E5990 PC1.2 0x00727D40 PC1.1 0x007A3930 PC1.0 0x007A3A60 XB1.0 ?.
    virtual void Update(bhkCharacterController& arInput);
};

#endif
