// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkutilities/hkDisableEntityCollisionFilter.obj).
// hkCollisionFilter plus a (private) hkEntityListener subobject at +0x18; m_disabledEntities is the array at +0x1C.
#ifndef HK_SDK_PHYSICS_HKUTILITIES_DEPRECATED_DISABLEENTITY_HKDISABLEENTITYCOLLISIONFILTER_H
#define HK_SDK_PHYSICS_HKUTILITIES_DEPRECATED_DISABLEENTITY_HKDISABLEENTITYCOLLISIONFILTER_H
#include <hkbase/hkBase.h>
#include <hkmath/hkMath.h>
#include <hkcollide/filter/hkCollisionFilter.h>
#include <hkdynamics/entity/hkEntityListener.h>
class hkEntity;
class hkFinishLoadedObjectFlag;

// Type location src: TDU PDB.
class hkDisableEntityCollisionFilter : public hkCollisionFilter, private hkEntityListener
{
public:
    HK_DECLARE_CLASS_ALLOCATOR(HK_MEMORY_CLASS_CDINFO)
    // FUNCTION PC1.2.1 0x00927B60 XB1.2.1 ? PC1.2 0x0077FEA0 PC1.1 0x008146B0 PC1.0 0x00814640 XB1.0 ?.
    hkDisableEntityCollisionFilter(hkFinishLoadedObjectFlag);
    // FUNCTION PC1.2.1 0x00927C70 XB1.2.1 ? PC1.2 0x0077FFB0 PC1.1 0x008147C0 PC1.0 0x00814750 XB1.0 ?.
    virtual ~hkDisableEntityCollisionFilter();
    // Name src: TDU PDB.
    // FUNCTION PC1.2.1 0x00927AD0 XB1.2.1 ? PC1.2 0x0077FE10 PC1.1 0x00814620 PC1.0 0x008145B0 XB1.0 ?.
    hkBool removeEntityFromFilter(hkEntity*);
    // overload group reversed: vtable order as in hkCollisionFilter
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00927A80 XB1.2.1 ? PC1.2 0x0077FDC0 PC1.1 0x008145D0 PC1.0 0x00814560 XB1.0 ?.
    virtual hkBool isCollisionEnabled(const hkCollidable&, const hkCollidable&) const;
    // Name src: TDU PDB.
    // FUNCTION PC1.2.1 F0x00927A70 XB1.2.1 ? PC1.2 F0x0077FDB0 PC1.1 F0x0074CB80 PC1.0 F0x0074CBB0 XB1.0 ?.
    virtual hkBool isCollisionEnabled(const hkCollisionInput&, const hkCdBody&, const hkCdBody&, const hkShapeCollection&, unsigned int) const;
    // Name src: TDU PDB.
    // FUNCTION PC1.2.1 F0x00899390 XB1.2.1 ? PC1.2 F0x0077F690 PC1.1 F0x0074CB90 PC1.0 F0x0074CBC0 XB1.0 ?.
    virtual hkBool isCollisionEnabled(const hkShapeRayCastInput&, const hkShapeCollection&, unsigned int) const;
    // Name src: TDU PDB.
    // FUNCTION PC1.2.1 F0x00899380 XB1.2.1 ? PC1.2 F0x006F17E0 PC1.1 F0x0074CB70 PC1.0 F0x00813E60 XB1.0 ?.
    virtual hkBool isCollisionEnabled(const hkWorldRayCastInput&, const hkCollidable&) const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00927B30 XB1.2.1 ? PC1.2 0x0077FE70 PC1.1 0x00814680 PC1.0 0x00814610 XB1.0 ?.
    virtual void entityRemovedCallback(hkEntity*);
    // Name src: EXE.
    // FUNCTION PC1.2.1 F0x009266A0 XB1.2.1 ? PC1.2 F0x00742380 PC1.1 F0x004C06E0 PC1.0 F0x00465800 XB1.0 ?.
    virtual void entityDeletedCallback(hkEntity*);
    hkArray<hkEntity*> m_disabledEntities;  // +0x1C. Name src: inferred
};

#endif
