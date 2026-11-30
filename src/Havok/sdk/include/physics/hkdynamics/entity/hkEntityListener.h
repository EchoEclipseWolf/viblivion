// File src: OR PDB (W:/Altar/Oblivion/Sources/Havok/sdk/include/physics/hkdynamics/entity/hkEntityListener.h).
#ifndef HK_SDK_PHYSICS_HKDYNAMICS_ENTITY_HKENTITYLISTENER_H
#define HK_SDK_PHYSICS_HKDYNAMICS_ENTITY_HKENTITYLISTENER_H
#include <hkbase/hkBase.h>
#include <hkmath/hkMath.h>
class hkEntity;

// Type location src: TDU PDB.
// CLASS hkEntityListener. Name src: TDU PDB
class hkEntityListener
{
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    virtual ~hkEntityListener() {}
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x0068F970 XB1.2.1 ? PC1.2 F0x0060CEB0 PC1.1 F0x004C06E0 PC1.0 F0x00465800 XB1.0 ?.
    virtual void entityAddedCallback(hkEntity* entity) {}
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x0068F970 XB1.2.1 ? PC1.2 F0x0060CEB0 PC1.1 F0x004C06E0 PC1.0 F0x00465800 XB1.0 ?.
    virtual void entityRemovedCallback(hkEntity* entity) {}
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004CA2A0 XB1.2.1 0x822107E8 PC1.2 0x004CA2B0 PC1.1 0x0052B350 PC1.0 0x004C05C0 XB1.0 ?.
    virtual void entityShapeSetCallback(hkEntity* entity);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x0068F970 XB1.2.1 ? PC1.2 F0x0060CEB0 PC1.1 F0x004C06E0 PC1.0 F0x00465800 XB1.0 ?.
    virtual void entityDeletedCallback(hkEntity* entity) {}
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE hkEntityListener() {}
};


// FUNCTION PC1.2.1 0x004CA290 XB1.2.1 ? PC1.2 0x004CA2A0 PC1.1 0x004C06D0 PC1.0 0x004C05B0 XB1.0 ?.

// FUNCTION PC1.2.1 0x004CA2D0 XB1.2.1 0x82210790 PC1.2 0x004CA2E0 PC1.1 0x004C06F0 PC1.0 0x004C05F0 XB1.0 ?.


#endif
