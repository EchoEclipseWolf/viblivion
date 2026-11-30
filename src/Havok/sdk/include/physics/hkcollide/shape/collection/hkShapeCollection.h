// File src: OR PDB (W:/Altar/Oblivion/Sources/Havok/sdk/include/physics/hkcollide/shape/collection/hkShapeCollection.h).
#ifndef HK_SDK_PHYSICS_HKCOLLIDE_SHAPE_COLLECTION_HKSHAPECOLLECTION_H
#define HK_SDK_PHYSICS_HKCOLLIDE_SHAPE_COLLECTION_HKSHAPECOLLECTION_H
#include <hkbase/hkBase.h>
#include <hkmath/hkMath.h>
#include <hkcollide/shape/hkShape.h>
class hkCdBody;
class hkFinishLoadedObjectFlag;
struct hkInternalClassMember;
class hkRayHitCollector;
struct hkShapeRayCastInput;
struct hkShapeRayCastOutput;
#include <hkcollide/shape/hkShapeType.h>
class hkStatisticsCollector;

// Type location src: TDU PDB.
// CLASS hkShapeCollection. Name src: TDU PDB
class hkShapeCollection : public hkShape
{
public:
	HK_DECLARE_REFLECTION();
private:
public:
    enum 
    {
        HK_SHAPE_BUFFER_ALIGNMENT = 16, HK_SHAPE_BUFFER_SIZE = 512
    };
    typedef HK_ALIGN16( char ShapeBuffer[HK_SHAPE_BUFFER_SIZE] );
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE hkShapeCollection(hkFinishLoadedObjectFlag flag) : hkShape(flag) {}
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x009156C0 XB1.2.1 0x82839C70 PC1.2 0x0076D9E0 PC1.1 0x00807500 PC1.0 0x008073C0 XB1.0 ?.
    hkShapeCollection();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00915670 XB1.2.1 0x82839BA0 PC1.2 0x0076D990 PC1.1 0x008074B0 PC1.0 0x00807370 XB1.0 ?.
    virtual int getNumChildShapes() const;
    virtual hkShapeKey getFirstKey() const = 0;
    virtual hkShapeKey getNextKey(hkShapeKey oldKey) const = 0;
    virtual const hkShape* getChildShape(hkShapeKey key, hkShapeCollection::ShapeBuffer& buffer) const = 0;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008DB120 XB1.2.1 ? PC1.2 0x00733370 PC1.1 F0x007C4820 PC1.0 F0x007B5DF0 XB1.0 ?.
    virtual unsigned int getCollisionFilterInfo(unsigned int) const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x009156E0 XB1.2.1 0x82839C98 PC1.2 0x0076DA00 PC1.1 0x00807520 PC1.0 0x008073E0 XB1.0 ?.
    virtual hkBool castRay(const hkShapeRayCastInput&, hkShapeRayCastOutput&) const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00915AE0 XB1.2.1 0x8283A270 PC1.2 0x0076DE00 PC1.1 0x00807920 PC1.0 0x008077E0 XB1.0 ?.
    virtual void castRayWithCollector(const hkShapeRayCastInput&, const hkCdBody&, hkRayHitCollector&) const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00915880 XB1.2.1 0x82839F10 PC1.2 0x0076DBA0 PC1.1 0x008076C0 PC1.0 0x00807580 XB1.0 ?.
    virtual void getAabb(const hkTransform&, float, hkAabb&) const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x009159D0 XB1.2.1 0x8283A100 PC1.2 0x0076DCF0 PC1.1 0x00807810 PC1.0 0x008076D0 XB1.0 ?.
    virtual float getMaximumProjection(const hkVector4&) const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x00950D50 XB1.2.1 ? PC1.2 F0x0074C110 PC1.1 F0x0079F5B0 PC1.0 F0x008427E0 XB1.0 ?.
    virtual hkShapeType getType() const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x009156A0 XB1.2.1 0x82839C10 PC1.2 0x0076D9C0 PC1.1 0x008074E0 PC1.0 0x008073A0 XB1.0 ?.
    virtual void calcStatistics(hkStatisticsCollector*) const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    virtual HK_FORCE_INLINE ~hkShapeCollection() {}
    hkBool m_disableWelding;  // +0xC. Name src: OR PDB
};


#endif
