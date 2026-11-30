// File src: TDU PDB (d:/eden-prog/games/testdrive/dev/libs/xenon/middleware/havok3.1.1/include/physics/hkdynamics/world/listener/hkworldpostintegratelistener.h).
#ifndef HK_SDK_PHYSICS_HKDYNAMICS_WORLD_LISTENER_HKWORLDPOSTINTEGRATELISTENER_H
#define HK_SDK_PHYSICS_HKDYNAMICS_WORLD_LISTENER_HKWORLDPOSTINTEGRATELISTENER_H
#include <hkbase/hkBase.h>
#include <hkmath/hkMath.h>
class hkStepInfo;
class hkWorld;

// Type location src: TDU PDB.
// CLASS hkWorldPostIntegrateListener. Name src: TDU PDB
class hkWorldPostIntegrateListener
{
public:
    virtual ~hkWorldPostIntegrateListener();
    virtual void postIntegrateCallback(hkWorld*, const hkStepInfo&);
    hkWorldPostIntegrateListener();
};


#endif
