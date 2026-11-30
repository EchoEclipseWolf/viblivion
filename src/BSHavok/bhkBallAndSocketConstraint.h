// File src: OR PDB (W:/Altar/Oblivion/Sources/BSHavok/bhkBallAndSocketConstraint.h).
#ifndef BSHAVOK_BHKBALLANDSOCKETCONSTRAINT_H
#define BSHAVOK_BHKBALLANDSOCKETCONSTRAINT_H

#include "BSHavok/bhkConstraint.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStream.h"
#include "Types.h"

// Type location src: OR PDB.
// CLASS bhkBallAndSocketConstraint. Name src: EXE
class bhkBallAndSocketConstraint : public bhkConstraint
{
public:
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x008C1270 XB1.2.1 ? PC1.2 F0x0071ADF0 PC1.1 F0x00791B00 PC1.0 F0x0075A9D0 XB1.0 ?.
    virtual void KillCinfo(bool abDelete);
    // Size of the construction info read by LoadCInfo.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x008C16C0 XB1.2.1 ? PC1.2 F0x007199D0 PC1.1 F0x0052E3F0 PC1.0 F0x0052E980 XB1.0 ?.
    virtual UInt32 QCinfoSize() { return 0x14; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x008C2D70 XB1.2.1 ? PC1.2 0x0071B060 PC1.1 0x00793FF0 PC1.0 0x00794230 XB1.0 ?.
    NiDeclareRTTI;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x008C2FB0 XB1.2.1 0x827D5668 PC1.2 0x0071B290 PC1.1 0x00794200 PC1.0 0x00794430 XB1.0 ?.
    static NiObject* CreateObject();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x008C32B0 XB1.2.1 ? PC1.2 0x0071B590 PC1.1 0x007944D0 PC1.0 0x00794700 XB1.0 ?.
    virtual hkSerializableCinfo* CreateCinfo(bool& arCreated);
    // Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
    // FUNCTION PC1.2.1 0x008C3120 XB1.2.1 ? PC1.2 F0x006F8D90 PC1.1 0x00794350 PC1.0 0x00794580 XB1.0 ?.
    virtual void LoadBinary(NiStream& stream);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 - XB1.2.1 0x827D5378 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    bhkBallAndSocketConstraint() { ++iCount; }
    // Name src: Gamebryo 1.2.2.6. Args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x008C3040 XB1.2.1 0x827D56B0 PC1.2 0x0071B320 PC1.1 0x00794280 PC1.0 0x007944B0 XB1.0 ?.
    virtual NiObject* CreateClone(NiCloningProcess& arCloneData);
    // FUNCTION PC1.2.1 0x008C2F40 XB1.2.1 ? PC1.2 0x0071B220 PC1.1 0x007941A0 PC1.0 0x007943D0 XB1.0 ?.
    virtual ~bhkBallAndSocketConstraint();

    // GLOBAL PC1.2.1 0x00BA80E8 XB1.2.1 ? PC1.2 0x00B9CAE8 PC1.1 0x00B65714 PC1.0 0x00B4BA9C XB1.0 ?. Name src: OR PDB
    static UInt32 iCount;
};

// Type location src: OR PDB.
// CLASS hkBallAndSocketConstraintCinfo. Name src: EXE
struct hkBallAndSocketConstraintCinfo : public hkConstraintCinfo
{
    // FUNCTION PC1.2.1 0x008C3290 XB1.2.1 ? PC1.2 0x0071B570 PC1.1 0x007944B0 PC1.0 0x007946E0 XB1.0 ?.
    hkBallAndSocketConstraintCinfo() BHK_CINFO_NOTHROW {}
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x008C2D80 XB1.2.1 0x827D5460 PC1.2 0x0071B070 PC1.1 0x00794000 PC1.0 0x00794240 XB1.0 ?.
    virtual void CloneData(hkConstraintData* apData, NiCloningProcess& arCloneData);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008C2EC0 XB1.2.1 0x827D55F8 PC1.2 0x0071B1B0 PC1.1 0x00794130 PC1.0 0x00794370 XB1.0 ?.
    virtual UInt32 CreateData();
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x008C2E70 XB1.2.1 0x827D5530 PC1.2 0x0071B160 PC1.1 0x007940E0 PC1.0 0x00794320 XB1.0 ?.
    virtual void LoadBinary(NiStream& arStream);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x008C3230 XB1.2.1 0x827D5850 PC1.2 0x0071B510 PC1.1 0x00794380 PC1.0 0x007945B0 XB1.0 ?.
    virtual void SaveBinary(NiStream& arStream);
    // Name src: EXE. Args src: OR PDB.
    // FUNCTION PC1.2.1 0x008C2F30 XB1.2.1 ? PC1.2 F0x00719A50 PC1.1 0x00794190 PC1.0 F0x00813230 XB1.0 ?.
    virtual void GetViewerStrings(NiViewerStringsArray* apStrings);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x008C3150 XB1.2.1 0x827D5748 PC1.2 0x0071B430 PC1.1 0x007943E0 PC1.0 0x00794610 XB1.0 ?.
    virtual void LoadOld(NiStream& arStream, oldhkConstraintCinfo* apInfo);
public:
	void setInWorldSpace(hkRigidBody*, hkRigidBody*, const hkVector4&);
public:
	void setInBodySpace(hkRigidBody*, hkRigidBody*, const hkVector4&, const hkVector4&);
public:
	void GetPivotInA(hkVector4&);
public:
	void GetPivotInB(hkVector4&);
public:
	void SetPivotInB(hkVector4&);
};

#endif
