// File src: TDU PDB (d:/eden-prog/games/testdrive/dev/libs/xenon/middleware/havok3.1.1/include/physics/hkdynamics/world/hkworldobject.h).

#include <hkbase/class/hkFinishLoadedObjectFlag.h>
#include <hkbase/class/hkInternalClassMember.h>
#include <hkbase/debugutil/hkMonitorStream.h>
#include <hkbase/debugutil/hkStatisticsCollector.h>
#include <hkcollide/agent/hkCollidable.h>
#include <hkcollide/shape/hkShape.h>
#include <hkdynamics/common/hkProperty.h>
#include <hkdynamics/world/hkMultiThreadLock.h>
#include <hkdynamics/world/hkWorld.h>
#include <hkdynamics/world/hkWorldObject.h>

// Every hkdynamics caller (actions, entities) calls these copies.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008BC720 XB1.2.1 ? PC1.2 0x00714AD0 PC1.1 0x0078DD60 PC1.0 0x0078DFB0 XB1.0 ?.
void hkWorldObject::addReference()
{
	hkReferencedObject::addReference();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008BC730 XB1.2.1 0x827CD380 PC1.2 0x00714AE0 PC1.1 0x0078DD70 PC1.0 0x0078DFC0 XB1.0 ?.
void hkWorldObject::removeReference()
{
	hkReferencedObject::removeReference();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008BC710 XB1.2.1 ? PC1.2 0x00709AA0 PC1.1 0x004039F0 PC1.0 0x00758EC0 XB1.0 ?.
hkWorldOperation::Result hkWorldObject::setShape(hkShape* shape)
{
    return hkWorldOperation::DONE;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008BC750 XB1.2.1 0x827CD3B8 PC1.2 0x00714B00 PC1.1 0x0078DD90 PC1.0 0x0078DFE0 XB1.0 ?.
void hkWorldObject::addProperty(hkUint32 key, hkPropertyValue value)
{
    for (int i = 0; i < m_properties.m_size; ++i)
    {
        if (m_properties.m_data[i].m_key == key)
        {
            return;
        }
    }
    hkProperty& property = m_properties.expandOne();
    property.m_value = value;
    property.m_key = key;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008BC7B0 XB1.2.1 0x827CD448 PC1.2 0x00714B60 PC1.1 0x0078DDF0 PC1.0 0x0078E040 XB1.0 ?.
hkPropertyValue hkWorldObject::removeProperty(hkUint32 key)
{
    for (int i = 0; i < m_properties.m_size; ++i)
    {
        if (m_properties.m_data[i].m_key == key)
        {
            const hkProperty found = m_properties.m_data[i];
            m_properties.removeAtAndCopy(i);
            return found.m_value;
        }
    }
    hkPropertyValue result;
    result.m_data = 0;
    return result;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008BC8F0 XB1.2.1 0x827CD5C8 PC1.2 0x00714CA0 PC1.1 0x0078DF30 PC1.0 0x0078E180 XB1.0 ?.
hkWorldObject::hkWorldObject(const hkShape* shape, hkWorldObject::BroadPhaseType broadPhaseType)
    : m_world(0),
      m_userData(0),
      m_name(0),
      m_collidable(shape, 0, broadPhaseType),
      m_properties()
{
    m_collidable.setOwner(this);
    if (shape != 0 && shape->m_memSizeAndFlags != 0)
    {
        ++const_cast<hkShape*>(shape)->m_referenceCount;
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008A9E50 XB1.2.1 0x827B67F0 PC1.2 0x00702260 PC1.1 0x00751700 PC1.0 0x00751710 XB1.0 ?.
void hkWorldObject::copyProperties(hkWorldObject* otherObj)
{
    m_properties = otherObj->m_properties;
    hkPropertyValue* value = 0;
    for (int i = 0; i < m_properties.m_size; ++i)
    {
        if (m_properties.m_data[i].m_key == 0x1140)
        {
            value = &m_properties.m_data[i].m_value;
            break;
        }
    }
    if (value)
    {
        unsigned char* bytes = reinterpret_cast<unsigned char*>(value);
        bytes[0] = 0xfd;
        bytes[1] = 0;
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008BC870 XB1.2.1 0x827CD4F8 PC1.2 0x00714C20 PC1.1 0x0078DEB0 PC1.0 0x0078E100 XB1.0 ?.
void hkWorldObject::calcStatistics(hkStatisticsCollector* collector) const
{
	collector->addChildObject("Shape", hkStatisticsCollector::MEMORY_SHARED, m_collidable.getShape());
	collector->addArray("CollAgtPtr", hkStatisticsCollector::MEMORY_RUNTIME, m_collidable.m_collisionEntries);
	collector->addArray("Properties", hkStatisticsCollector::MEMORY_ENGINE, m_properties);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008A66A0 XB1.2.1 0x827B08A8 PC1.2 0x006FEA30 PC1.1 0x0073FDF0 PC1.0 0x0073FF80 XB1.0 ?.
hkWorldObject::~hkWorldObject()
{
	if (m_collidable.getShape())
	{
		const_cast<hkShape*>(m_collidable.getShape())->removeReference();
	}
}

// FUNCTION PC1.2.1 0x008A6DE0 XB1.2.1 0x827B11C8 PC1.2 0x006FF170 PC1.1 0x00740530 PC1.0 0x007406C0 XB1.0 ?.
