// File src: OR PDB (W:/Altar/Oblivion/Sources/Havok/sdk/include/common/hkvisualize/shape/hkDisplayGeometry.h).
#ifndef HK_SDK_HKVISUALIZE_SHAPE_HKDISPLAYGEOMETRY_H
#define HK_SDK_HKVISUALIZE_SHAPE_HKDISPLAYGEOMETRY_H
#include <hkbase/baseobject/hkReferencedObject.h>
#include <hkbase/hkBase.h>
#include <hkmath/hkMath.h>
#include <hkmath/linear/hkTransform.h>
#include <hkmath/linear/hkVector4.h>
#include <hkvisualize/shape/hkDisplayGeometryTypes.h>
struct hkGeometry;

// Type location src: OR PDB.
class hkDisplayGeometry : public hkReferencedObject
{
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_DECLARE_CLASS_ALLOCATOR(HK_MEMORY_CLASS_DISPLAY)
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE hkDisplayGeometry(hkDisplayGeometryType type);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE hkGeometry* getGeometry();
    // Name src: TDU PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE const hkTransform& getTransform() const;
    // Name src: TDU PDB; body from 5.1 hkDisplayGeometry.inl.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE hkTransform& getTransform();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE hkDisplayGeometryType getType() const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00933DD0 XB1.2.1 0x8284EA08 PC1.2 0x0078C0F0 PC1.1 0x00826D00 PC1.0 0x00826C80 XB1.0 ?.
    virtual ~hkDisplayGeometry();
    virtual void getWireframeGeometry(hkArray<hkVector4>&) = 0;
    virtual void buildGeometry() = 0;
protected:
    hkTransform m_transform;  // x64 +0x10. Name src: OR PDB
    hkGeometry* m_geometry;  // x64 +0x50. Name src: OR PDB
    hkDisplayGeometryType m_type;  // x64 +0x58. Name src: OR PDB
};

#include <hkvisualize/shape/hkDisplayGeometry.inl>

#endif
