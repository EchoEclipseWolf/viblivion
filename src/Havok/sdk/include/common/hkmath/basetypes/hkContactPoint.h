// File src: OR PDB (W:/Altar/Oblivion/Sources/Havok/sdk/include/common/hkmath/basetypes/hkContactPoint.h).
#ifndef HK_SDK_COMMON_HKMATH_BASETYPES_HKCONTACTPOINT_H
#define HK_SDK_COMMON_HKMATH_BASETYPES_HKCONTACTPOINT_H
#include <hkbase/hkBase.h>
#include <hkmath/hkMath.h>
struct hkInternalClassMember;

// Type location src: FNV PDB.
// CLASS hkContactPoint. Name src: TDU PDB
class hkContactPoint
{
public:
	HK_DECLARE_REFLECTION();
private:
	friend class hkMultiSphereTriangleAgent;
	friend class bhkCapsuleShape;
	friend class hkCapsuleCapsuleAgent;
	friend class hkCapsuleTriangleAgent;
	friend class hkHeightFieldAgent;
	friend class hkHeightFieldRayForwardingCollector;
	friend class hkSphereBoxAgent;
	friend class hkSphereCapsuleAgent;
	friend class hkSphereSphereAgent;
	friend class hkSphereTriangleAgent;
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE hkVector4& getPosition() { return m_position; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE const hkVector4& getPosition() const { return m_position; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE void setPosition(const hkVector4& v) { m_position = v; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE const hkVector4& getNormal() const { return m_separatingNormal; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE hkVector4& getSeparatingNormal() { return m_separatingNormal; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE const hkVector4& getSeparatingNormal() const { return m_separatingNormal; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE void setSeparatingNormal(const hkVector4& v) { m_separatingNormal = v; }
    void setSeparatingNormal(const hkVector4&, float);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE void setNormal(const hkVector4& n);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE float getDistance() const { return m_separatingNormal(3); }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008F7000 XB1.2.1 ? PC1.2 0x0074F200 PC1.1 0x007E8EE0 PC1.0 0x007E8DF0 XB1.0 ?.
    hkSimdReal getDistanceSimdReal() const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE void setDistance(float d) { m_separatingNormal(3) = d; }
    void set(const hkVector4&, const hkVector4&, float);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE hkContactPoint() {}
protected:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(HK_MEMORY_CLASS_COLLIDE, hkContactPoint)
    hkVector4 m_position;  // +0x0
    hkVector4 m_separatingNormal;  // +0x10. Name src: OR PDB
};


#include <hkmath/basetypes/hkContactPoint.inl>

#endif
