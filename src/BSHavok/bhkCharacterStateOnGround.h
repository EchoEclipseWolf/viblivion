// File src: OR PDB (W:/Altar/Oblivion/Sources/BSHavok/bhkCharacterStateOnGround.h).
#ifndef BSHAVOK_BHKCHARACTERSTATEONGROUND_H
#define BSHAVOK_BHKCHARACTERSTATEONGROUND_H

#include "BSHavok/bhkCharacterState.h"
#include "Types.h"

// Type location src: OR PDB.
// CLASS bhkCharacterStateOnGround. Name src: EXE
class bhkCharacterStateOnGround : public bhkCharacterState
{
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x006F7070 XB1.2.1 ? PC1.2 F0x009567E0 PC1.1 F0x008868F0 PC1.0 F0x00818730 XB1.0 ?.
    virtual hkCharacterStateType getType() const;
    // FUNCTION PC1.2.1 F0x008CFA50 XB1.2.1 ? PC1.2 F0x007279A0 PC1.1 F0x007A35A0 PC1.0 F0x0071AB30 XB1.0 ?.
    bhkCharacterStateOnGround();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x008D0050 XB1.2.1 0x827E5FE8 PC1.2 0x00728310 PC1.1 0x007A3EE0 PC1.0 0x007A4030 XB1.0 ?.
    virtual void Update(bhkCharacterController& arInput);
protected:
    bool bKillVelocityOnLaunch;                    // 08. Name src: OR PDB
};

#endif
