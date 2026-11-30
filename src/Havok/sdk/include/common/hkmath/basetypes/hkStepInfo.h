// File src: OR PDB (W:/Altar/Oblivion/Sources/Havok/sdk/include/common/hkmath/basetypes/hkStepInfo.h).
#ifndef HK_SDK_COMMON_HKMATH_BASETYPES_HKSTEPINFO_H
#define HK_SDK_COMMON_HKMATH_BASETYPES_HKSTEPINFO_H
#include <hkbase/hkBase.h>
#include <hkmath/hkMath.h>

// Type location src: FNV PDB.
// CLASS hkStepInfo. Name src: TDU PDB
class hkStepInfo
{
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008D2C90 XB1.2.1 ? PC1.2 0x0072AF00 PC1.1 0x007BC0F0 PC1.0 0x007BC040 XB1.0 ?.
    hkStepInfo(float, float);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE hkStepInfo() {}
    float m_startTime;  // +0x0. Name src: OR PDB
    float m_endTime;  // +0x4. Name src: OR PDB
    float m_deltaTime;  // +0x8. Name src: OR PDB
    float m_invDeltaTime;  // +0xC. Name src: OR PDB
};


// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008D2C90 XB1.2.1 ? PC1.2 0x0072AF00 PC1.1 0x007BC0F0 PC1.0 0x007BC040 XB1.0 ?.
inline hkStepInfo::hkStepInfo(float startTime, float endTime)
{
    m_startTime = startTime;
    m_endTime = endTime;
    m_deltaTime = endTime - startTime;
    m_invDeltaTime = m_deltaTime == 0.0f ? 0.0f : 1.0f / m_deltaTime;
}

#endif
