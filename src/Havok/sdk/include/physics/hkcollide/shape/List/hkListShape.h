// File src: OR PDB (W:/Altar/Oblivion/Sources/Havok/sdk/include/physics/hkcollide/shape/List/hkListShape.h).
#ifndef HK_SDK_PHYSICS_HKCOLLIDE_SHAPE_LIST_HKLISTSHAPE_H
#define HK_SDK_PHYSICS_HKCOLLIDE_SHAPE_LIST_HKLISTSHAPE_H
#include <hkbase/hkBase.h>
#include <hkmath/hkMath.h>
#include <hkcollide/shape/collection/hkShapeCollection.h>
class hkFinishLoadedObjectFlag;
struct hkInternalClassMember;
class hkShape;
#include <hkcollide/shape/hkShapeType.h>
class hkStatisticsCollector;

// Type location src: OR PDB.
// CLASS hkListShape. Name src: TDU PDB
class hkListShape : public hkShapeCollection
{
public:
	HK_DECLARE_REFLECTION();
private:
public:
    // Type location src: inferred.
    struct ChildInfo
    {
	public:
		HK_DECLARE_REFLECTION();
	public:
    public:
        const hkShape* m_shape;  // +0x0. Name src: OR PDB
        unsigned int m_collisionFilterInfo;  // +0x4. Name src: OR PDB
    };
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    hkListShape(hkFinishLoadedObjectFlag);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008E89D0 XB1.2.1 0x828388B0 PC1.2 0x00740BB0 PC1.1 0x007B6140 PC1.0 0x007B6090 XB1.0 ?.
    hkListShape(const hkShape* const*, int);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008E8A10 XB1.2.1 ? PC1.2 0x00740BF0 PC1.1 0x007B6180 PC1.0 0x007B60D0 XB1.0 ?.
    virtual ~hkListShape();
    virtual const hkShape* getChildShape(hkShapeKey key, hkShapeCollection::ShapeBuffer& buffer) const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    inline const hkShape* getChildShape(int index) const { return m_childInfo.m_data[index].m_shape; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008E8830 XB1.2.1 ? PC1.2 0x00740A10 PC1.1 0x007B5FA0 PC1.0 F0x005300C0 XB1.0 ?.
    virtual int getNumChildShapes() const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x0092A380 XB1.2.1 ? PC1.2 F0x00725C70 PC1.1 F0x008868F0 PC1.0 F0x00818730 XB1.0 ?.
    virtual unsigned int getFirstKey() const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008E8840 XB1.2.1 ? PC1.2 0x00740A20 PC1.1 0x007B5FB0 PC1.0 0x007B5F00 XB1.0 ?.
    virtual unsigned int getNextKey(unsigned int) const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008E8870 XB1.2.1 ? PC1.2 0x00740A50 PC1.1 0x007B5FE0 PC1.0 0x007B5F30 XB1.0 ?.
    virtual unsigned int getCollisionFilterInfo(unsigned int) const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008E8880 XB1.2.1 ? PC1.2 0x00740A60 PC1.1 0x007B5FF0 PC1.0 0x007B5F40 XB1.0 ?.
    void setCollisionFilterInfo(unsigned int, unsigned int);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008E87B0 XB1.2.1 ? PC1.2 0x00740990 PC1.1 0x007B5F20 PC1.0 0x007B5E80 XB1.0 ?.
    virtual void getAabb(const hkTransform&, float, hkAabb&) const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x008E87A0 XB1.2.1 ? PC1.2 F0x00740980 PC1.1 F0x008024D0 PC1.0 F0x00802360 XB1.0 ?.
    virtual hkShapeType getType() const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008E8930 XB1.2.1 0x828387A8 PC1.2 0x00740B10 PC1.1 0x007B60A0 PC1.0 0x007B5FF0 XB1.0 ?.
    virtual void calcStatistics(hkStatisticsCollector*) const;
protected:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008E88A0 XB1.2.1 ? PC1.2 0x00740A80 PC1.1 0x007B6010 PC1.0 0x007B5F60 XB1.0 ?.
    void setShapes(const hkShape* const*, int, const hkUint32*);
public:
    hkArray<hkListShape::ChildInfo> m_childInfo;  // +0x10. Name src: OR PDB
};


// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline hkListShape::hkListShape(hkFinishLoadedObjectFlag flag) : hkShapeCollection(flag), m_childInfo(flag)
{
}

#endif
