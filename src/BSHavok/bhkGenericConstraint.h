// File src: OR PDB (W:/Altar/Oblivion/Sources/BSHavok/bhkGenericConstraint.h).
#ifndef BSHAVOK_BHKGENERICCONSTRAINT_H
#define BSHAVOK_BHKGENERICCONSTRAINT_H

#include "BSHavok/bhkConstraint.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Types.h"

// Type location src: OR PDB.
// CLASS bhkGenericConstraint. Name src: EXE
class bhkGenericConstraint : public bhkConstraint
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
    // FUNCTION PC1.2.1 0x008C1D40 XB1.2.1 ? PC1.2 F0x005399A0 PC1.1 0x00793010 PC1.0 0x00793250 XB1.0 ?.
    NiDeclareRTTI;
    // Name src: Gamebryo 1.2.2.6. Args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00911E60 XB1.2.1 0x82836288 PC1.2 0x0076A130 PC1.1 0x00803D60 PC1.0 0x00803C20 XB1.0 ?.
    virtual NiObject* CreateClone(NiCloningProcess& arCloneData);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00911F40 XB1.2.1 0x82836320 PC1.2 0x0076A210 PC1.1 0x00803E30 PC1.0 0x00803CF0 XB1.0 ?.
    virtual hkSerializableCinfo* CreateCinfo(bool& arCreated);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 - XB1.2.1 0x827D4168 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    bhkGenericConstraint() { ++iCount; }
    // FUNCTION PC1.2.1 0x00911DF0 XB1.2.1 ? PC1.2 0x0076A0C0 PC1.1 0x00803D00 PC1.0 0x00803BC0 XB1.0 ?.
    virtual ~bhkGenericConstraint();

    // GLOBAL PC1.2.1 0x00BA8354 XB1.2.1 ? PC1.2 0x00B9CD54 PC1.1 0x00B673AC PC1.0 0x00B4D724 XB1.0 ?. Name src: OR PDB
    static UInt32 iCount;
};

// Type location src: OR PDB.
// CLASS hkGenericConstraintCinfo. Name src: EXE
struct hkGenericConstraintCinfo : public hkConstraintCinfo
{
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00911D50 XB1.2.1 0x828361A0 PC1.2 0x00769FB0 PC1.1 0x00803C10 PC1.0 0x00803AD0 XB1.0 ?.
    virtual void CloneData(hkConstraintData* apData, NiCloningProcess& arCloneData);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x008C1F30 XB1.2.1 0x82836218 PC1.2 0x0076A050 PC1.1 F0x007931D0 PC1.0 F0x00793410 XB1.0 ?.
    virtual UInt32 CreateData();
    // FUNCTION PC1.2.1 0x008C22D0 XB1.2.1 ? PC1.2 0x0071A580 PC1.1 0x00793500 PC1.0 0x00793740 XB1.0 ?.
    hkGenericConstraintCinfo() BHK_CINFO_NOTHROW {}
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00911DD0 XB1.2.1 ? PC1.2 0x0076A030 PC1.1 0x00803C80 PC1.0 0x00803B40 XB1.0 ?.
    virtual void LoadBinary(NiStream& arStream);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00911DE0 XB1.2.1 ? PC1.2 0x0076A040 PC1.1 0x00803C90 PC1.0 0x00803B50 XB1.0 ?.
    virtual void SaveBinary(NiStream& arStream);
    virtual void GetViewerStrings(NiViewerStringsArray* apStrings);
};

#endif
