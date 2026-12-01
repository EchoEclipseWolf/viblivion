// File src: OR PDB (W:/Altar/Oblivion/Sources/BSHavok/bhkUtilFunctions.cpp).
#include "BSHavok/bhkBlendCollisionObject.h"
#include "BSHavok/bhkCapsuleShape.h"
#include "BSHavok/bhkCollisionObject.h"
#include "BSHavok/bhkRigidBody.h"
#include "BSHavok/bhkRigidBodyT.h"
#include "BSHavok/bhkUtilFunctions.h"
#include "BSHavok/bhkWorldObject.h"
#include "BSHavok/bhkConvert.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint3.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTransform.h"
#include <hkbase/memory/hkMemory.h>
#include <hkdynamics/world/hkWorldObject.h>
#include <hkmath/linear/hkQuaternion.h>
#include <hkmath/linear/hkTransform.h>
#include <intrin.h>
#include "SDK/BSMemory/MemoryHeap.h"
#include <xmmintrin.h>
#include "BSHavok/bhkBvTreeShape.h"
#include "BSHavok/bhkCollisionFilter.h"
#include "BSHavok/bhkNiCollisionObject.h"
#include "BSHavok/bhkPCollisionObject.h"
#include "BSHavok/bhkShape.h"
#include "BSHavok/bhkWorld.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAVObject.h"
#include "Gamebryo2.0/CORELIBS/NiSystem/NiCriticalSection.h"
#include "Gamebryo2.0/CORELIBS/NiSystem/NiMessageBox.h"
#include <hkbase/baseobject/hkReferencedObject.h>
#include <hkbase/debugutil/hkMonitorStream.h>
#include <hkbase/basesystem/hkbaseSystem.h>
#include <hkbase/memory/hkThreadMemory.h>
#include <hkbase/stream/hkOstream.h>
#include <hkbase/string/hkString.h>
#include <hkcollide/agent/hkCdBody.h>
#include <hkcollide/agent/hkCollidable.h>
#include <hkcollide/castutil/hkWorldRayCaster.h>
#include <hkcollide/castutil/hkWorldRayCastInput.h>
#include <hkcollide/collector/raycollector/hkAllRayHitCollector.h>
#include <hkcollide/collector/raycollector/hkClosestRayHitCollector.h>
#include <hkcollide/dispatch/hkAgentRegisterUtil.h>
#include <hkcollide/shape/hkShape.h>
#include <hkdynamics/action/hkAction.h>
#include <hkdynamics/common/hkProperty.h>
#include <hkdynamics/constraint/hkConstraintInstance.h>
#include <hkdynamics/entity/hkEntity.h>
#include <hkdynamics/entity/hkRigidBody.h>
#include <hkdynamics/motion/hkMotion.h>
#include <hkdynamics/Phantom/hkPhantom.h>
#include <hkdynamics/world/hkWorld.h>
#include <hkdynamics/world/util/hkWorldOperationUtil.h>
#include <hkinternal/collide/broadphase/hkBroadPhase.h>
#include <hkmath/linear/hkVector4.h>
#include <hkutilities/multithreading/hkMultithreadingUtil.h>
#include <hkutilities/serialize/hkHavokSnapshot.h>
#include <hkutilities/visualdebugger/hkPhysicsContext.h>
#include <hkvisualize/hkDebugDisplay.h>
#include <hkvisualize/hkVisualDebugger.h>
#include <math.h>
#include <new>
#include "BSHavok/bhkRefObject.h"
#include <stdio.h>
#include <string.h>
#include "BSHavok/bhkShapeCollection.h"
#include <ctype.h>
#include "RHI/D3DXMath.h"
#include <float.h>
#include "Gamebryo2.0/CORELIBS/NiMain/NiObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTPointerAllocator.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMatrix3.h"
#include <hkcollide/castutil/hkLinearCastInput.h>
#include <hkcollide/collector/pointcollector/hkAllCdPointCollector.h>
#include <hkcollide/util/hkAabbUtil.h>
#include <hkdynamics/Phantom/hkShapePhantom.h>
#include <hkmath/hkMath.h>
#include <hkutilities/charactercontrol/characterproxy/hkCharacterProxy.h>
#include <mbstring.h>
#include "Oblivion/AI/Actor.h"
#include "SDK/BSMemory/CriticalSection.h"
#include <stdexcept>
#include <stdlib.h>
#include <string>
#include "TESShared/CombatFormulas.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiFloatExtraData.h"
#include "TESShared/GamePlayFormulas.h"
#include "TESShared/Havok/TESTrapListener.h"
#include "TESShared/Magic/MagicSystem.h"
#include "TESShared/Havok/XBlendSettings.h"
#include "TESShared/Settings/XRegSetting.h"
#include "TESShared/Settings/XINISetting.h"
#include "TESShared/TESDataHandler.h"
#include "TESShared/TESDescription.h"
#include <time.h>
#include <vector>
#include <windows.h>
#include <hkcollide/shape/bvTree/hkBvTreeShape.h>
#include <hkcollide/shape/collection/hkShapeCollection.h>
#include <hkcollide/shape/ConvexVertices/hkConvexVerticesShape.h>
#include <hkcollide/shape/Mopp/hkMoppBvTreeShape.h>
#include "TESShared/SpeedTree/BSTreeModel.h"
#include "BSShared/BSStream.h"
#include "SpeedTree/SpeedTreeRT.h"
#include "BSHavok/bhkMouseSpringAction.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiQuaternion.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStream.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiViewerStrings.h"

class bhkShape;

// Shape wrapper of a world object (the user data of its collidable shape).
// Name src: inferred.
// FUNCTION PC1.2.1 0x00494F10 XB1.2.1 ? PC1.2 0x00494E20 PC1.1 0x0048D7E0 PC1.0 0x0048DB90 XB1.0 ?.
bhkShape* __fastcall GetWorldObjectShape(bhkWorldObject* apObject)
{
    if (apObject)
    {
        hkCollidable* pCollidable = bhkGetCollidable((hkWorldObject*)apObject->GethkObject());
        if (pCollidable && pCollidable->getShape())
            return bhkShape::Getbhk(pCollidable->getShape());
    }
    return 0;
}
// Converts a Gamebryo transform to a Havok transform.

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x008AFD70 XB1.2.1 0x827B8D40 PC1.2 0x007081C0 PC1.1 0x00757650 PC1.0 0x00757670 XB1.0 ?.
bhkRigidBody* bhkUtilFunctions::GetClosestBody(NiNode* apRoot, hkSphere& arSphere, bool abIgnoreHead)
{
    ClosestBody clBody;
    clBody.pBody = 0;
    GetClosestBodyRec(apRoot, arSphere, clBody, abIgnoreHead);
    return clBody.pBody;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x008AF8C0 XB1.2.1 0x827B8650 PC1.2 0x00707D10 PC1.1 0x007571F0 PC1.0 0x00757210 XB1.0 ?.
bool bhkUtilFunctions::GetClosestBodyRec(NiAVObject* apObject, hkSphere& arSphere, ClosestBody& arClosest, bool abIgnoreHead)
{
    bool bres = false;
    if (apObject)
    {
        bhkCollisionObject* pc = bhkCollisionObject::GetbhkCollisionObject(apObject);
        if (pc)
        {
            bhkWorldObject* pObject = pc->GetWorldObject();
            if (pObject)
            {
                hkWorldObject* pHk = (hkWorldObject*)pObject->GethkObject();
                hkCollidable* pCollidable = pHk ? pHk->getCollidable() : 0;
                UInt32 I = pCollidable ? pCollidable->getCollisionFilterInfo() : 0;
                if (CFilter(I).GetLayer() == L_BIPED)
                {
                    bool bCheck = false;
                    switch (CFilter(I).GetPart())
                    {
                    case 1:
                        bCheck = !abIgnoreHead;
                        break;
                    case 2:
                    case 3:
                    case 4:
                    case 5:
                    case 6:
                    case 7:
                    case 0xB:
                    case 0xC:
                    case 0xD:
                        bCheck = true;
                        break;
                    }
                    if (bCheck)
                    {
                        bhkShape* ps = GetWorldObjectShape(pObject);
                        bhkCapsuleShape* pcs = ps ? (bhkCapsuleShape*)NiObject::DynamicCast(&bhkCapsuleShape::ms_RTTI, (NiObject*)ps) : 0;
                        if (pcs)
                        {
                                hkTransform hkt;
                                bhkRigidBody* pb = (bhkRigidBody*)pObject;
                                pb->GetTransform(hkt);
                                if (NiRTTI::IsObjectOfRTTIType(&bhkBlendCollisionObject::ms_RTTI, pc))
                                {
                                    if (!pObject->IsAddedToWorld() || ((bhkBlendCollisionObject*)pc)->QHeirGain() == 1.0f)
                                    {
                                    NI2HK(&hkt, &apObject->GetWorldTransform());
                                    if (NiRTTI::IsObjectOfRTTIType(&bhkRigidBodyT::ms_RTTI, pObject))
                                    {
                                        hkTransform hkworld = hkt;
                                        hkTransform hklocal;
                                        hklocal.getRotation().set(((bhkRigidBodyT*)pObject)->LocalRot);
                                        hklocal.getTranslation().getQuad() = ((bhkRigidBodyT*)pObject)->LocalPos.getQuad();
                                        hkt.setMul(hkworld, hklocal);
                                    }
                                    }
                                }
                                else
                                    pb->GetTransform(hkt);
                                hkContactPoint contact;
                                if (pcs->GetClosestPoints(arSphere, hkt, contact) &&
                                    (!arClosest.pBody || arClosest.Contact.getDistance() > contact.getDistance()))
                                {
                                    arClosest.pBody = pb;
                                    arClosest.Contact = contact;
                                }
                        }
                    }
                }
            }
        }
        NiNode* pnode = apObject->IsNode();
        if (pnode)
        {
            for (UInt32 i = 0; i < pnode->GetArrayCount(); i++)
                bres |= GetClosestBodyRec(pnode->GetAt(i), arSphere, arClosest, abIgnoreHead);
        }
    }
    return bres;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00539850 XB1.2.1 ? PC1.2 0x005398A0 PC1.1 0x0052E220 PC1.0 0x0052E7B0 XB1.0 ?.
CPP_INLINE hkRotation* NI2HK(hkRotation* apOut, const NiMatrix3* apIn)
{
    NiPoint3 kCol;
    apIn->GetCol(0, kCol);
    (*apOut)(0, 0) = kCol.x;
    (*apOut)(1, 0) = kCol.y;
    (*apOut)(2, 0) = kCol.z;
    apIn->GetCol(1, kCol);
    (*apOut)(0, 1) = kCol.x;
    (*apOut)(1, 1) = kCol.y;
    (*apOut)(2, 1) = kCol.z;
    apIn->GetCol(2, kCol);
    (*apOut)(0, 2) = kCol.x;
    (*apOut)(1, 2) = kCol.y;
    (*apOut)(2, 2) = kCol.z;
    return apOut;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005398E0 XB1.2.1 ? PC1.2 0x00539930 PC1.1 0x0052E280 PC1.0 0x0052E810 XB1.0 ?.
hkTransform* NI2HK(hkTransform* apOut, const NiTransform* apIn)
{
    NI2HK(&apOut->getRotation(), &apIn->m_Rotate);
    hkVector4 kPos;
    kPos(0) = (float)(apIn->m_Translate.x * 0.1428767293691635f);
    kPos(1) = (float)(apIn->m_Translate.y * 0.1428767293691635f);
    kPos(2) = (float)(apIn->m_Translate.z * 0.1428767293691635f);
    apOut->getTranslation() = kPos;
    return apOut;
}

// Returns the wrapper stored in the child shape of the root bv-tree.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x008AFBE0 XB1.2.1 0x827B8AA0 PC1.2 0x00708030 PC1.1 0x007574C0 PC1.0 0x007574E0 XB1.0 ?.
bhkShapeCollection* bhkUtilFunctions::FindbhkShapeCollection(const hkCdBody& arBody)
{
    const hkCdBody* pbody = arBody.getParent();
    if (!pbody)
        pbody = &arBody;
    bhkShapeCollection* psc = 0;
    if (pbody)
    {
        const hkShape* pShape = pbody->getShape();
        bhkShape* pbs = pShape ? (bhkShape*)(uintptr_t)pShape->m_userData : 0;
        bhkBvTreeShape* pTree = (bhkBvTreeShape*)NiObject::DynamicCast(&bhkBvTreeShape::ms_RTTI, pbs);
        if (pTree)
        {
            char* pBvTree = (char*)pTree->GethkObject();
            hkShape* pChild = pBvTree ? (hkShape*)((hkBvTreeShape*)pBvTree)->getShapeCollection() : 0;
            psc = pChild ? (bhkShapeCollection*)pChild->m_userData : 0;
        }
    }
    return psc;
}

// Returns the child shape of the bounding volume tree shape owning the body (or its parent). Name src: OR PDB
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x008AFC40 XB1.2.1 ? PC1.2 0x00708090 PC1.1 0x00757520 PC1.0 0x00757540 XB1.0 ?.
const hkShapeCollection* bhkUtilFunctions::FindhkShapeCollection(const hkCdBody& arBody)
{
    const hkCdBody* pbody = arBody.getParent();
    if (!pbody)
        pbody = &arBody;
    const hkShapeCollection* psc = 0;
    if (pbody)
    {
        const hkShape* pShape = pbody->getShape();
        bhkShape* pbs = pShape ? (bhkShape*)(uintptr_t)pShape->m_userData : 0;
        bhkBvTreeShape* pTree = (bhkBvTreeShape*)NiObject::DynamicCast(&bhkBvTreeShape::ms_RTTI, pbs);
        if (pTree)
        {
            char* pBvTree = (char*)pTree->GethkObject();
            psc = pBvTree ? ((hkBvTreeShape*)pBvTree)->getShapeCollection() : 0;
        }
    }
    return psc;
}

// Resolves the scene graph object of a pick hit.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x008AFCE0 XB1.2.1 0x827B8C88 PC1.2 0x00708130 PC1.1 0x007575B0 PC1.0 0x007575D0 XB1.0 ?.
NiAVObject* bhkUtilFunctions::GetNiAVObject(const hkCollidable* apCollidable)
{
    const hkCollidable* pCollidable = apCollidable;
    NiAVObject* pResult = 0;
    hkRigidBody* prb = hkGetRigidBody(pCollidable);
    if (prb)
    {
        bhkNiCollisionObject* pcol = (bhkNiCollisionObject*)prb->getProperty((unsigned int)(uintptr_t)&bhkNiCollisionObject::ms_RTTI).getPtr();
        if (pcol)
            pResult = pcol->GetTargetObject();
    }
    else
    {
        hkPhantom* pph = hkGetPhantom(pCollidable);
        if (pph)
        {
            bhkNiCollisionObject* pcol = (bhkNiCollisionObject*)pph->getProperty((unsigned int)(uintptr_t)&bhkNiCollisionObject::ms_RTTI).getPtr();
            if (pcol)
                pResult = pcol->GetTargetObject();
            else
            {
                bhkWorldObject* pHolder = (bhkWorldObject*)pph->getUserData();
                if (pHolder)
                    pResult = pHolder->GetAVObject(0);
            }
        }
    }
    return pResult;
}

// Raw capsule cinfo built on the stack for the trunk collision.
struct __declspec(align(16)) BSTreeTrunkCapsuleInfo
{
    UInt32 uiType;                      // 00
    float fRadius;                      // 04
    UInt32 pad08;                       // 08
    UInt32 pad0C;                       // 0C
    float afVertexA[4];                 // 10
    float afVertexB[4];                 // 20
};

// Builds the trunk collision of a tree without a .NIF collision mesh.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x008AFDC0 XB1.2.1 0x827B8D78 PC1.2 0x00708210 PC1.1 0x00757690 PC1.0 0x007576B0 XB1.0 ?.
bhkRigidBody* bhkUtilFunctions::CreateTree(float afHeight, float afRadius)
{
    BSTreeTrunkCapsuleInfo kShapeInfo;
    kShapeInfo.uiType = 0;
    kShapeInfo.afVertexA[3] = 0.0f;
    kShapeInfo.afVertexB[3] = 0.0f;
    if (afHeight <= afRadius * 2.0f)
        afHeight = afRadius * 2.0f + 1.0f;
    kShapeInfo.fRadius = NI2HK(afRadius);
    kShapeInfo.afVertexA[0] = 0.0f;
    kShapeInfo.afVertexA[1] = 0.0f;
    float fLength = afHeight - afRadius;
    kShapeInfo.afVertexA[2] = NI2HK(fLength);
    kShapeInfo.afVertexB[0] = 0.0f;
    kShapeInfo.afVertexB[1] = 0.0f;
    kShapeInfo.afVertexB[2] = kShapeInfo.fRadius;
    bhkRigidBody* prb = 0;
    bhkCapsuleShape* pcs = new bhkCapsuleShape((hkCapsuleShapeCinfo*)&kShapeInfo);
    if (pcs)
    {
        pcs->SetMaterial(9);
        bhkRigidBodyCinfo rbi;
        rbi.GetHK().m_mass = 0.0f;
        rbi.GetHK().m_friction = 0.6f;
        rbi.SetMotionType(hkMotion::MOTION_FIXED);
        rbi.m_collisionFilterInfo = 0x40009;
        rbi.GetHK().m_collisionFilterInfo = 0x40009;
        hkShape* pHkShape = (hkShape*)pcs->GethkObject();
        rbi.m_shape = pHkShape;
        rbi.GetHK().m_shape = pHkShape;
        prb = new bhkRigidBody(&rbi);
    }
    return prb;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x008AFC90 XB1.2.1 0x827B8C00 PC1.2 0x007080E0 PC1.1 0x00757570 PC1.0 0x00757590 XB1.0 ?.
SInt32 bhkUtilFunctions::GetMaterialValue(const hkCdBody& arBody)
{
    bhkShapeCollection* psc = bhkUtilFunctions::FindbhkShapeCollection(arBody);
    SInt32 imaterial = 0;
    if (psc)
    {
        UInt32 uiKey = arBody.getShapeKey();
        if ((SInt32)psc->QSubMaterial(uiKey) < 0x1E)
            return psc->QSubMaterial(uiKey);
        imaterial = 0x1E;
    }
    return imaterial;
}

// Depth-first search of a scene graph for the collision object on the given Havok layer.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008AFB50 XB1.2.1 0x827B89B8 PC1.2 0x00707FA0 PC1.1 0x00757440 PC1.0 0x00757460 XB1.0 ?.
bhkWorldObject* bhkUtilFunctions::FindBipedPart(NiAVObject* apObject, UInt32 auiLayer)
{
    bhkWorldObject* pFound = 0;
    if (apObject)
    {
        bhkCollisionObject* pc = bhkCollisionObject::GetbhkCollisionObject(apObject);
        bhkWorldObject* pWorldObject = pc ? pc->GetWorldObject() : 0;
        if (pWorldObject)
        {
            hkWorldObject* pbody = pWorldObject->GethkObject() ? static_cast<hkWorldObject*>(pWorldObject->GethkObject()) : 0;
            hkCollidable* pColl = bhkGetCollidable(pbody);
            UInt32 ifilter = pColl ? pColl->getCollisionFilterInfo() : 0;
            if (CFilter(ifilter).GetBipedPart() == auiLayer)
                return pWorldObject;
        }
        if (NiNode* pnode = apObject->IsNode())
        {
            for (UInt32 I = 0; !pFound && I < pnode->GetArrayCount(); I++)
                pFound = bhkUtilFunctions::FindBipedPart(pnode->GetAt(I), auiLayer);
        }
    }
    return pFound;
}
