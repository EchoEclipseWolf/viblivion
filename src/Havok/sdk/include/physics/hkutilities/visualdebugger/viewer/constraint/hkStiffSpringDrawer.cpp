// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkutilities/hkStiffSpringDrawer.obj).

#include <hkdynamics/constraint/bilateral/stiffspring/hkStiffSpringConstraintData.h>
#include <hkdynamics/constraint/hkConstraintInstance.h>
#include <hkutilities/visualdebugger/viewer/constraint/hkStiffSpringDrawer.h>
#include <hkvisualize/hkDebugDisplayHandler.h>
#include <hkvisualize/type/hkColor.h>

// Name src: OR PDB; ported from the parked b3/f94ED70.cpp. Draws the spring rest length.
// FUNCTION PC1.2.1 0x0094ED70 XB1.2.1 0x8287C478 PC1.2 0x007A7110 PC1.1 0x00841D90 PC1.0 0x00841C70 XB1.0 ?.
// Draws the spring rest length
// from pivot A towards pivot B and the remaining stretch in red.
void hkStiffSpringDrawer::drawConstraint(hkConstraintInstance* constraint, hkDebugDisplayHandler* displayHandler, int tag)
{
    hkStiffSpringConstraintData* spring = static_cast<hkStiffSpringConstraintData*>(constraint->getData());

    m_primitiveDrawer.setDisplayHandler(displayHandler);

    {
        hkTransform refLocalToWorld;
        hkTransform attLocalToWorld;
        updateCommonParameters(constraint, refLocalToWorld, attLocalToWorld);

        m_bodyBWPivot.setTransformedPos(refLocalToWorld, spring->m_pivotInB);
        m_bodyAWPivot.setTransformedPos(attLocalToWorld, spring->m_pivotInA);
    }

    drawPivots(tag);
    drawBodyFrames(tag);

    {
        hkReal springLength = spring->m_springLength;

        hkVector4 dir;
        dir.setSub4(m_bodyBWPivot, m_bodyAWPivot);
        dir.normalize3();
        dir.setMul4(springLength, dir);
        dir.add4(m_bodyAWPivot);
        displayHandler->displayLine(m_bodyAWPivot, dir, hkColor::rgbFromFloats(0, .5f, 1, 1), tag);
        displayHandler->displayLine(dir, m_bodyBWPivot, hkColor::RED, tag);
    }
}
