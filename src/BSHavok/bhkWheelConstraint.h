// File src: OR PDB (W:/Altar/Oblivion/Sources/BSHavok/bhkWheelConstraint.h).
#ifndef BSHAVOK_BHKWHEELCONSTRAINT_H
#define BSHAVOK_BHKWHEELCONSTRAINT_H

#include "BSHavok/bhkConstraint.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include <hkdynamics/constraint/bilateral/wheel/hkWheelConstraintData.h>
#include "Types.h"

// Type location src: OR PDB.
// CLASS bhkWheelConstraint. Name src: EXE
class bhkWheelConstraint : public bhkConstraint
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
    // FUNCTION PC1.2.1 0x008BFDA0 XB1.2.1 ? PC1.2 0x007180F0 PC1.1 0x007910F0 PC1.0 0x00791380 XB1.0 ?.
    NiDeclareRTTI;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x008BFE90 XB1.2.1 0x827D1D68 PC1.2 0x007181E0 PC1.1 0x007911D0 PC1.0 0x00791460 XB1.0 ?.
    static NiObject* CreateObject();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x008C0350 XB1.2.1 0x827D2348 PC1.2 0x007186A0 PC1.1 0x00791640 PC1.0 0x007918D0 XB1.0 ?.
    virtual hkSerializableCinfo* CreateCinfo(bool& arCreated);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 - XB1.2.1 0x827D1C10 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    bhkWheelConstraint() { ++iCount; }
    // Name src: Gamebryo 1.2.2.6. Args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x008BFF20 XB1.2.1 0x827D1DB0 PC1.2 0x00718270 PC1.1 0x00791250 PC1.0 0x007914E0 XB1.0 ?.
    virtual NiObject* CreateClone(NiCloningProcess& arCloneData);
    // FUNCTION PC1.2.1 0x008BFE20 XB1.2.1 0x827D1C80 PC1.2 0x00718170 PC1.1 0x00791170 PC1.0 0x00791400 XB1.0 ?.
    virtual ~bhkWheelConstraint();

    // GLOBAL PC1.2.1 0x00BA80A0 XB1.2.1 ? PC1.2 0x00B9CAA0 PC1.1 0x00B656CC PC1.0 0x00B4BA54 XB1.0 ?. Name src: OR PDB
    static UInt32 iCount;
};

// Type location src: OR PDB.
// CLASS hkWheelConstraintCinfo. Name src: EXE
struct hkWheelConstraintCinfo : public hkConstraintCinfo
{
    // Name src: EXE. Args src: OR PDB.
    // FUNCTION PC1.2.1 F0x008C2F30 XB1.2.1 ? PC1.2 F0x00719A50 PC1.1 F0x00794190 PC1.0 F0x00813230 XB1.0 ?.
    virtual void GetViewerStrings(NiViewerStringsArray* apStrings);
    // FUNCTION PC1.2.1 0x008C0330 XB1.2.1 ? PC1.2 0x00718680 PC1.1 0x00791620 PC1.0 0x007918B0 XB1.0 ?.
    hkWheelConstraintCinfo() BHK_CINFO_NOTHROW {}
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x008C0020 XB1.2.1 0x827D1E48 PC1.2 0x00718370 PC1.1 0x00791340 PC1.0 0x007915D0 XB1.0 ?.
    virtual void CloneData(hkConstraintData* apData, NiCloningProcess& arCloneData);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x008C0170 XB1.2.1 0x827D1F98 PC1.2 0x007184C0 PC1.1 0x00791480 PC1.0 0x00791710 XB1.0 ?.
    virtual void LoadBinary(NiStream& arStream);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x008C0240 XB1.2.1 0x827D2240 PC1.2 0x00718590 PC1.1 0x00791540 PC1.0 0x007917D0 XB1.0 ?.
    virtual void SaveBinary(NiStream& arStream);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008BFDB0 XB1.2.1 ? PC1.2 0x00718100 PC1.1 0x00791100 PC1.0 0x00791390 XB1.0 ?.
    virtual UInt32 CreateData();
public:
	hkVector4& GetPivotInB();
};

#endif
