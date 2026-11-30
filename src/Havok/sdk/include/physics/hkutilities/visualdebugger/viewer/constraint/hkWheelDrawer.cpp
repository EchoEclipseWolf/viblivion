// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkutilities/hkWheelDrawer.obj).

#include <hkdynamics/constraint/bilateral/wheel/hkWheelConstraintData.h>
#include <hkdynamics/constraint/hkConstraintInstance.h>
#include <hkutilities/visualdebugger/viewer/constraint/hkWheelDrawer.h>
#include <hkvisualize/hkDebugDisplayHandler.h>
#include <hkvisualize/type/hkColor.h>

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0094EA10 XB1.2.1 0x8287C088 PC1.2 0x007A6DB0 PC1.1 0x00841A30 PC1.0 0x00841910 XB1.0 ?.
void hkWheelDrawer::drawConstraint(hkConstraintInstance* constraint, hkDebugDisplayHandler* displayHandler, int tag)
{
    hkWheelConstraintData* wheel = static_cast<hkWheelConstraintData*>(constraint->getData());

    m_primitiveDrawer.setDisplayHandler(displayHandler);

    {
        hkTransform refLocalToWorld;
        hkTransform attLocalToWorld;
        updateCommonParameters(constraint, refLocalToWorld, attLocalToWorld);

        m_bodyBWPivot.setTransformedPos(refLocalToWorld, wheel->m_basisB.m_pivot);
        m_bodyAWPivot.setTransformedPos(attLocalToWorld, wheel->m_basisA.m_pivot);
    }

    drawBodyFrames(tag);
    drawPivots(tag);

    displayHandler->displayLine(m_bodyAWPivot, m_bodyBWPivot, hkColor::RED, tag);

    hkVector4 suspensionAxis;
    suspensionAxis.setRotatedDir(m_RB, wheel->m_basisB.m_suspensionAxis);

    {
        hkVector4 p1;
        hkVector4 p2;
        p1.setMul4(-0.5f * m_lineLength, suspensionAxis);
        p1.add4(m_bodyBWPivot);
        p2.setMul4(0.5f * m_lineLength, suspensionAxis);
        p2.add4(m_bodyBWPivot);
        displayHandler->displayLine(p1, p2, hkColor::GREEN, tag);
    }

    {
        hkVector4 p1;
        hkVector4 start;
        hkVector4 end;
        hkReal suspensionMin = wheel->m_suspensionMinLimit;
        hkReal suspensionMax = wheel->m_suspensionMaxLimit;

        hkVector4 perpSuspension;
        perpSuspension.setRotatedDir(m_RB, wheel->m_basisB.m_perpToSuspensionAxis);

        p1.setMul4(suspensionMax, suspensionAxis);
        p1.add4(m_bodyBWPivot);
        start.setMul4(0.1f * m_lineLength, perpSuspension);
        start.add4(p1);
        end.setMul4(-0.1f * m_lineLength, perpSuspension);
        end.add4(p1);
        displayHandler->displayLine(start, end, hkColor::WHITE, tag);

        p1.setMul4(suspensionMin, suspensionAxis);
        p1.add4(m_bodyBWPivot);
        start.setMul4(0.1f * m_lineLength, perpSuspension);
        start.add4(p1);
        end.setMul4(-0.1f * m_lineLength, perpSuspension);
        end.add4(p1);
        displayHandler->displayLine(start, end, hkColor::WHITE, tag);
    }

    {
        hkVector4 p1;
        hkVector4 p2;
        hkVector4 steeringAxis;
        steeringAxis.setRotatedDir(m_RB, wheel->m_basisB.m_steeringAxis);
        p1.setMul4(-0.5f * m_lineLength, steeringAxis);
        p1.add4(m_bodyBWPivot);
        p2.setMul4(0.5f * m_lineLength, steeringAxis);
        p2.add4(m_bodyBWPivot);
        displayHandler->displayLine(p1, p2, hkColor::YELLOW, tag);
    }

    {
        hkVector4 p1;
        hkVector4 p2;
        hkVector4 axle;
        axle.setRotatedDir(m_RA, wheel->m_basisA.m_axle);
        p1.setMul4(-0.5f * m_lineLength, axle);
        p1.add4(m_bodyAWPivot);
        p2.setMul4(0.5f * m_lineLength, axle);
        p2.add4(m_bodyAWPivot);
        displayHandler->displayLine(p1, p2, hkColor::BLUE, tag);
    }
}
