// File src: OR PDB (W:/Altar/Oblivion/Sources/BSHavok/bhkPoweredHingeConstraint.cpp).
#include "BSHavok/bhkLimitedHingeConstraint.h"
#include "BSHavok/bhkPoweredHingeConstraint.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCloningProcess.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStream.h"
#include "Types.h"

// Name src: EXE. Args src: OR PDB.
// FUNCTION PC1.2.1 0x00926B70 XB1.2.1 ? PC1.2 0x0077EE60 PC1.1 0x008136F0 PC1.0 0x00813650 XB1.0 ?.
void hkPoweredHingeConstraintCinfo::GetViewerStrings(NiViewerStringsArray* apStrings)
{
    hkLimitedHingeConstraintCinfo::GetViewerStrings(apStrings);
}

// INIT PC1.2.1 0x00A13E40 XB1.2.1 ? PC1.2 0x00A01FC0 PC1.1 0x009EBD60 PC1.0 0x009DA710 XB1.0 ?.
// GLOBAL PC1.2.1 0x00BA851C XB1.2.1 ? PC1.2 0x00B9CF1C PC1.1 0x00B67780 PC1.0 0x00B4DB00 XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(bhkPoweredHingeConstraint, bhkConstraint);

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00926A60 XB1.2.1 0x8284E7B0 PC1.2 0x0077ED50 PC1.1 0x008135E0 PC1.0 0x00813540 XB1.0 ?.
void hkPoweredHingeConstraintCinfo::CloneData(hkConstraintData* apData, NiCloningProcess& arCloneData)
{
    hkPoweredHingeConstraintData* pd = static_cast<hkPoweredHingeConstraintData*>(pData);
    hkPoweredHingeConstraintData* pnd = apData ? static_cast<hkPoweredHingeConstraintData*>(apData) : new hkPoweredHingeConstraintData;
    pnd->setMotor(pd->m_motor);
    hkBool bIgnore = pd->m_ignoreLimits;
    pnd->m_ignoreLimits = bIgnore;
    hkLimitedHingeConstraintCinfo::CloneData(pnd, arCloneData);
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00926B80 XB1.2.1 0x8284E8A8 PC1.2 0x0077EE70 PC1.1 0x00813700 PC1.0 0x00813660 XB1.0 ?.
void hkPoweredHingeConstraintCinfo::LoadBinary(NiStream& arStream)
{
    hkLimitedHingeConstraintCinfo::LoadBinary(arStream);
    hkPoweredHingeConstraintData* pd = static_cast<hkPoweredHingeConstraintData*>(pData);
    hkBool bonOff;
    NiStreamLoadBinary(arStream, bonOff);
    NiStreamLoadBinary(arStream, pd->m_ignoreLimits);
    pd->setMotor(0);
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00926BF0 XB1.2.1 0x8284E928 PC1.2 0x0077EEE0 PC1.1 0x00813770 PC1.0 0x008136D0 XB1.0 ?.
void hkPoweredHingeConstraintCinfo::SaveBinary(NiStream& arStream)
{
    hkLimitedHingeConstraintCinfo::SaveBinary(arStream);
    hkPoweredHingeConstraintData* pd = static_cast<hkPoweredHingeConstraintData*>(pData);
    UInt8 bonOff = *(UInt8*)&pd->m_motorActive;
    NiStreamSaveBinary(arStream, bonOff);
    NiStreamSaveBinary(arStream, pd->m_ignoreLimits);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00926B00 XB1.2.1 0x8284E838 PC1.2 0x0077EDF0 PC1.1 0x00813680 PC1.0 0x008135E0 XB1.0 ?.
UInt32 hkPoweredHingeConstraintCinfo::CreateData()
{
    if (!pData)
        pData = new hkPoweredHingeConstraintData;
    return 0xA0;
}
