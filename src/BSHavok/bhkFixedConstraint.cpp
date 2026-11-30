// File src: OR PDB (W:/Altar/Oblivion/Sources/BSHavok/bhkFixedConstraint.cpp).
#include "BSHavok/bhkFixedConstraint.h"
#include "BSHavok/bhkGenericConstraint.h"
#include "BSHavok/bhkMalleableConstraint.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCloningProcess.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include <hkbase/memory/hkMemory.h>
#include <hkdynamics/constraint/constraintkit/hkConstraintConstructionKit.h>
#include <hkdynamics/constraint/constraintkit/hkGenericConstraintData.h>
#include <hkdynamics/entity/hkRigidBody.h>
#include <hkdynamics/world/hkWorldObject.h>
#include <intrin.h>
#include "Types.h"

// INIT PC1.2.1 0x00A12880 XB1.2.1 ? PC1.2 0x00A00A00 PC1.1 0x009E4500 PC1.0 0x009D2ED0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00BA80D4 XB1.2.1 0x82AEC5C0 PC1.2 0x00B9CAD4 PC1.1 0x00B65700 PC1.0 0x00B4BA88 XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(bhkFixedConstraint, bhkGenericConstraint);

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x008C2020 XB1.2.1 0x827D4438 PC1.2 0x0071A2D0 PC1.1 0x007932A0 PC1.0 0x007934E0 XB1.0 ?.
NiObject* bhkFixedConstraint::CreateObject()
{
    return new bhkFixedConstraint;
}

// FUNCTION PC1.2.1 0x008C21B0 XB1.2.1 ? PC1.2 0x0071A460 PC1.1 0x00793410 PC1.0 0x00793650 XB1.0 ?.

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x008C1F10 XB1.2.1 ? PC1.2 0x0071A230 PC1.1 0x007931B0 PC1.0 0x007933F0 XB1.0 ?.
void hkFixedConstraintCinfo::LoadBinary(NiStream& arStream)
{
    hkGenericConstraintCinfo::LoadBinary(arStream);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x008C1F20 XB1.2.1 ? PC1.2 0x0071A240 PC1.1 0x007931C0 PC1.0 0x00793400 XB1.0 ?.
void hkFixedConstraintCinfo::SaveBinary(NiStream& arStream)
{
    hkGenericConstraintCinfo::SaveBinary(arStream);
}

// Name src: EXE. Args src: OR PDB.
// FUNCTION PC1.2.1 0x008C1FA0 XB1.2.1 ? PC1.2 0x0071A250 PC1.1 0x00793230 PC1.0 0x00793470 XB1.0 ?.
void hkFixedConstraintCinfo::GetViewerStrings(NiViewerStringsArray* apStrings)
{
    hkGenericConstraintCinfo::GetViewerStrings(apStrings);
}

// GLOBAL PC1.2.1 0x00BA80D0 XB1.2.1 ? PC1.2 0x00B9CAD0 PC1.1 0x00B656FC PC1.0 0x00B4BA84 XB1.0 ?. Name src: OR PDB
UInt32 bhkFixedConstraint::iCount;

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x008C1E90 XB1.2.1 0x827D43C0 PC1.2 0x0071A1B0 PC1.1 0x00793140 PC1.0 0x00793380 XB1.0 ?.
void hkFixedConstraintCinfo::CloneData(hkConstraintData* apData, NiCloningProcess& arCloneData)
{
    if (!apData)
        apData = new hkGenericConstraintData;
    hkGenericConstraintCinfo::CloneData(apData, arCloneData);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008C1F30 XB1.2.1 ? PC1.2 F0x0076A050 PC1.1 0x007931D0 PC1.0 0x00793410 XB1.0 ?.
UInt32 hkFixedConstraintCinfo::CreateData()
{
    if (!pData)
        pData = new hkGenericConstraintData;
    return 0x4C;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x008C21D0 XB1.2.1 0x827D4560 PC1.2 0x0071A480 PC1.1 0x00793430 PC1.0 0x00793670 XB1.0 ?.
void hkFixedConstraintCinfo::Fix(const hkTransform& arPoint)
{
    CreateData();
    hkConstraintConstructionKit kit;
    kit.begin((hkGenericConstraintData*)pData);
    hkRigidBody* pbb = static_cast<hkRigidBody*>(pEntityB);
    hkTransform transAToP;
    transAToP.setMulInverseMul(static_cast<hkRigidBody*>(pEntityA)->getTransform(), arPoint);
    hkTransform transBToP;
    transBToP.setMulInverseMul(pbb->getTransform(), arPoint);
    kit.setPivotA(transAToP.getTranslation());
    kit.setAngularBasisA(transAToP.getRotation());
    RefPivotIndex = kit.setPivotB(transBToP.getTranslation());
    RefAngularBasisIndex = kit.setAngularBasisB(transBToP.getRotation());
    kit.constrainAllLinearDof();
    kit.constrainAllAngularDof();
    kit.setStiffnessAndDamping(0.1f, 1.0f);
    kit.restoreStiffnessAndDamping();
    kit.end();
}

// FUNCTION PC1.2.1 0x008C1FB0 XB1.2.1 ? PC1.2 0x0071A260 PC1.1 0x00793240 PC1.0 0x00793480 XB1.0 ?.
bhkFixedConstraint::~bhkFixedConstraint()
{
    bhkSerializable::Kill();
    --iCount;
}

// Name src: Gamebryo 1.2.2.6. Args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x008C20C0 XB1.2.1 0x827D44B0 PC1.2 0x0071A370 PC1.1 0x00793330 PC1.0 0x00793570 XB1.0 ?.
NiObject* bhkFixedConstraint::CreateClone(NiCloningProcess& arCloneData)
{
    CloneCrit.Lock();
    bhkFixedConstraint* pobj = new bhkFixedConstraint;
    bhkConstraint::CopyMembers(pobj, arCloneData);
    CloneCrit.Unlock();
    return pobj;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x008C24C0 XB1.2.1 0x827D4810 PC1.2 0x0071A770 PC1.1 0x007936E0 PC1.0 0x00793920 XB1.0 ?.
hkSerializableCinfo* bhkFixedConstraint::CreateCinfo(bool& arCreated)
{
    if (!pInfo)
    {
        hkFixedConstraintCinfo* pNew = new hkFixedConstraintCinfo;
        hkSerializableCinfo* pSerializable = static_cast<hkSerializableCinfo*>(pNew);
        pInfo = pSerializable;
        if (phkObject)
        {
            hkConstraintCinfo* pkInfo = static_cast<hkConstraintCinfo*>(pSerializable);
            bhkConstraint::GetCinfo(*pkInfo);
        }
        arCreated = true;
    }
    else
    {
        arCreated = false;
    }
    return (hkSerializableCinfo*)pInfo;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 F0x008C1270 XB1.2.1 ? PC1.2 F0x0071ADF0 PC1.1 F0x00791B00 PC1.0 F0x0075A9D0 XB1.0 ?.
void bhkFixedConstraint::KillCinfo(bool abCreated)
{
    if (abCreated)
    {
        hkConstraintCinfo* pkInfo = static_cast<hkConstraintCinfo*>(pInfo);
        if (pkInfo)
            delete pkInfo;
        pInfo = 0;
    }
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x008C22F0 XB1.2.1 0x827D4640 PC1.2 0x0071A5A0 PC1.1 0x00793520 PC1.0 0x00793760 XB1.0 ?.
bhkConstraint* bhkFixedConstraint::FixConstraint(bhkConstraint* apConstraint, float afStrength)
{
    hkFixedConstraintCinfo ci;
    ci.SetEntities(apConstraint->GetEntityA(), apConstraint->GetEntityB());
    hkRigidBody* prb = static_cast<hkRigidBody*>(apConstraint->GethkEntityA());
    if (prb)
    {
        ci.Fix(prb->getTransform());
    }
    else
        ci.Fix(hkTransform::getIdentity());
    bhkConstraint* pcon;
    if (afStrength < 1.0f)
    {
        hkMalleableConstraintCinfo mci;
        mci.CreateData();
        mci.SetWrappedConstraint(&ci);
        mci.SetDamping(1.0f);
        mci.SetStrength(afStrength);
        pcon = new bhkMalleableConstraint(&mci);
    }
    else
    {
        pcon = new bhkFixedConstraint(&ci);
    }
    return pcon;
}

