// File src: OR PDB (W:/Altar/Oblivion/Sources/BSHavok/bhkStiffSpringConstraint.h).
#ifndef BSHAVOK_BHKSTIFFSPRINGCONSTRAINT_H
#define BSHAVOK_BHKSTIFFSPRINGCONSTRAINT_H

#include "BSHavok/bhkConstraint.h"
#include "BSHavok/bhkConvert.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include <hkdynamics/constraint/bilateral/stiffspring/hkStiffSpringConstraintData.h>
#include "Types.h"

// Type location src: OR PDB.
// CLASS bhkStiffSpringConstraint. Name src: EXE
class bhkStiffSpringConstraint : public bhkConstraint
{
public:
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x008C1270 XB1.2.1 ? PC1.2 F0x0071ADF0 PC1.1 0x00791B00 PC1.0 F0x0075A9D0 XB1.0 ?.
    virtual void KillCinfo(bool abCreated);
    // Size of the construction info read by LoadCInfo.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x008C16C0 XB1.2.1 ? PC1.2 F0x007199D0 PC1.1 F0x0052E3F0 PC1.0 F0x0052E980 XB1.0 ?.
    virtual UInt32 QCinfoSize() { return 0x14; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x008C03E0 XB1.2.1 ? PC1.2 0x00718730 PC1.1 0x007916D0 PC1.0 0x00791960 XB1.0 ?.
    NiDeclareRTTI;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x008C05C0 XB1.2.1 0x827D2640 PC1.2 0x00718910 PC1.1 0x00791880 PC1.0 0x00791B10 XB1.0 ?.
    static NiObject* CreateObject();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x008C0860 XB1.2.1 0x827D28A8 PC1.2 0x00718BB0 PC1.1 0x00791B40 PC1.0 0x00791D80 XB1.0 ?.
    virtual hkSerializableCinfo* CreateCinfo(bool& arCreated);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 - XB1.2.1 0x827D2410 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    bhkStiffSpringConstraint() { ++iCount; }
    // Name src: Gamebryo 1.2.2.6. Args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x008C0650 XB1.2.1 0x827D2688 PC1.2 0x007189A0 PC1.1 0x00791900 PC1.0 0x00791B90 XB1.0 ?.
    virtual NiObject* CreateClone(NiCloningProcess& arCloneData);
    // FUNCTION PC1.2.1 0x008C0550 XB1.2.1 ? PC1.2 0x007188A0 PC1.1 0x00791820 PC1.0 0x00791AB0 XB1.0 ?.
    virtual ~bhkStiffSpringConstraint();

    // GLOBAL PC1.2.1 0x00BA80AC XB1.2.1 ? PC1.2 0x00B9CAAC PC1.1 0x00B656D8 PC1.0 0x00B4BA60 XB1.0 ?. Name src: OR PDB
    static UInt32 iCount;
};

// Type location src: OR PDB.
// CLASS hkStiffSpringConstraintCinfo. Name src: EXE
struct hkStiffSpringConstraintCinfo : public hkConstraintCinfo
{
    // Name src: EXE. Args src: OR PDB.
    // FUNCTION PC1.2.1 F0x008C2F30 XB1.2.1 ? PC1.2 F0x00719A50 PC1.1 F0x00794190 PC1.0 F0x00813230 XB1.0 ?.
    virtual void GetViewerStrings(NiViewerStringsArray* apStrings);
    // FUNCTION PC1.2.1 0x008C0840 XB1.2.1 ? PC1.2 0x00718B90 PC1.1 0x00791AE0 PC1.0 0x00791D60 XB1.0 ?.
    hkStiffSpringConstraintCinfo() BHK_CINFO_NOTHROW {}
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x008C03F0 XB1.2.1 0x827D24F8 PC1.2 0x00718740 PC1.1 0x007916E0 PC1.0 0x00791970 XB1.0 ?.
    virtual void CloneData(hkConstraintData* apData, NiCloningProcess& arCloneData);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008C04E0 XB1.2.1 0x827D25D0 PC1.2 0x00718830 PC1.1 0x007917C0 PC1.0 0x00791A50 XB1.0 ?.
    virtual UInt32 CreateData();
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x008C0750 XB1.2.1 0x827D2720 PC1.2 0x00718AA0 PC1.1 0x00791A00 PC1.0 0x00791C80 XB1.0 ?.
    virtual void LoadBinary(NiStream& arStream);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x008C07C0 XB1.2.1 0x827D2810 PC1.2 0x00718B10 PC1.1 0x00791A60 PC1.0 0x00791CE0 XB1.0 ?.
    virtual void SaveBinary(NiStream& arStream);
public:
public:
public:
public:
public:
	void SetSpringLength(hkReal);
};

#endif
