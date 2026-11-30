// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkutilities/hkConstrainedSystemFilter.obj).

#include <hkdynamics/constraint/hkConstraintData.h>
#include <hkdynamics/constraint/hkConstraintInstance.h>
#include <hkdynamics/entity/hkRigidBody.h>
#include <hkutilities/collide/filter/constrainedsystem/hkConstrainedSystemFilter.h>

// FUNCTION PC1.2.1 0x00927D80 XB1.2.1 ? PC1.2 0x007800C0 PC1.1 0x008148D0 PC1.0 0x00814860 XB1.0 ?.
hkConstrainedSystemFilter::~hkConstrainedSystemFilter()
{
    if (m_otherFilter)
        m_otherFilter->removeReference();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00927DE0 XB1.2.1 ? PC1.2 0x00780120 PC1.1 0x00814930 PC1.0 0x008148C0 XB1.0 ?.
hkBool hkConstrainedSystemFilter::isCollisionEnabled(const hkCollisionInput& input, const hkCdBody& bodyA, const hkCdBody& bodyB, const hkShapeCollection& collection, unsigned int key) const
{
    return !m_otherFilter || m_otherFilter->isCollisionEnabled(input, bodyA, bodyB, collection, key);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00927E30 XB1.2.1 ? PC1.2 0x00780170 PC1.1 0x00814980 PC1.0 0x00814910 XB1.0 ?.
hkBool hkConstrainedSystemFilter::isCollisionEnabled(const hkShapeRayCastInput& input, const hkShapeCollection& collection, unsigned int key) const
{
    return !m_otherFilter || m_otherFilter->isCollisionEnabled(input, collection, key);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00927E70 XB1.2.1 ? PC1.2 0x007801B0 PC1.1 0x008149C0 PC1.0 0x00814950 XB1.0 ?.
hkBool hkConstrainedSystemFilter::isCollisionEnabled(const hkWorldRayCastInput& input, const hkCollidable& collidable) const
{
    return !m_otherFilter || m_otherFilter->isCollisionEnabled(input, collidable);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00927F00 XB1.2.1 ? PC1.2 0x00780240 PC1.1 0x00814A50 PC1.0 0x008149E0 XB1.0 ?.
hkBool hkConstrainedSystemFilter::isCollisionEnabled(const hkCollidable& a, const hkCollidable& b) const
{
    hkEntity* rigidBodyA = hkGetRigidBody(&a);
    hkEntity* rigidBodyB = hkGetRigidBody(&b);

    if (m_otherFilter && !m_otherFilter->isCollisionEnabled(a, b))
        return false;

    if (!rigidBodyA || !rigidBodyB)
        return true;

    const hkEntity* thisRigidBody;
    const hkEntity* otherRigidBody;
    if (rigidBodyA->getNumConstraints() > rigidBodyB->getNumConstraints())
    {
        thisRigidBody = rigidBodyB;
        otherRigidBody = rigidBodyA;
    }
    else
    {
        thisRigidBody = rigidBodyA;
        otherRigidBody = rigidBodyB;
    }
    const int numConstraints = thisRigidBody->getNumConstraints();

    for (int c = 0; c < numConstraints; ++c)
    {
        const hkConstraintInstance* constraint = thisRigidBody->getConstraint(c);
        if (constraint && constraint->getData()->getType() != 11 &&
            (constraint->m_entities[0] == otherRigidBody || constraint->m_entities[1] == otherRigidBody))
        {
            return false;
        }
    }
    return true;
}

// FUNCTION PC1.2.1 0x00927ED0 XB1.2.1 ? PC1.2 0x00780210 PC1.1 0x00814A20 PC1.0 0x008149B0 XB1.0 ?.

// FUNCTION PC1.2.1 0x00927EB0 XB1.2.1 ? PC1.2 0x007801F0 PC1.1 0x00814A00 PC1.0 0x00814990 XB1.0 ?.

// FUNCTION PC1.2.1 0x00927EC0 XB1.2.1 ? PC1.2 0x00780200 PC1.1 0x00814A10 PC1.0 0x008149A0 XB1.0 ?.
