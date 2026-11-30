// File src: TDU PDB (d:/eden-prog/games/testdrive/dev/libs/xenon/middleware/havok3.1.1/include/physics/hkdynamics/world/listener/hkworldpostcollidelistener.h).
#ifndef HK_SDK_PHYSICS_HKDYNAMICS_WORLD_LISTENER_HKWORLDPOSTCOLLIDELISTENER_H
#define HK_SDK_PHYSICS_HKDYNAMICS_WORLD_LISTENER_HKWORLDPOSTCOLLIDELISTENER_H
#include <hkbase/hkBase.h>
#include <hkmath/hkMath.h>
class hkStepInfo;
class hkWorld;

// Type location src: TDU PDB.
// CLASS hkWorldPostCollideListener. Name src: TDU PDB
class hkWorldPostCollideListener
{
public:
    virtual ~hkWorldPostCollideListener();
    virtual void postCollideCallback(hkWorld*, const hkStepInfo&);
    hkWorldPostCollideListener();
};


#endif
