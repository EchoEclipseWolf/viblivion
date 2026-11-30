// File src: OR PDB (W:/Altar/Oblivion/Sources/BSHavok/bhkLimitedHingeConstraint.h).
#ifndef BSHAVOK_BHKLIMITEDHINGECONSTRAINT_H
#define BSHAVOK_BHKLIMITEDHINGECONSTRAINT_H

#include "BSHavok/bhkConstraint.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include <hkdynamics/constraint/bilateral/limitedhinge/hkLimitedHingeConstraintData.h>
#include "Types.h"

// Type location src: OR PDB.
// CLASS bhkLimitedHingeConstraint. Name src: EXE
class bhkLimitedHingeConstraint : public bhkConstraint
{
public:
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x008C1270 XB1.2.1 ? PC1.2 F0x0071ADF0 PC1.1 F0x00791B00 PC1.0 0x0075A9D0 XB1.0 ?.
    virtual void KillCinfo(bool abCreated);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x00539A30 XB1.2.1 0x8228E4E0 PC1.2 0x00539A80 PC1.1 0x0052E3E0 PC1.0 0x0052E970 XB1.0 ?.
    NiDeclareRTTI;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x008B2BE0 XB1.2.1 0x827C0F58 PC1.2 0x0070B000 PC1.1 0x0075A3D0 PC1.0 0x0075A3D0 XB1.0 ?.
    static NiObject* CreateObject();
    // Name src: Gamebryo 1.2.2.6. Args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x008B2C70 XB1.2.1 0x827C0FA0 PC1.2 0x0070B090 PC1.1 0x0075A450 PC1.0 0x0075A450 XB1.0 ?.
    virtual NiObject* CreateClone(NiCloningProcess& arCloneData);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x008B34B0 XB1.2.1 0x827C1B20 PC1.2 0x0070B8D0 PC1.1 0x0075AD10 PC1.0 0x0075AD50 XB1.0 ?.
    virtual hkSerializableCinfo* CreateCinfo(bool& arCreated);
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bhkLimitedHingeConstraint() { ++iCount; }
    // FUNCTION PC1.2.1 0x005399B0 XB1.2.1 0x827C0E78 PC1.2 0x00539A00 PC1.1 0x0052E370 PC1.0 0x0052E900 XB1.0 ?.
    bhkLimitedHingeConstraint(struct hkLimitedHingeConstraintCinfo* arInfo);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008C16C0 XB1.2.1 0x8270AA68 PC1.2 0x007199D0 PC1.1 0x0052E3F0 PC1.0 0x0052E980 XB1.0 ?.
    virtual UInt32 QCinfoSize();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x008B2D50 XB1.2.1 0x827C0E70 PC1.2 0x0070B170 PC1.1 0x0075A520 PC1.0 0x0075A520 XB1.0 ?.
    virtual void SetEntityB(hkEntity* apEntity);
    // FUNCTION PC1.2.1 0x008B2B70 XB1.2.1 0x827C0E20 PC1.2 0x0070AF90 PC1.1 0x0075A370 PC1.0 0x0075A370 XB1.0 ?.
    virtual ~bhkLimitedHingeConstraint();

    // GLOBAL PC1.2.1 0x00BA7FC8 XB1.2.1 ? PC1.2 0x00B9C9C8 PC1.1 0x00B634B8 PC1.0 0x00B49838 XB1.0 ?. Name src: OR PDB
    static UInt32 iCount;
};

// Type location src: OR PDB.
// CLASS hkLimitedHingeConstraintCinfo. Name src: EXE
struct hkLimitedHingeConstraintCinfo : public hkConstraintCinfo
{
    // FUNCTION PC1.2.1 0x00539B60 XB1.2.1 ? PC1.2 0x00539BB0 PC1.1 0x0052E510 PC1.0 0x0052EAB0 XB1.0 ?.
    hkLimitedHingeConstraintCinfo() BHK_CINFO_NOTHROW {}
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetMinAngularLimit(float afLimit) { static_cast<hkLimitedHingeConstraintData*>(pData)->m_minAngle = afLimit; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetMaxAngularLimit(float afLimit) { static_cast<hkLimitedHingeConstraintData*>(pData)->m_maxAngle = afLimit; }
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x008B2DD0 XB1.2.1 0x827C1038 PC1.2 0x0070B1F0 PC1.1 0x0075A530 PC1.0 0x0075A530 XB1.0 ?.
    virtual void CloneData(hkConstraintData* apData, NiCloningProcess& arCloneData);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x008B30D0 XB1.2.1 0x827C1170 PC1.2 0x0070B4F0 PC1.1 0x0075A650 PC1.0 0x0075A650 XB1.0 ?.
    virtual void LoadBinary(NiStream& arStream);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x008B2F00 XB1.2.1 0x827C1398 PC1.2 0x0070B320 PC1.1 0x0075A7C0 PC1.0 0x0075A7C0 XB1.0 ?.
    virtual void LoadOld(NiStream& arStream, oldhkConstraintCinfo* apInfo);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x008B3180 XB1.2.1 0x827C15E8 PC1.2 0x0070B5A0 PC1.1 0x0075A700 PC1.0 0x0075A700 XB1.0 ?.
    virtual void SaveBinary(NiStream& arStream);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008B2B00 XB1.2.1 0x827C0EE8 PC1.2 0x0070AF20 PC1.1 0x0075A300 PC1.0 0x0075A300 XB1.0 ?.
    virtual UInt32 CreateData();
    // Name src: EXE. Args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x008B3250 XB1.2.1 0x827C16D0 PC1.2 0x0070B670 PC1.1 0x0075A9D0 PC1.0 0x0075AA10 XB1.0 ?.
    virtual void GetViewerStrings(NiViewerStringsArray* apStrings);
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
	void SetInWorldSpace(const hkTransform& arBodyA, const hkTransform& arBodyB, const hkVector4& arPivot, const hkVector4& arAxis) { static_cast<hkLimitedHingeConstraintData*>(pData)->setInWorldSpace(arBodyA, arBodyB, arPivot, arAxis); }
public:
public:
public:
	hkVector4& GetPivotInA();
public:
	hkVector4& GetPivotInB();
};

// FUNCTION PC1.2.1 0x005399B0 XB1.2.1 0x827C0E78 PC1.2 0x00539A00 PC1.1 0x0052E370 PC1.0 0x0052E900 XB1.0 ?.
inline bhkLimitedHingeConstraint::bhkLimitedHingeConstraint(hkLimitedHingeConstraintCinfo* arInfo)
{
    Init(static_cast<hkSerializableCinfo*>(arInfo));
    ++iCount;
}

#endif
