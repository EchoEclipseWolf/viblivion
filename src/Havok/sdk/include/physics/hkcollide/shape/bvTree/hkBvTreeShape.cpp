// File src: TDU PDB (d:/eden-prog/games/testdrive/dev/libs/xenon/middleware/havok3.1.1/include/physics/hkcollide/shape/bvtree/hkbvtreeshape.h).

#include <hkbase/debugutil/hkStatisticsCollector.h>
#include <hkcollide/shape/bvTree/hkBvTreeShape.h>

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0092B530 XB1.2.1 ? PC1.2 0x00780880 PC1.1 F0x0081E460 PC1.0 F0x00632E30 XB1.0 ?.
hkShapeType hkBvTreeShape::getType() const { return HK_SHAPE_BV_TREE; }

// FUNCTION PC1.2.1 0x008F0540 XB1.2.1 ? PC1.2 0x00748770 PC1.1 0x007D6F90 PC1.0 0x007D6F50 XB1.0 ?.

// FUNCTION PC1.2.1 0x008F0670 XB1.2.1 ? PC1.2 0x007488A0 PC1.1 0x007D70C0 PC1.0 0x007D7080 XB1.0 ?.

// Name src: OR PDB; exe hkBvTreeShape vtable slot 1.
// FUNCTION PC1.2.1 0x0092B540 XB1.2.1 0x8284E270 PC1.2 0x00783860 PC1.1 0x0081E470 PC1.0 0x0081E3F0 XB1.0 ?.
void hkBvTreeShape::calcStatistics(hkStatisticsCollector* collector) const
{
	collector->beginObject("BvTreeShape", hkStatisticsCollector::MEMORY_SHARED, this);
	collector->addChildObject("Collection", hkStatisticsCollector::MEMORY_SHARED, m_shapeCollection);
	collector->endObject();
}
