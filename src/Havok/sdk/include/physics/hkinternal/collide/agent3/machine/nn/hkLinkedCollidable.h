// File src: OR PDB (W:/Altar/Oblivion/Sources/Havok/sdk/include/physics/hkinternal/collide/agent3/machine/nn/hkLinkedCollidable.h).
#ifndef HK_SDK_PHYSICS_HKINTERNAL_COLLIDE_AGENT3_MACHINE_NN_HKLINKEDCOLLIDABLE_H
#define HK_SDK_PHYSICS_HKINTERNAL_COLLIDE_AGENT3_MACHINE_NN_HKLINKEDCOLLIDABLE_H
#include <hkbase/hkBase.h>
#include <hkmath/hkMath.h>
#include <hkcollide/agent/hkCollidable.h>
struct hkAgentNnEntry;
class hkFinishLoadedObjectFlag;
struct hkInternalClassMember;
class hkShape;

// Type location src: TDU PDB.
// CLASS hkLinkedCollidable. Name src: TDU PDB
class hkLinkedCollidable : public hkCollidable
{
public:
	HK_DECLARE_REFLECTION();
private:
public:
    // Type location src: inferred.
    struct CollisionEntry
    {
    public:
        hkAgentNnEntry* m_agentEntry;  // +0x0. Name src: OR PDB
        hkLinkedCollidable* m_partner;  // +0x4. Name src: OR PDB
    };
    HK_DECLARE_CLASS_ALLOCATOR(HK_MEMORY_CLASS_CDINFO)
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    hkLinkedCollidable(hkFinishLoadedObjectFlag);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE hkLinkedCollidable(const hkShape* s, const hkMotionState* m, int type);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE ~hkLinkedCollidable() {}
    hkArray<hkLinkedCollidable::CollisionEntry> m_collisionEntries;  // +0x24. Name src: OR PDB
};


#include <hkinternal/collide/agent3/machine/nn/hkLinkedCollidable.inl>

#endif
