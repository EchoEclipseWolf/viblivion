// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkutilities/hkWorldMemoryViewer.obj).

#include <hkdynamics/world/hkWorld.h>
#include <hkutilities/visualdebugger/viewer/hkWorldMemoryViewer.h>
#include <hkvisualize/hkDebugDisplayHandler.h>
#include <hkvisualize/hkProcessFactory.h>

// Name src: TDU PDB.
// FUNCTION PC1.2.1 - XB1.2.1 0x8283DC58 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
inline hkWorldMemoryViewer::hkWorldMemoryViewer(const hkArray<hkProcessContext*>& contexts)
    : hkWorldViewerBase(contexts), m_collector(500000)
{
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00918D10 XB1.2.1 0x8283DCD8 PC1.2 0x00771010 PC1.1 0x0080AA20 PC1.0 0x0080A920 XB1.0 ?.
hkProcess* hkWorldMemoryViewer::create(const hkArray<hkProcessContext*>& contexts)
{
    return new hkWorldMemoryViewer(contexts);
}

// GLOBAL PC1.2.1 0x00BA8410 XB1.2.1 ? PC1.2 0x00B9CE10 PC1.1 0x00B67490 PC1.0 0x00B4D810 XB1.0 ?. Name src: OR PDB
int hkWorldMemoryViewer::m_tag;

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00918CF0 XB1.2.1 ? PC1.2 F0x00770FF0 PC1.1 0x0080AA00 PC1.0 0x0080A900 XB1.0 ?.
int hkWorldMemoryViewer::getProcessTag()
{
    return m_tag;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00918D60 XB1.2.1 0x8283DDD0 PC1.2 0x007710A0 PC1.1 0x0080AA70 PC1.0 0x0080A970 XB1.0 ?.
void hkWorldMemoryViewer::step(float frameTimeInMs)
{
    m_collector.reset();
    m_collector.beginSnapshot(hkStatisticsCollector::MEMORY_ALL);

    for (int w = 0; w < m_context->m_worlds.getSize(); ++w)
    {
        hkWorld* world = m_context->m_worlds[w];
        m_collector.addChildObject("World", hkStatisticsCollector::MEMORY_ENGINE, world);
    }
    m_collector.endSnapshot();

    if (m_collector.getDataStream())
    {
        m_displayHandler->sendMemStatsDump(m_collector.getDataStream(), m_collector.getDataStreamSize());
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00918DF0 XB1.2.1 0x8283DEB8 PC1.2 0x00771130 PC1.1 0x0080AB00 PC1.0 0x0080AA00 XB1.0 ?.
void hkWorldMemoryViewer::registerViewer()
{
    m_tag = hkProcessFactory::getInstance().registerProcess(getName(), create);
}
// FUNCTION PC1.2.1 0x00918E10 XB1.2.1 0x8283DEF8 PC1.2 0x00771150 PC1.1 0x0080AB20 PC1.0 0x0080AA20 XB1.0 ?.
// FUNCTION PC1.2.1 0x00918D00 XB1.2.1 0x8283DCD0 PC1.2 F0x00771000 PC1.1 0x0080AA10 PC1.0 0x0080A910 XB1.0 ?.

void hkWorldMemoryViewer::init()
{
    if (m_context)
    {
        for (int i = 0; i < m_context->m_worlds.getSize(); i++)
        {
            worldAddedCallback(m_context->m_worlds[i]);
        }
    }
}
