// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkutilities/hkHingeDrawer.obj).

#include <hkdynamics/constraint/bilateral/hinge/hkHingeConstraintData.h>
#include <hkdynamics/constraint/hkConstraintInstance.h>
#include <hkutilities/visualdebugger/viewer/constraint/hkHingeDrawer.h>
#include <hkvisualize/hkDebugDisplayHandler.h>
#include <hkvisualize/type/hkColor.h>

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0094F4E0 XB1.2.1 0x8287CC40 PC1.2 0x007A7880 PC1.1 0x00842500 PC1.0 0x008423E0 XB1.0 ?.
void hkHingeDrawer::drawConstraint(hkConstraintInstance* constraint, hkDebugDisplayHandler* displayHandler, int tag)
{
    hkHingeConstraintData* hinge = static_cast<hkHingeConstraintData*>(constraint->getData());

    m_primitiveDrawer.setDisplayHandler(displayHandler);

    {
        hkTransform refLocalToWorld;
        hkTransform attLocalToWorld;
        updateCommonParameters(constraint, refLocalToWorld, attLocalToWorld);

        m_bodyBWPivot.setTransformedPos(refLocalToWorld, hinge->m_basisB.m_pivot);
        m_bodyAWPivot.setTransformedPos(attLocalToWorld, hinge->m_basisA.m_pivot);
    }

    drawBodyFrames(tag);
    drawPivots(tag);

    displayHandler->displayLine(m_bodyAWPivot, m_bodyBWPivot, hkColor::RED, tag);

    {
        hkVector4 axisInWorld;
        axisInWorld.setRotatedDir(m_RB, hinge->m_basisB.m_axle);

        hkVector4 startAxis, endAxis;
        endAxis.setMul4(.5f * m_lineLength, axisInWorld);
        endAxis.add4(m_bodyBWPivot);
        startAxis.setMul4(-.5f * m_lineLength, axisInWorld);
        startAxis.add4(m_bodyBWPivot);

        displayHandler->displayLine(startAxis, endAxis, hkColor::rgbFromFloats(0.f, .5f, 1.f, 1.f), tag);
    }
}
