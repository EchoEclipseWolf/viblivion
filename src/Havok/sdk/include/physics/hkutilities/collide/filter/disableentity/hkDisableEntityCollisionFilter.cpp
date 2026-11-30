// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkutilities/hkDisableEntityCollisionFilter.obj).

#include <hkdynamics/entity/hkEntity.h>
#include <hkutilities/collide/filter/disableentity/hkDisableEntityCollisionFilter.h>

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00927A80 XB1.2.1 ? PC1.2 0x0077FDC0 PC1.1 0x008145D0 PC1.0 0x00814560 XB1.0 ?.
hkBool hkDisableEntityCollisionFilter::isCollisionEnabled(const hkCollidable& a, const hkCollidable& b) const
{
    for (int i = 0; i < m_disabledEntities.m_size; ++i)
    {
        const hkCollidable* stored = m_disabledEntities.m_data[i]->getCollidable();
        if (stored == &a || stored == &b)
            return false;
    }
    return true;
}

// Name src: TDU PDB.
// FUNCTION PC1.2.1 0x00927AD0 XB1.2.1 ? PC1.2 0x0077FE10 PC1.1 0x00814620 PC1.0 0x008145B0 XB1.0 ?.
hkBool hkDisableEntityCollisionFilter::removeEntityFromFilter(hkEntity* entity)
{
    if (!entity)
        return false;
    for (int i = 0; i < m_disabledEntities.m_size; ++i)
    {
        if (m_disabledEntities.m_data[i] == entity)
        {
            m_disabledEntities.removeAt(i);
            return true;
        }
    }
    return false;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00927B30 XB1.2.1 ? PC1.2 0x0077FE70 PC1.1 0x00814680 PC1.0 0x00814610 XB1.0 ?.
void hkDisableEntityCollisionFilter::entityRemovedCallback(hkEntity* entity)
{
    if (entity)
    {
        removeEntityFromFilter(entity);
        entity->removeEntityListener(this);
    }
}

// FUNCTION PC1.2.1 0x00927B60 XB1.2.1 ? PC1.2 0x0077FEA0 PC1.1 0x008146B0 PC1.0 0x00814640 XB1.0 ?.
hkDisableEntityCollisionFilter::hkDisableEntityCollisionFilter(hkFinishLoadedObjectFlag flag)
    : hkCollisionFilter(flag)
{
}

// FUNCTION PC1.2.1 0x00927C70 XB1.2.1 ? PC1.2 0x0077FFB0 PC1.1 0x008147C0 PC1.0 0x00814750 XB1.0 ?.
hkDisableEntityCollisionFilter::~hkDisableEntityCollisionFilter()
{
    hkEntityListener* listener = this;
    for (int i = 0; i < m_disabledEntities.m_size; ++i)
    {
        hkEntity* entity = m_disabledEntities.m_data[i];
        int index = -1;
        for (int j = 0; j < entity->getEntityListeners().m_size; ++j)
        {
            if (entity->getEntityListeners().m_data[j] == listener)
            {
                index = j;
                break;
            }
        }
        if (index >= 0)
            entity->removeEntityListener(listener);
    }
}

// FUNCTION PC1.2.1 0x00927D50 XB1.2.1 ? PC1.2 0x00780090 PC1.1 0x008148A0 PC1.0 0x00814830 XB1.0 ?.

// FUNCTION PC1.2.1 0x00927BD0 XB1.2.1 ? PC1.2 0x0077FF10 PC1.1 0x00814720 PC1.0 0x008146B0 XB1.0 ?.

// FUNCTION PC1.2.1 0x00927BE0 XB1.2.1 ? PC1.2 F0x0077F7F0 PC1.1 0x00814730 PC1.0 0x008146C0 XB1.0 ?.

// FUNCTION PC1.2.1 0x00927BF0 XB1.2.1 ? PC1.2 0x0077FF30 PC1.1 0x00814740 PC1.0 0x008146D0 XB1.0 ?.

// Name src: EXE.
// FUNCTION PC1.2.1 F0x009266A0 XB1.2.1 ? PC1.2 F0x00742380 PC1.1 F0x004C06E0 PC1.0 F0x00465800 XB1.0 ?.
void hkDisableEntityCollisionFilter::entityDeletedCallback(class hkEntity *)
{
}

// Name src: TDU PDB.
// FUNCTION PC1.2.1 F0x00927A70 XB1.2.1 ? PC1.2 F0x0077FDB0 PC1.1 F0x0074CB80 PC1.0 F0x0074CBB0 XB1.0 ?.
hkBool hkDisableEntityCollisionFilter::isCollisionEnabled(const hkCollisionInput& input, const hkCdBody& a, const hkCdBody& b, const hkShapeCollection& shape, unsigned int key) const
{
    return true;
}

// Name src: TDU PDB.
// FUNCTION PC1.2.1 F0x00899390 XB1.2.1 ? PC1.2 F0x0077F690 PC1.1 F0x0074CB90 PC1.0 F0x0074CBC0 XB1.0 ?.
hkBool hkDisableEntityCollisionFilter::isCollisionEnabled(const hkShapeRayCastInput& input, const hkShapeCollection& shape, unsigned int key) const
{
    return true;
}

// Name src: TDU PDB.
// FUNCTION PC1.2.1 F0x00899380 XB1.2.1 ? PC1.2 F0x006F17E0 PC1.1 F0x0074CB70 PC1.0 F0x00813E60 XB1.0 ?.
hkBool hkDisableEntityCollisionFilter::isCollisionEnabled(const hkWorldRayCastInput& input, const hkCollidable& collidable) const
{
    return true;
}
