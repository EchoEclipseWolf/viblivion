// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkdynamics/hkEntityCallbackUtil.obj).
// Static fire* helpers, one per hkEntityListener / hkCollisionListener callback.
#ifndef HK_SDK_PHYSICS_HKDYNAMICS_ENTITY_UTIL_HKENTITYCALLBACKUTIL_H
#define HK_SDK_PHYSICS_HKDYNAMICS_ENTITY_UTIL_HKENTITYCALLBACKUTIL_H
#include <hkbase/hkBase.h>
#include <hkdynamics/entity/hkEntity.h>
#include <hkmath/hkMath.h>

class hkEntity;
struct hkContactPointAddedEvent;
struct hkContactPointConfirmedEvent;
struct hkContactPointRemovedEvent;
struct hkContactProcessEvent;

// Type location src: TDU PDB.
class hkEntityCallbackUtil
{
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008DBEF0 XB1.2.1 0x827F37E0 PC1.2 0x00734130 PC1.1 0x007BBD80 PC1.0 0x007BBCD0 XB1.0 ?.
    static void HK_CALL fireEntityAdded(hkEntity* entity);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008DC1C0 XB1.2.1 0x827F3AC0 PC1.2 0x00734400 PC1.1 0x007BC050 PC1.0 0x007BBFA0 XB1.0 ?.
    static void HK_CALL fireEntityRemoved(hkEntity* entity);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008DBF20 XB1.2.1 0x827F3840 PC1.2 0x00734160 PC1.1 0x007BBDB0 PC1.0 0x007BBD00 XB1.0 ?.
    static void HK_CALL fireEntityShapeSet(hkEntity* entity);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008DBF50 XB1.2.1 0x827F38A0 PC1.2 0x00734190 PC1.1 0x007BBDE0 PC1.0 0x007BBD30 XB1.0 ?.
    static void HK_CALL fireEntityDeleted(hkEntity* entity);
    // Name src: TDU PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static HK_FORCE_INLINE void HK_CALL fireContactPointAdded(hkEntity* entity, hkContactPointAddedEvent& event);
    // Name src: TDU PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static HK_FORCE_INLINE void HK_CALL fireContactPointConfirmed(hkEntity* entity, hkContactPointConfirmedEvent& event);
    // Name src: TDU PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static HK_FORCE_INLINE void HK_CALL fireContactPointRemoved(hkEntity* entity, hkContactPointRemovedEvent& event);
    // Name src: TDU PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static HK_FORCE_INLINE void HK_CALL fireContactProcess(hkEntity* entity, hkContactProcessEvent& event);

protected:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008DBF80 XB1.2.1 0x827F3900 PC1.2 0x007341C0 PC1.1 0x007BBE10 PC1.0 0x007BBD60 XB1.0 ?.
    static void HK_CALL fireContactPointAddedInternal(hkEntity* entity, hkContactPointAddedEvent& event);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008DC010 XB1.2.1 0x827F3970 PC1.2 0x00734250 PC1.1 0x007BBEA0 PC1.0 0x007BBDF0 XB1.0 ?.
    static void HK_CALL fireContactPointConfirmedInternal(hkEntity* entity, hkContactPointConfirmedEvent& event);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008DC0A0 XB1.2.1 ? PC1.2 0x007342E0 PC1.1 0x007BBF30 PC1.0 0x007BBE80 XB1.0 ?.
    static void HK_CALL fireContactPointRemovedInternal(hkEntity* entity, hkContactPointRemovedEvent& event);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008DC130 XB1.2.1 0x827F3A50 PC1.2 0x00734370 PC1.1 0x007BBFC0 PC1.0 0x007BBF10 XB1.0 ?.
    static void HK_CALL fireContactProcessInternal(hkEntity* entity, hkContactProcessEvent& event);
};

// Name src: TDU PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
HK_FORCE_INLINE void HK_CALL hkEntityCallbackUtil::fireContactPointAdded(hkEntity* entity, hkContactPointAddedEvent& event)
{
    if (entity->getCollisionListeners().getSize())
    {
        fireContactPointAddedInternal(entity, event);
    }
}

// Name src: TDU PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
HK_FORCE_INLINE void HK_CALL hkEntityCallbackUtil::fireContactPointConfirmed(hkEntity* entity, hkContactPointConfirmedEvent& event)
{
    if (entity->getCollisionListeners().getSize())
    {
        fireContactPointConfirmedInternal(entity, event);
    }
}

// Name src: TDU PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
HK_FORCE_INLINE void HK_CALL hkEntityCallbackUtil::fireContactPointRemoved(hkEntity* entity, hkContactPointRemovedEvent& event)
{
    if (entity->getCollisionListeners().getSize())
    {
        fireContactPointRemovedInternal(entity, event);
    }
}

// Name src: TDU PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
HK_FORCE_INLINE void HK_CALL hkEntityCallbackUtil::fireContactProcess(hkEntity* entity, hkContactProcessEvent& event)
{
    if (entity->getCollisionListeners().getSize())
    {
        fireContactProcessInternal(entity, event);
    }
}

#endif
