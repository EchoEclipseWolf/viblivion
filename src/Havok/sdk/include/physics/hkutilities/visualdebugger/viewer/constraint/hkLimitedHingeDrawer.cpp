// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkutilities/hkLimitedHingeDrawer.obj).

#include <hkdynamics/constraint/bilateral/limitedhinge/hkLimitedHingeConstraintData.h>
#include <hkdynamics/constraint/hkConstraintInstance.h>
#include <hkutilities/visualdebugger/viewer/constraint/hkLimitedHingeDrawer.h>
#include <hkvisualize/hkDebugDisplayHandler.h>
#include <hkvisualize/type/hkColor.h>

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0094F1C0 XB1.2.1 0x8287C8F0 PC1.2 0x007A7560 PC1.1 0x008421E0 PC1.0 0x008420C0 XB1.0 ?.
void hkLimitedHingeDrawer::drawConstraint(hkConstraintInstance* constraint, hkDebugDisplayHandler* displayHandler, int tag)
{
    hkLimitedHingeConstraintData* hinge = static_cast<hkLimitedHingeConstraintData*>(constraint->getData());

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

    hkVector4 axisInWorld;
    axisInWorld.setRotatedDir(m_RB, hinge->m_basisB.m_axle);
    hkVector4 axisPerpInWorld;
    axisPerpInWorld.setRotatedDir(m_RB, hinge->m_basisB.m_perp2FreeAxis);

    displayHandler->displayLine(m_bodyAWPivot, m_bodyBWPivot, hkColor::RED, tag);

    {
        hkVector4 startAxis;
        hkVector4 endAxis;
        endAxis.setMul4(0.5f * m_lineLength, axisInWorld);
        endAxis.add4(m_bodyBWPivot);
        startAxis.setMul4(-0.5f * m_lineLength, axisInWorld);
        startAxis.add4(m_bodyBWPivot);

        displayHandler->displayLine(startAxis, endAxis, hkColor::rgbFromFloats(0.0f, 0.5f, 1.0f, 1.0f), tag);
    }

    {
        hkReal thetaMax = hinge->m_maxAngle;
        hkReal thetaMin = hinge->m_minAngle;

        m_angularLimit.setParameters(1.5f, thetaMin, thetaMax, 24, m_bodyBWPivot, axisInWorld, axisPerpInWorld);

        hkArray<hkDisplayGeometry*> geometry;
        geometry.setSize(1);
        geometry[0] = &m_angularLimit;
        displayHandler->displayGeometry(geometry, hkColor::WHITE, tag);
    }

    {
        hkVector4 start = m_bodyBWPivot;
        hkVector4 end = start;
        end.addMul4(0.5f * m_lineLength, axisPerpInWorld);
        displayHandler->displayLine(start, end, hkColor::YELLOW, tag);

        hkVector4 axisPerpA;
        axisPerpA.setRotatedDir(m_RA, hinge->m_basisA.m_perpToAxle2);
        axisPerpA.normalize3();

        start = m_bodyAWPivot;
        end = start;
        end.addMul4(0.5f * m_lineLength, axisPerpA);
        displayHandler->displayLine(start, end, hkColor::YELLOW, tag);
    }
}
