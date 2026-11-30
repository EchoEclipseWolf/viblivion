// File src: OR PDB (W:/Altar/Oblivion/Sources/BSHavok/bhkPrismaticConstraint.cpp).
#include "BSHavok/bhkPrismaticConstraint.h"
#include "BSShared/BSCloningProcess.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCloningProcess.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStream.h"
#include <hkdynamics/constraint/hkConstraintInstance.h>

// INIT PC1.2.1 0x00A12860 XB1.2.1 ? PC1.2 0x00A009E0 PC1.1 0x009E44E0 PC1.0 0x009D2EB0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00BA80C8 XB1.2.1 ? PC1.2 0x00B9CAC8 PC1.1 0x00B656F4 PC1.0 0x00B4BA7C XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(bhkPrismaticConstraint, bhkConstraint);

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x008C17B0 XB1.2.1 0x827D3B00 PC1.2 0x00719AD0 PC1.1 0x00792AD0 PC1.0 0x00792D10 XB1.0 ?.
NiObject* bhkPrismaticConstraint::CreateObject()
{
    return new bhkPrismaticConstraint;
}

// FUNCTION PC1.2.1 0x008C1970 XB1.2.1 ? PC1.2 0x00719C90 PC1.1 0x00792C70 PC1.0 0x00792EB0 XB1.0 ?.

// GLOBAL PC1.2.1 0x00BA80C4 XB1.2.1 ? PC1.2 0x00B9CAC4 PC1.1 0x00B656F0 PC1.0 0x00B4BA78 XB1.0 ?. Name src: OR PDB
UInt32 bhkPrismaticConstraint::iCount;

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x008C1990 XB1.2.1 0x827D3C68 PC1.2 0x00719CB0 PC1.1 0x00792C90 PC1.0 0x00792ED0 XB1.0 ?.
void hkPrismaticConstraintCinfo::CloneData(hkConstraintData* apData, NiCloningProcess& arCloneData)
{
    hkPrismaticConstraintData* pd = static_cast<hkPrismaticConstraintData*>(pData);
    hkPrismaticConstraintData* pnd = static_cast<hkPrismaticConstraintData*>(apData);
    if (!pnd)
        pnd = new hkPrismaticConstraintData;
    pnd->m_basisA.m_pivot = pd->m_basisA.m_pivot;
    pnd->m_basisA.m_shaft = pd->m_basisA.m_shaft;
    pnd->m_basisA.m_BtoAoffsetRotation = pd->m_basisA.m_BtoAoffsetRotation;
    pnd->m_basisB.m_pivot = pd->m_basisB.m_pivot;
    pnd->m_basisB.m_shaft = pd->m_basisB.m_shaft;
    pnd->m_basisB.m_perpToShaft = pd->m_basisB.m_perpToShaft;
    pnd->m_maxLimit = pd->m_maxLimit;
    pnd->m_minLimit = pd->m_minLimit;
    pnd->m_maxFrictionForce = pd->m_maxFrictionForce;
    float fscale = static_cast<BSCloningProcess&>(arCloneData).Scale.x;
    if (fscale != 1.0f)
    {
        pnd->m_basisA.m_pivot.mul4(fscale);
        pnd->m_basisA.m_shaft.mul4(fscale);
        pnd->m_basisB.m_pivot.mul4(fscale);
        pnd->m_basisB.m_shaft.mul4(fscale);
    }
    hkConstraintCinfo::CloneData(pnd, arCloneData);
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x008C1B00 XB1.2.1 0x827D3DE8 PC1.2 0x00719E20 PC1.1 0x00792DF0 PC1.0 0x00793030 XB1.0 ?.
void hkPrismaticConstraintCinfo::LoadBinary(NiStream& arStream)
{
    hkConstraintCinfo::LoadBinary(arStream);
    hkPrismaticConstraintData* pd = static_cast<hkPrismaticConstraintData*>(pData);
    arStream.Istr().BinaryRead(&pd->m_basisA, 0x50, 0, 0);
    arStream.Istr().BinaryRead(&pd->m_basisB, 0x30, 0, 0);
    NiStreamLoadBinary(arStream, pd->m_minLimit);
    NiStreamLoadBinary(arStream, pd->m_maxLimit);
    NiStreamLoadBinary(arStream, pd->m_maxFrictionForce);
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x008C1BC0 XB1.2.1 0x827D3FB8 PC1.2 0x00719EE0 PC1.1 0x00792EA0 PC1.0 0x007930E0 XB1.0 ?.
void hkPrismaticConstraintCinfo::SaveBinary(NiStream& arStream)
{
    hkConstraintCinfo::SaveBinary(arStream);
    hkPrismaticConstraintData* pd = static_cast<hkPrismaticConstraintData*>(pData);
    NiBinaryStreamSave(&arStream.Ostr(), &pd->m_basisA, 1);
    NiBinaryStreamSave(&arStream.Ostr(), &pd->m_basisB, 1);
    NiStreamSaveBinary(arStream, pd->m_minLimit);
    NiStreamSaveBinary(arStream, pd->m_maxLimit);
    NiStreamSaveBinary(arStream, pd->m_maxFrictionForce);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008C16D0 XB1.2.1 0x827D3A90 PC1.2 0x007199E0 PC1.1 0x00792A00 PC1.0 0x00792C40 XB1.0 ?.
UInt32 hkPrismaticConstraintCinfo::CreateData()
{
    if (!pData)
        pData = new hkPrismaticConstraintData;
    return 0xA0;
}

// Name src: EXE. Args src: OR PDB.
// FUNCTION PC1.2.1 F0x008C2F30 XB1.2.1 ? PC1.2 0x00719A50 PC1.1 F0x00794190 PC1.0 F0x00813230 XB1.0 ?.
void hkPrismaticConstraintCinfo::GetViewerStrings(NiViewerStringsArray* apStrings)
{
    hkConstraintCinfo::GetViewerStrings(apStrings);
}

// FUNCTION PC1.2.1 0x008C1740 XB1.2.1 ? PC1.2 0x00719A60 PC1.1 0x00792A70 PC1.0 0x00792CB0 XB1.0 ?.
bhkPrismaticConstraint::~bhkPrismaticConstraint()
{
    bhkSerializable::Kill();
    --iCount;
}

// Name src: Gamebryo 1.2.2.6. Args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x008C1840 XB1.2.1 0x827D3B48 PC1.2 0x00719B60 PC1.1 0x00792B50 PC1.0 0x00792D90 XB1.0 ?.
NiObject* bhkPrismaticConstraint::CreateClone(NiCloningProcess& arCloneData)
{
    CloneCrit.Lock();
    bhkPrismaticConstraint* pobj = new bhkPrismaticConstraint;
    bhkConstraint::CopyMembers(pobj, arCloneData);
    CloneCrit.Unlock();
    return pobj;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x008C1CB0 XB1.2.1 0x827D40A0 PC1.2 0x00719FD0 PC1.1 0x00792F80 PC1.0 0x007931C0 XB1.0 ?.
hkSerializableCinfo* bhkPrismaticConstraint::CreateCinfo(bool& arCreated)
{
    if (!pInfo)
    {
        hkPrismaticConstraintCinfo* pNew = new hkPrismaticConstraintCinfo;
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
void bhkPrismaticConstraint::KillCinfo(bool abCreated)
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
// FUNCTION PC1.2.1 0x008C1920 XB1.2.1 0x827D3BE0 PC1.2 0x00719C40 PC1.1 0x00792C20 PC1.0 0x00792E60 XB1.0 ?.
void bhkPrismaticConstraint::Init(hkSerializableCinfo* apInfo)
{
    bhkConstraint::Init(apInfo);
    hkPrismaticConstraintData* pd = (hkPrismaticConstraintData*)GetData();

    if (pd && pd->getMaxFrictionForce() != 0.0f)
    {
        hkConstraintInstance* po = **this;
        if (po)
            po->setWantRuntime(true);
    }
}
