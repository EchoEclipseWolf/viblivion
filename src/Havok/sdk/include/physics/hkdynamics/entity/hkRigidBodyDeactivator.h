// File src: OR PDB (W:/Altar/Oblivion/Sources/Havok/sdk/include/physics/hkdynamics/entity/hkRigidBodyDeactivator.h).
#ifndef HK_SDK_PHYSICS_HKDYNAMICS_ENTITY_HKRIGIDBODYDEACTIVATOR_H
#define HK_SDK_PHYSICS_HKDYNAMICS_ENTITY_HKRIGIDBODYDEACTIVATOR_H
#include <hkbase/hkBase.h>
#include <hkmath/hkMath.h>
#include <hkdynamics/entity/hkEntityDeactivator.h>
struct hkInternalClassMember;

// Type location src: TDU PDB.
// CLASS hkRigidBodyDeactivator. Name src: TDU PDB
class hkRigidBodyDeactivator : public hkEntityDeactivator
{
public:
	HK_DECLARE_REFLECTION();
private:
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    hkRigidBodyDeactivator(hkFinishLoadedObjectFlag);  // Reflection finish ctor.
    // Type location src: inferred.
    enum DeactivatorType 
    {
        DEACTIVATOR_INVALID = 0, DEACTIVATOR_NEVER = 1, DEACTIVATOR_SPATIAL = 2, DEACTIVATOR_MAX_ID = 3
    };
    virtual hkRigidBodyDeactivator::DeactivatorType getRigidBodyDeactivatorType() const = 0;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    hkRigidBodyDeactivator();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    virtual ~hkRigidBodyDeactivator();
};


// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline hkRigidBodyDeactivator::hkRigidBodyDeactivator(hkFinishLoadedObjectFlag flag) : hkEntityDeactivator(flag)
{
}

#endif
