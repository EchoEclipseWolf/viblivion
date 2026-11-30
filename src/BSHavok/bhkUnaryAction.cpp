// File src: OR PDB (W:/Altar/Oblivion/Sources/BSHavok/bhkUnaryAction.cpp).
#include "BSHavok/bhkUnaryAction.h"
#include "BSHavok/bhkConvert.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCloningProcess.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint3.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStream.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTransform.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiViewerStrings.h"
#include <hkbase/memory/hkMemory.h>
#include <hkcollide/agent/hkCollidable.h>
#include <hkdynamics/action/hkUnaryAction.h>
#include <hkdynamics/common/hkProperty.h>
#include <hkdynamics/entity/hkEntity.h>
#include <hkdynamics/entity/hkRigidBody.h>
#include <hkdynamics/world/hkWorldObject.h>
#include <intrin.h>
#include "SDK/BSMemory/MemoryHeap.h"
#include <stdio.h>
#include <xmmintrin.h>

// FUNCTION PC1.2.1 0x0047DE70 XB1.2.1 0x821AD550 PC1.2 0x0047DC90 PC1.1 0x00476510 PC1.0 0x00476630 XB1.0 ?.

// INIT PC1.2.1 0x00A121C0 XB1.2.1 ? PC1.2 0x00A00340 PC1.1 0x009DCE90 PC1.0 0x009CB840 XB1.0 ?.
// GLOBAL PC1.2.1 0x00BA7D10 XB1.2.1 0x82AEC0D8 PC1.2 0x00B9C710 PC1.1 0x00B62A18 PC1.0 0x00B48D98 XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(bhkUnaryAction, bhkAction);

// GLOBAL PC1.2.1 0x00BA7D0C XB1.2.1 ? PC1.2 0x00B9C70C PC1.1 0x00B62A14 PC1.0 0x00B48D94 XB1.0 ?. Name src: OR PDB
UInt32 bhkUnaryAction::iCount;

// FUNCTION PC1.2.1 0x0089DFF0 XB1.2.1 0x827A9A78 PC1.2 0x006F6410 PC1.1 0x0072B3A0 PC1.0 0x0072B650 XB1.0 ?.
bhkUnaryAction::~bhkUnaryAction()
{
    bhkSerializable::Kill();
    --iCount;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0089E060 XB1.2.1 0x827A9AC8 PC1.2 0x006F6480 PC1.1 0x0072B400 PC1.0 0x0072B6B0 XB1.0 ?.
void bhkUnaryAction::GetCinfo(hkUnaryActionCinfo& arInfo)
{
    bhkAction::GetCinfo(arInfo);
    arInfo.m_body = GethkRigidBody();
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0089E1A0 XB1.2.1 0x827A9B28 PC1.2 0x006F65C0 PC1.1 0x0072B540 PC1.0 0x0072B7F0 XB1.0 ?.
void bhkUnaryAction::CopyMembers(bhkSerializable* pDest, NiCloningProcess& arCloneData)
{
    hkUnaryActionCinfo* pinfo = QCinfoPtr();
    bhkSerializable* pBody = pinfo->m_body ? (bhkSerializable*)pinfo->m_body->getUserData() : 0;
    pinfo->m_body = 0;
    if (pBody)
    {
        NiObject* pc;
        if (arCloneData.m_pkCloneMap->GetAt(pBody, pc))
            pinfo->m_body = pc ? static_cast<hkRigidBody*>(static_cast<bhkSerializable*>(pc)->GethkObject()) : 0;
    }
    bhkSerializable::CopyMembers(pDest, arCloneData);
}

// Name src: Gamebryo 1.2.2.6. Args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0089E090 XB1.2.1 0x827A9BD0 PC1.2 0x006F64B0 PC1.1 0x0072B430 PC1.0 0x0072B6E0 XB1.0 ?.
void bhkUnaryAction::LoadBinary(NiStream& arStream)
{
    arStream.ReadLinkID();
    bhkSerializable::LoadBinary(arStream);
    hkUnaryActionCinfo* pi = QCinfoPtr();
    if (pi)
        pi->m_body = 0;
}

// Name src: inferred.
// FUNCTION PC1.2.1 0x0089E2E0 XB1.2.1 ? PC1.2 0x006F6700 PC1.1 0x0072B680 PC1.0 0x0072B930 XB1.0 ?.
void DeleteHavokAction(void* apObject)
{
    hkMemory::getInstance().deallocateChunk(apObject, static_cast<hkReferencedObject*>(apObject)->m_memSizeAndFlags, (HK_MEMORY_CLASS)0x26);
}

// Name src: Gamebryo 1.2.2.6. Args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0089E0D0 XB1.2.1 0x827A9C40 PC1.2 0x006F64F0 PC1.1 0x0072B470 PC1.0 0x0072B720 XB1.0 ?.
void bhkUnaryAction::LinkObject(NiStream& arStream)
{
    hkUnaryActionCinfo* pi = QCinfoPtr();
    bhkSerializable* pbody = (bhkSerializable*)arStream.GetObjectFromLinkID();
    if (pi && pbody)
        pi->m_body = static_cast<hkRigidBody*>(pbody->GethkObject());
    bhkSerializable::LinkObject(arStream);
}

// Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
// FUNCTION PC1.2.1 0x0089E110 XB1.2.1 0x827A9CA0 PC1.2 0x006F6530 PC1.1 0x0072B4B0 PC1.0 0x0072B760 XB1.0 ?.
void bhkUnaryAction::SaveBinary(NiStream& arStream)
{
    arStream.SaveLinkID((NiObject*)GetRigidBody());
    bhkSerializable::SaveBinary(arStream);
}

// Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
// FUNCTION PC1.2.1 0x0089E150 XB1.2.1 0x827A9D28 PC1.2 0x006F6570 PC1.1 0x0072B4F0 PC1.0 0x0072B7A0 XB1.0 ?.
bool bhkUnaryAction::IsEqual(NiObject* apObject)
{
    bool bres = bhkAction::IsEqual(apObject);
    if (bres)
    {
        bres = bres & (GethkRigidBody() == ((bhkUnaryAction*)apObject)->GethkRigidBody());
    }
    return bres;
}

// Name src: EXE. Args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0089E210 XB1.2.1 0x827A9DC0 PC1.2 0x006F6630 PC1.1 0x0072B5B0 PC1.0 0x0072B860 XB1.0 ?.
void bhkUnaryAction::GetViewerStrings(NiViewerStringsArray* apStrings)
{
    bhkAction::GetViewerStrings(apStrings);
    apStrings->Add(NiGetViewerString(ms_RTTI.GetName()));
    char pstr[32];
    sprintf(pstr, "0x%08X", (GethkRigidBody()));
    apStrings->Add(NiGetViewerString("hkRigidBody", pstr));
}


// Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
// FUNCTION PC1.2.1 F0x006EC2C0 XB1.2.1 ? PC1.2 F0x0091C400 PC1.1 F0x00770820 PC1.0 F0x007AF4B0 XB1.0 ?.
bool bhkUnaryAction::RegisterStreamables(NiStream& arStream)
{
    return bhkSerializable::RegisterStreamables(arStream);
}
