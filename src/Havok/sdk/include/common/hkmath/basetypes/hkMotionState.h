// File src: OR PDB (W:/Altar/Oblivion/Sources/Havok/sdk/include/common/hkmath/basetypes/hkMotionState.h).
// x86 size 0xB0.
#ifndef HK_MATH_MOTION_STATE_H
#define HK_MATH_MOTION_STATE_H
#include <hkmath/linear/hkSweptTransform.h>
HK_CLASSALIGN16(class) hkMotionState
{
public:
	HK_DECLARE_REFLECTION();
private:
public:
	HK_FORCE_INLINE hkMotionState();
	void initMotionState(const hkVector4& position, const hkQuaternion& rotation);
	hkMotionState& operator=(const hkMotionState& other);
	HK_FORCE_INLINE const hkTransform& getTransform() const;
	HK_FORCE_INLINE hkTransform& getTransform();
	HK_FORCE_INLINE hkSweptTransform& getSweptTransform();
	HK_FORCE_INLINE const hkSweptTransform& getSweptTransform() const;
protected:
	hkTransform m_transform;
	hkSweptTransform m_sweptTransform;
public:
	hkVector4 m_deltaAngle;
	hkReal m_objectRadius;
	hkReal m_maxLinearVelocity;
	hkReal m_maxAngularVelocity;
	hkUint16 m_deactivationClass;
	hkUint16 m_deactivationCounter;
};
HK_COMPILE_TIME_ASSERT(sizeof(hkMotionState) == 0xB0);
#include <hkmath/basetypes/hkMotionState.inl>

#endif
