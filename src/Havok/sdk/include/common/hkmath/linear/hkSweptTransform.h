// File src: OR PDB (W:/Altar/Oblivion/Sources/Havok/sdk/include/common/hkmath/linear/hkSweptTransform.h).
#ifndef HK_MATH_SWEPT_TRANSFORM_H
#define HK_MATH_SWEPT_TRANSFORM_H
#include <hkmath/linear/hkTransform.h>
HK_CLASSALIGN16(class) hkSweptTransform
{
public:
	HK_DECLARE_REFLECTION();
private:
public:
	// Name src: OR PDB.
	// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
	HK_FORCE_INLINE hkSweptTransform() {}
	HK_FORCE_INLINE hkReal getBaseTime() const;
	HK_FORCE_INLINE hkReal getInvDeltaTime() const;
	HK_FORCE_INLINE hkReal getInterpolationValue(hkReal t) const;
	HK_FORCE_INLINE hkReal getInterpolationValueHiAccuracy(hkReal t, hkReal deltaTimeAddon) const;
	void _approxTransformAt(hkReal time, hkTransform& transformOut) const;
	void approxTransformAt(hkReal time, hkTransform& transformOut) const;
	void initSweptTransform(const hkVector4& position, const hkQuaternion& rotation);
	hkVector4 m_centerOfMass0;
	hkVector4 m_centerOfMass1;
	hkQuaternion m_rotation0;
	hkQuaternion m_rotation1;
	hkVector4 m_centerOfMassLocal;
};
#include <hkmath/linear/hkSweptTransform.inl>

#endif
