// File src: OR PDB (W:/Altar/Oblivion/Sources/Havok/sdk/include/physics/hkCollide/shape/trisampledheightfield/hkTriSampledHeightFieldCollection.h).
#ifndef HK_SDK_HKCOLLIDE_SHAPE_TRISAMPLEDHEIGHTFIELD_HKTRISAMPLEDHEIGHTFIELDCOLLECTION_H
#define HK_SDK_HKCOLLIDE_SHAPE_TRISAMPLEDHEIGHTFIELD_HKTRISAMPLEDHEIGHTFIELDCOLLECTION_H
#include <hkbase/hkBase.h>
#include <hkcollide/shape/collection/hkShapeCollection.h>
#include <hkcollide/shape/sampledheightfield/hkSampledHeightFieldShape.h>
#include <hkmath/hkMath.h>
class hkFinishLoadedObjectFlag;
class hkShape;

// Type location src: TDU PDB.
class hkTriSampledHeightFieldCollection : public hkShapeCollection
{
public:
	HK_DECLARE_REFLECTION();
private:
	friend class hkTriSampledHeightFieldBvTreeShape;
public:
    HK_DECLARE_CLASS_ALLOCATOR(HK_MEMORY_CLASS_CDINFO)
    // Type location src: inferred.
    struct DefaultStruct
    {
    public:
    };
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    hkTriSampledHeightFieldCollection(hkFinishLoadedObjectFlag);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008F0C10 XB1.2.1 ? PC1.2 0x00748E40 PC1.1 0x007D7660 PC1.0 0x007D7620 XB1.0 ?.
    hkTriSampledHeightFieldCollection(const hkSampledHeightFieldShape*,float);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    virtual HK_FORCE_INLINE ~hkTriSampledHeightFieldCollection() { const_cast<hkSampledHeightFieldShape*>(m_heightfield)->removeReference(); }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x0092A380 XB1.2.1 ? PC1.2 F0x00725C70 PC1.1 F0x008868F0 PC1.0 F0x00818730 XB1.0 ?.
    virtual unsigned int getFirstKey() const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008F0B50 XB1.2.1 ? PC1.2 0x00748D80 PC1.1 0x007D75A0 PC1.0 0x007D7560 XB1.0 ?.
    virtual unsigned int getNextKey(unsigned int) const;
    virtual const hkShape* getChildShape(unsigned int,char (&)[512]) const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008F0B20 XB1.2.1 ? PC1.2 0x00748D50 PC1.1 0x007D7570 PC1.0 0x007D7530 XB1.0 ?.
    virtual void getAabb(const hkTransform&,float,hkAabb&) const;
    // Name src: Havok.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    inline const hkSampledHeightFieldShape* getHeightFieldShape() const { return m_heightfield; }
protected:
    const hkSampledHeightFieldShape* m_heightfield;  // x64 +0x20. Name src: OR PDB
    float m_radius;  // x64 +0x28. Name src: OR PDB
};

#endif
