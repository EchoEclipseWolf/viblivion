// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkcollide/hkSimpleClosestContactCollector.obj).

#include <hkcollide/agent/hkCdPoint.h>
#include <hkcollide/collector/pointcollector/hkSimpleClosestContactCollector.h>

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0093FB00 XB1.2.1 ? PC1.2 0x00797E30 PC1.1 0x00832A30 PC1.0 0x008329B0 XB1.0 ?.
void hkSimpleClosestContactCollector::addCdPoint(const hkCdPoint& event)
{
    if (!m_hasHit || event.m_contact.getDistance() < m_hitPoint.getDistance())
    {
        m_hasHit = true;
        m_hitPoint = event.m_contact;
        m_earlyOutDistance = event.m_contact.getDistance();
    }
}
