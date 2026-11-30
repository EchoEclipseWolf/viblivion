// File src: OR PDB (W:/Altar/Oblivion/Sources/BSHavok/bhkPoweredHingeConstraint.h).
#ifndef BSHAVOK_BHKPOWEREDHINGECONSTRAINT_H
#define BSHAVOK_BHKPOWEREDHINGECONSTRAINT_H

#include "BSHavok/bhkLimitedHingeConstraint.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include <hkdynamics/constraint/bilateral/poweredhinge/hkPoweredHingeConstraintData.h>
#include "Types.h"

// Type location src: OR PDB.
// CLASS bhkPoweredHingeConstraint. Name src: EXE
class bhkPoweredHingeConstraint : public bhkConstraint
{
public:
    NiDeclareRTTI;
};

// Type location src: OR PDB.
// CLASS hkPoweredHingeConstraintCinfo. Name src: EXE
struct hkPoweredHingeConstraintCinfo : public hkLimitedHingeConstraintCinfo
{
    // FUNCTION PC1.2.1 0x008E7E40 XB1.2.1 ? PC1.2 0x00740030 PC1.1 0x007B5600 PC1.0 0x007B5550 XB1.0 ?.
    hkPoweredHingeConstraintCinfo() BHK_CINFO_NOTHROW {}
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00926A60 XB1.2.1 0x8284E7B0 PC1.2 0x0077ED50 PC1.1 0x008135E0 PC1.0 0x00813540 XB1.0 ?.
    virtual void CloneData(hkConstraintData* apData, NiCloningProcess& arCloneData);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00926B80 XB1.2.1 0x8284E8A8 PC1.2 0x0077EE70 PC1.1 0x00813700 PC1.0 0x00813660 XB1.0 ?.
    virtual void LoadBinary(NiStream& arStream);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00926BF0 XB1.2.1 0x8284E928 PC1.2 0x0077EEE0 PC1.1 0x00813770 PC1.0 0x008136D0 XB1.0 ?.
    virtual void SaveBinary(NiStream& arStream);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00926B00 XB1.2.1 0x8284E838 PC1.2 0x0077EDF0 PC1.1 0x00813680 PC1.0 0x008135E0 XB1.0 ?.
    virtual UInt32 CreateData();
    // Name src: EXE. Args src: OR PDB.
    // FUNCTION PC1.2.1 0x00926B70 XB1.2.1 ? PC1.2 0x0077EE60 PC1.1 0x008136F0 PC1.0 0x00813650 XB1.0 ?.
    virtual void GetViewerStrings(NiViewerStringsArray* apStrings);
};

#endif
