// File src: inferred.
#ifndef HK_SDK_PHYSICS_HKUTILITIES_CHARACTERCONTROL_HKSURFACEINFO_H
#define HK_SDK_PHYSICS_HKUTILITIES_CHARACTERCONTROL_HKSURFACEINFO_H
#include <hkbase/hkBase.h>
#include <hkmath/hkMath.h>

// Type location src: inferred.
// CLASS hkSurfaceInfo. Name src: TDU PDB
struct hkSurfaceInfo
{
    // Type location src: inferred.
    enum SupportedState 
    {
        UNSUPPORTED = 0, SLIDING = 1, SUPPORTED = 2
    };
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE hkSurfaceInfo() {}
    hkSurfaceInfo::SupportedState m_supportedState;  // +0x0. Name src: OR PDB
    hkVector4 m_surfaceNormal;  // +0x10. Name src: OR PDB
    hkVector4 m_surfaceVelocity;  // +0x20. Name src: OR PDB
};


// Type location src: inferred.
struct hkSurfaceInfoDeprecated
{
    hkBool m_isSupported;  // +0x0. Name src: OR PDB
    hkBool m_isSliding;  // +0x1. Name src: OR PDB
    hkVector4 m_surfaceNormal;  // +0x10. Name src: OR PDB
    hkVector4 m_surfaceVelocity;  // +0x20. Name src: OR PDB
};

#endif
