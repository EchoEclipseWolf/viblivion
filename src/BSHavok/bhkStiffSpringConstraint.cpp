// File src: OR PDB (W:/Altar/Oblivion/Sources/BSHavok/bhkStiffSpringConstraint.cpp).
#include "BSHavok/bhkStiffSpringConstraint.h"
#include "BSShared/BSCloningProcess.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCloningProcess.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStream.h"

// INIT PC1.2.1 0x00A12820 XB1.2.1 ? PC1.2 0x00A009A0 PC1.1 0x009E44A0 PC1.0 0x009D2E70 XB1.0 ?.
// GLOBAL PC1.2.1 0x00BA80B0 XB1.2.1 ? PC1.2 0x00B9CAB0 PC1.1 0x00B656DC PC1.0 0x00B4BA64 XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(bhkStiffSpringConstraint, bhkConstraint);

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x008C05C0 XB1.2.1 0x827D2640 PC1.2 0x00718910 PC1.1 0x00791880 PC1.0 0x00791B10 XB1.0 ?.
NiObject* bhkStiffSpringConstraint::CreateObject()
{
    return new bhkStiffSpringConstraint;
}

// FUNCTION PC1.2.1 0x008C0730 XB1.2.1 ? PC1.2 0x00718A80 PC1.1 0x007919E0 PC1.0 0x00791C60 XB1.0 ?.

// GLOBAL PC1.2.1 0x00BA80AC XB1.2.1 ? PC1.2 0x00B9CAAC PC1.1 0x00B656D8 PC1.0 0x00B4BA60 XB1.0 ?. Name src: OR PDB
UInt32 bhkStiffSpringConstraint::iCount;

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x008C03F0 XB1.2.1 0x827D24F8 PC1.2 0x00718740 PC1.1 0x007916E0 PC1.0 0x00791970 XB1.0 ?.
void hkStiffSpringConstraintCinfo::CloneData(hkConstraintData* apData, NiCloningProcess& arCloneData)
{
    hkStiffSpringConstraintData* pd = static_cast<hkStiffSpringConstraintData*>(pData);
    hkStiffSpringConstraintData* pnd = static_cast<hkStiffSpringConstraintData*>(apData);
    if (!pnd)
        pnd = new hkStiffSpringConstraintData;
    pnd->m_pivotInA = pd->m_pivotInA;
    pnd->m_pivotInB = pd->m_pivotInB;
    pnd->m_springLength = pd->m_springLength;
    float fscale = static_cast<BSCloningProcess&>(arCloneData).Scale.x;
    if (fscale != 1.0f)
    {
        pnd->m_pivotInA.mul4(fscale);
        pnd->m_pivotInB.mul4(fscale);
    }
    hkConstraintCinfo::CloneData(pnd, arCloneData);
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x008C0750 XB1.2.1 0x827D2720 PC1.2 0x00718AA0 PC1.1 0x00791A00 PC1.0 0x00791C80 XB1.0 ?.
void hkStiffSpringConstraintCinfo::LoadBinary(NiStream& arStream)
{
    hkConstraintCinfo::LoadBinary(arStream);
    hkStiffSpringConstraintData* pd = static_cast<hkStiffSpringConstraintData*>(pData);
    arStream.Istr().BinaryRead(&pd->m_pivotInA, 0x10, 0, 0);
    arStream.Istr().BinaryRead(&pd->m_pivotInB, 0x10, 0, 0);
    NiStreamLoadBinary(arStream, pd->m_springLength);
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x008C07C0 XB1.2.1 0x827D2810 PC1.2 0x00718B10 PC1.1 0x00791A60 PC1.0 0x00791CE0 XB1.0 ?.
void hkStiffSpringConstraintCinfo::SaveBinary(NiStream& arStream)
{
    hkConstraintCinfo::SaveBinary(arStream);
    hkStiffSpringConstraintData* pd = static_cast<hkStiffSpringConstraintData*>(pData);
    NiBinaryStreamSave(&arStream.Ostr(), &pd->m_pivotInA, 1);
    NiBinaryStreamSave(&arStream.Ostr(), &pd->m_pivotInB, 1);
    NiStreamSaveBinary(arStream, pd->m_springLength);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008C04E0 XB1.2.1 0x827D25D0 PC1.2 0x00718830 PC1.1 0x007917C0 PC1.0 0x00791A50 XB1.0 ?.
UInt32 hkStiffSpringConstraintCinfo::CreateData()
{
    if (!pData)
        pData = new hkStiffSpringConstraintData;
    return 0x30;
}

// Name src: EXE. Args src: OR PDB.
// FUNCTION PC1.2.1 F0x008C2F30 XB1.2.1 ? PC1.2 F0x00719A50 PC1.1 F0x00794190 PC1.0 F0x00813230 XB1.0 ?.
void hkStiffSpringConstraintCinfo::GetViewerStrings(NiViewerStringsArray* apStrings)
{
    hkConstraintCinfo::GetViewerStrings(apStrings);
}

// FUNCTION PC1.2.1 0x008C0550 XB1.2.1 ? PC1.2 0x007188A0 PC1.1 0x00791820 PC1.0 0x00791AB0 XB1.0 ?.
bhkStiffSpringConstraint::~bhkStiffSpringConstraint()
{
    bhkSerializable::Kill();
    --iCount;
}

// Name src: Gamebryo 1.2.2.6. Args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x008C0650 XB1.2.1 0x827D2688 PC1.2 0x007189A0 PC1.1 0x00791900 PC1.0 0x00791B90 XB1.0 ?.
NiObject* bhkStiffSpringConstraint::CreateClone(NiCloningProcess& arCloneData)
{
    CloneCrit.Lock();
    bhkStiffSpringConstraint* pobj = new bhkStiffSpringConstraint;
    bhkConstraint::CopyMembers(pobj, arCloneData);
    CloneCrit.Unlock();
    return pobj;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x008C0860 XB1.2.1 0x827D28A8 PC1.2 0x00718BB0 PC1.1 0x00791B40 PC1.0 0x00791D80 XB1.0 ?.
hkSerializableCinfo* bhkStiffSpringConstraint::CreateCinfo(bool& arCreated)
{
    if (!pInfo)
    {
        hkStiffSpringConstraintCinfo* pNew = new hkStiffSpringConstraintCinfo;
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
// FUNCTION PC1.2.1 F0x008C1270 XB1.2.1 ? PC1.2 F0x0071ADF0 PC1.1 0x00791B00 PC1.0 F0x0075A9D0 XB1.0 ?.
void bhkStiffSpringConstraint::KillCinfo(bool abCreated)
{
    if (abCreated)
    {
        hkConstraintCinfo* pkInfo = static_cast<hkConstraintCinfo*>(pInfo);
        if (pkInfo)
            delete pkInfo;
        pInfo = 0;
    }
}
