// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkutilities/hkPairwiseCollisionFilter.obj).

#include <hkcollide/agent/hkCollidable.h>
#include <hkdynamics/entity/hkEntity.h>
#include <hkutilities/collide/filter/pairwise/hkPairwiseCollisionFilter.h>

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00927370 XB1.2.1 ? PC1.2 0x0077F6A0 PC1.1 0x00813F20 PC1.0 0x00813E80 XB1.0 ?.
hkBool hkPairwiseCollisionFilter::isCollisionEnabled(const hkCollidable& a, const hkCollidable& b) const
{
    hkEntity* entityA = static_cast<hkEntity*>(a.getOwner());
    hkEntity* entityB = static_cast<hkEntity*>(b.getOwner());
    CollisionPair pair(entityA, entityB);
    return m_disabledPairs.indexOf(pair) < 0;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x009273D0 XB1.2.1 ? PC1.2 0x0077F700 PC1.1 0x00813F80 PC1.0 0x00813EE0 XB1.0 ?.
void hkPairwiseCollisionFilter::entityRemovedCallback(hkEntity* entity)
{
    int i = 0;
    while (i < m_disabledPairs.getSize())
    {
        if (m_disabledPairs[i].m_a == entity || m_disabledPairs[i].m_b == entity)
        {
            m_disabledPairs.removeAt(i);
        }
        else
        {
            ++i;
        }
    }
    entity->removeEntityListener(this);
}

// FUNCTION PC1.2.1 0x00927650 XB1.2.1 ? PC1.2 0x0077F990 PC1.1 0x00814200 PC1.0 0x00814160 XB1.0 ?.

// FUNCTION PC1.2.1 0x009274A0 XB1.2.1 ? PC1.2 0x0077F7E0 PC1.1 0x00814050 PC1.0 0x00813FB0 XB1.0 ?.

// FUNCTION PC1.2.1 0x009274B0 XB1.2.1 ? PC1.2 0x0077F7F0 PC1.1 0x00814060 PC1.0 0x00813FC0 XB1.0 ?.

// FUNCTION PC1.2.1 0x009274C0 XB1.2.1 ? PC1.2 0x0077F800 PC1.1 0x00814070 PC1.0 0x00813FD0 XB1.0 ?.

// FUNCTION PC1.2.1 0x00927430 XB1.2.1 ? PC1.2 0x0077F770 PC1.1 0x00813FE0 PC1.0 0x00813F40 XB1.0 ?.
hkPairwiseCollisionFilter::hkPairwiseCollisionFilter(hkFinishLoadedObjectFlag flag) : hkCollisionFilter(flag)
{
}
// FUNCTION PC1.2.1 0x00927540 XB1.2.1 ? PC1.2 0x0077F880 PC1.1 0x008140F0 PC1.0 0x00814050 XB1.0 ?.
hkPairwiseCollisionFilter::~hkPairwiseCollisionFilter()
{
    for (int i = 0; i < m_disabledPairs.getSize(); ++i)
    {
        if (m_disabledPairs[i].m_a->getEntityListeners().indexOf(this) >= 0)
        {
            m_disabledPairs[i].m_a->removeEntityListener(this);
        }
        if (m_disabledPairs[i].m_b->getEntityListeners().indexOf(this) >= 0)
        {
            m_disabledPairs[i].m_b->removeEntityListener(this);
        }
    }
}

// Name src: EXE.
// FUNCTION PC1.2.1 F0x009266A0 XB1.2.1 ? PC1.2 F0x00742380 PC1.1 F0x004C06E0 PC1.0 F0x00465800 XB1.0 ?.
void hkPairwiseCollisionFilter::entityDeletedCallback(hkEntity*)
{
}
