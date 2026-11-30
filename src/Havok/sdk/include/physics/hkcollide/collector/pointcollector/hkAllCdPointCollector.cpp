// File src: TDU PDB (d:/eden-prog/games/testdrive/dev/libs/xenon/middleware/havok3.1.1/include/physics/hkcollide/collector/pointcollector/hkallcdpointcollector.h).

#include <hkbase/htl/hkAlgorithm.h>
#include <hkcollide/agent/hkCdBody.h>
#include <hkcollide/agent/hkCdPoint.h>
#include <hkcollide/collector/pointcollector/hkAllCdPointCollector.h>
#include <new>

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008AF6D0 XB1.2.1 0x827B8398 PC1.2 0x00707B20 PC1.1 0x00757000 PC1.0 0x00757020 XB1.0 ?.
void hkAllCdPointCollector::addCdPoint(const hkCdPoint& event)
{
    hkRootCdPoint& hit = m_hits.expandOne();
    hit.m_contact = event.m_contact;
    hit.m_rootCollidableA = event.m_cdBodyA.getRootCollidable();
    hit.m_shapeKeyA = event.m_cdBodyA.getShapeKey();
    hit.m_rootCollidableB = event.m_cdBodyB.getRootCollidable();
    hit.m_shapeKeyB = event.m_cdBodyB.getShapeKey();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008AF890 XB1.2.1 0x827B8608 PC1.2 0x00707CE0 PC1.1 0x007571C0 PC1.0 0x007571E0 XB1.0 ?.
void hkAllCdPointCollector::sortHits()
{
    hkAlgorithm::quickSort(m_hits.begin(), m_hits.getSize());
}

// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x008AF760 XB1.2.1 ? PC1.2 0x00707BB0 PC1.1 0x00757090 PC1.0 0x007570B0 XB1.0 ?.
template void HK_CALL hkAlgorithm::quickSortRecursive<hkRootCdPoint, hkAlgorithm::less<hkRootCdPoint> >(hkRootCdPoint*, int, int, hkAlgorithm::less<hkRootCdPoint>);
