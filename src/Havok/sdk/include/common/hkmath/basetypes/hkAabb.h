// File src: OR PDB (W:/Altar/Oblivion/Sources/Havok/sdk/include/common/hkmath/basetypes/hkAabb.h).
#ifndef HK_MATH_AABB_H
#define HK_MATH_AABB_H
#include <hkbase/hkBase.h>
#include <hkmath/linear/hkVector4.h>
HK_CLASSALIGN16(class) hkAabb
{
public:
	HK_DECLARE_REFLECTION();
private:
public:
	// Name src: OR PDB.
	// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
	HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(HK_MEMORY_CLASS_CDINFO, hkAabb)
	HK_FORCE_INLINE hkAabb();
	HK_FORCE_INLINE hkAabb(const hkVector4& min, const hkVector4& max);
	HK_FORCE_INLINE hkBool overlaps(const hkAabb& o) const;
	hkBool isValid() const;
	hkBool contains(const hkAabb& other) const;
	hkVector4 m_min;
	hkVector4 m_max;
};
#include <hkmath/basetypes/hkAabb.inl>

#endif
