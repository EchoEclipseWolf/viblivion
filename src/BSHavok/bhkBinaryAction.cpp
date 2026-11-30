// File src: OR PDB (W:/Altar/Oblivion/Sources/BSHavok/bhkBinaryAction.cpp).
#include "BSHavok/bhkBinaryAction.h"
#include "BSHavok/bhkRigidBody.h"
#include "BSHavok/bhkWorld.h"
#include "BSHavok/bhkConvert.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCloningProcess.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint3.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStream.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTransform.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiViewerStrings.h"
#include <hkbase/memory/hkMemory.h>
#include <hkcollide/agent/hkCollidable.h>
#include <hkdynamics/action/hkBinaryAction.h>
#include <hkdynamics/common/hkProperty.h>
#include <hkdynamics/entity/hkRigidBody.h>
#include <hkdynamics/world/hkWorldObject.h>
#include <hkutilities/actions/angulardashpot/hkAngularDashpotAction.h>
#include <hkutilities/actions/dashpot/hkDashpotAction.h>
#include <hkutilities/actions/spring/hkSpringAction.h>
#include <intrin.h>
#include "SDK/BSMemory/MemoryHeap.h"
#include <xmmintrin.h>

// FUNCTION PC1.2.1 0x0089FF80 XB1.2.1 0x827CEBB0 PC1.2 0x006F83D0 PC1.1 0x00732220 PC1.0 0x00732410 XB1.0 ?.

// INIT PC1.2.1 0x00A12260 XB1.2.1 ? PC1.2 0x00A003E0 PC1.1 0x009DD390 PC1.0 0x009CBD40 XB1.0 ?.
// GLOBAL PC1.2.1 0x00BA7D44 XB1.2.1 0x82AEC884 PC1.2 0x00B9C744 PC1.1 0x00B62F3C PC1.0 0x00B492BC XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(bhkBinaryAction, bhkAction);

// GLOBAL PC1.2.1 0x00BA7D40 XB1.2.1 ? PC1.2 0x00B9C740 PC1.1 0x00B62F38 PC1.0 0x00B492B8 XB1.0 ?. Name src: OR PDB
UInt32 bhkBinaryAction::iCount;

// FUNCTION PC1.2.1 0x0089FC90 XB1.2.1 ? PC1.2 0x006F80E0 PC1.1 0x00731F40 PC1.0 0x00732130 XB1.0 ?.
bhkBinaryAction::~bhkBinaryAction()
{
    bhkSerializable::Kill();
    --iCount;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0089FD10 XB1.2.1 0x82833098 PC1.2 0x006F8160 PC1.1 0x00731FB0 PC1.0 0x007321A0 XB1.0 ?.
void bhkBinaryAction::GetCinfo(hkBinaryActionCinfo& arInfo)
{
    bhkAction::GetCinfo(arInfo);
    arInfo.m_bodyA = GethkRigidBodyA();
    arInfo.m_bodyB = GethkRigidBodyB();
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0089FFA0 XB1.2.1 0x82833118 PC1.2 0x006F83F0 PC1.1 0x00732240 PC1.0 0x00732430 XB1.0 ?.
void bhkBinaryAction::CopyMembers(bhkSerializable* pDest, NiCloningProcess& arCloneData)
{
    hkBinaryActionCinfo* pi = QCinfoPtr();
    bhkSerializable* pba = pi->m_bodyA ? (bhkSerializable*)pi->m_bodyA->getUserData() : 0;
    bhkSerializable* pbb = pi->m_bodyB ? (bhkSerializable*)pi->m_bodyB->getUserData() : 0;
    pi->m_bodyA = 0;
    pi->m_bodyB = 0;
    if (pba)
    {
        NiObject* pc;
        if (arCloneData.m_pkCloneMap->GetAt(pba, pc))
            pi->m_bodyA = pc ? static_cast<hkRigidBody*>(static_cast<bhkSerializable*>(pc)->GethkObject()) : 0;
        if (pbb)
        {
            NiObject* pCloneB = arCloneData.m_pkCloneMap->GetAt(pbb, pc) ? pc : pbb->CreateClone(arCloneData);
            pi->m_bodyB = pCloneB ? static_cast<hkRigidBody*>(static_cast<bhkSerializable*>(pCloneB)->GethkObject()) : 0;
        }
    }
    bhkSerializable::CopyMembers(pDest, arCloneData);
}

// Name src: Gamebryo 1.2.2.6. Args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0089FD60 XB1.2.1 0x82833238 PC1.2 0x006F81B0 PC1.1 0x00732000 PC1.0 0x007321F0 XB1.0 ?.
void bhkBinaryAction::LoadBinary(NiStream& arStream)
{
    arStream.ReadLinkID();
    arStream.ReadLinkID();
    bhkSerializable::LoadBinary(arStream);
    hkBinaryActionCinfo* pi = QCinfoPtr();
    if (pi)
    {
        pi->m_bodyA = 0;
        pi->m_bodyB = 0;
    }
}

// Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
// FUNCTION PC1.2.1 0x0089FDA0 XB1.2.1 0x828332B8 PC1.2 0x006F81F0 PC1.1 0x00732040 PC1.0 0x00732230 XB1.0 ?.
void bhkBinaryAction::LinkObject(NiStream& arStream)
{
    bhkSerializable* pba = (bhkSerializable*)arStream.GetObjectFromLinkID();
    bhkSerializable* pbb = (bhkSerializable*)arStream.GetObjectFromLinkID();
    hkBinaryActionCinfo* pi = QCinfoPtr();
    if (pi && pba)
    {
        pi->m_bodyA = static_cast<hkRigidBody*>(pba->GethkObject());
        pi->m_bodyB = pbb ? static_cast<hkRigidBody*>(pbb->GethkObject()) : 0;
    }
    bhkSerializable::LinkObject(arStream);
}

// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
static inline bhkWorld* GetOwnerbhkWorld(bhkSerializable* apObject)
{
    char* pHkWorld = (char*)apObject->GethkWorld();
    return pHkWorld ? ((ahkWorld*)pHkWorld)->GetbhkWorld() : 0;
}

// Name src: Gamebryo 1.2.2.6. Args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x008A0060 XB1.2.1 0x82833530 PC1.2 0x006F84B0 PC1.1 0x00732300 PC1.0 0x007324F0 XB1.0 ?.
bool bhkBinaryAction::RegisterStreamables(NiStream& arStream)
{
    bhkSerializable* pbody = (bhkSerializable*)GetRigidBodyB();
    if (pbody)
        pbody->RegisterStreamables(arStream);
    return bhkSerializable::RegisterStreamables(arStream);
}

// Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
// FUNCTION PC1.2.1 0x008A00A0 XB1.2.1 0x828335C0 PC1.2 0x006F84F0 PC1.1 0x00732340 PC1.0 0x00732530 XB1.0 ?.
void bhkBinaryAction::SaveBinary(NiStream& arStream)
{
    bhkRigidBody* pbody = GetRigidBodyA();
    arStream.SaveLinkID((NiObject*)pbody);
    pbody = GetRigidBodyB();
    arStream.SaveLinkID((NiObject*)pbody);
    bhkSerializable::SaveBinary(arStream);
}

// Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
// FUNCTION PC1.2.1 0x0089FE10 XB1.2.1 0x82833340 PC1.2 0x006F8260 PC1.1 0x007320B0 PC1.0 0x007322A0 XB1.0 ?.
bool bhkBinaryAction::IsEqual(NiObject* apObject)
{
    bool bres = bhkAction::IsEqual(apObject);
    if (bres)
    {
        bhkBinaryAction* pOther = (bhkBinaryAction*)apObject;
        bres = GethkRigidBodyA() == pOther->GethkRigidBodyA();
        if (bres)
            bres = GethkRigidBodyB() == pOther->GethkRigidBodyB();
    }
    return bres;
}

// Name src: EXE. Args src: OR PDB.
// FUNCTION PC1.2.1 0x008A0180 XB1.2.1 0x82833748 PC1.2 0x006F85D0 PC1.1 0x00732410 PC1.0 0x00732600 XB1.0 ?.
void bhkBinaryAction::GetViewerStrings(NiViewerStringsArray* apStrings)
{
    bhkAction::GetViewerStrings(apStrings);
    apStrings->Add(NiGetViewerString(ms_RTTI.GetName()));
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline hkRigidBody* bhkBinaryAction::GethkRigidBodyA()
{
    hkBinaryAction* pa = **this;
    return pa ? (hkRigidBody*)pa->getEntityA() : 0;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline hkRigidBody* bhkBinaryAction::GethkRigidBodyB()
{
    hkBinaryAction* pa = **this;
    return pa ? (hkRigidBody*)pa->getEntityB() : 0;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline bhkRigidBody* bhkBinaryAction::GetRigidBodyA()
{
    hkRigidBody* pBody = GethkRigidBodyA();
    return pBody ? (bhkRigidBody*)pBody->getUserData() : 0;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline bhkRigidBody* bhkBinaryAction::GetRigidBodyB()
{
    hkRigidBody* pBody = GethkRigidBodyB();
    return pBody ? (bhkRigidBody*)pBody->getUserData() : 0;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0089FE90 XB1.2.1 ? PC1.2 0x006F82E0 PC1.1 0x00732130 PC1.0 0x00732320 XB1.0 ?.
bhkRigidBody* bhkBinaryAction::GetRigidBody(char acBody)
{
    hkRigidBody* phkbody = (acBody == 'A' || acBody == 'a') ? GethkRigidBodyA() : GethkRigidBodyB();
    return (bhkRigidBody*)(phkbody ? phkbody->getUserData() : 0);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0089FED0 XB1.2.1 0x82833430 PC1.2 0x006F8320 PC1.1 0x00732170 PC1.0 0x00732360 XB1.0 ?.
void bhkBinaryAction::SetRigidBodyA(bhkRigidBody* apBody)
{
    hkBinaryAction* pa = **this;
    if (pa)
        pa->setEntityA((hkEntity*)apBody->GethkObject());
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0089FEF0 XB1.2.1 0x82833450 PC1.2 0x006F8340 PC1.1 0x00732190 PC1.0 0x00732380 XB1.0 ?.
void bhkBinaryAction::SetRigidBodyB(bhkRigidBody* apBody)
{
    hkBinaryAction* pa = **this;
    if (pa)
        pa->setEntityB((hkEntity*)apBody->GethkObject());
}

// Name src: inferred.
// FUNCTION PC1.2.1 0x008A01D0 XB1.2.1 ? PC1.2 0x006F8620 PC1.1 0x00732460 PC1.0 0x0075A2E0 XB1.0 ?.
void DeleteHavokConstraintData(void* apObject)
{
    hkMemory::getInstance().deallocateChunk(apObject, static_cast<hkReferencedObject*>(apObject)->m_memSizeAndFlags, (HK_MEMORY_CLASS)0x29);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x008A0110 XB1.2.1 0x82833690 PC1.2 0x006F8560 PC1.1 0x007323A0 PC1.0 0x00732590 XB1.0 ?.
bool bhkBinaryAction::Add(bhkWorld* apWorld)
{
    bool bResult = false;
    hkBinaryAction* pAction = this ? (hkBinaryAction*)phkObject : 0;
    if (pAction)
    {
        if (apWorld)
        {
            bhkSerializable* prb = (bhkSerializable*)GetRigidBodyB();
            if (prb)
            {
                if (prb->Add(apWorld))
                    bResult = bhkAction::Add(apWorld);
            }
            else
                bResult = bhkAction::Add(apWorld);
        }
        else
            Remove();
    }
    return bResult;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0089FF10 XB1.2.1 0x82833470 PC1.2 0x006F8360 PC1.1 0x007321B0 PC1.0 0x007323A0 XB1.0 ?.
bool bhkBinaryAction::Remove()
{
    bool bres = false;
    bhkWorld* pbw = GetOwnerbhkWorld(this);
    if (pbw)
    {
        bres = bhkAction::Remove();
        hkEntity* pEntityB = phkObject ? static_cast<hkBinaryAction*>(phkObject)->m_entityB : 0;
        hkWorld* pOtherWorld = (hkWorld*)pbw->GethkWorld();
        hkEntity* pOther = pOtherWorld ? (hkEntity*)pOtherWorld->getFixedRigidBody() : 0;
        if (pEntityB == pOther && phkObject)
            ((hkBinaryAction*)phkObject)->setEntityB(0);
    }
    return bres;
}

