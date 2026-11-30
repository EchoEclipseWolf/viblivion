// File src: OR PDB (W:/Altar/Oblivion/Sources/Havok/sdk/include/physics/hkdynamics/common/hkMaterial.h).
#ifndef HK_SDK_PHYSICS_HKDYNAMICS_COMMON_HKMATERIAL_H
#define HK_SDK_PHYSICS_HKDYNAMICS_COMMON_HKMATERIAL_H
#include <hkbase/hkBase.h>
#include <hkmath/hkMath.h>
class hkFinishLoadedObjectFlag;
struct hkInternalClassMember;

// Type location src: TDU PDB.
// CLASS hkMaterial. Name src: TDU PDB
class hkMaterial
{
public:
	HK_DECLARE_REFLECTION();
private:
	friend class hkRigidBody;
	friend class hkWorldAgentUtil;
public:
    // Type location src: inferred.
    enum ResponseType 
    {
        RESPONSE_INVALID = 0, RESPONSE_SIMPLE_CONTACT = 1, RESPONSE_REPORTING = 2, RESPONSE_NONE = 3, RESPONSE_MAX_ID = 4
    };
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    hkMaterial(hkFinishLoadedObjectFlag);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE hkMaterial();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE float getFriction() const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE float getRestitution() const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE void setFriction(float v);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE void setRestitution(float v);
private:
    hkEnum<hkMaterial::ResponseType,signed char> m_responseType;  // +0x0. Name src: OR PDB
    float m_friction;  // +0x4. Name src: OR PDB
    float m_restitution;  // +0x8. Name src: OR PDB
};


#include <hkdynamics/common/hkMaterial.inl>

#endif
