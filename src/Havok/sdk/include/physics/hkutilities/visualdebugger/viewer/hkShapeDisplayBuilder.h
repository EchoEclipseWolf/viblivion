// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkutilities/hkShapeDisplayBuilder.obj).
// (viewer): turns hkShapes into display geometries for the visual debugger. Size 0x14: hkReferencedObject (8),
// environment (8), current raw geometry (4); the entity viewers construct it on the stack
// (hkSweptTransformDisplayViewer::entityAddedCallback 0x91ADB0). 1. Name src: Havok 5.
#ifndef HK_SDK_PHYSICS_HKUTILITIES_VISUALDEBUGGER_VIEWER_HKSHAPEDISPLAYBUILDER_H
#define HK_SDK_PHYSICS_HKUTILITIES_VISUALDEBUGGER_VIEWER_HKSHAPEDISPLAYBUILDER_H
#include <hkbase/hkBase.h>
#include <hkmath/hkMath.h>
#include <hkcollide/shape/hkShapeType.h>
#include <hkbase/singleton/hkSingleton.h>
class hkCollidable;
class hkDisplayGeometry;
class hkShape;
class hkTransform;

// Type location src: TDU PDB.
class hkShapeDisplayBuilder : public hkReferencedObject
{
public:
    HK_DECLARE_CLASS_ALLOCATOR(HK_MEMORY_CLASS_VDB)
    // Type location src: inferred.
    struct hkShapeDisplayBuilderEnvironment
    {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(HK_MEMORY_CLASS_VDB, hkShapeDisplayBuilder::hkShapeDisplayBuilderEnvironment)
        // Name src: OR PDB.
        // FUNCTION PC1.2.1 0x0094A520 XB1.2.1 0x82877628 PC1.2 0x007A28C0 PC1.1 0x0083D560 PC1.0 0x0083D440 XB1.0 ?.
        hkShapeDisplayBuilderEnvironment();
        int m_spherePhiRes;  // Name src: inferred
        int m_sphereThetaRes;  // Name src: inferred
    };
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0094A530 XB1.2.1 0x82877638 PC1.2 0x007A28D0 PC1.1 0x0083D570 PC1.0 0x0083D450 XB1.0 ?.
    hkShapeDisplayBuilder(const hkShapeDisplayBuilderEnvironment& env);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0094B7E0 XB1.2.1 0x82878AB0 PC1.2 0x007A3C30 PC1.1 0x0083E830 PC1.0 0x0083E6C0 XB1.0 ?.
    void buildDisplayGeometries(const hkShape* shape, hkArray<hkDisplayGeometry*>& displayGeometries);
    // Name src: OR PDB; 3.1 body decoded from 0x0094A630: the.
    // FUNCTION PC1.2.1 0x0094A630 XB1.2.1 0x82877840 PC1.2 0x007A2A80 PC1.1 0x0083D680 PC1.0 0x0083D510 XB1.0 ?.
    void buildShapeDisplay(const hkShape* shape, const hkTransform& transform, hkArray<hkDisplayGeometry*>& displayGeometries);
    // Name src: TDU PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE void resetCurrentRawGeometry() { m_currentGeometry = HK_NULL; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0094A560 XB1.2.1 0x828776E8 PC1.2 0x007A2930 PC1.1 0x0083D5A0 PC1.0 0x0083D480 XB1.0 ?.
    hkDisplayGeometry* getCurrentRawGeometry(hkArray<hkDisplayGeometry*>& displayGeometries);
protected:
    hkShapeDisplayBuilderEnvironment m_environment;  // Name src: inferred
    hkDisplayGeometry* m_currentGeometry;  // Name src: inferred
};

// Registry of user shape display builders. Name src: TDU PDB.
// Type location src: inferred.
class hkUserShapeDisplayBuilder : public hkSingleton<hkUserShapeDisplayBuilder>
{
public:
    HK_DECLARE_CLASS_ALLOCATOR(HK_MEMORY_CLASS_SINGLETON)
    typedef void (HK_CALL *ShapeBuilderFunction)(const hkShape* shape, const hkTransform& transform, hkArray<hkDisplayGeometry*>& displayGeometries, hkShapeDisplayBuilder* builder);
    // Name src: TDU PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE hkUserShapeDisplayBuilder() {}
    void registerUserShapeDisplayBuilder(ShapeBuilderFunction f, hkShapeType type);
    // Type location src: inferred.
    struct UserShapeBuilder
    {
        ShapeBuilderFunction f;  // Name src: FNV PDB
        hkShapeType type;  // Name src: FNV PDB
    };
    hkArray<UserShapeBuilder> m_userShapeBuilders;  // +0x08. Name src: inferred
};


#endif
