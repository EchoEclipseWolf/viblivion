// File src: OR PDB (W:/Altar/Oblivion/Sources/BSHavok/bhkCharacterListener.cpp).
#include "BSHavok/bhkCharacterController.h"
#include "BSHavok/bhkCharacterListener.h"
#include <float.h>
#include <hkcollide/agent/hkCollidable.h>
#include <math.h>
#include "BSHavok/bhkCollisionFilter.h"
#include <ctype.h>
#include "RHI/D3DXMath.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTPointerAllocator.h"
#include <hkbase/debugutil/hkMonitorStream.h>
#include <hkbase/basesystem/hkbaseSystem.h>
#include <hkbase/htl/hkArray.h>
#include <hkbase/memory/hkMemory.h>
#include <hkbase/memory/hkThreadMemory.h>
#include <hkcollide/agent/hkCdBody.h>
#include <hkcollide/agent/hkCollisionInput.h>
#include <hkcollide/castutil/hkLinearCastInput.h>
#include <hkcollide/collector/bodypaircollector/hkAllCdBodyPairCollector.h>
#include <hkcollide/collector/pointcollector/hkAllCdPointCollector.h>
#include <hkcollide/collector/pointcollector/hkClosestCdPointCollector.h>
#include <hkcollide/collector/pointcollector/hkRootCdPoint.h>
#include <hkcollide/collector/raycollector/hkAllRayHitCollector.h>
#include <hkcollide/collector/raycollector/hkClosestRayHitCollector.h>
#include <hkcollide/dispatch/hkCollisionDispatcher.h>
#include <hkcollide/filter/hkCollisionFilter.h>
#include <hkcollide/shape/Capsule/hkCapsuleShape.h>
#include <hkcollide/shape/collection/hkShapeCollection.h>
#include <hkcollide/shape/Convex/hkConvexShape.h>
#include <hkcollide/shape/hkShape.h>
#include <hkcollide/shape/hkShapeRayCastInput.h>
#include <hkcollide/shape/hkShapeRayCastOutput.h>
#include <hkcollide/shape/List/hkListShape.h>
#include <hkcollide/shape/Transform/hkTransformShape.h>
#include <hkcollide/shape/Triangle/hkTriangleShape.h>
#include <hkconstraintsolver/simplex/hkSimplexSolver.h>
#include <hkdynamics/common/hkProperty.h>
#include <hkdynamics/entity/hkRigidBody.h>
#include <hkdynamics/motion/rigid/hkRigidMotion.h>
#include <hkdynamics/Phantom/hkAabbPhantom.h>
#include <hkdynamics/Phantom/hkShapePhantom.h>
#include <hkdynamics/Phantom/hkSimpleShapePhantom.h>
#include <hkdynamics/world/hkWorld.h>
#include <hkdynamics/world/hkWorldObject.h>
#include <hkinternal/collide/util/hkCollideCapsuleUtil.h>
#include <hkinternal/collide/util/hkCollideTriangleUtil.h>
#include <hkmath/basetypes/hkStepInfo.h>
#include <hkmath/linear/hkVector4.h>
#include <hkutilities/charactercontrol/characterproxy/hkCharacterProxy.h>
#include <hkvisualize/hkDebugDisplay.h>
#include <hkvisualize/type/hkColor.h>
#include <intrin.h>
#include <mbstring.h>
#include <new>
#include "BSHavok/bhkRefObject.h"
#include <stdexcept>
#include <stdio.h>
#include <stdlib.h>
#include <string>
#include <string.h>
#include <vector>
#include <windows.h>
#include <xmmintrin.h>
#include <hkdynamics/Phantom/hkPhantom.h>

// GLOBAL PC1.2.1 0x00B2E764 XB1.2.1 ? PC1.2 0x00B2457C PC1.1 0x00000014 PC1.0 0x00000014 XB1.0 ?. Name src: OR PDB
float bhkCharacterListener::fMoveLimitMass = 95.0f;


// FUNCTION PC1.2.1 0x008901D0 XB1.2.1 ? PC1.2 0x006E85D0 PC1.1 0x0076C070 PC1.0 0x0071A240 XB1.0 ?.

// Args src: OR PDB.
// FUNCTION PC1.2.1 0x00890130 XB1.2.1 0x827985E8 PC1.2 0x006E8530 PC1.1 0x00718EE0 PC1.0 0x0071A1D0 XB1.0 ?.
bhkCharacterListener::bhkCharacterListener(const hkVector4& arUp, float afMaxSlope, float afStepHeight)
{
    hkUp = arUp;
    fMaxSlope = cos(afMaxSlope);
    fStepHeight = afStepHeight;
    iFlags = 0;
    eSupportMaterial = MT_INVALID;
    eSupportLayer = L_UNIDENTIFIED;
    hkSupportVelocity.setZero4();
    bAllSurfacesStopped = false;
    iNumCollisions = 0;
    bStickyCollisions = false;
    SupportHeight[1] = FLT_MIN;
    SupportHeight[0] = FLT_MIN;
    fCastDepth = (float)cos(afMaxSlope) * (afStepHeight / (float)sin(afMaxSlope));
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0088FE70 XB1.2.1 0x827986B8 PC1.2 0x006E8270 PC1.1 0x00718C60 PC1.0 0x00719F50 XB1.0 ?.
void bhkCharacterListener::contactPointAddedCallback(const hkRootCdPoint& arPoint)
{
    if (CFilter(arPoint.m_rootCollidableB->getCollisionFilterInfo()).GetLayer() == L_CHARCONTROLLER)
    {
        ++iNumCollisions;
        if (bStickyCollisions)
            static_cast<bhkCharacterController*>(this)->ClearVelocity();
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0088FEB0 XB1.2.1 0x827986F8 PC1.2 0x006E82B0 PC1.1 0x00718CA0 PC1.0 0x00719F90 XB1.0 ?.
void bhkCharacterListener::contactPointRemovedCallback(const hkRootCdPoint& arPoint)
{
    if (CFilter(arPoint.m_rootCollidableB->getCollisionFilterInfo()).GetLayer() == L_CHARCONTROLLER)
    {
        if (iNumCollisions > 0)
            --iNumCollisions;
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 F0x00890B90 XB1.2.1 ? PC1.2 F0x0060CE90 PC1.1 F0x006FCED0 PC1.0 F0x007C8D10 XB1.0 ?.
void bhkCharacterListener::objectInteractionCallback(hkCharacterProxy* apProxy, const hkCharacterObjectInteractionEvent& arInput, hkCharacterObjectInteractionResult& arOutput)
{
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0088FEE0 XB1.2.1 ? PC1.2 0x006E82E0 PC1.1 0x00718CC0 PC1.0 0x00719FB0 XB1.0 ?.
void bhkCharacterListener::AddSupportHeight(UInt32 aiIndex, float afHeight)
{
    if (SupportHeight[aiIndex] == 1.1754943508222875e-38f)
        SupportHeight[aiIndex] = afHeight;
    else
    {
        afHeight += SupportHeight[aiIndex];
        SupportHeight[aiIndex] = afHeight * 0.5f;
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0088FF20 XB1.2.1 ? PC1.2 0x006E8320 PC1.1 0x00718CF0 PC1.0 0x00719FE0 XB1.0 ?.
void bhkCharacterListener::AddSupportHeight2(hkVector4* apFrontBack, const hkVector4& arPos)
{
    hkVector4 kTarget = arPos;
    hkVector4 diffs[2];
    for (int i = 0; i < 2; i++)
    {
        diffs[i].setSub4(kTarget, apFrontBack[i]);
        diffs[i](2) = 0.0f;
    }
    AddSupportHeight((diffs[0].lengthSquared3() < diffs[1].lengthSquared3()) ? 0 : 1, kTarget.getSimdAt(2));
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00890020 XB1.2.1 0x827987F8 PC1.2 0x006E8420 PC1.1 0x00718DC0 PC1.0 0x0071A0B0 XB1.0 ?.
void bhkCharacterListener::characterInteractionCallback(hkCharacterProxy* apProxy, hkCharacterProxy* apOtherProxy, const hkContactPoint& arContact)
{
    hkVector4 vel = apProxy->getLinearVelocity();
    hkVector4 kDiff;
    kDiff.setSub4(vel, hkVector4::getZero());
    kDiff.setAbs4(kDiff);
    hkVector4 kTolerance;
    kTolerance.setAll(0.01f);
    if (!(kTolerance.compareLessThan4(kDiff) & 7))
        return;
    hkVector4 normal = arContact.getSeparatingNormal();
    normal(2) = 0.0f;
    vel(2) = 0.0f;
    normal.setMul4(normal.lengthInverse3(), normal);
    normal.mul4(vel);
    vel.setAdd4(apOtherProxy->getLinearVelocity(), normal);
    apOtherProxy->setLinearVelocity(vel);
}
