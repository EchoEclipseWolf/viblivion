// File src: OR PDB (W:/Altar/Oblivion/Sources/BSHavok/bhkRagdollConstraint.h).
#ifndef BSHAVOK_BHKRAGDOLLCONSTRAINT_H
#define BSHAVOK_BHKRAGDOLLCONSTRAINT_H

#include "BSHavok/bhkConstraint.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include <hkdynamics/entity/hkRigidBody.h>
#include <hkinternal/dynamics/constraint/bilateral/ragdoll/hkRagdollConstraintData.h>
#include "Types.h"

// Type location src: OR PDB.
// CLASS bhkRagdollConstraint. Name src: EXE
class bhkRagdollConstraint : public bhkConstraint
{
public:
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x008C1270 XB1.2.1 0x827C1AA0 PC1.2 F0x0071ADF0 PC1.1 F0x00791B00 PC1.0 F0x0075A9D0 XB1.0 ?.
    virtual void KillCinfo(bool abDelete);
    // Size of the construction info read by LoadCInfo.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x008C16C0 XB1.2.1 ? PC1.2 F0x007199D0 PC1.1 F0x0052E3F0 PC1.0 F0x0052E980 XB1.0 ?.
    virtual UInt32 QCinfoSize() { return 0x14; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x008C08F0 XB1.2.1 ? PC1.2 0x00718C40 PC1.1 0x00791BD0 PC1.0 0x00791E10 XB1.0 ?.
    NiDeclareRTTI;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x008C09E0 XB1.2.1 0x827D2AC0 PC1.2 0x00718D30 PC1.1 0x00791CB0 PC1.0 0x00791EF0 XB1.0 ?.
    static NiObject* CreateObject();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x008C1620 XB1.2.1 ? PC1.2 F0x0098A6E5 PC1.1 0x00792960 PC1.0 0x00792BA0 XB1.0 ?.
    virtual hkSerializableCinfo* CreateCinfo(bool& arCreated);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 - XB1.2.1 0x827D2968 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    bhkRagdollConstraint() { ++iCount; }
    // Name src: Gamebryo 1.2.2.6. Args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x008C0A70 XB1.2.1 0x827D2B08 PC1.2 0x00718DC0 PC1.1 0x00791D30 PC1.0 0x00791F70 XB1.0 ?.
    virtual NiObject* CreateClone(NiCloningProcess& arCloneData);
    // FUNCTION PC1.2.1 0x008C0970 XB1.2.1 0x827D29D8 PC1.2 0x00718CC0 PC1.1 0x00791C50 PC1.0 0x00791E90 XB1.0 ?.
    virtual ~bhkRagdollConstraint();

    // GLOBAL PC1.2.1 0x00BA80B8 XB1.2.1 ? PC1.2 0x00B9CAB8 PC1.1 0x00B656E4 PC1.0 0x00B4BA6C XB1.0 ?. Name src: OR PDB
    static UInt32 iCount;
};

// Type location src: OR PDB.
// CLASS hkRagdollConstraintCinfo. Name src: EXE
struct hkRagdollConstraintCinfo : public hkConstraintCinfo
{
    // FUNCTION PC1.2.1 0x008C1250 XB1.2.1 ? PC1.2 0x007195A0 PC1.1 0x007924D0 PC1.0 0x00792710 XB1.0 ?.
    hkRagdollConstraintCinfo() BHK_CINFO_NOTHROW {}
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x008C0B70 XB1.2.1 0x827D2BA0 PC1.2 0x00718EC0 PC1.1 0x00791E20 PC1.0 0x00792060 XB1.0 ?.
    virtual void CloneData(hkConstraintData* apData, NiCloningProcess& arCloneData);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008C0900 XB1.2.1 ? PC1.2 0x00718C50 PC1.1 0x00791BE0 PC1.0 0x00791E20 XB1.0 ?.
    virtual UInt32 CreateData();
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x008C0CB0 XB1.2.1 0x827D2CE0 PC1.2 0x00719000 PC1.1 0x00791F50 PC1.0 0x00792190 XB1.0 ?.
    virtual void LoadBinary(NiStream& arStream);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x008C0F20 XB1.2.1 0x827D3040 PC1.2 0x00719270 PC1.1 0x00792200 PC1.0 0x00792440 XB1.0 ?.
    virtual void SaveBinary(NiStream& arStream);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x008C1030 XB1.2.1 0x827D3190 PC1.2 0x00719380 PC1.1 0x00792300 PC1.0 0x00792540 XB1.0 ?.
    virtual void LoadOld(NiStream& arStream, oldhkConstraintCinfo* apInfo);
    // Name src: EXE. Args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x008C12B0 XB1.2.1 0x827D33B8 PC1.2 0x007195C0 PC1.1 0x007924F0 PC1.0 0x00792730 XB1.0 ?.
    virtual void GetViewerStrings(NiViewerStringsArray* apStrings);
    // Name src: inferred.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    hkRagdollConstraintData* GetRagdollData() const { return static_cast<hkRagdollConstraintData*>(pData); }
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetConeMinAngle(float afVal);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetPlaneMinAngle(float afVal);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetPlaneMaxAngle(float afVal);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetTwistMinAngle(float afVal);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetTwistMaxAngle(float afVal);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetMaxFrictionTorque(float afVal);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetPivotInB(hkVector4& arPivot);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    const hkVector4& GetPivotInB();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetInBodySpace(hkVector4& arPivotInA, hkVector4& arPivotInB, hkVector4& arPlaneInA, hkVector4& arPlaneInB, hkVector4& arTwistInA, hkVector4& arTwistInB);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetInWorldSpace(hkRigidBody* apBodyA, hkRigidBody* apBodyB, const hkVector4& arPivot, const hkVector4& arTwistAxisW, const hkVector4& arPlaneAxisW);
};

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline const hkVector4& hkRagdollConstraintCinfo::GetPivotInB()
{
    return pData ? GetRagdollData()->m_basisB.m_pivot : hkVector4::getZero();
}

#endif
