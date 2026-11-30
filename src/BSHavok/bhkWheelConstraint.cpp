// File src: OR PDB (W:/Altar/Oblivion/Sources/BSHavok/bhkWheelConstraint.cpp).
#include "BSHavok/bhkWheelConstraint.h"
#include "BSShared/BSCloningProcess.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCloningProcess.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStream.h"

// INIT PC1.2.1 0x00A12800 XB1.2.1 ? PC1.2 0x00A00980 PC1.1 0x009E4480 PC1.0 0x009D2E50 XB1.0 ?.
// GLOBAL PC1.2.1 0x00BA80A4 XB1.2.1 ? PC1.2 0x00B9CAA4 PC1.1 0x00B656D0 PC1.0 0x00B4BA58 XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(bhkWheelConstraint, bhkConstraint);

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x008BFE90 XB1.2.1 0x827D1D68 PC1.2 0x007181E0 PC1.1 0x007911D0 PC1.0 0x00791460 XB1.0 ?.
NiObject* bhkWheelConstraint::CreateObject()
{
    return new bhkWheelConstraint;
}

// FUNCTION PC1.2.1 0x008C0000 XB1.2.1 ? PC1.2 0x00718350 PC1.1 0x00791320 PC1.0 0x007915B0 XB1.0 ?.

// GLOBAL PC1.2.1 0x00BA80A0 XB1.2.1 ? PC1.2 0x00B9CAA0 PC1.1 0x00B656CC PC1.0 0x00B4BA54 XB1.0 ?. Name src: OR PDB
UInt32 bhkWheelConstraint::iCount;

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x008C0020 XB1.2.1 0x827D1E48 PC1.2 0x00718370 PC1.1 0x00791340 PC1.0 0x007915D0 XB1.0 ?.
void hkWheelConstraintCinfo::CloneData(hkConstraintData* apData, NiCloningProcess& arCloneData)
{
    hkWheelConstraintData* pd = static_cast<hkWheelConstraintData*>(pData);
    hkWheelConstraintData* pnd = static_cast<hkWheelConstraintData*>(apData);
    if (!pnd)
        pnd = new hkWheelConstraintData;
    pnd->m_basisA.m_pivot = pd->m_basisA.m_pivot;
    pnd->m_basisA.m_axle = pd->m_basisA.m_axle;
    pnd->m_basisB.m_pivot = pd->m_basisB.m_pivot;
    pnd->m_basisB.m_steeringAxis = pd->m_basisB.m_steeringAxis;
    pnd->m_basisB.m_perpToSteeringAxis = pd->m_basisB.m_perpToSteeringAxis;
    pnd->m_basisB.m_suspensionAxis = pd->m_basisB.m_suspensionAxis;
    pnd->m_basisB.m_perpToSuspensionAxis = pd->m_basisB.m_perpToSuspensionAxis;
    pnd->m_basisB.m_referenceAxle = pd->m_basisB.m_referenceAxle;
    pnd->m_suspensionMinLimit = pd->m_suspensionMinLimit;
    pnd->m_suspensionMaxLimit = pd->m_suspensionMaxLimit;
    pnd->m_suspensionStrength = pd->m_suspensionStrength;
    pnd->m_suspensionDamping = pd->m_suspensionDamping;
    float fscale = static_cast<BSCloningProcess&>(arCloneData).Scale.x;
    if (fscale != 1.0f)
    {
        pnd->m_basisA.m_pivot.mul4(fscale);
        pnd->m_basisB.m_pivot.mul4(fscale);
    }
    hkConstraintCinfo::CloneData(pnd, arCloneData);
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x008C0170 XB1.2.1 0x827D1F98 PC1.2 0x007184C0 PC1.1 0x00791480 PC1.0 0x00791710 XB1.0 ?.
void hkWheelConstraintCinfo::LoadBinary(NiStream& arStream)
{
    hkConstraintCinfo::LoadBinary(arStream);
    hkWheelConstraintData* pd = static_cast<hkWheelConstraintData*>(pData);
    arStream.Istr().BinaryRead(&pd->m_basisA, 0x20, 0, 0);
    arStream.Istr().BinaryRead(&pd->m_basisB, 0x60, 0, 0);
    NiStreamLoadBinary(arStream, pd->m_suspensionMinLimit);
    NiStreamLoadBinary(arStream, pd->m_suspensionMaxLimit);
    NiStreamLoadBinary(arStream, pd->m_suspensionStrength);
    NiStreamLoadBinary(arStream, pd->m_suspensionDamping);
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x008C0240 XB1.2.1 0x827D2240 PC1.2 0x00718590 PC1.1 0x00791540 PC1.0 0x007917D0 XB1.0 ?.
void hkWheelConstraintCinfo::SaveBinary(NiStream& arStream)
{
    hkConstraintCinfo::SaveBinary(arStream);
    hkWheelConstraintData* pd = static_cast<hkWheelConstraintData*>(pData);
    NiBinaryStreamSave(&arStream.Ostr(), &pd->m_basisA, 1);
    NiBinaryStreamSave(&arStream.Ostr(), &pd->m_basisB, 1);
    NiStreamSaveBinary(arStream, pd->m_suspensionMinLimit);
    NiStreamSaveBinary(arStream, pd->m_suspensionMaxLimit);
    NiStreamSaveBinary(arStream, pd->m_suspensionStrength);
    NiStreamSaveBinary(arStream, pd->m_suspensionDamping);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008BFDB0 XB1.2.1 ? PC1.2 0x00718100 PC1.1 0x00791100 PC1.0 0x00791390 XB1.0 ?.
UInt32 hkWheelConstraintCinfo::CreateData()
{
    if (!pData)
        pData = new hkWheelConstraintData;
    return 0xA0;
}

// Name src: EXE. Args src: OR PDB.
// FUNCTION PC1.2.1 F0x008C2F30 XB1.2.1 ? PC1.2 F0x00719A50 PC1.1 F0x00794190 PC1.0 F0x00813230 XB1.0 ?.
void hkWheelConstraintCinfo::GetViewerStrings(NiViewerStringsArray* apStrings)
{
    hkConstraintCinfo::GetViewerStrings(apStrings);
}

// FUNCTION PC1.2.1 0x008BFE20 XB1.2.1 0x827D1C80 PC1.2 0x00718170 PC1.1 0x00791170 PC1.0 0x00791400 XB1.0 ?.
bhkWheelConstraint::~bhkWheelConstraint()
{
    bhkSerializable::Kill();
    --iCount;
}

// Name src: Gamebryo 1.2.2.6. Args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x008BFF20 XB1.2.1 0x827D1DB0 PC1.2 0x00718270 PC1.1 0x00791250 PC1.0 0x007914E0 XB1.0 ?.
NiObject* bhkWheelConstraint::CreateClone(NiCloningProcess& arCloneData)
{
    CloneCrit.Lock();
    bhkWheelConstraint* pobj = new bhkWheelConstraint;
    bhkConstraint::CopyMembers(pobj, arCloneData);
    CloneCrit.Unlock();
    return pobj;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x008C0350 XB1.2.1 0x827D2348 PC1.2 0x007186A0 PC1.1 0x00791640 PC1.0 0x007918D0 XB1.0 ?.
hkSerializableCinfo* bhkWheelConstraint::CreateCinfo(bool& arCreated)
{
    if (!pInfo)
    {
        hkWheelConstraintCinfo* pNew = new hkWheelConstraintCinfo;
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
void bhkWheelConstraint::KillCinfo(bool abCreated)
{
    if (abCreated)
    {
        hkConstraintCinfo* pkInfo = static_cast<hkConstraintCinfo*>(pInfo);
        if (pkInfo)
            delete pkInfo;
        pInfo = 0;
    }
}
