// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkutilities/hkPrismaticDrawer.obj).

#include <hkdynamics/constraint/bilateral/prismatic/hkPrismaticConstraintData.h>
#include <hkdynamics/constraint/hkConstraintInstance.h>
#include <hkutilities/visualdebugger/viewer/constraint/hkPrismaticDrawer.h>
#include <hkvisualize/hkDebugDisplayHandler.h>
#include <hkvisualize/type/hkColor.h>

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0094EEE0 XB1.2.1 0x8287C5D8 PC1.2 0x007A7280 PC1.1 0x00841F00 PC1.0 0x00841DE0 XB1.0 ?.
void hkPrismaticDrawer::drawConstraint(hkConstraintInstance* constraint, hkDebugDisplayHandler* displayHandler, int tag)
{
    hkPrismaticConstraintData* prismatic = static_cast<hkPrismaticConstraintData*>(constraint->getData());

    m_primitiveDrawer.setDisplayHandler(displayHandler);

    {
        hkTransform refLocalToWorld;
        hkTransform attLocalToWorld;
        updateCommonParameters(constraint, refLocalToWorld, attLocalToWorld);

        m_bodyBWPivot.setTransformedPos(refLocalToWorld, prismatic->m_basisB.m_pivot);
        m_bodyAWPivot.setTransformedPos(attLocalToWorld, prismatic->m_basisA.m_pivot);
    }

    drawPivots(tag);
    drawBodyFrames(tag);

    hkVector4 axisInWorld;
    axisInWorld.setRotatedDir(m_RB, prismatic->m_basisB.m_shaft);
    hkVector4 axisPerpInWorld;
    axisPerpInWorld.setRotatedDir(m_RB, prismatic->m_basisB.m_perpToShaft);

    displayHandler->displayLine(m_bodyAWPivot, m_bodyBWPivot, hkColor::RED, tag);

    {
        hkVector4 startAxis;
        hkVector4 endAxis;
        if (prismatic->m_maxLimit != 3.402823466e+38F)
        {
            endAxis.setMul4(prismatic->m_maxLimit, axisInWorld);
            endAxis.add4(m_bodyBWPivot);
            startAxis.setMul4(prismatic->m_minLimit, axisInWorld);
            startAxis.add4(m_bodyBWPivot);
            displayHandler->displayLine(startAxis, endAxis, hkColor::rgbFromFloats(0.0f, 0.5f, 1.0f, 1.0f), tag);
        }
        else
        {
            endAxis.setMul4(m_lineLength, axisInWorld);
            endAxis.add4(m_bodyBWPivot);
            startAxis.setMul4(-m_lineLength, axisInWorld);
            startAxis.add4(m_bodyBWPivot);
            displayHandler->displayLine(startAxis, endAxis, hkColor::rgbFromFloats(0.0f, 0.5f, 1.0f, 1.0f), tag);
        }
    }

    {
        hkVector4 startLine;
        hkVector4 endLine;
        hkVector4 center;
        hkVector4 temp;

        hkReal minLimit = prismatic->m_minLimit;
        hkReal maxLimit = prismatic->m_maxLimit;

        temp.setMul4(minLimit, axisInWorld);
        center.setAdd4(m_bodyBWPivot, temp);
        temp.setMul4(0.5f * m_lineLength, axisPerpInWorld);
        startLine.setAdd4(center, temp);
        temp.setMul4(-0.5f * m_lineLength, axisPerpInWorld);
        endLine.setAdd4(center, temp);
        displayHandler->displayLine(startLine, endLine, hkColor::WHITE, tag);

        temp.setMul4(maxLimit, axisInWorld);
        center.setAdd4(m_bodyBWPivot, temp);
        temp.setMul4(0.5f * m_lineLength, axisPerpInWorld);
        startLine.setAdd4(center, temp);
        temp.setMul4(-0.5f * m_lineLength, axisPerpInWorld);
        endLine.setAdd4(center, temp);
        displayHandler->displayLine(startLine, endLine, hkColor::WHITE, tag);
    }
}
