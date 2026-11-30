// File src: OR PDB (W:/Altar/Oblivion/Sources/Havok/sdk/include/physics/hkdynamics/phantom/hkPhantomListener.h).
#ifndef HK_SDK_PHYSICS_HKDYNAMICS_PHANTOM_HKPHANTOMLISTENER_H
#define HK_SDK_PHYSICS_HKDYNAMICS_PHANTOM_HKPHANTOMLISTENER_H
#include <hkbase/hkBase.h>
#include <hkmath/hkMath.h>
class hkPhantom;

// Type location src: TDU PDB.
// CLASS hkPhantomListener. Name src: TDU PDB
class hkPhantomListener
{
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    virtual ~hkPhantomListener() {}
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x0068F970 XB1.2.1 ? PC1.2 F0x0060CEB0 PC1.1 F0x004C06E0 PC1.0 F0x00465800 XB1.0 ?.
    virtual void phantomAddedCallback(hkPhantom*) {}
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x0068F970 XB1.2.1 ? PC1.2 F0x0060CEB0 PC1.1 F0x004C06E0 PC1.0 F0x00465800 XB1.0 ?.
    virtual void phantomRemovedCallback(hkPhantom*) {}
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x004CA2A0 XB1.2.1 ? PC1.2 F0x004CA2B0 PC1.1 F0x0052B350 PC1.0 F0x004C05C0 XB1.0 ?.
    virtual void phantomShapeSetCallback(hkPhantom*);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x0068F970 XB1.2.1 ? PC1.2 F0x0060CEB0 PC1.1 F0x004C06E0 PC1.0 F0x00465800 XB1.0 ?.
    virtual void phantomDeletedCallback(hkPhantom*) {}
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE hkPhantomListener() {}
};


// FUNCTION PC1.2.1 0x00536960 XB1.2.1 0x8228C368 PC1.2 0x00536850 PC1.1 0x0052B380 PC1.0 0x0052B8B0 XB1.0 ?.

#endif
