// File src: OR PDB (W:/Altar/Oblivion/Sources/Havok/sdk/include/physics/hkcollide/shape/mopp/hkMoppFitToleranceRequirements.h).
#ifndef HK_SDK_PHYSICS_HKCOLLIDE_SHAPE_MOPP_HKMOPPFITTOLERANCEREQUIREMENTS_H
#define HK_SDK_PHYSICS_HKCOLLIDE_SHAPE_MOPP_HKMOPPFITTOLERANCEREQUIREMENTS_H
#include <hkbase/hkBase.h>
#include <hkmath/hkMath.h>

// Type location src: TDU PDB.
// CLASS hkMoppFitToleranceRequirements. Name src: TDU PDB
class hkMoppFitToleranceRequirements : public hkReferencedObject
{
public:
    HK_DECLARE_CLASS_ALLOCATOR(HK_MEMORY_CLASS_SHAPE)  /* memory class from directory: verify */
    // FUNCTION PC1.2.1 0x00914340 XB1.2.1 ? PC1.2 0x0076C650 PC1.1 0x00806120 PC1.0 0x00806000 XB1.0 ?.
    hkMoppFitToleranceRequirements();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE void setAbsoluteFitToleranceOfTriangles(float v) { m_absoluteFitToleranceOfTriangles = v; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x009142E0 XB1.2.1 ? PC1.2 0x0076C5F0 PC1.1 F0x00646100 PC1.0 F0x0061BB90 XB1.0 ?.
    float getAbsoluteFitToleranceOfTriangles() const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE void setAbsoluteFitToleranceOfAxisAlignedTriangles(const hkVector4& v) { m_absoluteFitToleranceOfAxisAlignedTriangles = v; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x009142F0 XB1.2.1 ? PC1.2 0x0076C600 PC1.1 0x008060F0 PC1.0 0x00805FD0 XB1.0 ?.
    hkVector4 getAbsoluteFitToleranceOfAxisAlignedTriangles() const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE void setRelativeFitToleranceOfInternalNodes(float v) { m_relativeFitToleranceOfInternalNodes = v; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00914320 XB1.2.1 ? PC1.2 0x0076C630 PC1.1 F0x00646110 PC1.0 F0x004A20D0 XB1.0 ?.
    float getRelativeFitToleranceOfInternalNodes() const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE void setAbsoluteFitToleranceOfInternalNodes(float v) { m_absoluteFitToleranceOfInternalNodes = v; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00914330 XB1.2.1 ? PC1.2 0x0076C640 PC1.1 F0x004A1FA0 PC1.0 F0x004A20E0 XB1.0 ?.
    float getAbsoluteFitToleranceOfInternalNodes() const;
    // No user destructor: the implicit one only restores hkBaseObject's vtable.
    hkVector4 m_absoluteFitToleranceOfAxisAlignedTriangles;  // +0x10. Name src: OR PDB
    float m_relativeFitToleranceOfInternalNodes;  // +0x20. Name src: OR PDB
    float m_absoluteFitToleranceOfInternalNodes;  // +0x24. Name src: OR PDB
    float m_absoluteFitToleranceOfTriangles;  // +0x28. Name src: OR PDB
    hkBool m_useShapeKeys;  // +0x2C. Name src: OR PDB
    hkBool m_enablePrimitiveSplitting;  // +0x2D. Name src: OR PDB
};


#endif
