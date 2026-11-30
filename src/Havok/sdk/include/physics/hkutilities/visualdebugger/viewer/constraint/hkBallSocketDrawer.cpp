// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkutilities/hkBallSocketDrawer.obj).

#include <hkdynamics/constraint/bilateral/ballandsocket/hkBallAndSocketConstraintData.h>
#include <hkdynamics/constraint/hkConstraintInstance.h>
#include <hkutilities/visualdebugger/viewer/constraint/hkBallSocketDrawer.h>
#include <hkvisualize/hkDebugDisplayHandler.h>
#include <hkvisualize/type/hkColor.h>

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0094F610 XB1.2.1 0x8287CDA0 PC1.2 0x007A79B0 PC1.1 0x00842630 PC1.0 0x00842510 XB1.0 ?.
void hkBallSocketDrawer::drawConstraint(hkConstraintInstance* constraint, hkDebugDisplayHandler* displayHandler, int tag)
{
    hkBallAndSocketConstraintData* ballSocket = static_cast<hkBallAndSocketConstraintData*>(constraint->getData());

    m_primitiveDrawer.setDisplayHandler(displayHandler);

    {
        hkTransform refLocalToWorld;
        hkTransform attLocalToWorld;
        updateCommonParameters(constraint, refLocalToWorld, attLocalToWorld);

        m_bodyBWPivot.setTransformedPos(refLocalToWorld, ballSocket->m_pivotInB);
        m_bodyAWPivot.setTransformedPos(attLocalToWorld, ballSocket->m_pivotInA);
    }

    drawPivots(tag);
    drawBodyFrames(tag);

    displayHandler->displayLine(m_bodyAWPivot, m_bodyBWPivot, hkColor::RED, tag);
}
