// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkcollide/hkMultiRayShape.obj).
// Layout: hkShape (0xC) + hkArray<Ray> m_rays (+0xC, 32-byte rays) + m_rayPenetrationDistance (+0x18), size 0x1C.
#ifndef HK_SDK_PHYSICS_HKCOLLIDE_SHAPE_MISC_MULTIRAY_HKMULTIRAYSHAPE_H
#define HK_SDK_PHYSICS_HKCOLLIDE_SHAPE_MISC_MULTIRAY_HKMULTIRAYSHAPE_H
#include <hkbase/hkBase.h>
#include <hkmath/hkMath.h>
#include <hkbase/htl/hkArray.h>
#include <hkcollide/shape/hkShape.h>
class hkStatisticsCollector;
extern const hkClass hkMultiRayShapeClass;
// FUNCTION PC1.2.1 0x009299E0 XB1.2.1 ? PC1.2 0x00781D50 PC1.1 0x00816530 PC1.0 0x008164F0 XB1.0 ?.
// Type location src: TDU PDB.
// CLASS hkMultiRayShape. Name src: OR PDB
class hkMultiRayShape : public hkShape
{
	public:
    // Name src: OR PDB
    HK_DECLARE_REFLECTION();
		// Type location src: inferred.
		struct Ray
		{
			HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR( HK_MEMORY_CLASS_COLLIDE, hkMultiRayShape::Ray );
			hkVector4 m_start;  // Name src: FNV PDB
			hkVector4 m_end;  // Name src: FNV PDB
		};
	public:
		hkMultiRayShape( const Ray* rays, int nRays, hkReal rayPenetrationDistance = 0.0f );
		// Name src: OR PDB.
		// FUNCTION PC1.2.1 0x00929960 XB1.2.1 0x8285A718 PC1.2 0x00781CD0 PC1.1 0x008164B0 PC1.0 0x00816470 XB1.0 ?.
		virtual void calcStatistics( hkStatisticsCollector* collector) const;
		// Name src: OR PDB.
		// FUNCTION PC1.2.1 0x00929930 XB1.2.1 ? PC1.2 0x00781CA0 PC1.1 F0x00816480 PC1.0 F0x00816440 XB1.0 ?.
		virtual hkShapeType getType() const;
		// Name src: OR PDB.
		// FUNCTION PC1.2.1 0x00929A30 XB1.2.1 0x8285A8C8 PC1.2 0x00781DA0 PC1.1 0x00816580 PC1.0 0x00816540 XB1.0 ?.
		virtual void getAabb( const hkTransform& localToWorld, hkReal tolerance, hkAabb& out  ) const;
		// Name src: OR PDB.
		// FUNCTION PC1.2.1 0x00929920 XB1.2.1 ? PC1.2 0x00781C90 PC1.1 0x00816470 PC1.0 F0x007F3AD0 XB1.0 ?.
		virtual hkBool castRay( const hkShapeRayCastInput& input, hkShapeRayCastOutput& results ) const;
		// Name src: OR PDB.
		// FUNCTION PC1.2.1 0x00948CA0 XB1.2.1 ? PC1.2 0x00781C80 PC1.1 F0x006FCED0 PC1.0 F0x007C8D10 XB1.0 ?.
		virtual void castRayWithCollector( const hkShapeRayCastInput& input, const hkCdBody& cdBody, hkRayHitCollector& collector ) const;
		// Name src: TDU PDB.
		// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
		inline const hkArray<Ray>& getRays() const{ return m_rays; }
		// Name src: TDU PDB.
		// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
		inline hkReal getRayPenetrationDistance() const{ return m_rayPenetrationDistance; }
	protected:
		hkArray<struct Ray> m_rays;  // Name src: inferred
		hkReal m_rayPenetrationDistance;  // Name src: inferred
	public:
		// Name src: TDU PDB.
		// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
		hkMultiRayShape( hkFinishLoadedObjectFlag flag ) : hkShape(flag), m_rays(flag) { /* 3.1: no m_type member; the game finish function stores only the vtable and refcount. */ }
};
#endif
