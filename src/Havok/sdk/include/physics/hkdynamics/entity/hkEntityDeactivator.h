// File src: OR PDB (W:/Altar/Oblivion/Sources/Havok/sdk/include/physics/hkdynamics/entity/hkEntityDeactivator.h).
#ifndef HK_SDK_PHYSICS_HKDYNAMICS_ENTITY_HKENTITYDEACTIVATOR_H
#define HK_SDK_PHYSICS_HKDYNAMICS_ENTITY_HKENTITYDEACTIVATOR_H
#include <hkbase/hkBase.h>
#include <hkmath/hkMath.h>
class hkEntity;
class hkFinishLoadedObjectFlag;
struct hkInternalClassMember;

// Type location src: TDU PDB.
// CLASS hkEntityDeactivator. Name src: TDU PDB
class hkEntityDeactivator : public hkReferencedObject
{
public:
	HK_DECLARE_REFLECTION();
    HK_DECLARE_CLASS_ALLOCATOR(HK_MEMORY_CLASS_DEACTIVATOR)
    virtual hkBool shouldDeactivateHighFrequency(const hkEntity*) = 0;
    virtual hkBool shouldDeactivateLowFrequency(const hkEntity*) = 0;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    hkEntityDeactivator(hkFinishLoadedObjectFlag);
protected:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    hkEntityDeactivator();
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    virtual ~hkEntityDeactivator();
};


// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline hkEntityDeactivator::hkEntityDeactivator(hkFinishLoadedObjectFlag flag) : hkReferencedObject(flag)
{
}

#endif
