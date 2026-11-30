// File src: OR PDB (W:/Altar/Oblivion/Sources/Havok/sdk/include/physics/hkdynamics/world/listener/hkWorldDeletionListener.h).
#ifndef HK_SDK_PHYSICS_HKDYNAMICS_WORLD_LISTENER_HKWORLDDELETIONLISTENER_H
#define HK_SDK_PHYSICS_HKDYNAMICS_WORLD_LISTENER_HKWORLDDELETIONLISTENER_H
#include <hkbase/hkBase.h>
#include <hkmath/hkMath.h>
class hkWorld;

// Type location src: TDU PDB.
// CLASS hkWorldDeletionListener. Name src: TDU PDB
class hkWorldDeletionListener
{
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    virtual ~hkWorldDeletionListener() {}
    virtual void worldDeletedCallback(hkWorld*) = 0;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE hkWorldDeletionListener() {}
};


#endif
