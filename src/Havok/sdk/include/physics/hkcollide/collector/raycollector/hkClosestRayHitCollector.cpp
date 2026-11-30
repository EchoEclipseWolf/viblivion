// File src: TDU PDB (d:/eden-prog/games/testdrive/dev/libs/xenon/middleware/havok3.1.1/include/physics/hkcollide/collector/raycollector/hkclosestrayhitcollector.h).

#include <hkbase/debugutil/hkMonitorStream.h>
#include <hkbase/debugutil/hkStatisticsCollector.h>
#include <hkcollide/agent/hkCdBody.h>
#include <hkcollide/collector/raycollector/hkClosestRayHitCollector.h>
#include <hkcollide/shape/hkShapeRayCastOutput.h>

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008B1AB0 XB1.2.1 0x827B6C68 PC1.2 0x00709EF0 PC1.1 0x007592A0 PC1.0 0x007592A0 XB1.0 ?.
void hkClosestRayHitCollector::addRayHit(const hkCdBody& cdBody, const hkShapeRayCastOutput& hitInfo)
{
    if (hitInfo.m_hitFraction < m_rayHit.m_hitFraction)
    {
        *(__m128*)&m_rayHit.m_normal = *(const __m128*)&hitInfo.m_normal;
        m_rayHit.m_shapeKey = hitInfo.m_shapeKey;
        m_rayHit.m_hitFraction = hitInfo.m_hitFraction;
        m_rayHit.m_rootCollidable = cdBody.getRootCollidable();
        m_earlyOutHitFraction = hitInfo.m_hitFraction;
    }
}

