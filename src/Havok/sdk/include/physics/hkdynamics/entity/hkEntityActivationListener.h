// File src: OR PDB (W:/Altar/Oblivion/Sources/Havok/sdk/include/physics/hkdynamics/entity/hkEntityActivationListener.h).
#ifndef HK_SDK_HKDYNAMICS_ENTITY_HKENTITYACTIVATIONLISTENER_H
#define HK_SDK_HKDYNAMICS_ENTITY_HKENTITYACTIVATIONLISTENER_H
#include <hkbase/hkBase.h>
#include <hkmath/hkMath.h>
class hkEntity;

// Type location src: TDU PDB.
class hkEntityActivationListener
{
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE hkEntityActivationListener() {}
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    virtual ~hkEntityActivationListener() {}
    virtual void entityDeactivatedCallback(hkEntity*) = 0;
    virtual void entityActivatedCallback(hkEntity*) = 0;
};

// FUNCTION PC1.2.1 0x0068F980 XB1.2.1 ? PC1.2 0x0068F520 PC1.1 0x00678F30 PC1.0 0x00679170 XB1.0 ?.
// FUNCTION PC1.2.1 0x0068F990 XB1.2.1 0x824484E8 PC1.2 0x0068F530 PC1.1 0x00678F40 PC1.0 0x00679180 XB1.0 ?.

#endif
