// File src: OR PDB (W:/Altar/Oblivion/Sources/Havok/sdk/include/physics/hkcollide/shape/hkShapeRayCastInput.h).
#ifndef HK_SDK_PHYSICS_HKCOLLIDE_SHAPE_HKSHAPERAYCASTINPUT_H
#define HK_SDK_PHYSICS_HKCOLLIDE_SHAPE_HKSHAPERAYCASTINPUT_H
#include <hkbase/hkBase.h>
#include <hkmath/hkMath.h>
struct hkInternalClassMember;
class hkRayShapeCollectionFilter;

// Type location src: TDU PDB.
// CLASS hkShapeRayCastInput. Name src: TDU PDB
struct hkShapeRayCastInput
{
public:
	HK_DECLARE_REFLECTION();
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE hkShapeRayCastInput();
    hkVector4 m_from;  // +0x0. Name src: OR PDB
    hkVector4 m_to;  // +0x10. Name src: OR PDB
    unsigned int m_filterInfo;  // +0x20. Name src: OR PDB
    const hkRayShapeCollectionFilter* m_rayShapeCollectionFilter;  // +0x24. Name src: OR PDB
};


#include <hkcollide/shape/hkShapeRayCastInput.inl>

#endif
