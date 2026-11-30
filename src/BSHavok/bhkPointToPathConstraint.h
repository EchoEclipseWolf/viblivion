// File src: OR PDB (W:/Altar/Oblivion/Sources/BSHavok/bhkPointToPathConstraint.h).
#ifndef BSHAVOK_BHKPOINTTOPATHCONSTRAINT_H
#define BSHAVOK_BHKPOINTTOPATHCONSTRAINT_H

#include "BSHavok/bhkConstraint.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include <hkdynamics/constraint/bilateral/pointtopath/hkPointToPathConstraintData.h>
#include "Types.h"

// Type location src: OR PDB.
// CLASS bhkPointToPathConstraint. Name src: EXE
class bhkPointToPathConstraint : public bhkConstraint
{
public:
    NiDeclareRTTI;
};

// Type location src: OR PDB.
// CLASS hkPointToPathConstraintCinfo. Name src: EXE
struct hkPointToPathConstraintCinfo : public hkConstraintCinfo
{
    // Name src: EXE. Args src: OR PDB.
    // FUNCTION PC1.2.1 F0x008C2F30 XB1.2.1 ? PC1.2 F0x00719A50 PC1.1 F0x00794190 PC1.0 0x00813230 XB1.0 ?.
    virtual void GetViewerStrings(NiViewerStringsArray* apStrings);
    // FUNCTION PC1.2.1 0x008E7E20 XB1.2.1 ? PC1.2 0x00740010 PC1.1 0x007B55E0 PC1.0 0x007B5530 XB1.0 ?.
    hkPointToPathConstraintCinfo() BHK_CINFO_NOTHROW {}
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00926720 XB1.2.1 0x8284E370 PC1.2 0x0077EA10 PC1.1 0x008132E0 PC1.0 0x00813240 XB1.0 ?.
    virtual void CloneData(hkConstraintData* apData, NiCloningProcess& arCloneData);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00926860 XB1.2.1 0x8284E4B8 PC1.2 0x0077EB50 PC1.1 0x00813410 PC1.0 0x00813370 XB1.0 ?.
    virtual void LoadBinary(NiStream& arStream);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x009268F0 XB1.2.1 0x8284E5E8 PC1.2 0x0077EBE0 PC1.1 0x00813490 PC1.0 0x008133F0 XB1.0 ?.
    virtual void SaveBinary(NiStream& arStream);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00926990 XB1.2.1 0x8284E6A8 PC1.2 0x0077EC80 PC1.1 0x00813530 PC1.0 0x00813490 XB1.0 ?.
    virtual void LoadOld(NiStream& arStream, oldhkConstraintCinfo* apInfo);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x009266B0 XB1.2.1 0x8284E300 PC1.2 0x0077E9A0 PC1.1 0x00813270 PC1.0 0x008131C0 XB1.0 ?.
    virtual UInt32 CreateData();
};

#endif
