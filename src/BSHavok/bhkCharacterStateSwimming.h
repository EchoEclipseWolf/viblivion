// File src: OR PDB (W:/Altar/Oblivion/Sources/BSHavok/bhkCharacterStateSwimming.h).
#ifndef BSHAVOK_BHKCHARACTERSTATESWIMMING_H
#define BSHAVOK_BHKCHARACTERSTATESWIMMING_H

#include "BSHavok/bhkCharacterState.h"
#include "Types.h"

// Type location src: OR PDB.
// CLASS bhkCharacterStateSwimming. Name src: EXE
class bhkCharacterStateSwimming : public bhkCharacterState
{
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x00924E30 XB1.2.1 ? PC1.2 F0x006C07F0 PC1.1 F0x00686C40 PC1.0 F0x007A3C10 XB1.0 ?.
    virtual hkCharacterStateType getType() const;
    // FUNCTION PC1.2.1 F0x008CFA50 XB1.2.1 ? PC1.2 F0x007279A0 PC1.1 F0x007A35A0 PC1.0 F0x0071AB30 XB1.0 ?.
    bhkCharacterStateSwimming();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x008CFC70 XB1.2.1 0x827E5BA0 PC1.2 0x00727F30 PC1.1 0x007A3AF0 PC1.0 0x007A3C30 XB1.0 ?.
    virtual void Update(bhkCharacterController& arInput);
};

#endif
