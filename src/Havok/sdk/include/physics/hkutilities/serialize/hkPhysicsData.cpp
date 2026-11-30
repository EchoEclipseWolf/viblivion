// File src: TDU PDB (d:/eden-prog/games/testdrive/dev/libs/xenon/middleware/havok3.1.1/include/physics/hkutilities/serialize/hkphysicsdata.h).

#include <hkbase/class/hkFinishLoadedObjectFlag.h>
#include <hkbase/class/hkInternalClassMember.h>
#include <hkbase/debugutil/hkMonitorStream.h>
#include <hkbase/debugutil/hkStatisticsCollector.h>
#include <hkdynamics/world/hkPhysicsSystem.h>
#include <hkdynamics/world/hkWorld.h>
#include <hkdynamics/world/hkWorldCinfo.h>
#include <hkutilities/serialize/hkPhysicsData.h>

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0090F080 XB1.2.1 ? PC1.2 0x00767300 PC1.1 0x00800FB0 PC1.0 0x00800E20 XB1.0 ?.
hkPhysicsData::hkPhysicsData()
{
    m_worldCinfo = 0;
}

// FUNCTION PC1.2.1 0x0090F1D0 XB1.2.1 0x82831890 PC1.2 0x00767450 PC1.1 0x00801100 PC1.0 0x00800F70 XB1.0 ?.

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0090F0B0 XB1.2.1 0x828316B0 PC1.2 0x00767330 PC1.1 0x00800FE0 PC1.0 0x00800E50 XB1.0 ?.
void hkPhysicsData::populateFromWorld(const hkWorld* world)
{
    if (!m_worldCinfo)
    {
        m_worldCinfo = new hkWorldCinfo();
    }
    world->getCinfo(*m_worldCinfo);
    m_systems.pushBack(world->getWorldAsOneSystem());
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0090F130 XB1.2.1 0x82831778 PC1.2 0x007673B0 PC1.1 0x00801060 PC1.0 0x00800ED0 XB1.0 ?.
hkPhysicsData::~hkPhysicsData()
{
    if (m_worldCinfo)
    {
        m_worldCinfo->removeReference();
    }
    for (int i = 0; i < m_systems.m_size; ++i)
    {
        m_systems.m_data[i]->removeReference();
    }
}
