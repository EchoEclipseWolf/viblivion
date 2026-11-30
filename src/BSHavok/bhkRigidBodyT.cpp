// File src: OR PDB (W:/Altar/Oblivion/Sources/BSHavok/bhkRigidBodyT.cpp).
#include "BSHavok/bhkRigidBody.h"
#include "BSHavok/bhkRigidBodyT.h"
#include "BSHavok/bhkShape.h"
#include "BSHavok/bhkConvert.h"
#include "BSShared/BSCloningProcess.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCloningProcess.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint3.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiQuaternion.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiViewerStrings.h"
#include <hkcollide/shape/hkShape.h>
#include <hkdynamics/entity/hkRigidBody.h>
#include <hkdynamics/motion/hkMotion.h>
#include <intrin.h>
#include <xmmintrin.h>

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void bhkRigidBodyT::GetLocalPos(NiPoint3& arPos)
{
    HK2NI(&arPos, &LocalPos);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void bhkRigidBodyT::GetLocalRot(NiQuaternion& arRot)
{
    const hkQuaternion& rLocalRot = GetLocalRot();
    arRot.m_fX = rLocalRot.m_vec(0);
    arRot.m_fY = rLocalRot.m_vec(1);
    arRot.m_fZ = rLocalRot.m_vec(2);
    arRot.m_fW = rLocalRot.m_vec(3);
}

// INIT PC1.2.1 0x00A12680 XB1.2.1 ? PC1.2 0x00A00800 PC1.1 0x009DF080 PC1.0 0x009CDA50 XB1.0 ?.
// GLOBAL PC1.2.1 0x00BA8018 XB1.2.1 0x82AEC4F8 PC1.2 0x00B9CA18 PC1.1 0x00B63A54 PC1.0 0x00B49DDC XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(bhkRigidBodyT, bhkRigidBody);

// Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
// FUNCTION PC1.2.1 0x008B8F40 XB1.2.1 0x827C87B8 PC1.2 0x007112C0 PC1.1 0x0076E3E0 PC1.0 0x0076E700 XB1.0 ?.
bool bhkRigidBodyT::IsEqual(NiObject* apObject)
{
    return bhkRigidBody::IsEqual(apObject);
}

// GLOBAL PC1.2.1 0x00BA8014 XB1.2.1 ? PC1.2 0x00B9CA14 PC1.1 0x00B63A50 PC1.0 0x00B49DD8 XB1.0 ?. Name src: OR PDB
UInt32 bhkRigidBodyT::iCount;

// Args src: OR PDB.
// FUNCTION PC1.2.1 0x008B96D0 XB1.2.1 0x827C91D8 PC1.2 0x00711A50 PC1.1 0x0076EA80 PC1.0 0x0076EDA0 XB1.0 ?.
bhkRigidBodyT::bhkRigidBodyT(bhkRigidBody* apBody)
{
    ++iCount;
    hkRigidBody* prb = static_cast<hkRigidBody*>(apBody->GethkObject());
    prb->addReference();
    hkRigidBody* pSourceBody = static_cast<hkRigidBody*>(apBody->GethkObject());
    hkCollidable* pCollidable = pSourceBody ? bhkGetCollidable(pSourceBody) : 0;
    hkShape* pShape = pCollidable ? const_cast<hkShape*>(pCollidable->m_shape) : 0;
    bhkShape* pshape = (bhkShape*)(pShape ? pShape->getUserData() : 0);
    if (pshape)
        pshape->IncRefCount();
    apBody->SethkObject(0);
    SethkObject(prb);
#if OBLIVION_VERSION < OBLIVION_1_2_0214
    pshape->DecRefCount();
#else
    if (pshape)
        pshape->DecRefCount();
#endif
    prb->removeReference();
}

// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
bhkRigidBodyT::bhkRigidBodyT()
{
    iFlags = 0;
    ++iCount;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x008B97A0 XB1.2.1 0x827C9320 PC1.2 0x00711B20 PC1.1 0x0076EB40 PC1.0 0x0076EE60 XB1.0 ?.
NiObject* bhkRigidBodyT::CreateObject()
{
    return new bhkRigidBodyT;
}

// Name src: Gamebryo 1.2.2.6. Args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x008B9820 XB1.2.1 0x827C9368 PC1.2 0x00711BA0 PC1.1 0x0076EBB0 PC1.0 0x0076EED0 XB1.0 ?.
NiObject* bhkRigidBodyT::CreateClone(NiCloningProcess& arCloneData)
{
    CloneCrit.Lock();
    bhkRigidBodyT* pobj = new bhkRigidBodyT;
    CopyMembers(pobj, arCloneData);
    CloneCrit.Unlock();
    return pobj;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x008B8E70 XB1.2.1 0x827C8850 PC1.2 0x007111F0 PC1.1 0x0076E300 PC1.0 0x0076E620 XB1.0 ?.
void bhkRigidBodyT::CopyMembers(bhkSerializable* pDest, NiCloningProcess& arCloneData)
{
    bool bcreated;
    bhkRigidBodyCinfo* pi = (bhkRigidBodyCinfo*)CreateCinfo(bcreated);
    if (pi)
    {
        pi->GetHK().m_rotation.m_vec.getQuad() = LocalRot.m_vec.getQuad();
        pi->GetHK().m_position.getQuad() = LocalPos.getQuad();
        float fscale = static_cast<BSCloningProcess&>(arCloneData).Scale.x;
        if (fscale != 1.0f)
            pi->GetHK().m_position.mul4(fscale);
    }
    bhkRigidBody::CopyMembers(pDest, arCloneData);
}

// Converts a Havok vector to a Gamebryo point.

// FUNCTION PC1.2.1 0x008B8DF0 XB1.2.1 0x827C87D0 PC1.2 0x00711170 PC1.1 0x0076E290 PC1.0 0x0076E5B0 XB1.0 ?.
bhkRigidBodyT::~bhkRigidBodyT()
{
    bhkRigidBody::Kill();
    --iCount;
}

// Name src: Gamebryo 1.2.2.6. Args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x008B8EF0 XB1.2.1 0x827C88F0 PC1.2 0x00711270 PC1.1 0x0076E390 PC1.0 0x0076E6B0 XB1.0 ?.
void bhkRigidBodyT::SaveBinary(NiStream& arStream)
{
    bool bcreated;
    bhkRigidBodyCinfo* pi = (bhkRigidBodyCinfo*)CreateCinfo(bcreated);
    if (pi)
    {
        pi->GetHK().m_position.getQuad() = LocalPos.getQuad();
        pi->GetHK().m_rotation.m_vec.getQuad() = LocalRot.m_vec.getQuad();
    }
    bhkRigidBody::SaveBinary(arStream);
    KillCinfo(bcreated);
}

// Name src: EXE. Args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x008B9900 XB1.2.1 0x827C9410 PC1.2 0x00711C80 PC1.1 0x0076EC80 PC1.0 0x0076EFA0 XB1.0 ?.
void bhkRigidBodyT::GetViewerStrings(NiViewerStringsArray* apStrings)
{
    bhkRigidBody::GetViewerStrings(apStrings);
    apStrings->Add(NiGetViewerString(ms_RTTI.GetName()));
    NiQuaternion rot;
    GetLocalRot(rot);
    NiPoint3 pos;
    GetLocalPos(pos);
    apStrings->Add(rot.GetViewerString("Local Rot"));
    apStrings->Add(pos.GetViewerString("Local Pos"));
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x008B8F50 XB1.2.1 0x827C8988 PC1.2 0x007112D0 PC1.1 0x0076E3F0 PC1.0 0x0076E710 XB1.0 ?.
void bhkRigidBodyT::PostInit(hkSerializableCinfo* apInfo)
{
    bhkRigidBodyCinfo* pInfo = (bhkRigidBodyCinfo*)apInfo;
    if (pInfo)
    {
        hkVector4* pPosition = &pInfo->GetHK().m_position;
        LocalPos.getQuad() = pPosition->getQuad();
        hkQuaternion* pRotation = &pInfo->GetHK().m_rotation;
        LocalRot.m_vec.getQuad() = pRotation->m_vec.getQuad();
        pPosition->getQuad() = hkVector4Zero.getQuad();
        pRotation->m_vec.getQuad() = _mm_setzero_ps();
        pRotation->m_vec(3) = 1.0f;
        bhkRigidBody::SetPosition(*pPosition);
        bhkRigidBody::SetRotation(*pRotation);
    }
    bhkSerializable::PostInit(apInfo);
}

// FUNCTION PC1.2.1 0x008B9120 XB1.2.1 0x827C87D0 PC1.2 0x007114A0 PC1.1 0x0076E560 PC1.0 0x0076E880 XB1.0 ?.

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x008B92C0 XB1.2.1 0x827C8D80 PC1.2 0x00711640 PC1.1 0x0076E6F0 PC1.0 0x0076EA10 XB1.0 ?.
void bhkRigidBodyT::SetPosition(const hkVector4& arPos)
{
    if (**this)
    {
        hkQuaternion hkq;
        GetRotation(hkq);
        hkVector4 hkp;
        hkVector4 kTrans = LocalPos;
        hkp.setRotatedDir(hkq, kTrans);
        hkp.add4(arPos);
        bhkRigidBody::SetPosition(hkp);
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x008B9150 XB1.2.1 0x827C8C30 PC1.2 0x007114D0 PC1.1 0x0076E590 PC1.0 0x0076E8B0 XB1.0 ?.
hkVector4& bhkRigidBodyT::GetPosition(hkVector4& arPos)
{
    if (**this)
    {
        hkQuaternion hkq;
        GetRotation(hkq);
        hkVector4 hkp = LocalPos;
        hkVector4 kOffset;
        kOffset.setRotatedDir(hkq, hkp);
        bhkRigidBody::GetPosition(arPos);
        arPos.sub4(kOffset);
    }
    else
        arPos = hkVector4Zero;
    return arPos;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
const hkQuaternion& bhkRigidBodyT::GetLocalRot()
{
    return LocalRot;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x008B8FB0 XB1.2.1 0x827C8A10 PC1.2 0x00711330 PC1.1 0x0076E450 PC1.0 0x0076E770 XB1.0 ?.
hkQuaternion& bhkRigidBodyT::GetRotation(hkQuaternion& arRot)
{
    hkQuaternion hkr;
    bhkRigidBody::GetRotation(hkr);
    arRot.setMulInverse(hkr, LocalRot);
    return arRot;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x008B9000 XB1.2.1 0x827C8AC0 PC1.2 0x00711380 PC1.1 0x0076E490 PC1.0 0x0076E7B0 XB1.0 ?.
void bhkRigidBodyT::SetRotation(const hkQuaternion& arRot)
{
    hkQuaternion hkq;
    hkq.setMul(arRot, LocalRot);
    bhkRigidBody::SetRotation(hkq);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x008B9400 XB1.2.1 0x827C8EB8 PC1.2 0x00711780 PC1.1 0x0076E810 PC1.0 0x0076EB30 XB1.0 ?.
void bhkRigidBodyT::SetPosRot(const hkVector4& arPos, const hkQuaternion& arRot)
{
    hkVector4 hkp;
    hkVector4 kTrans = LocalPos;
    hkp.setRotatedDir(arRot, kTrans);
    hkp.add4(arPos);
    hkQuaternion hkq;
    hkq.setMul(arRot, LocalRot);
    bhkRigidBody::SetPosRot(hkp, hkq);
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x008B9050 XB1.2.1 0x827C8B48 PC1.2 0x007113D0 PC1.1 0x0076E4C0 PC1.0 0x0076E7E0 XB1.0 ?.
hkVector4& bhkRigidBodyT::GetCenterOfMassInWorld(hkVector4& arCOM)
{
    bhkRigidBody::GetCenterOfMassInWorld(arCOM);
    hkRigidBody* pb = **this;
    if (pb)
    {
        hkVector4 hkp;
        const hkTransform& rhkt = pb->getTransform();
        hkp.setRotatedDir(rhkt.getRotation(), LocalPos);
        arCOM.sub4(hkp);
    }
    return arCOM;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x008B90C0 XB1.2.1 0x827C8BC0 PC1.2 0x00711440 PC1.1 0x0076E510 PC1.0 0x0076E830 XB1.0 ?.
hkTransform& bhkRigidBodyT::GetTransform(hkTransform& arTrans)
{
    GetPosition(arTrans.getTranslation());
    hkQuaternion hkrot;
    GetRotation(hkrot);
    arTrans.getRotation().set(hkrot);
    return arTrans;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x008B9540 XB1.2.1 0x827C9008 PC1.2 0x007118C0 PC1.1 0x0076E920 PC1.0 0x0076EC40 XB1.0 ?.
NiAVObject* bhkRigidBodyT::CreateDisplayGeometry(NiNode* apNode)
{
    NiNode* pnode;
    if (apNode)
    {
        if (!apNode->GetName())
        {
            pnode = apNode;
        }
        else
        {
            pnode = new NiNode(0);
            apNode->AttachChild(pnode, false);
            pnode->Update(0.0f, true);
        }
    }
    else
    {
        pnode = new NiNode(0);
    }
    pnode->SetName("bhkRigidBodyT");
    hkTransform hkt;
    hkt.getRotation().set(LocalRot);
    hkt.getTranslation() = LocalPos;
    NiTransform nit;
    HK2NI(&nit.m_Rotate, &hkt);
    HK2NI(&nit.m_Translate, &hkt.getTranslation());
    pnode->SetRotate(nit.m_Rotate);
    pnode->SetTranslate(nit.m_Translate);
    return bhkRigidBody::CreateDisplayGeometry(pnode);
}
