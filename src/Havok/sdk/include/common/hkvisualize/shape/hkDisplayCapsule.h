// File src: OR PDB (W:/Altar/Oblivion/Sources/Havok/sdk/include/common/hkvisualize/shape/hkDisplayCapsule.h).
#ifndef HK_SDK_HKVISUALIZE_SHAPE_HKDISPLAYCAPSULE_H
#define HK_SDK_HKVISUALIZE_SHAPE_HKDISPLAYCAPSULE_H
#include <hkbase/hkBase.h>
#include <hkmath/hkMath.h>
#include <hkmath/linear/hkVector4.h>
#include <hkvisualize/shape/hkDisplayGeometry.h>

// Type location src: FNV PDB.
class hkDisplayCapsule : public hkDisplayGeometry
{
	friend class hkDisplaySerializeOStream;
public:
    HK_DECLARE_CLASS_ALLOCATOR(HK_MEMORY_CLASS_DISPLAY)
    hkDisplayCapsule(hkDisplayCapsule*);
    hkDisplayCapsule(const hkVector4&,const hkVector4&,float,int,int);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008F4100 XB1.2.1 ? PC1.2 0x0074C330 PC1.1 0x007DAAD0 PC1.0 0x007DAA80 XB1.0 ?.
    virtual void buildGeometry();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x009266A0 XB1.2.1 ? PC1.2 F0x00742380 PC1.1 F0x004C06E0 PC1.0 F0x00465800 XB1.0 ?.
    virtual void getWireframeGeometry(hkArray<hkVector4>&);
    // FUNCTION PC1.2.1 F0x008F4050 XB1.2.1 ? PC1.2 F0x007B0950 PC1.1 F0x00840AD0 PC1.0 F0x0080AFF0 XB1.0 ?.
    virtual ~hkDisplayCapsule() {}
protected:
    hkVector4 m_top;  // x64 +0x60. Name src: OR PDB
    hkVector4 m_bottom;  // x64 +0x70. Name src: OR PDB
    float m_radius;  // x64 +0x80. Name src: OR PDB
    int m_numSides;  // x64 +0x84. Name src: OR PDB
    int m_numHeightSegments;  // x64 +0x88. Name src: OR PDB
};

#endif
