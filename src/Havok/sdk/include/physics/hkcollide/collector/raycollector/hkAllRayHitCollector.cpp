// File src: TDU PDB (d:/eden-prog/games/testdrive/dev/libs/xenon/middleware/havok3.1.1/include/physics/hkcollide/collector/raycollector/hkallrayhitcollector.h).

#include <hkbase/htl/hkAlgorithm.h>
#include <hkcollide/agent/hkCdBody.h>
#include <hkcollide/collector/raycollector/hkAllRayHitCollector.h>
#include <hkcollide/shape/hkShapeRayCastOutput.h>
#include <new>

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008B22F0 XB1.2.1 0x827BF498 PC1.2 0x0070A730 PC1.1 0x00759AE0 PC1.0 0x00759AF0 XB1.0 ?.
void hkAllRayHitCollector::sortHits()
{
    hkAlgorithm::quickSort(m_hits.begin(), m_hits.getSize());
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008B2190 XB1.2.1 0x827BF2B0 PC1.2 0x0070A5D0 PC1.1 0x00759980 PC1.0 0x00759990 XB1.0 ?.
void hkAllRayHitCollector::addRayHit(const hkCdBody& cdBody, const hkShapeRayCastOutput& hitInfo)
{
    hkWorldRayCastOutput& hit = m_hits.expandOne();
    hit.m_normal = hitInfo.m_normal;
    hit.m_shapeKey = hitInfo.m_shapeKey;
    hit.m_hitFraction = hitInfo.m_hitFraction;
    hit.m_rootCollidable = cdBody.getRootCollidable();
}

// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x008B21F0 XB1.2.1 0x827BF340 PC1.2 0x0070A630 PC1.1 0x007599E0 PC1.0 0x007599F0 XB1.0 ?.
template void HK_CALL hkAlgorithm::quickSortRecursive<hkWorldRayCastOutput, hkAlgorithm::less<hkWorldRayCastOutput> >(hkWorldRayCastOutput*, int, int, hkAlgorithm::less<hkWorldRayCastOutput>);

// FUNCTION PC1.2.1 0x00539830 XB1.2.1 0x8228E3D0 PC1.2 0x00539880 PC1.1 0x0052E200 PC1.0 0x0052E790 XB1.0 ?.
