// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkutilities/hkPointToPlaneDrawer.obj).

#include <hkdynamics/constraint/bilateral/pointtoplane/hkPointToPlaneConstraintData.h>
#include <hkdynamics/constraint/hkConstraintInstance.h>
#include <hkmath/linear/hkVector4Util.h>
#include <hkutilities/visualdebugger/viewer/constraint/hkPointToPlaneDrawer.h>
#include <hkvisualize/hkDebugDisplayHandler.h>
#include <hkvisualize/type/hkColor.h>

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0094E5C0 XB1.2.1 0x8287BBB0 PC1.2 0x007A6960 PC1.1 0x008415E0 PC1.0 0x008414C0 XB1.0 ?.
void hkPointToPlaneDrawer::drawConstraint(hkConstraintInstance* constraint, hkDebugDisplayHandler* displayHandler, int tag)
{
    hkPointToPlaneConstraintData* plane = static_cast<hkPointToPlaneConstraintData*>(constraint->getData());

    m_primitiveDrawer.setDisplayHandler(displayHandler);

    {
        hkTransform refLocalToWorld;
        hkTransform attLocalToWorld;
        updateCommonParameters(constraint, refLocalToWorld, attLocalToWorld);
        m_bodyBWPivot.setTransformedPos(refLocalToWorld, plane->m_pivotInB);
        m_bodyAWPivot.setTransformedPos(attLocalToWorld, plane->m_pivotInA);
    }

    drawPivots(tag);

    drawBodyFrames(tag);

    {
        hkVector4 perpVec0;
        hkVector4Util::calculatePerpendicularVector(plane->m_planeNormalA, perpVec0);
        hkVector4 perpVec1; perpVec1.setCross(plane->m_planeNormalA, perpVec0);

        hkVector4 lines[6][2];
        for (int coord = 0; coord < 2; coord++)
        {
            for (int i = -1; i <= 1; i++)
            {
                hkVector4 v0 = coord ? perpVec0 : perpVec1;
                hkVector4 v1 = coord ? perpVec1 : perpVec0;
                lines[coord*3 + i + 1][0] = m_bodyAWPivot;
                lines[coord*3 + i + 1][1] = m_bodyAWPivot;
                lines[coord*3 + i + 1][0].addMul4( 2.0f, v0);
                lines[coord*3 + i + 1][1].addMul4(-2.0f, v0);
                lines[coord*3 + i + 1][0].addMul4(hkReal(i) * 1.4f, v1);
                lines[coord*3 + i + 1][1].addMul4(hkReal(i) * 1.4f, v1);
            }
        }

        for (int i = 0; i < 6; i++)
        {
            displayHandler->displayLine(lines[i][0], lines[i][1], hkColor::rgbFromFloats(0.8f, .8f, .8f, 1.0f), tag);
        }
    }

    displayHandler->displayLine(m_bodyBWPivot, m_bodyBWPos, hkColor::rgbFromFloats(0.3f, .3f, .8f, 1.0f), tag);
}
