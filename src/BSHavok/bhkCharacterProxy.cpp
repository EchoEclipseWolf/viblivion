// File src: OR PDB (W:/Altar/Oblivion/Sources/BSHavok/bhkCharacterProxy.cpp).
#include "BSHavok/bhkCharacterController.h"
#include "BSHavok/bhkCharacterProxy.h"
#include "BSHavok/bhkShapePhantom.h"
#include "BSHavok/bhkWorldObject.h"
#include "BSHavok/bhkConvert.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint3.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStream.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTransform.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiViewerStrings.h"
#include <hkbase/memory/hkMemory.h>
#include <hkcollide/agent/hkCollidable.h>
#include <hkdynamics/common/hkProperty.h>
#include <hkdynamics/entity/hkRigidBody.h>
#include <hkdynamics/Phantom/hkPhantom.h>
#include <hkdynamics/phantom/hkShapePhantom.h>
#include <hkdynamics/world/hkWorldObject.h>
#include <intrin.h>
#include <new>
#include "SDK/BSMemory/MemoryHeap.h"
#include "Types.h"
#include <xmmintrin.h>

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void bhkCharacterProxy::UnMarkRead()
{
    GethkWorld()->unmarkForRead();
}

// FUNCTION PC1.2.1 0x00890390 XB1.2.1 0x82798DB8 PC1.2 0x006E8790 PC1.1 0x00719100 PC1.0 0x0071A3A0 XB1.0 ?.

// INIT PC1.2.1 0x00A126A0 XB1.2.1 ? PC1.2 0x00A00820 PC1.1 0x009DF0A0 PC1.0 0x009CDA70 XB1.0 ?.
// GLOBAL PC1.2.1 0x00BA8024 XB1.2.1 0x82AEC504 PC1.2 0x00B9CA24 PC1.1 0x00B63A60 PC1.0 0x00B49DE8 XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(bhkCharacterProxy, bhkSerializable);

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008902A0 XB1.2.1 0x82798D20 PC1.2 0x006E86A0 PC1.1 0x00719040 PC1.0 0x0071A2E0 XB1.0 ?.
UInt32 bhkCharacterProxy::QCinfoSize()
{
    return 0x70;
}

// GLOBAL PC1.2.1 0x00BA8020 XB1.2.1 ? PC1.2 0x00B9CA20 PC1.1 0x00B63A5C PC1.0 0x00B49DE4 XB1.0 ?. Name src: OR PDB
UInt32 bhkCharacterProxy::iCount;

// FUNCTION PC1.2.1 0x00890240 XB1.2.1 0x82798CC0 PC1.2 0x006E8640 PC1.1 0x00718FE0 PC1.0 0x0071A280 XB1.0 ?.
bhkCharacterProxy::bhkCharacterProxy()
    : m_ignoredCollisionStartCollector(0)
{
    ++iCount;
}

// FUNCTION PC1.2.1 0x008B9DD0 XB1.2.1 0x827C9DF0 PC1.2 0x00712160 PC1.1 0x0076F170 PC1.0 0x0076F4C0 XB1.0 ?.
bhkCharacterProxy::~bhkCharacterProxy()
{
    if (phkObject)
        static_cast<ahkCharacterProxy*>(phkObject)->getShapePhantom();
    bhkSerializable::Kill();
    --iCount;
}

// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline hkWorldObject* GetProxyBody(bhkCharacterProxy* apProxy)
{
    ahkCharacterProxy* pProxy = apProxy ? static_cast<ahkCharacterProxy*>(apProxy->phkObject) : 0;
    return pProxy ? (hkWorldObject*)pProxy->getShapePhantom() : 0;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x008B9A00 XB1.2.1 ? PC1.2 0x00711D80 PC1.1 0x0076ED80 PC1.0 0x0076F0C0 XB1.0 ?.
void bhkCharacterProxy::GetCinfo(bhkCharacterProxyCinfo& arInfo)
{
    hkCharacterProxy* pcp = **this;

    if (pcp)
        static_cast<ahkCharacterProxy*>(pcp)->getCinfo(arInfo);
}

// Name src: Gamebryo 1.2.2.6. Args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x008B9A20 XB1.2.1 0x827C9790 PC1.2 0x00711DA0 PC1.1 0x0076EDA0 PC1.0 0x0076F0E0 XB1.0 ?.
NiObject* bhkCharacterProxy::CreateClone(NiCloningProcess& arCloneData)
{
    CloneCrit.Lock();
    bhkCharacterProxy* pobj = new bhkCharacterProxy;
    CopyMembers(pobj, arCloneData);
    CloneCrit.Unlock();
    return pobj;
}

// Name src: Gamebryo 1.2.2.6. Args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x008B9AE0 XB1.2.1 0x827C98E8 PC1.2 0x00711E60 PC1.1 0x0076EE50 PC1.0 0x0076F190 XB1.0 ?.
void bhkCharacterProxy::LoadBinary(NiStream& arStream)
{
    arStream.ReadLinkID();
    bhkSerializable::LoadBinary(arStream);
    bhkCharacterProxyCinfo* pi = QCinfoPtr();
    if (pi)
        pi->m_shapePhantom = 0;
}

// Name src: Gamebryo 1.2.2.6. Args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x008B9B20 XB1.2.1 0x827C9958 PC1.2 0x00711EA0 PC1.1 0x0076EE90 PC1.0 0x0076F1D0 XB1.0 ?.
void bhkCharacterProxy::LinkObject(NiStream& arStream)
{
    NiObject* pshape = arStream.GetObjectFromLinkID();
    bhkCharacterProxyCinfo* pi = QCinfoPtr();
    if (pi && pshape)
        pi->m_shapePhantom = (hkShapePhantom*)((bhkRefObject*)pshape)->GethkObject();
    bhkSerializable::LinkObject(arStream);
}

// Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
// FUNCTION PC1.2.1 0x008B9B60 XB1.2.1 0x827C99C0 PC1.2 0x00711EE0 PC1.1 0x0076EED0 PC1.0 0x0076F210 XB1.0 ?.
bool bhkCharacterProxy::RegisterStreamables(NiStream& arStream)
{
    hkWorldObject* pBody = GetProxyBody(this);
    bhkSerializable* pWrapper = pBody ? (bhkSerializable*)pBody->getUserData() : 0;
    if (pWrapper)
        pWrapper->RegisterStreamables(arStream);
    return bhkSerializable::RegisterStreamables(arStream);
}

// Name src: Gamebryo 1.2.2.6. Args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x008B9BA0 XB1.2.1 0x827C9A48 PC1.2 0x00711F20 PC1.1 0x0076EF10 PC1.0 0x0076F250 XB1.0 ?.
void bhkCharacterProxy::SaveBinary(NiStream& arStream)
{
    hkWorldObject* pp = GetProxyBody(this);
    arStream.SaveLinkID(pp ? (NiObject*)pp->getUserData() : 0);
    bhkSerializable::SaveBinary(arStream);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008B9C80 XB1.2.1 0x827C9C40 PC1.2 0x00712010 PC1.1 0x0076F000 PC1.0 0x0076F340 XB1.0 ?.
hkWorld* bhkCharacterProxy::GethkWorld()
{
    hkWorld* pWorld = 0;
    ahkCharacterProxy* pProxy = this ? static_cast<ahkCharacterProxy*>(phkObject) : 0;
    if (pProxy)
    {
        hkWorldObject* pBody = (hkWorldObject*)pProxy->getShapePhantom();
        if (pBody)
            pWorld = pBody->getWorld();
    }
    return pWorld;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x008B9F00 XB1.2.1 0x827C9CA8 PC1.2 0x00712290 PC1.1 0x0076F290 PC1.0 0x0076F5E0 XB1.0 ?.
hkSerializableCinfo* bhkCharacterProxy::CreateCinfo(bool& arCreated)
{
    if (!pInfo)
    {
        // The result is the allocation, not the constructor return.
        void* pMem = operator new(sizeof(bhkCharacterProxyCinfo));
        bhkCharacterProxyCinfo* pkInfo = pMem ? (::new (pMem) bhkCharacterProxyCinfo, (bhkCharacterProxyCinfo*)pMem) : 0;
        pInfo = (hkSerializableCinfo*)pkInfo;
        if (phkObject)
            static_cast<ahkCharacterProxy*>(phkObject)->getCinfo(*pkInfo);
        arCreated = true;
        return (hkSerializableCinfo*)pInfo;
    }
    arCreated = false;
    return (hkSerializableCinfo*)pInfo;
}

// Name src: EXE. Args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x008B9F80 XB1.2.1 0x827C9E60 PC1.2 0x00712310 PC1.1 0x0076F310 PC1.0 0x0076F660 XB1.0 ?.
void bhkCharacterProxy::GetViewerStrings(NiViewerStringsArray* apStrings)
{
    bhkSerializable::GetViewerStrings(apStrings);
    apStrings->Add(NiGetViewerString(ms_RTTI.GetName()));
    NiPoint3 pnt;
    GetPosition(pnt);
    apStrings->Add(pnt.GetViewerString("Pos"));
    hkCharacterProxy* pp = **this;
    if (pp)
        HK2NI(&pnt, &pp->getLinearVelocity());
    apStrings->Add(pnt.GetViewerString("Vel"));
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008B9F60 XB1.2.1 0x827C9D38 PC1.2 0x007122F0 PC1.1 0x0076F2F0 PC1.0 0x0076F640 XB1.0 ?.
void bhkCharacterProxy::CleanUp()
{
    static_cast<ahkCharacterProxy*>(phkObject)->RemoveEntityListeners();
    m_ignoredCollisionStartCollector.reset();
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void bhkCharacterProxy::GetPosition(NiPoint3& arPos)
{
    HK2NI(&arPos, &GethkPosition());
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void bhkCharacterProxy::AddbhkRefs()
{
    hkShapePhantom* pp = GethkShapePhantom();
    bhkShapePhantom* pshape = (bhkShapePhantom*)(pp ? pp->getUserData() : 0);
    if (pshape)
        pshape->IncRefCount();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void bhkCharacterProxy::RembhkRefs()
{
    hkShapePhantom* pp = GethkShapePhantom();
    bhkShapePhantom* pshape = (bhkShapePhantom*)(pp ? pp->getUserData() : 0);
    if (pshape)
        pshape->DecRefCount();
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x008B9BE0 XB1.2.1 0x827C9BC8 PC1.2 0x00711F70 PC1.1 0x0076EF60 PC1.0 0x0076F2A0 XB1.0 ?.
void bhkCharacterProxy::Link(bool abAttach)
{
    ahkCharacterProxy* pwo = this ? static_cast<ahkCharacterProxy*>(phkObject) : 0;
    if (abAttach)
        AddbhkRefs();
    else
        RembhkRefs();
    if (pwo)
        pwo->setUserData(abAttach ? this : 0);
    bhkSerializable::Link(abAttach);
}

// Type location src: inferred.
struct bhkProxyVelocitySlots
{
    virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3();
    virtual void Slot4(); virtual void Slot5(); virtual void Slot6(); virtual void Slot7();
    virtual void Slot8(); virtual void Slot9(); virtual void Slot10(); virtual void Slot11();
    virtual void Slot12(); virtual void Slot13(); virtual void SetVelocity(const void* apVelocity);
};

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x005639A0 XB1.2.1 ? PC1.2 0x00563930 PC1.1 - PC1.0 - XB1.0 ?.
void bhkCharacterProxy::SetLinearVelocity(const hkVector4& arVel)
{
    if (!this)
        return;
    bhkProxyVelocitySlots* pProxy = (bhkProxyVelocitySlots*)phkObject;
    if (pProxy)
    {
        ((bhkWorldObject*)this)->MarkWrite();
        pProxy->SetVelocity(&arVel);
        ((bhkWorldObject*)this)->MarkWrite();
    }
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x005639D0 XB1.2.1 ? PC1.2 0x00563960 PC1.1 0x00557400 PC1.0 0x00557CD0 XB1.0 ?.
void bhkCharacterProxy::GetLinearVelocity(NiPoint3& arVel)
{
    hkCharacterProxy* pp = **this;
    if (pp)
        HK2NI(&arVel, &pp->getLinearVelocity());
}

// FUNCTION PC1.2.1 0x008B9D30 XB1.2.1 0x827C9D80 PC1.2 0x007120C0 PC1.1 0x0076F0B0 PC1.0 0x0076F400 XB1.0 ?.
// FUNCTION PC1.2.1 0x008B9D10 XB1.2.1 0x827C96C0 PC1.2 0x007120A0 PC1.1 F0x007545E0 PC1.0 F0x00754580 XB1.0 ?.
// FUNCTION PC1.2.1 0x008B9D20 XB1.2.1 0x827C96C8 PC1.2 0x007120B0 PC1.1 F0x007545F0 PC1.0 F0x00754590 XB1.0 ?.

// FUNCTION PC1.2.1 0x008B9CA0 XB1.2.1 0x827C9588 PC1.2 0x00712030 PC1.1 0x0076F020 PC1.0 0x0076F370 XB1.0 ?.
ahkCharacterProxy::ahkCharacterProxy(const bhkCharacterProxyCinfo& arInfo)
    : hkCharacterProxy(arInfo)
{
    hkVector4 kUp;
    kUp.set(0.0f, 0.0f, 1.0f, 0.0f);
    m_userData = 0;
    m_up = kUp;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x008B9D60 XB1.2.1 0x827C96D0 PC1.2 0x007120F0 PC1.1 0x0076F0F0 PC1.0 0x0076F440 XB1.0 ?.
void ahkCharacterProxy::RemoveEntityListeners()
{
    for (int i = 0; i < m_bodies.getSize(); i++)
        m_bodies[i]->removeEntityListener(this);
    m_bodies.clear();
    for (int j = 0; j < m_phantoms.getSize(); j++)
        m_phantoms[j]->removePhantomListener(this);
    m_phantoms.clear();
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x008B9E50 XB1.2.1 0x827C9828 PC1.2 0x007121E0 PC1.1 0x0076F1F0 PC1.0 0x0076F540 XB1.0 ?.
void bhkCharacterProxy::Init(hkSerializableCinfo* apInfo)
{
    ahkCharacterProxy* po = new ahkCharacterProxy(*(bhkCharacterProxyCinfo*)apInfo);
    SethkObject(po);
    po->removeReference();
    PostInit(apInfo);
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x008902B0 XB1.2.1 0x82798D28 PC1.2 0x006E86B0 PC1.1 0x00719050 PC1.0 0x0071A2F0 XB1.0 ?.
void bhkCharacterProxy::Integrate(hkStepInfo& arInfo)
{
    ((bhkWorldObject*)this)->MarkWrite();
    if (this)
    {
        hkCharacterProxy* pProxy = static_cast<hkCharacterProxy*>(phkObject);
        if (pProxy)
        {
            bhkCharacterPointCollector castCollector(&m_ignoredCollisionStartCollector);
            pProxy->integrateWithCollectors(arInfo, GethkWorld()->getGravity(), castCollector, m_ignoredCollisionStartCollector);
            m_ignoredCollisionStartCollector.handleCollisions();
        }
    }
    ((bhkWorldObject*)this)->MarkWrite();
}

// Name src: inferred.
// FUNCTION PC1.2.1 0x008903B0 XB1.2.1 ? PC1.2 0x006E87B0 PC1.1 0x00719120 PC1.0 0x0076F0A0 XB1.0 ?.
void DeleteHavokCharacterObject(void* apObject)
{
    hkMemory::getInstance().deallocateChunk(apObject, static_cast<hkReferencedObject*>(apObject)->m_memSizeAndFlags, (HK_MEMORY_CLASS)0x31);
}

// Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
// FUNCTION PC1.2.1 F0x006EC2E0 XB1.2.1 ? PC1.2 0x00711F60 PC1.1 0x0076EF50 PC1.0 0x0076F290 XB1.0 ?.
bool bhkCharacterProxy::IsEqual(NiObject* apObject)
{
    return bhkSerializable::IsEqual(apObject);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void bhkCharacterProxy::AddCharacterProxyListener(hkCharacterProxyListener* apListener)
{
    hkCharacterProxy* pProxy = static_cast<hkCharacterProxy*>(phkObject);
    if (pProxy)
        pProxy->addCharacterProxyListener(apListener);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void bhkCharacterProxy::RemoveCharacterProxyListener(hkCharacterProxyListener* apListener)
{
    hkCharacterProxy* pProxy = static_cast<hkCharacterProxy*>(phkObject);
    if (pProxy)
        pProxy->removeCharacterProxyListener(apListener);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
bhkShapePhantom* bhkCharacterProxy::GetShapePhantom()
{
    hkShapePhantom* pPhantom = GethkShapePhantom();
    return pPhantom ? (class bhkShapePhantom*)pPhantom->getUserData() : 0;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 F0x008B6950 XB1.2.1 ? PC1.2 F0x00707970 PC1.1 F0x00757FB0 PC1.0 F0x0079AC60 XB1.0 ?.
void bhkCharacterProxy::KillCinfo(bool abCreated)
{
    if (abCreated)
    {
        operator delete(pInfo);
        pInfo = 0;
    }
}


// 1.0/1.1 copies of inline and template functions this file compiled, kept unfolded.
// FUNCTION PC1.2.1 - XB1.2.1 ? PC1.2 - PC1.1 0x0076F0E0 PC1.0 0x0076F430 XB1.0 ?.
