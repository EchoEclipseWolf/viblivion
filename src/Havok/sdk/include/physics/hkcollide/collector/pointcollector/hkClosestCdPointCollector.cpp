// File src: TDU PDB (d:/eden-prog/games/testdrive/dev/libs/xenon/middleware/havok3.1.1/include/physics/hkcollide/collector/pointcollector/hkclosestcdpointcollector.h).

#include <hkcollide/agent/hkCdBody.h>
#include <hkcollide/agent/hkCdPoint.h>
#include <hkcollide/collector/pointcollector/hkClosestCdPointCollector.h>

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008CF120 XB1.2.1 0x827E4FB0 PC1.2 0x007273F0 PC1.1 0x007A3050 PC1.0 0x007A31B0 XB1.0 ?.
void hkClosestCdPointCollector::addCdPoint(const hkCdPoint& event)
{
    if (m_hitPoint.m_rootCollidableA == HK_NULL || event.m_contact.getDistance() < m_hitPoint.m_contact.getDistance())
    {
        m_hitPoint.m_contact = event.m_contact;
        m_hitPoint.m_rootCollidableA = event.m_cdBodyA.getRootCollidable();
        m_hitPoint.m_shapeKeyA = event.m_cdBodyA.getShapeKey();
        m_hitPoint.m_rootCollidableB = event.m_cdBodyB.getRootCollidable();
        m_hitPoint.m_shapeKeyB = event.m_cdBodyB.getShapeKey();
        m_earlyOutDistance = event.m_contact.getDistance();
    }
}
