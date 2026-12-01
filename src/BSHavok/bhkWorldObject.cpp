// File src: OR PDB (W:/Altar/Oblivion/Sources/BSHavok/bhkWorldObject.cpp).
#include "Gamebryo2.0/CORELIBS/NiSystem/NiEndian.h"
#include "BSHavok/bhkCollisionFilter.h"
#include "BSHavok/bhkRigidBody.h"
#include "BSHavok/bhkShape.h"
#include "BSHavok/bhkWorld.h"
#include "BSHavok/bhkWorldObject.h"
#include "BSHavok/bhkConvert.h"
#include "BSHavok/bhkPhantom.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCloningProcess.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiColor.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMaterialProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint3.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiQuaternion.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTransform.h"
#include <hkbase/memory/hkMemory.h>
#include <hkbase/memory/hkThreadMemory.h>
#include <hkcollide/agent/hkCollidable.h>
#include <hkcollide/shape/hkShape.h>
#include <hkdynamics/common/hkProperty.h>
#include <hkdynamics/entity/hkRigidBody.h>
#include <hkdynamics/Phantom/hkShapePhantom.h>
#include <hkdynamics/world/hkWorldObject.h>
#include <intrin.h>
#include "Oblivion/AI/MobileObject.h"
#include "BSHavok/bhkConstraint.h"
#include "BSHavok/bhkSerializable.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiViewerStrings.h"
#include "SDK/BSMemory/MemoryHeap.h"
#include <xmmintrin.h>
#include "BSHavok/bhkRefObject.h"
#include <stdio.h>

// INIT PC1.2.1 0x00A12240 XB1.2.1 ? PC1.2 0x00A003C0 PC1.1 0x009DCF80 PC1.0 0x009CB930 XB1.0 ?.
// GLOBAL PC1.2.1 0x00BA7D38 XB1.2.1 0x82AEC214 PC1.2 0x00B9C738 PC1.1 0x00B62A5C PC1.0 0x00B48DDC XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(bhkWorldObject, bhkSerializable);

// FUNCTION PC1.2.1 0x00531DC0 XB1.2.1 0x82286C18 PC1.2 0x00531A00 PC1.1 0x00526760 PC1.0 0x00526C90 XB1.0 ?.

// GLOBAL PC1.2.1 0x00BA7D34 XB1.2.1 ? PC1.2 0x00B9C734 PC1.1 0x00B62A58 PC1.0 0x00B48DD8 XB1.0 ?. Name src: OR PDB
UInt32 bhkWorldObject::iCount;

// FUNCTION PC1.2.1 0x0089F2E0 XB1.2.1 0x827AB140 PC1.2 0x006F7710 PC1.1 0x0072DA60 PC1.0 0x0072DD30 XB1.0 ?.
bhkWorldObject::~bhkWorldObject()
{
    bhkSerializable::Kill();
    --iCount;
}

// Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
// FUNCTION PC1.2.1 0x0089F350 XB1.2.1 0x827AB2D0 PC1.2 0x006F7780 PC1.1 0x0072DAC0 PC1.0 0x0072DD90 XB1.0 ?.
void bhkWorldObject::LinkObject(NiStream& arStream)
{
    bhkShape* pshape = (bhkShape*)arStream.GetObjectFromLinkID();
    bool bCreated;
    hkPhantomCinfo* pi = (hkPhantomCinfo*)CreateCinfo(bCreated);
    if (pi && pshape)
        pi->m_shape = static_cast<hkShape*>(pshape->GethkObject());
    bhkSerializable::LinkObject(arStream);
}

// Debug colour of a Havok collision layer.

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0089F5D0 XB1.2.1 0x827AB200 PC1.2 0x006F7A20 PC1.1 0x0072DD40 PC1.0 0x0072E000 XB1.0 ?.
void bhkWorldObject::CopyMembers(bhkSerializable* apDest, NiCloningProcess& arCloneData)
{
    bool bcreated;
    hkWorldObjectCinfo* pi = (hkWorldObjectCinfo*)CreateCinfo(bcreated);
    if (pi)
    {
        hkShape* pRawShape = (hkShape*)pi->m_shape;
        pi->m_properties.m_size = 0;
        bhkShape* ps = (bhkShape*)(pRawShape ? pRawShape->getUserData() : 0);
        if (ps && !ps->CanShare(arCloneData))
        {
            bhkShape* pnewS = (bhkShape*)ps->CreateClone(arCloneData);
            pi->m_shape = pnewS ? static_cast<hkShape*>(pnewS->GethkObject()) : 0;
        }
        pi->m_collisionFilterInfo &= 0xFFFF;
    }
    bhkSerializable::CopyMembers(apDest, arCloneData);
}

// Name src: Gamebryo 1.2.2.6. Args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0089F9A0 XB1.2.1 0x827ABB00 PC1.2 0x006F7DF0 PC1.1 0x0072E120 PC1.0 0x0072E3E0 XB1.0 ?.
void bhkWorldObject::SaveBinary(NiStream& arStream)
{
    bool bcreated;
    hkWorldObjectCinfo* pi = (hkWorldObjectCinfo*)CreateCinfo(bcreated);
    pi->m_properties.clearAndDeallocate();
    hkShape* ps = pi ? (hkShape*)pi->m_shape : 0;
    arStream.SaveLinkID((bhkShape*)(ps ? ps->getUserData() : 0));
    bhkSerializable::SaveBinary(arStream);
    KillCinfo(bcreated);
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void bhkWorldObject::AddbhkShapeRef()
{
    bhkShape* pshape = GetShape();
    if (pshape)
        pshape->IncRefCount();
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void bhkWorldObject::RembhkShapeRef()
{
    bhkShape* pshape = GetShape();
    if (pshape)
        pshape->DecRefCount();
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0089F3D0 XB1.2.1 0x827AB4C0 PC1.2 0x006F7800 PC1.1 0x0072DB40 PC1.0 0x0072DE10 XB1.0 ?.
void bhkWorldObject::Link(bool abAttach)
{
    bhkWorldObject* plink;
    if (abAttach)
    {
        AddbhkShapeRef();
        plink = this;
    }
    else
    {
        Remove();
        RembhkShapeRef();
        plink = 0;
    }
    hkWorldObject* pwo = this ? (hkWorldObject*)phkObject : 0;
    if (pwo)
        pwo->setUserData(plink);
    bhkRefObject::Link(abAttach);
}

// Replaces the node stored as a Havok property.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0089F650 XB1.2.1 0x827AB6D0 PC1.2 0x006F7AA0 PC1.1 0x0072DDC0 PC1.0 0x0072E080 XB1.0 ?.
void bhkWorldObject::SetAVObject(NiAVObject* apObject, UInt32 aiKey)
{
    if (!aiKey)
        aiKey = (UInt32)(uintptr_t)&NiAVObject::ms_RTTI;
    if (HasProperty(aiKey))
        RemoveProperty(aiKey);
    if (apObject)
    {
        hkPropertyValue kValue((void*)apObject);
        AddProperty(aiKey, kValue);
    }
}

// Node stored as a Havok property; the key defaults to NiAVObject::ms_RTTI.
// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0089F6B0 XB1.2.1 0x827AB760 PC1.2 0x006F7B00 PC1.1 0x0072DE20 PC1.0 0x0072E0E0 XB1.0 ?.
NiAVObject* bhkWorldObject::GetAVObject(UInt32 aiKey)
{
    NiAVObject* pav = 0;
    if (!aiKey)
        aiKey = (UInt32)(uintptr_t)&NiAVObject::ms_RTTI;
    if (HasProperty(aiKey))
        pav = (NiAVObject*)NiObject::DynamicCast(&NiAVObject::ms_RTTI, this && phkObject ? (NiObject*)Gethk()->getProperty(aiKey).getPtr() : 0);
    return pav;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0089F470 XB1.2.1 0x827AB550 PC1.2 0x006F78C0 PC1.1 0x0072DBE0 PC1.0 0x0072DEB0 XB1.0 ?.
bool bhkWorldObject::Add(bhkWorld* apWorld)
{
    hkWorldObject* pw = this ? (hkWorldObject*)phkObject : 0;
    bool bAdded = false;
    if (pw)
    {
        if (apWorld)
        {
            hkWorld* pcur = GethkWorld();
            if (pcur != apWorld->GethkObject())
            {
                Remove();
                apWorld->Add(pw);
                bAdded = true;
            }
        }
        else
        {
            Remove();
        }
    }
    return bAdded;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0089F4D0 XB1.2.1 0x827AB5F0 PC1.2 0x006F7920 PC1.1 0x0072DC40 PC1.0 0x0072DF10 XB1.0 ?.
void bhkWorldObject::SetCollisionGroup(UInt32 aiGroup)
{
    hkWorldObject* pHk = this ? (hkWorldObject*)phkObject : 0;
    hkCollidable* pCollidable = pHk ? pHk->getCollidable() : 0;
    UInt32 ifilter = pCollidable ? pCollidable->getCollisionFilterInfo() : 0;
    ifilter = (ifilter & 0xFFFF) | (aiGroup << 16);
    pHk = this ? (hkWorldObject*)phkObject : 0;
    pCollidable = pHk ? pHk->getCollidable() : 0;
    if (pCollidable)
        pCollidable->setCollisionFilterInfo(ifilter);
    UpdateCFilter();
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0089F730 XB1.2.1 0x827AB810 PC1.2 0x006F7B80 PC1.1 0x0072DE90 PC1.0 0x0072E150 XB1.0 ?.
NiAVObject* bhkWorldObject::CreateDisplayGeometry(NiNode* apNode)
{
    bhkShape* ps = GetShape();
    if (ps)
    {
        NiNode* pNode = apNode;
        if (!pNode)
            pNode = new NiNode(0);
        if (!pNode->GetName())
            pNode->SetName("bhkWorldObject");
        NiColor clr;
        clr.r = 0.0f;
        clr.g = 0.0f;
        clr.b = 0.0f;
        hkWorldObject* pHk = this ? (hkWorldObject*)phkObject : 0;
        const hkCollidable* pCollidable = pHk ? pHk->getCollidable() : 0;
        CFilter kFilter;
        kFilter.iFilter = pCollidable ? pCollidable->getCollisionFilterInfo() : 0;
        bhkCollisionFilter::GetDebugColor(kFilter, clr);
        if (clr != NiColor::WHITE)
        {
            NiMaterialProperty* pmat = new NiMaterialProperty;
            pmat->m_amb = NiColor::WHITE;
            pmat->m_uiRevID++;
            pmat->m_diff = NiColor::WHITE;
            pmat->m_uiRevID++;
            pmat->m_emit = clr;
            pmat->m_uiRevID++;
            pNode->AttachProperty(pmat);
        }
        ps->BuildDisplayGeometry(pNode);
        return pNode;
    }
    return apNode;
}


// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0089F580 XB1.2.1 0x827AB190 PC1.2 0x006F79D0 PC1.1 0x0072DCF0 PC1.0 0x0072DFB0 XB1.0 ?.
void bhkWorldObject::GetCinfo(hkWorldObjectCinfo& arInfo)
{
    hkCollidable* pCollidable = GetCollidable();
    if (pCollidable)
    {
        arInfo.m_shape = pCollidable->getShape();
        arInfo.m_broadPhaseType = (hkWorldObjectCinfo::BroadPhaseType)pCollidable->getBroadPhaseHandle()->getType();
    }
    arInfo.m_properties.clear();
    pCollidable = GetCollidable();
    arInfo.m_collisionFilterInfo = pCollidable ? pCollidable->getCollisionFilterInfo() : 0;
}

// Name src: Gamebryo 1.2.2.6. Args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0089F390 XB1.2.1 0x827AB338 PC1.2 0x006F77C0 PC1.1 0x0072DB00 PC1.0 0x0072DDD0 XB1.0 ?.
bool bhkWorldObject::RegisterStreamables(NiStream& arStream)
{
    bhkShape* ps = GetShape();
    if (ps)
        ps->RegisterStreamables(arStream);
    return bhkSerializable::RegisterStreamables(arStream);
}

// Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
// FUNCTION PC1.2.1 0x0089FA50 XB1.2.1 0x827ABBE0 PC1.2 0x006F7EA0 PC1.1 0x0072E1D0 PC1.0 0x0072E490 XB1.0 ?.
bool bhkWorldObject::IsEqual(NiObject* apObject)
{
    bool bres = bhkSerializable::IsEqual(apObject);
    if (bres)
    {
        hkWorldObjectCinfo kThis;
        hkWorldObjectCinfo kOther;
        GetCinfo(kThis);
        ((bhkWorldObject*)apObject)->GetCinfo(kOther);
    }
    return bres;
}

// Name src: EXE. Args src: OR PDB.
// FUNCTION PC1.2.1 0x0089FB70 XB1.2.1 0x827ABCB8 PC1.2 0x006F7FC0 PC1.1 0x0072E2E0 PC1.0 0x0072E5A0 XB1.0 ?.
void bhkWorldObject::GetViewerStrings(NiViewerStringsArray* apStrings)
{
    bhkSerializable::GetViewerStrings(apStrings);
    apStrings->Add(NiGetViewerString(ms_RTTI.GetName()));
    hkWorldObject* pHk = this ? static_cast<hkWorldObject*>(phkObject) : 0;
    hkCollidable* pCollidable = pHk ? &pHk->m_collidable : 0;
    CFilter ifilter(pCollidable ? pCollidable->getCollisionFilterInfo() : 0);
    ifilter.GetViewerStrings(apStrings);
    pHk = this ? static_cast<hkWorldObject*>(phkObject) : 0;
    pCollidable = pHk ? &pHk->m_collidable : 0;
    hkShape* pHkShape = pCollidable ? const_cast<hkShape*>(pCollidable->m_shape) : 0;
    bhkShape* ps = (bhkShape*)(pHkShape ? pHkShape->getUserData() : 0);
    if (ps)
    {
        char pstr[128];
        sprintf(pstr, "%s: 0x%8X", ps->GetRTTI()->GetName(), ps);
        apStrings->Add(NiGetViewerString("Shape", pstr));
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0089F520 XB1.2.1 ? PC1.2 0x006F7970 PC1.1 0x0072DC90 PC1.0 0x0072DF60 XB1.0 ?.
void bhkWorldObject::EnableCollision(bool abTF)
{
    hkCollidable* pCollidable = GetCollidable();
    CFilter ifilter(pCollidable ? pCollidable->getCollisionFilterInfo() : 0);
    ifilter.SetNoCollision(!abTF);
    SetCollisionFilter(ifilter);
    UpdateCFilter();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0089F570 XB1.2.1 0x827C9D28 PC1.2 0x006F79C0 PC1.1 0x0072DCE0 PC1.0 0x0076F360 XB1.0 ?.
void bhkWorldObject::MarkWrite()
{
    GethkWorld();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0047DE20 XB1.2.1 ? PC1.2 0x00531A40 PC1.1 F0x0072DCE0 PC1.0 F0x0076F360 XB1.0 ?.
hkReferencedObject* bhkWorldObject::MarkRead()
{
    return this ? phkObject : 0;
}

// Collision group used when an actor is dismounted.
// Name src: inferred.
// FUNCTION PC1.2.1 0x00531D80 XB1.2.1 ? PC1.2 0x005319C0 PC1.1 0x00526720 PC1.0 0x00526C50 XB1.0 ?.
UInt32 GetNewCollisionSystemGroup()
{
    return bhkCollisionFilter::GetNewSystemGroup();
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00531DB0 XB1.2.1 0x82286C88 PC1.2 0x005319F0 PC1.1 0x00526750 PC1.0 0x00526C80 XB1.0 ?.
bool bhkWorldObject::ForceAdd(bhkWorld* apWorld)
{
    return Add(apWorld);
}

// Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
// FUNCTION PC1.2.1 0x0089F8E0 XB1.2.1 0x827ABA08 PC1.2 0x006F7D30 PC1.1 0x0072E060 PC1.0 0x0072E320 XB1.0 ?.
void bhkWorldObject::LoadBinary(NiStream& arStream)
{
    arStream.ReadLinkID();
    bhkSerializable::LoadBinary(arStream);
    bool bCreated;
    hkWorldObjectCinfo* pi = (hkWorldObjectCinfo*)CreateCinfo(bCreated);
    if (pi)
        pi->m_properties.clearAndDeallocate();
#ifdef XENON  // NIF data is little-endian
    NiEndian::Swap32((char*)&pi->m_collisionFilterInfo, 1);
#endif
    if (arStream.m_BSStreamHeader.uiVersion < 9 && (pi->m_collisionFilterInfo & 0x20))
        pi->m_collisionFilterInfo = (pi->m_collisionFilterInfo & ~0x20u) | 0x8000;
    if ((pi->m_collisionFilterInfo & 0x3F) == 8)
        pi->m_collisionFilterInfo &= 0xFFFFBFFF;
}

// The bhkWorld stored as user data of an hkWorld; null in, null out.
// Name src: inferred.
// FUNCTION PC1.2.1 0x00531DE0 XB1.2.1 ? PC1.2 0x00531A20 PC1.1 0x00526780 PC1.0 0x00526CB0 XB1.0 ?.
void* GetbhkWorldFromhkWorld(void* apObject)
{
    return apObject ? static_cast<ahkWorld*>((hkWorld*)apObject)->getUserData() : 0;
}

#if OBLIVION_VERSION >= OBLIVION_1_2_0214
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004D68A0 XB1.2.1 ? PC1.2 0x004D68B0 PC1.1 - PC1.0 - XB1.0 -.
void HK2NINS(NiPoint3* apOut, const hkVector4* apVec)
{
    __m128 kTemp;
    float* pTemp = (float*)&kTemp;
    _mm_store_ss(pTemp + 3, apVec->getQuad());
    apOut->x = pTemp[3];
    _mm_store_ss(pTemp + 3, _mm_shuffle_ps(apVec->getQuad(), apVec->getQuad(), _MM_SHUFFLE(1, 1, 1, 1)));
    apOut->y = pTemp[3];
    _mm_store_ss(pTemp + 3, _mm_shuffle_ps(apVec->getQuad(), apVec->getQuad(), _MM_SHUFFLE(2, 2, 2, 2)));
    apOut->z = pTemp[3];
}
#endif

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x0089D940 XB1.2.1 0x827A9F48 PC1.2 0x006F78A0 PC1.1 F0x0072AD00 PC1.0 F0x0072AFB0 XB1.0 ?.
hkWorld* bhkWorldObject::GethkWorld()
{
    hkWorldObject* pw = **this;
    if (pw)
        return pw->getWorld();
    return 0;
}
