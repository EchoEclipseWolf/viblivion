// File src: OR PDB (W:/Altar/Oblivion/Sources/BSHavok/bhkPrismaticConstraint.h).
#ifndef BSHAVOK_BHKPRISMATICCONSTRAINT_H
#define BSHAVOK_BHKPRISMATICCONSTRAINT_H

#include "BSHavok/bhkConstraint.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include <hkdynamics/constraint/bilateral/prismatic/hkPrismaticConstraintData.h>
#include "Types.h"

// Type location src: OR PDB.
// CLASS bhkPrismaticConstraint. Name src: EXE
class bhkPrismaticConstraint : public bhkConstraint
{
public:
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x008C1270 XB1.2.1 ? PC1.2 F0x0071ADF0 PC1.1 F0x00791B00 PC1.0 F0x0075A9D0 XB1.0 ?.
    virtual void KillCinfo(bool abCreated);
    // Size of the construction info read by LoadCInfo.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x008C16C0 XB1.2.1 ? PC1.2 F0x007199D0 PC1.1 F0x0052E3F0 PC1.0 F0x0052E980 XB1.0 ?.
    virtual UInt32 QCinfoSize() { return 0x14; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x008C16B0 XB1.2.1 ? PC1.2 0x007199C0 PC1.1 0x007929F0 PC1.0 0x00792C30 XB1.0 ?.
    NiDeclareRTTI;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x008C17B0 XB1.2.1 0x827D3B00 PC1.2 0x00719AD0 PC1.1 0x00792AD0 PC1.0 0x00792D10 XB1.0 ?.
    static NiObject* CreateObject();
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x008C1920 XB1.2.1 0x827D3BE0 PC1.2 0x00719C40 PC1.1 0x00792C20 PC1.0 0x00792E60 XB1.0 ?.
    virtual void Init(hkSerializableCinfo* arInfo);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x008C1CB0 XB1.2.1 0x827D40A0 PC1.2 0x00719FD0 PC1.1 0x00792F80 PC1.0 0x007931C0 XB1.0 ?.
    virtual hkSerializableCinfo* CreateCinfo(bool& arCreated);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 - XB1.2.1 0x827D39A8 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    bhkPrismaticConstraint() { ++iCount; }
    // Name src: Gamebryo 1.2.2.6. Args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x008C1840 XB1.2.1 0x827D3B48 PC1.2 0x00719B60 PC1.1 0x00792B50 PC1.0 0x00792D90 XB1.0 ?.
    virtual NiObject* CreateClone(NiCloningProcess& arCloneData);
    // FUNCTION PC1.2.1 0x008C1740 XB1.2.1 ? PC1.2 0x00719A60 PC1.1 0x00792A70 PC1.0 0x00792CB0 XB1.0 ?.
    virtual ~bhkPrismaticConstraint();

    // GLOBAL PC1.2.1 0x00BA80C4 XB1.2.1 ? PC1.2 0x00B9CAC4 PC1.1 0x00B656F0 PC1.0 0x00B4BA78 XB1.0 ?. Name src: OR PDB
    static UInt32 iCount;
};

// Type location src: OR PDB.
// CLASS hkPrismaticConstraintCinfo. Name src: EXE
struct hkPrismaticConstraintCinfo : public hkConstraintCinfo
{
    // Name src: EXE. Args src: OR PDB.
    // FUNCTION PC1.2.1 F0x008C2F30 XB1.2.1 ? PC1.2 0x00719A50 PC1.1 F0x00794190 PC1.0 F0x00813230 XB1.0 ?.
    virtual void GetViewerStrings(NiViewerStringsArray* apStrings);
    // FUNCTION PC1.2.1 0x008C1C90 XB1.2.1 ? PC1.2 0x00719FB0 PC1.1 0x00792F60 PC1.0 0x007931A0 XB1.0 ?.
    hkPrismaticConstraintCinfo() BHK_CINFO_NOTHROW {}
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x008C1990 XB1.2.1 0x827D3C68 PC1.2 0x00719CB0 PC1.1 0x00792C90 PC1.0 0x00792ED0 XB1.0 ?.
    virtual void CloneData(hkConstraintData* apData, NiCloningProcess& arCloneData);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x008C1B00 XB1.2.1 0x827D3DE8 PC1.2 0x00719E20 PC1.1 0x00792DF0 PC1.0 0x00793030 XB1.0 ?.
    virtual void LoadBinary(NiStream& arStream);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x008C1BC0 XB1.2.1 0x827D3FB8 PC1.2 0x00719EE0 PC1.1 0x00792EA0 PC1.0 0x007930E0 XB1.0 ?.
    virtual void SaveBinary(NiStream& arStream);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008C16D0 XB1.2.1 0x827D3A90 PC1.2 0x007199E0 PC1.1 0x00792A00 PC1.0 0x00792C40 XB1.0 ?.
    virtual UInt32 CreateData();
public:
public:
public:
public:
	hkVector4& GetPivotInB();
};

#endif
