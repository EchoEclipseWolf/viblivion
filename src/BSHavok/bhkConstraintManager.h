// File src: OR PDB (W:/Altar/Oblivion/Sources/BSHavok/bhkConstraintManager.h).
#ifndef BSHAVOK_BHKCONSTRAINTMANAGER_H
#define BSHAVOK_BHKCONSTRAINTMANAGER_H

#include "Types.h"

struct hkConstraintCinfo;
class hkConstraintData;
class NiCloningProcess;
class NiStream;

// Type location src: OR PDB.
// CLASS bhkConstraintManager. Name src: OR PDB
class bhkConstraintManager
{
public:
    // Name of a constraint data type id, "Unknown" when out of range or unused.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x008E7D80 XB1.2.1 ? PC1.2 0x0073FF70 PC1.1 0x007B5540 PC1.0 0x007B5490 XB1.0 ?.
    static const char* GetTypeName(UInt32 aiType);
    // Creates the cinfo matching a constraint data type id.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x008E7E60 XB1.2.1 0x82809E28 PC1.2 0x00740050 PC1.1 0x007B5620 PC1.0 0x007B5570 XB1.0 ?.
    static hkConstraintCinfo* GetInfo(UInt32 aiType);
    // Clones constraint data through a temporary cinfo of its type.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x008E7FD0 XB1.2.1 0x8280A1D0 PC1.2 0x007401C0 PC1.1 0x007B5790 PC1.0 0x007B56E0 XB1.0 ?.
    static hkConstraintData* Clone(hkConstraintData* apData, NiCloningProcess& arCloneData);
    // Reads a type id and the constraint data of that type.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x008E8040 XB1.2.1 0x8280A280 PC1.2 0x00740230 PC1.1 0x007B5800 PC1.0 0x007B5750 XB1.0 ?.
    static hkConstraintData* LoadBinary(NiStream& arStream);
    // Writes the type id and the constraint data.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x008E80C0 XB1.2.1 0x8280A338 PC1.2 0x007402B0 PC1.1 0x007B5880 PC1.0 0x007B57D0 XB1.0 ?.
    static void SaveBinary(NiStream& arStream, hkConstraintData* apData);
};

#endif
