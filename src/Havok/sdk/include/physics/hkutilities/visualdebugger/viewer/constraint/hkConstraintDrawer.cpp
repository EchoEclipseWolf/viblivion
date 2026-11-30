// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkutilities/hkConstraintDrawer.obj).

#include <hkdynamics/constraint/hkConstraintInstance.h>
#include <hkdynamics/entity/hkRigidBody.h>
#include <hkutilities/visualdebugger/viewer/constraint/hkConstraintDrawer.h>
#include <hkvisualize/type/hkColor.h>

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0094CEF0 XB1.2.1 0x8287A090 PC1.2 0x007A5290 PC1.1 0x0083FF30 PC1.0 0x0083FE10 XB1.0 ?.
hkConstraintDrawer::hkConstraintDrawer()
{
    m_coneSize = 2.0f;
    m_planeSize = 2.0f;
    m_numSegments = 24;
    m_pivotSize = 0.5f;
    m_arcRadius = 3.0f;
    m_lineLength = 5.0f;
    m_arrowSize = 1.5f;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0094CF30 XB1.2.1 0x8287A110 PC1.2 0x007A52D0 PC1.1 0x0083FF70 PC1.0 0x0083FE50 XB1.0 ?.
void hkConstraintDrawer::drawPivots(int tag)
{
    m_primitiveDrawer.displayOrientedPoint(m_bodyAWPivot, m_RA, .25f, hkColor::RED, tag);
    m_primitiveDrawer.displayOrientedPoint(m_bodyBWPivot, m_RB, .25f, hkColor::WHITE, tag);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0094CF80 XB1.2.1 0x8287A178 PC1.2 0x007A5320 PC1.1 0x0083FFC0 PC1.0 0x0083FEA0 XB1.0 ?.
void hkConstraintDrawer::drawBodyFrames(int tag)
{
    hkUint32 yellow, orange, purple;
    yellow = hkColor::rgbFromFloats(1.f, 1.f, 0.f, 1.f);
    orange = hkColor::rgbFromFloats(1.f, .5f, 0.f, 1.f);
    purple = hkColor::rgbFromFloats(1.f, 0.f, 1.f, 1.f);

    hkVector4 Ax = m_RA.getColumn(0);
    hkVector4 Ay = m_RA.getColumn(1);
    hkVector4 Az = m_RA.getColumn(2);
    hkVector4 Bx = m_RB.getColumn(0);
    hkVector4 By = m_RB.getColumn(1);
    hkVector4 Bz = m_RB.getColumn(2);

    m_primitiveDrawer.displayArrow(m_bodyAWPos, Ax, Ay, hkColor::RED, m_arrowSize, tag);
    m_primitiveDrawer.displayArrow(m_bodyAWPos, Ay, Az, hkColor::GREEN, m_arrowSize, tag);
    m_primitiveDrawer.displayArrow(m_bodyAWPos, Az, Ax, hkColor::BLUE, m_arrowSize, tag);

    m_primitiveDrawer.displayArrow(m_bodyBWPos, Bx, By, yellow, m_arrowSize, tag);
    m_primitiveDrawer.displayArrow(m_bodyBWPos, By, Bz, orange, m_arrowSize, tag);
    m_primitiveDrawer.displayArrow(m_bodyBWPos, Bz, Bx, purple, m_arrowSize, tag);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0094D100 XB1.2.1 0x8287A338 PC1.2 0x007A54A0 PC1.1 0x00840140 PC1.0 0x00840020 XB1.0 ?.
void hkConstraintDrawer::updateCommonParameters(hkConstraintInstance* constraint, hkTransform& refLocalToWorld, hkTransform& attLocalToWorld)
{
    hkRigidBody* refBody = static_cast<hkRigidBody*>(constraint->m_entities[1]);
    hkRigidBody* attBody = static_cast<hkRigidBody*>(constraint->m_entities[0]);

    refLocalToWorld = refBody->getTransform();
    attLocalToWorld = attBody->getTransform();

    m_RB = refLocalToWorld.getRotation();
    m_RA = attLocalToWorld.getRotation();
    m_bodyBWPos = refLocalToWorld.getTranslation();
    m_bodyAWPos = attLocalToWorld.getTranslation();
}
