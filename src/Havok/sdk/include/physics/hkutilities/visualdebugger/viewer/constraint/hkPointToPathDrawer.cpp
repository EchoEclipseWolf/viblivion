// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkutilities/hkPointToPathDrawer.obj).

#include <hkdynamics/constraint/bilateral/pointtopath/hkParametricCurve.h>
#include <hkdynamics/constraint/bilateral/pointtopath/hkPointToPathConstraintData.h>
#include <hkdynamics/constraint/hkConstraintInstance.h>
#include <hkdynamics/entity/hkRigidBody.h>
#include <hkutilities/visualdebugger/viewer/constraint/hkPointToPathDrawer.h>
#include <hkvisualize/hkDebugDisplayHandler.h>
#include <hkvisualize/type/hkColor.h>

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0094E860 XB1.2.1 0x8287BEA0 PC1.2 0x007A6C00 PC1.1 0x00841880 PC1.0 0x00841760 XB1.0 ?.
void hkPointToPathDrawer::drawConstraint(hkConstraintInstance* constraint, hkDebugDisplayHandler* displayHandler, int tag)
{
    hkPointToPathConstraintData* pointToPath = static_cast<hkPointToPathConstraintData*>(constraint->getData());

    m_primitiveDrawer.setDisplayHandler(displayHandler);

    hkTransform refLocalToWorld;
    hkTransform attLocalToWorld;
    updateCommonParameters(constraint, refLocalToWorld, attLocalToWorld);

    m_bodyBWPivot = refLocalToWorld.getTranslation();
    pointToPath->calcPivot(static_cast<hkRigidBody*>(constraint->m_entities[0])->getTransform(), m_bodyAWPivot);

    drawBodyFrames(tag);
    drawPivots(tag);

    if (pointToPath->getPath() != 0)
    {
        hkTransform refConstraintToWorld;
        refConstraintToWorld.setMul(refLocalToWorld, pointToPath->m_transform_OS_KS[1]);

        hkParametricCurve* curve = pointToPath->getPath();
        if (curve != 0)
        {
            hkArray<hkVector4> points;
            curve->getPointsToDraw(points);

            int size = points.getSize();
            hkVector4 p1;
            hkVector4 p2;
            hkVector4 p;
            for (int i = 1; i < size; ++i)
            {
                p = points[i];
                p1.setTransformedPos(refConstraintToWorld, p);
                p = points[i - 1];
                p2.setTransformedPos(refConstraintToWorld, p);
                displayHandler->displayLine(p1, p2, hkColor::rgbFromFloats(0.0f, 0.25f, 1.0f, 1.0f), tag);
            }
        }
    }
}
