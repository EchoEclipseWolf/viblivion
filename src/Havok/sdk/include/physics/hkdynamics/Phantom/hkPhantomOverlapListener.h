// File src: OR PDB (W:/Altar/Oblivion/Sources/Havok/sdk/include/physics/hkdynamics/phantom/hkPhantomOverlapListener.h).
#ifndef HK_SDK_PHYSICS_HKDYNAMICS_PHANTOM_HKPHANTOMOVERLAPLISTENER_H
#define HK_SDK_PHYSICS_HKDYNAMICS_PHANTOM_HKPHANTOMOVERLAPLISTENER_H
#include <hkbase/hkBase.h>
#include <hkmath/hkMath.h>

class hkCollidable;
class hkPhantom;
// hkCollidableAccept, hkCollidableAddedEvent, hkCollidableRemovedEvent: formerly inferred headers; Havok declares
// them with the listener that receives them.
// Type location src: inferred.
enum hkCollidableAccept 
{
    HK_COLLIDABLE_ACCEPT = 0, HK_COLLIDABLE_REJECT = 1
};

// Type location src: inferred.
struct hkCollidableAddedEvent
{
    const hkPhantom* m_phantom;  // +0x0. Name src: OR PDB
    const hkCollidable* m_collidable;  // +0x4. Name src: OR PDB
    hkCollidableAccept m_collidableAccept;  // +0x8. Name src: OR PDB
};


// Type location src: inferred.
struct hkCollidableRemovedEvent
{
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE hkCollidableRemovedEvent() {}
    const hkPhantom* m_phantom;  // +0x0. Name src: OR PDB
    const hkCollidable* m_collidable;  // +0x4. Name src: OR PDB
    hkBool m_collidableWasAdded;  // +0x8. Name src: OR PDB
};


// Type location src: TDU PDB.
// CLASS hkPhantomOverlapListener. Name src: TDU PDB
class hkPhantomOverlapListener
{
public:
    virtual void collidableAddedCallback(const hkCollidableAddedEvent&) = 0;
    virtual void collidableRemovedCallback(const hkCollidableRemovedEvent&) = 0;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    virtual ~hkPhantomOverlapListener() {}
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE hkPhantomOverlapListener() {}
};


#endif
