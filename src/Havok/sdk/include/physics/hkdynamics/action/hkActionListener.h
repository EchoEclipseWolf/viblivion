// File src: OR PDB (W:/Altar/Oblivion/Sources/Havok/sdk/include/physics/hkdynamics/action/hkActionListener.h).
#ifndef HK_SDK_PHYSICS_HKDYNAMICS_ACTION_HKACTIONLISTENER_H
#define HK_SDK_PHYSICS_HKDYNAMICS_ACTION_HKACTIONLISTENER_H
#include <hkbase/hkBase.h>
#include <hkmath/hkMath.h>
class hkAction;

// Type location src: TDU PDB.
// CLASS hkActionListener. Name src: TDU PDB
class hkActionListener
{
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    virtual ~hkActionListener() {}
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x009266A0 XB1.2.1 ? PC1.2 F0x00742380 PC1.1 F0x004C06E0 PC1.0 F0x00465800 XB1.0 ?.
    virtual void actionAddedCallback(hkAction*) {}
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x009266A0 XB1.2.1 ? PC1.2 F0x00742380 PC1.1 F0x004C06E0 PC1.0 F0x00465800 XB1.0 ?.
    virtual void actionRemovedCallback(hkAction*) {}
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE hkActionListener() {}
};


#endif
