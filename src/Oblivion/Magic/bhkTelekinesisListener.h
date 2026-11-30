// File src: OR PDB (W:/Altar/Oblivion/Sources/Oblivion/Magic/bhkTelekinesisListener.h).
#ifndef BSHAVOK_BHKTELEKINESISLISTENER_H
#define BSHAVOK_BHKTELEKINESISLISTENER_H

#include "BSHavok/bhkCollisionFilter.h"
#include "BSHavok/bhkCollisionListener.h"
#include <hkdynamics/collide/hkCollisionListener.h>
#include <hkdynamics/entity/hkEntityActivationListener.h>
#include <hkdynamics/entity/hkEntityListener.h>
#include "Types.h"

class TESObjectREFR;
class bhkRigidBody;
class bhkWorldObject;
class hkEntity;

// Keeps a telekinesis-held reference's Havok body under control and releases it when the body is deleted or deactivated.
// Type location src: FNV PDB.
// CLASS bhkTelekinesisListener. Name src: EXE
class bhkTelekinesisListener : public bhkCollisionListener, public hkEntityListener, public hkEntityActivationListener
{
public:
    // Registers the three listener interfaces on the body's entity.
    // Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x0068FAF0 XB1.2.1 0x824481A0 PC1.2 0x0068F690 PC1.1 0x00678F60 PC1.0 0x006791A0 XB1.0 ?.
    bhkTelekinesisListener(TESObjectREFR* apReference, bhkRigidBody* apBody, CFilter aDefaultFilter);
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 F0x0068F970 XB1.2.1 ? PC1.2 F0x0060CEB0 PC1.1 F0x004C06E0 PC1.0 F0x00465800 XB1.0 ?.
    virtual void contactPointAddedCallback(hkContactPointAddedEvent& event);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x0068F970 XB1.2.1 ? PC1.2 F0x0060CEB0 PC1.1 F0x004C06E0 PC1.0 F0x00465800 XB1.0 ?.
    virtual void contactPointConfirmedCallback(hkContactPointConfirmedEvent& event);
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 F0x0068F970 XB1.2.1 ? PC1.2 F0x0060CEB0 PC1.1 F0x004C06E0 PC1.0 F0x00465800 XB1.0 ?.
    virtual void contactPointRemovedCallback(hkContactPointRemovedEvent& event);
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 F0x0068F970 XB1.2.1 ? PC1.2 F0x0060CEB0 PC1.1 F0x004C06E0 PC1.0 F0x00465800 XB1.0 ?.
    virtual void contactProcessCallback(hkContactProcessEvent& event);
    // Unregisters from the deleted entity and destroys the listener.
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x0068F9B0 XB1.2.1 0x82448308 PC1.2 0x0068F550 PC1.1 0x006790B0 PC1.0 0x006792F0 XB1.0 ?.
    virtual void entityDeletedCallback(hkEntity* apEntity);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x0068F970 XB1.2.1 ? PC1.2 F0x0060CEB0 PC1.1 F0x004C06E0 PC1.0 F0x00465800 XB1.0 ?.
    virtual void entityAddedCallback(hkEntity* apEntity);
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 F0x0068F970 XB1.2.1 ? PC1.2 F0x0060CEB0 PC1.1 F0x004C06E0 PC1.0 F0x00465800 XB1.0 ?.
    virtual void entityRemovedCallback(hkEntity* apEntity);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x004CA2A0 XB1.2.1 ? PC1.2 F0x004CA2B0 PC1.1 F0x0052B350 PC1.0 F0x004C05C0 XB1.0 ?.
    virtual void entityShapeSetCallback(hkEntity* apEntity);
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x0068FC40 XB1.2.1 0x82448358 PC1.2 0x0068F7E0 PC1.1 0x006791F0 PC1.0 0x00679430 XB1.0 ?.
    virtual void entityDeactivatedCallback(hkEntity* apEntity);
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 F0x0068F970 XB1.2.1 ? PC1.2 F0x0060CEB0 PC1.1 F0x004C06E0 PC1.0 F0x00465800 XB1.0 ?.
    virtual void entityActivatedCallback(hkEntity* apEntity);

protected:
    // Restores the held reference's state, unregisters from the entity and destroys the listener.
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x0068FA00 XB1.2.1 0x82448370 PC1.2 0x0068F5A0 PC1.1 0x00679100 PC1.0 0x00679340 XB1.0 ?.
    void Finish(hkEntity* apEntity);
    // Unregisters the listener from the entity's collision, entity and activation listener lists.
    // Name src: inferred.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 0x82448468 PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void RemoveFromEntity(hkEntity* apEntity);
public:
    // Finishes the telekinesis listener attached to the body, if any.
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x0068FA90 XB1.2.1 ? PC1.2 0x0068F630 PC1.1 0x00679190 PC1.0 0x006793D0 XB1.0 ?.
    static void RemoveTelekinesisListeners(bhkRigidBody* apBody);

private:
    TESObjectREFR* pRef;        // 0C. Name src: OR PDB
    bhkRigidBody* pBody;              // 10. Name src: OR PDB
    CFilter DefaultFilter;              // 14. Name src: OR PDB
    bool bCanFinish;                      // 18. Name src: OR PDB
};

#endif
