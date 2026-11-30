// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkutilities/hkConvexRadiusBuilder.obj).
// Builds display geometry for the convex radius of shapes.
#ifndef HK_SDK_PHYSICS_HKUTILITIES_VISUALDEBUGGER_VIEWER_COLLIDE_HKCONVEXRADIUSBUILDER_H
#define HK_SDK_PHYSICS_HKUTILITIES_VISUALDEBUGGER_VIEWER_COLLIDE_HKCONVEXRADIUSBUILDER_H
#include <hkbase/hkBase.h>
#include <hkmath/hkMath.h>
#include <hkbase/singleton/hkSingleton.h>
#include <hkcollide/shape/hkShapeType.h>
class hkCollidable;
class hkDisplayGeometry;
class hkShape;

// Type location src: TDU PDB.
class hkConvexRadiusBuilder : public hkReferencedObject
{
	public:
		HK_DECLARE_CLASS_ALLOCATOR(HK_MEMORY_CLASS_VDB);
		// Type location src: inferred.
		struct hkConvexRadiusBuilderEnvironment
		{
			// Name src: OR PDB.
			// FUNCTION PC1.2.1 0x0094B840 XB1.2.1 ? PC1.2 0x007A3C90 PC1.1 0x0083E890 PC1.0 0x0083E720 XB1.0 ?.
			hkConvexRadiusBuilderEnvironment();
			float m_minVisibleRadius;  // Name src: inferred
		};
		// Name src: OR PDB.
		// FUNCTION PC1.2.1 F0x0094B880 XB1.2.1 ? PC1.2 F0x007A2900 PC1.1 F0x0083E8D0 PC1.0 F0x0083E760 XB1.0 ?.
		hkConvexRadiusBuilder(const hkConvexRadiusBuilderEnvironment& env);
		// Name src: OR PDB.
		// FUNCTION PC1.2.1 0x0094CC50 XB1.2.1 0x82879D78 PC1.2 0x007A4FF0 PC1.1 0x0083FC90 PC1.0 0x0083FB70 XB1.0 ?.
		void buildDisplayGeometries(const hkShape* shape, hkArray<hkDisplayGeometry*>& displayGeometries);
		// Name src: OR PDB; 3.1 body decoded from 0x0094BE00 (jump table.
		// FUNCTION PC1.2.1 0x0094BE00 XB1.2.1 0x828791D8 PC1.2 0x007A41A0 PC1.1 0x0083EE40 PC1.0 0x0083ED20 XB1.0 ?.
		void buildShapeDisplay(const hkShape* shape, const hkTransform& transform, hkArray<hkDisplayGeometry*>& displayGeometries);
		// Name src: TDU PDB.
		// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
		HK_FORCE_INLINE void resetCurrentRawGeometry() { m_currentGeometry = HK_NULL; }
	protected:
		hkConvexRadiusBuilderEnvironment m_environment;  // Name src: inferred
		hkDisplayGeometry* m_currentGeometry;  // Name src: inferred
};

/* Name src: Havok */
// Type location src: inferred.
class hkUserConvexRadiusBuilder : public hkSingleton<hkUserConvexRadiusBuilder>
{
public:
    HK_DECLARE_CLASS_ALLOCATOR(HK_MEMORY_CLASS_SINGLETON)
    typedef void (HK_CALL *ConvexRadiusBuilderFunction)(const hkShape* shape, const hkTransform& transform, hkArray<hkDisplayGeometry*>& displayGeometries, hkConvexRadiusBuilder* builder);
    // Name src: TDU PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE hkUserConvexRadiusBuilder() {}
    void registerUserConvexRadiusDisplayBuilder(ConvexRadiusBuilderFunction f, hkShapeType type);
    // Type location src: inferred.
    struct UserShapeBuilder
    {
        ConvexRadiusBuilderFunction f;  // Name src: FNV PDB
        hkShapeType type;  // Name src: FNV PDB
    };
    hkArray<UserShapeBuilder> m_userConvexRadiusBuilders;  // +0x08. Name src: inferred
};


#endif
