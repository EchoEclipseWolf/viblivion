// File src: OR PDB (W:/Altar/Oblivion/Sources/BSHavok/bhkGenericConstraint.cpp).
#include "BSHavok/bhkGenericConstraint.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCloningProcess.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include <hkdynamics/constraint/constraintkit/hkGenericConstraintData.h>

// FUNCTION PC1.2.1 0x008C1D50 XB1.2.1 ? PC1.2 0x0071A070 PC1.1 0x00793020 PC1.0 0x00793260 XB1.0 ?.

// INIT PC1.2.1 0x00A13870 XB1.2.1 ? PC1.2 0x00A019F0 PC1.1 0x009EB000 PC1.0 0x009D99B0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00BA8358 XB1.2.1 ? PC1.2 0x00B9CD58 PC1.1 0x00B673B0 PC1.0 0x00B4D728 XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(bhkGenericConstraint, bhkConstraint);

// GLOBAL PC1.2.1 0x00BA8354 XB1.2.1 ? PC1.2 0x00B9CD54 PC1.1 0x00B673AC PC1.0 0x00B4D724 XB1.0 ?. Name src: OR PDB
UInt32 bhkGenericConstraint::iCount;

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00911D50 XB1.2.1 0x828361A0 PC1.2 0x00769FB0 PC1.1 0x00803C10 PC1.0 0x00803AD0 XB1.0 ?.
void hkGenericConstraintCinfo::CloneData(hkConstraintData* apData, NiCloningProcess& arCloneData)
{
    if (!apData)
        apData = new hkGenericConstraintData;
    hkConstraintCinfo::CloneData(apData, arCloneData);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00911DD0 XB1.2.1 ? PC1.2 0x0076A030 PC1.1 0x00803C80 PC1.0 0x00803B40 XB1.0 ?.
void hkGenericConstraintCinfo::LoadBinary(NiStream& arStream)
{
    hkConstraintCinfo::LoadBinary(arStream);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00911DE0 XB1.2.1 ? PC1.2 0x0076A040 PC1.1 0x00803C90 PC1.0 0x00803B50 XB1.0 ?.
void hkGenericConstraintCinfo::SaveBinary(NiStream& arStream)
{
    hkConstraintCinfo::SaveBinary(arStream);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x008C1F30 XB1.2.1 0x82836218 PC1.2 0x0076A050 PC1.1 F0x007931D0 PC1.0 F0x00793410 XB1.0 ?.
UInt32 hkGenericConstraintCinfo::CreateData()
{
    if (!pData)
        pData = new hkGenericConstraintData;
    return 0x4C;
}

// FUNCTION PC1.2.1 0x00911DF0 XB1.2.1 ? PC1.2 0x0076A0C0 PC1.1 0x00803D00 PC1.0 0x00803BC0 XB1.0 ?.
bhkGenericConstraint::~bhkGenericConstraint()
{
    bhkSerializable::Kill();
    --iCount;
}

// Name src: Gamebryo 1.2.2.6. Args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00911E60 XB1.2.1 0x82836288 PC1.2 0x0076A130 PC1.1 0x00803D60 PC1.0 0x00803C20 XB1.0 ?.
NiObject* bhkGenericConstraint::CreateClone(NiCloningProcess& arCloneData)
{
    CloneCrit.Lock();
    bhkGenericConstraint* pobj = new bhkGenericConstraint;
    bhkConstraint::CopyMembers(pobj, arCloneData);
    CloneCrit.Unlock();
    return pobj;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00911F40 XB1.2.1 0x82836320 PC1.2 0x0076A210 PC1.1 0x00803E30 PC1.0 0x00803CF0 XB1.0 ?.
hkSerializableCinfo* bhkGenericConstraint::CreateCinfo(bool& arCreated)
{
    if (!pInfo)
    {
        hkGenericConstraintCinfo* pNew = new hkGenericConstraintCinfo;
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
void bhkGenericConstraint::KillCinfo(bool abCreated)
{
    if (abCreated)
    {
        hkConstraintCinfo* pkInfo = static_cast<hkConstraintCinfo*>(pInfo);
        if (pkInfo)
            delete pkInfo;
        pInfo = 0;
    }
}
