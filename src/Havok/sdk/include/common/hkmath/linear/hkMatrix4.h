// File src: OR PDB (W:/Altar/Oblivion/Sources/Havok/sdk/include/common/hkmath/linear/hkMatrix4.h).
#ifndef HK_SDK_COMMON_HKMATH_LINEAR_HKMATRIX4_H
#define HK_SDK_COMMON_HKMATH_LINEAR_HKMATRIX4_H
#include <hkbase/hkBase.h>
#include <hkmath/hkMath.h>

// Type location src: FNV PDB.
// CLASS hkMatrix4. Name src: TDU PDB
class hkMatrix4
{
public:
    float& operator()(int, int);
    float& operator()(int, int) const;
protected:
    hkVector4 m_col0;  // +0x0. Name src: OR PDB
    hkVector4 m_col1;  // +0x10. Name src: OR PDB
    hkVector4 m_col2;  // +0x20. Name src: OR PDB
    hkVector4 m_col3;  // +0x30. Name src: OR PDB
};


#endif
