// File src: OR PDB (W:/Altar/Oblivion/Sources/BSHavok/bhkHingeConstraint.h).
#ifndef BSHAVOK_BHKHINGECONSTRAINT_H
#define BSHAVOK_BHKHINGECONSTRAINT_H

#include "BSHavok/bhkConstraint.h"
#include "BSHavok/bhkConvert.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include <hkdynamics/constraint/bilateral/hinge/hkHingeConstraintData.h>
#include "Types.h"

// Type location src: OR PDB.
// CLASS bhkHingeConstraint. Name src: EXE
class bhkHingeConstraint : public bhkConstraint
{
public:
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x008C1270 XB1.2.1 ? PC1.2 0x0071ADF0 PC1.1 F0x00791B00 PC1.0 F0x0075A9D0 XB1.0 ?.
    virtual void KillCinfo(bool abCreated);
    // Size of the construction info read by LoadCInfo.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x008C16C0 XB1.2.1 ? PC1.2 F0x007199D0 PC1.1 F0x0052E3F0 PC1.0 F0x0052E980 XB1.0 ?.
    virtual UInt32 QCinfoSize() { return 0x14; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x008C2550 XB1.2.1 ? PC1.2 0x0071A800 PC1.1 0x00793770 PC1.0 0x007939B0 XB1.0 ?.
    NiDeclareRTTI;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x008C2690 XB1.2.1 0x827D4B80 PC1.2 0x0071A940 PC1.1 0x00793890 PC1.0 0x00793AD0 XB1.0 ?.
    static NiObject* CreateObject();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 - XB1.2.1 0x827D48D0 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    bhkHingeConstraint() { ++iCount; }
    // Name src: Gamebryo 1.2.2.6. Args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x008C2720 XB1.2.1 0x827D4BC8 PC1.2 0x0071A9D0 PC1.1 0x00793910 PC1.0 0x00793B50 XB1.0 ?.
    virtual NiObject* CreateClone(NiCloningProcess& arCloneData);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x008C2CE0 XB1.2.1 0x827D52B0 PC1.2 0x0071AFD0 PC1.1 0x00793F60 PC1.0 0x007941A0 XB1.0 ?.
    virtual hkSerializableCinfo* CreateCinfo(bool& arCreated);
    // FUNCTION PC1.2.1 0x008C2620 XB1.2.1 ? PC1.2 0x0071A8D0 PC1.1 0x00793830 PC1.0 0x00793A70 XB1.0 ?.
    virtual ~bhkHingeConstraint();

    // GLOBAL PC1.2.1 0x00BA80DC XB1.2.1 ? PC1.2 0x00B9CADC PC1.1 0x00B65708 PC1.0 0x00B4BA90 XB1.0 ?. Name src: OR PDB
    static UInt32 iCount;
};

// Type location src: OR PDB.
// CLASS hkHingeConstraintCinfo. Name src: EXE
struct hkHingeConstraintCinfo : public hkConstraintCinfo
{
    // FUNCTION PC1.2.1 0x008C2B20 XB1.2.1 ? PC1.2 0x0071ADD0 PC1.1 0x00793CB0 PC1.0 0x00793EF0 XB1.0 ?.
    hkHingeConstraintCinfo() BHK_CINFO_NOTHROW {}
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x008C2820 XB1.2.1 0x827D4C60 PC1.2 0x0071AAD0 PC1.1 0x00793A00 PC1.0 0x00793C40 XB1.0 ?.
    virtual void CloneData(hkConstraintData* apData, NiCloningProcess& arCloneData);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008C25B0 XB1.2.1 0x827D4B10 PC1.2 0x0071A860 PC1.1 0x007937D0 PC1.0 0x00793A10 XB1.0 ?.
    virtual UInt32 CreateData();
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x008C2560 XB1.2.1 0x827D49B8 PC1.2 0x0071A810 PC1.1 0x00793780 PC1.0 0x007939C0 XB1.0 ?.
    virtual void LoadBinary(NiStream& arStream);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x008C2AC0 XB1.2.1 0x827D4F18 PC1.2 0x0071AD70 PC1.1 0x00793C50 PC1.0 0x00793E90 XB1.0 ?.
    virtual void SaveBinary(NiStream& arStream);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x008C2920 XB1.2.1 0x827D4D60 PC1.2 0x0071ABD0 PC1.1 0x00793AF0 PC1.0 0x00793D30 XB1.0 ?.
    virtual void LoadOld(NiStream& arStream, oldhkConstraintCinfo* apInfo);
    // Name src: EXE. Args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x008C2B40 XB1.2.1 0x827D4FA8 PC1.2 0x0071AE30 PC1.1 0x00793CD0 PC1.0 0x00793F10 XB1.0 ?.
    virtual void GetViewerStrings(NiViewerStringsArray* apStrings);
public:
	hkVector4& GetPivotInA();
	hkVector4& GetPivotInB();
};

#endif
