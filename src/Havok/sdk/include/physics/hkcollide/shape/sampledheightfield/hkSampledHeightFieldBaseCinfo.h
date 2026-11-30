// File src: OR PDB (W:/Altar/Oblivion/Sources/Havok/sdk/include/physics/hkcollide/shape/sampledheightfield/hkSampledHeightFieldBaseCinfo.h).
#ifndef HK_SDK_PHYSICS_HKCOLLIDE_SHAPE_SAMPLEDHEIGHTFIELD_HKSAMPLEDHEIGHTFIELDBASECINFO_H
#define HK_SDK_PHYSICS_HKCOLLIDE_SHAPE_SAMPLEDHEIGHTFIELD_HKSAMPLEDHEIGHTFIELDBASECINFO_H
#include <hkbase/hkBase.h>
#include <hkmath/hkMath.h>

// Type location src: OR PDB.
// CLASS hkSampledHeightFieldBaseCinfo. Name src: TDU PDB
class hkSampledHeightFieldBaseCinfo
{
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE hkSampledHeightFieldBaseCinfo()
    {
        m_scale.set(1.0f, 1.0f, 1.0f);
        m_xRes = 2;
        m_zRes = 2;
        m_minHeight = 0.0f;
        m_maxHeight = -1.0f;
    }
    hkVector4 m_scale;  // +0x0. Name src: OR PDB
    int m_xRes;  // +0x10. Name src: OR PDB
    int m_zRes;  // +0x14. Name src: OR PDB
    float m_minHeight;  // +0x18. Name src: OR PDB
    float m_maxHeight;  // +0x1C. Name src: OR PDB
};


#endif
