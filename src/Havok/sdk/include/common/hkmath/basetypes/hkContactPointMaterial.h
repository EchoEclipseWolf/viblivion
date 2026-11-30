// File src: OR PDB (W:/Altar/Oblivion/Sources/Havok/sdk/include/common/hkmath/basetypes/hkContactPointMaterial.h).
#ifndef HK_SDK_COMMON_HKMATH_BASETYPES_HKCONTACTPOINTMATERIAL_H
#define HK_SDK_COMMON_HKMATH_BASETYPES_HKCONTACTPOINTMATERIAL_H
#include <hkbase/hkBase.h>
#include <hkmath/hkMath.h>
struct hkInternalClassMember;

// Type location src: FNV PDB.
// CLASS hkContactPointMaterial. Name src: TDU PDB
class hkContactPointMaterial
{
public:
	HK_DECLARE_REFLECTION();
private:
	friend class SoundCollisionListener;
	friend class hkReportContactMgr;
	friend class hkSimpleConstraintContactMgr;
	friend class hkSimpleContactConstraintData;
public:
    // Type location src: inferred.
    enum FlagEnum 
    {
        CONTACT_IS_NEW_AND_POTENTIAL = 1, CONTACT_USES_SOLVER_PATH2 = 2
    };
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    float getFriction() const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    int getFriction8_8() const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE void setFriction(float r) { m_friction = static_cast<unsigned short>(hkMath::hkToIntFast(r * 256.0f)); }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    float getRestitution() const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE void setRestitution(float r) { m_restitution = static_cast<unsigned char>(hkMath::hkToIntFast(r * 128.0f)); }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE void* getUserData() const { return m_userData; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE void setUserData(void* v) { m_userData = v; }
protected:
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(HK_MEMORY_CLASS_COLLIDE, hkContactPointMaterial)
    void* m_userData;  // +0x0
    unsigned short m_friction;  // +0x4. Name src: OR PDB
    unsigned char m_restitution;  // +0x6. Name src: OR PDB
public:
    unsigned char m_flags;  // +0x7. Name src: OR PDB
};


#include <hkmath/basetypes/hkContactPointMaterial.inl>

#endif
