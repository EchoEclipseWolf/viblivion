// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkdynamics/hkBroadPhaseBorder.obj).
#ifndef HK_SDK_PHYSICS_HKDYNAMICS_WORLD_UTIL_BROADPHASE_HKBROADPHASEBORDER_H
#define HK_SDK_PHYSICS_HKDYNAMICS_WORLD_UTIL_BROADPHASE_HKBROADPHASEBORDER_H
#include <hkbase/hkBase.h>
#include <hkdynamics/world/hkWorldCinfo.h>
#include <hkdynamics/world/listener/hkWorldDeletionListener.h>
#include <hkdynamics/Phantom/hkPhantomOverlapListener.h>
class hkWorld;
class hkPhantom;
class hkRigidBody;

// Type location src: TDU PDB.
class hkBroadPhaseBorder : public hkReferencedObject, protected hkWorldDeletionListener, protected hkPhantomOverlapListener
{
public:
    HK_DECLARE_CLASS_ALLOCATOR(HK_MEMORY_CLASS_UTILITIES)
    hkBroadPhaseBorder(hkWorld* world, hkWorldCinfo::BroadPhaseBorderBehaviour type);
    // FUNCTION PC1.2.1 0x008DEED0 XB1.2.1 0x827F6ED0 PC1.2 0x00737140 PC1.1 0x007C73C0 PC1.0 0x007C7320 XB1.0 ?.
    virtual ~hkBroadPhaseBorder();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008DEF20 XB1.2.1 0x827F6F60 PC1.2 0x00737190 PC1.1 0x007C7410 PC1.0 0x007C7370 XB1.0 ?.
    virtual void maxPositionExceededCallback(hkEntity* body);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008DEFA0 XB1.2.1 0x827F7038 PC1.2 0x00737210 PC1.1 0x007C7490 PC1.0 0x007C73F0 XB1.0 ?.
    virtual void deactivate();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008DF050 XB1.2.1 ? PC1.2 0x007372C0 PC1.1 0x007C7540 PC1.0 0x007C74A0 XB1.0 ?.
    virtual void collidableAddedCallback(const hkCollidableAddedEvent& event);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    virtual void collidableRemovedCallback(const hkCollidableRemovedEvent& event) {}
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008DEF60 XB1.2.1 0x827F6FC0 PC1.2 0x007371D0 PC1.1 0x007C7450 PC1.0 0x007C73B0 XB1.0 ?.
    virtual void worldDeletedCallback(hkWorld* world);
    hkWorld* m_world;  // +0x10. Name src: inferred
    hkPhantom* m_phantoms[6];  // +0x14. Name src: inferred
    hkWorldCinfo::BroadPhaseBorderBehaviour m_type;  // +0x2C. Name src: inferred
};


#endif
