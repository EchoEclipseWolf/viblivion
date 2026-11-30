// File src: TDU PDB (d:/eden-prog/games/testdrive/dev/libs/xenon/middleware/havok3.1.1/include/physics/hkcollide/collector/bodypaircollector/hkallcdbodypaircollector.h).

#include <hkcollide/agent/hkCdBody.h>
#include <hkcollide/collector/bodypaircollector/hkAllCdBodyPairCollector.h>
#include <new>


// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008B20F0 XB1.2.1 0x827BF198 PC1.2 0x0070A530 PC1.1 0x007598E0 PC1.0 0x007598E0 XB1.0 ?.
void hkAllCdBodyPairCollector::addCdBodyPair(const hkCdBody& bodyA, const hkCdBody& bodyB)
{
    hkRootCdBodyPair& hit = m_hits.expandOne();
    hit.m_rootCollidableA = bodyA.getRootCollidable();
    hit.m_shapeKeyA = bodyA.getShapeKey();
    hit.m_rootCollidableB = bodyB.getRootCollidable();
    hit.m_shapeKeyB = bodyB.getShapeKey();
}

// FUNCTION PC1.2.1 0x00537690 XB1.2.1 0x8228B400 PC1.2 0x00537570 PC1.1 0x0052C0F0 PC1.0 0x0052C660 XB1.0 ?.
