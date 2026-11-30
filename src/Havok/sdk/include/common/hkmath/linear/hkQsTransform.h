// File src: OR PDB (W:/Altar/Oblivion/Sources/Havok/sdk/include/common/hkmath/linear/hkQsTransform.h).
#ifndef HK_SDK_COMMON_HKMATH_LINEAR_HKQSTRANSFORM_H
#define HK_SDK_COMMON_HKMATH_LINEAR_HKQSTRANSFORM_H
#include <hkbase/hkBase.h>
#include <hkmath/hkMath.h>

// Type location src: FNV PDB.
// CLASS hkQsTransform. Name src: TDU PDB
class hkQsTransform
{
public:
    // Type location src: inferred.
    enum IdentityInitializer 
    {
        IDENTITY = 0
    };
    // Type location src: inferred.
    enum ZeroInitializer 
    {
        ZERO = 0
    };
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE const hkVector4& getTranslation();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE void setTranslation(const hkVector4& v);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE const hkVector4& getScale();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE void setScale(const hkVector4& v);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE const hkQuaternion& getRotation();
    void setRotation(const hkRotation&);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE void setRotation(const hkQuaternion& v);
    hkVector4 m_translation;  // +0x0. Name src: OR PDB
    hkQuaternion m_rotation;  // +0x10. Name src: OR PDB
    hkVector4 m_scale;  // +0x20. Name src: OR PDB
};


#include <hkmath/linear/hkQsTransform.inl>

#endif
