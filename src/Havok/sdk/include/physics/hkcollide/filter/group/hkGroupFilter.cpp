// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkcollide/hkGroupFilter.obj).

#include <hkcollide/agent/hkCollidable.h>
#include <hkcollide/agent/hkCollisionInput.h>
#include <hkcollide/castutil/hkWorldRayCastInput.h>
#include <hkcollide/dispatch/hkCollisionDispatcher.h>
#include <hkcollide/filter/group/hkGroupFilter.h>
#include <hkcollide/shape/bvTree/hkBvTreeShape.h>
#include <hkcollide/shape/hkShapeRayCastInput.h>

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0092A2E0 XB1.2.1 ? PC1.2 0x00782620 PC1.1 0x00816E20 PC1.0 0x00816DE0 XB1.0 ?.
hkBool hkGroupFilter::isCollisionEnabled(
    unsigned int infoA, unsigned int infoB) const
{
    unsigned int zeroIfSameSystemGroup = (infoA ^ infoB) & 0xffff0000;
    if (zeroIfSameSystemGroup == 0)
    {
        if ((infoA & 0xffff0000) != 0)
        {
            int idA = (infoA >> 5) & 0x1f;
            int dontCollideB = (infoB >> 10) & 0x1f;
            if (idA == dontCollideB)
            {
                return false;
            }

            int idB = (infoB >> 5) & 0x1f;
            int dontCollideA = (infoA >> 10) & 0x1f;
            if (idB == dontCollideA)
            {
                return false;
            }
            return true;
        }
    }

    unsigned int f = 0x1f;
    unsigned int layerBitsA = m_collisionLookupTable[infoA & f];
    unsigned int layerBitsB = (unsigned int)(1 << (infoB & f));
    return 0 != (layerBitsA & layerBitsB);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0092A3B0 XB1.2.1 ? PC1.2 0x007826E0 PC1.1 0x00816EE0 PC1.0 0x00816EA0 XB1.0 ?.
hkBool hkGroupFilter::isCollisionEnabled(const hkCollidable& a, const hkCollidable& b) const
{
    return isCollisionEnabled(a.getCollisionFilterInfo(), b.getCollisionFilterInfo());
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0092A3E0 XB1.2.1 0x8285B3F0 PC1.2 0x00782710 PC1.1 0x00816F10 PC1.0 0x00816ED0 XB1.0 ?.
hkBool hkGroupFilter::isCollisionEnabled(const hkCollisionInput& input, const hkCdBody& bodyA, const hkCdBody& bodyB, const hkShapeCollection& collectionB, unsigned int keyB) const
{
    unsigned int infoB = collectionB.getCollisionFilterInfo(keyB);
    unsigned int infoA;
    if (bodyA.getShapeKey() == 0xffffffff)
    {
        infoA = bodyA.getRootCollidable()->getCollisionFilterInfo();
    }
    else
    {
        const hkCdBody* p = bodyA.getParent();
        while (1)
        {
            hkShapeType type = p->getShape()->getType();
            unsigned int alt = input.m_dispatcher->m_hasAlternateType[type];
            hkBool isCOLLECTION = hkBool((alt >> HK_SHAPE_COLLECTION) & 1);
            if (isCOLLECTION)
            {
                infoA = static_cast<const hkShapeCollection*>(p->getShape())->getCollisionFilterInfo(bodyA.getShapeKey());
                break;
            }
            hkBool isBV_TREE = hkBool((alt >> HK_SHAPE_BV_TREE) & 1);
            if (isBV_TREE)
            {
                infoA = static_cast<const hkBvTreeShape*>(p->getShape())->m_shapeCollection->getCollisionFilterInfo(bodyA.getShapeKey());
                break;
            }
            hkBool isMS = hkBool((alt >> 11) & 1);
            if (isMS)
            {
                infoA = bodyA.getRootCollidable()->getCollisionFilterInfo();
                break;
            }
            p = p->getParent();
            if (!p)
            {
                infoA = 0;
                break;
            }
        }
    }
    return isCollisionEnabled(infoA, infoB);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0092A350 XB1.2.1 0x8285B380 PC1.2 0x00782690 PC1.1 0x00816E90 PC1.0 0x00816E50 XB1.0 ?.
hkBool hkGroupFilter::isCollisionEnabled(const hkShapeRayCastInput& input, const hkShapeCollection& collection, unsigned int key) const
{
    unsigned int infoB = collection.getCollisionFilterInfo(key);
    return isCollisionEnabled(input.m_filterInfo, infoB);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0092A4B0 XB1.2.1 ? PC1.2 0x007827E0 PC1.1 0x00816FE0 PC1.0 0x00816FA0 XB1.0 ?.
hkBool hkGroupFilter::isCollisionEnabled(const hkWorldRayCastInput& input, const hkCollidable& collidable) const
{
    return isCollisionEnabled(input.m_filterInfo, collidable.getCollisionFilterInfo());
}
