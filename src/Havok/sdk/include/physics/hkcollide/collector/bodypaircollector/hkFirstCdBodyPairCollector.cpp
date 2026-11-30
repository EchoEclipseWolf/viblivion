// File src: OR PDB (W:/Altar/Oblivion/Sources/Havok/sdk/include/physics/hkcollide/collector/bodypaircollector/hkFirstCdBodyPairCollector.h).

#include <hkcollide/agent/hkCdBody.h>
#include <hkcollide/collector/bodypaircollector/hkFirstCdBodyPairCollector.h>

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x0088D8D0 XB1.2.1 ? PC1.2 F0x00536A00 PC1.1 0x00704EB0 PC1.0 0x00705100 XB1.0 ?.
// FUNCTION PC1.2.1 0x008CDE90 XB1.2.1 ? PC1.2 0x00726160 PC1.1 0x0079F010 PC1.0 0x0079F270 XB1.0 ?.
void hkFirstCdBodyPairCollector::addCdBodyPair(
    const hkCdBody& bodyA, const hkCdBody& bodyB)
{
    m_cdBodyPair.m_rootCollidableA = bodyA.getRootCollidable();
    m_cdBodyPair.m_shapeKeyA = bodyA.getShapeKey();

    m_cdBodyPair.m_rootCollidableB = bodyB.getRootCollidable();
    m_cdBodyPair.m_shapeKeyB = bodyB.getShapeKey();

    m_earlyOut = true;
}

