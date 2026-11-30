// File src: OR PDB (W:/Altar/Oblivion/Sources/Havok/sdk/include/common/hkmath/linear/hkRotation.h).
#ifndef HK_MATH_ROTATION_H
#define HK_MATH_ROTATION_H
#include <hkmath/linear/hkMatrix3.h>
class hkQuaternion;
HK_CLASSALIGN16(class) hkRotation : public hkMatrix3
{
public:
	// Name src: TDU PDB.
	// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
	HK_FORCE_INLINE hkRotation() {}
	// Name src: TDU PDB.
	// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
	HK_FORCE_INLINE hkRotation(const hkRotation& o) : hkMatrix3(o) {}
	// Name src: EXE.
	// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
	HK_FORCE_INLINE hkRotation& operator=(const hkRotation& o) { m_col0 = o.m_col0; m_col1 = o.m_col1; m_col2 = o.m_col2; return *this; }
	void set(const hkQuaternion& q);
	void setAxisAngle(const hkVector4& axis, hkReal angle);
};
#endif
