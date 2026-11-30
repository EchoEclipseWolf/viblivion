// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkcollide/hkCollisionFilterList.obj).

#include <hkcollide/filter/list/hkCollisionFilterList.h>

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0092AF40 XB1.2.1 ? PC1.2 0x00783270 PC1.1 0x00817A70 PC1.0 0x00817A20 XB1.0 ?.
hkBool hkCollisionFilterList::isCollisionEnabled(const hkCollidable& a, const hkCollidable& b) const
{
    for (int i = m_collisionFilters.m_size - 1; i >= 0; --i)
    {
        if (!m_collisionFilters.m_data[i]->isCollisionEnabled(a, b))
            return false;
    }
    return true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0092AF90 XB1.2.1 ? PC1.2 0x007832C0 PC1.1 0x00817AC0 PC1.0 0x00817A70 XB1.0 ?.
hkBool hkCollisionFilterList::isCollisionEnabled(const hkCollisionInput& input, const hkCdBody& a, const hkCdBody& b, const hkShapeCollection& c, unsigned int key) const
{
    for (int i = m_collisionFilters.m_size - 1; i >= 0; --i)
    {
        if (!m_collisionFilters.m_data[i]->isCollisionEnabled(input, a, b, c, key))
            return false;
    }
    return true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0092AFF0 XB1.2.1 ? PC1.2 0x00783320 PC1.1 0x00817B20 PC1.0 0x00817AD0 XB1.0 ?.
hkBool hkCollisionFilterList::isCollisionEnabled(const hkShapeRayCastInput& input, const hkShapeCollection& container, unsigned int key) const
{
    for (int i = m_collisionFilters.m_size - 1; i >= 0; --i)
    {
        if (!m_collisionFilters.m_data[i]->isCollisionEnabled(input, container, key))
            return false;
    }
    return true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0092B050 XB1.2.1 ? PC1.2 0x00783380 PC1.1 0x00817B80 PC1.0 0x00817B30 XB1.0 ?.
hkBool hkCollisionFilterList::isCollisionEnabled(const hkWorldRayCastInput& input, const hkCollidable& collidable) const
{
    for (int i = m_collisionFilters.m_size - 1; i >= 0; --i)
    {
        if (!m_collisionFilters.m_data[i]->isCollisionEnabled(input, collidable))
            return false;
    }
    return true;
}

// FUNCTION PC1.2.1 0x0092B110 XB1.2.1 0x8285C690 PC1.2 0x00783440 PC1.1 0x00817C40 PC1.0 0x00817BF0 XB1.0 ?.
hkCollisionFilterList::~hkCollisionFilterList()
{
    for (int i = 0; i < m_collisionFilters.m_size; i++)
        m_collisionFilters.m_data[i]->removeReference();
}

// FUNCTION PC1.2.1 0x0092B1C0 XB1.2.1 0x8285C7B0 PC1.2 0x007834F0 PC1.1 0x00817CF0 PC1.0 0x00817CA0 XB1.0 ?.

// FUNCTION PC1.2.1 0x0092B0A0 XB1.2.1 0x8285C668 PC1.2 0x007833D0 PC1.1 0x00817BD0 PC1.0 0x00817B80 XB1.0 ?.

// FUNCTION PC1.2.1 0x0092B0B0 XB1.2.1 0x8285C670 PC1.2 0x007833E0 PC1.1 0x00817BE0 PC1.0 0x00817B90 XB1.0 ?.
