// File src: OR PDB (W:/Altar/Oblivion/Sources/BSHavok/bhkBackfaceCollisionListener.cpp).
#include "BSHavok/bhkAabbPhantom.h"
#include "BSHavok/bhkAngularDashpotAction.h"
#include "BSHavok/bhkBackfaceCollisionListener.h"
#include "BSHavok/bhkBallAndSocketConstraint.h"
#include "BSHavok/bhkBlendCollisionObject.h"
#include "BSHavok/bhkBlendController.h"
#include "BSHavok/bhkBoxShape.h"
#include "BSHavok/bhkBreakableConstraint.h"
#include "BSHavok/bhkBvTreeShape.h"
#include "BSHavok/bhkCachingShapePhantom.h"
#include "BSHavok/bhkCapsuleShape.h"
#include "BSHavok/bhkCollisionFilter.h"
#include "BSHavok/bhkCollisionObject.h"
#include "BSHavok/bhkConvexSweepShape.h"
#include "BSHavok/bhkConvexTransformShape.h"
#include "BSHavok/bhkConvexVerticesShape.h"
#include "BSHavok/bhkCylinderShape.h"
#include "BSHavok/bhkDashpotAction.h"
#include "BSHavok/bhkExtraData.h"
#include "BSHavok/bhkFixedConstraint.h"
#include "BSHavok/bhkHingeConstraint.h"
#include "BSHavok/bhkLimitedHingeConstraint.h"
#include "BSHavok/bhkListShape.h"
#include "BSHavok/bhkMalleableConstraint.h"
#include "BSHavok/bhkMemory.h"
#include "BSHavok/bhkMoppBvTreeShape.h"
#include "BSHavok/bhkMotorAction.h"
#include "BSHavok/bhkMouseSpringAction.h"
#include "BSHavok/bhkMultiSphereShape.h"
#include "BSHavok/bhkNiTriStripsShape.h"
#include "BSHavok/bhkPackedNiTriStripsShape.h"
#include "BSHavok/bhkPCollisionObject.h"
#include "BSHavok/bhkPlaneShape.h"
#include "BSHavok/bhkPrismaticConstraint.h"
#include "BSHavok/bhkRagdollConstraint.h"
#include "BSHavok/bhkRigidBody.h"
#include "BSHavok/bhkRigidBodyT.h"
#include "BSHavok/bhkSimpleShapePhantom.h"
#include "BSHavok/bhkSPCollisionObject.h"
#include "BSHavok/bhkSphereShape.h"
#include "BSHavok/bhkSpringAction.h"
#include "BSHavok/bhkStiffSpringConstraint.h"
#include "BSHavok/bhkTransformShape.h"
#include "BSHavok/bhkTriangleShape.h"
#include "BSHavok/bhkTriSampledHeightFieldBvTreeShape.h"
#include "BSHavok/bhkUtilFunctions.h"
#include "BSHavok/bhkWheelConstraint.h"
#include "BSHavok/bhkWorld.h"
#include "BSHavok/bhkWorldObject.h"
#include "BSHavok/hkPackedNiTriStripsShape.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStream.h"
#include <hkbase/basesystem/hkbaseSystem.h>
#include <hkbase/memory/hkThreadMemory.h>
#include <hkcollide/agent/hkCdBody.h>
#include <hkcollide/agent/hkCollidable.h>
#include <hkcollide/shape/hkShape.h>
#include "BSHavok/hkNormalTriangleShape.h"
#include <hkdynamics/collide/hkCollisionListener.h>
#include <hkdynamics/entity/hkRigidBody.h>
#include <hkmath/basetypes/hkContactPoint.h>
#include <intrin.h>
#include <math.h>
#include <stdio.h>

// GLOBAL PC1.2.1 0x00BA7A00 XB1.2.1 0x82A8BDAC PC1.2 0x00B9C400 PC1.1 0x00B61E00 PC1.0 0x00B48288 XB1.0 ?. Name src: OR PDB
bhkBackfaceCollisionListener* bhkBackfaceCollisionListener::pListener;

// Whether a contact body sees a backface hit for the event.

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0088D4E0 XB1.2.1 ? PC1.2 0x006E5910 PC1.1 0x006F8010 PC1.0 0x006F8570 XB1.0 ?.
void bhkBackfaceCollisionListener::contactPointAddedCallback(hkContactPointAddedEvent& arEvent)
{
    if (bhkBackfaceCollisionListener::CheckBackface(arEvent.m_bodyA, arEvent) || bhkBackfaceCollisionListener::CheckBackface(arEvent.m_bodyB, arEvent))
        arEvent.m_status = HK_CONTACT_POINT_REJECT;
}

// Whether a body hit on a landscape shape faces up: height-field shapes need an upward normal, other child shapes a positive dot with the shape direction.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0088D3D0 XB1.2.1 ? PC1.2 0x006E5800 PC1.1 0x006F7F30 PC1.0 0x006F8490 XB1.0 ?.
bool bhkBackfaceCollisionListener::CheckBackface(const hkCdBody& arBody, hkContactPointAddedEvent& arEvent)
{
    const hkCdBody* pRoot = &arBody;
    while (pRoot->getParent())
        pRoot = pRoot->getParent();
    if (static_cast<const hkCollidable*>(pRoot)->getType() == 1)
    {
        const hkShapeCollection* phksc = bhkUtilFunctions::FindhkShapeCollection(arBody);
        if (phksc)
        {
            if (phksc->m_userData)
            {
                hkVector4 normal;
                normal.setRotatedDir(arBody.getTransform().getRotation(), static_cast<const hkNormalTriangleShape*>(arBody.getShape())->Normal);
                const hkVector4& rNormal = arEvent.m_contactPoint->getSeparatingNormal();
                if (normal.dot3(rNormal) < 0.0f)
                    return true;
            }
            else if (arBody.getParent())
            {
                bhkShape* pshape = (bhkShape*)(arBody.getParent()->getShape() ? arBody.getParent()->getShape()->m_userData : 0);
                if (NiRTTI::IsExactKindOf(&bhkTriSampledHeightFieldBvTreeShape::ms_RTTI, pshape))
                {
                    if (arEvent.m_contactPoint->getSeparatingNormal()(2) < 0.0f)
                        return true;
                }
            }
        }
    }
    return false;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0088D520 XB1.2.1 ? PC1.2 0x006E5950 PC1.1 0x00704B80 PC1.0 0x00704DD0 XB1.0 ?.
