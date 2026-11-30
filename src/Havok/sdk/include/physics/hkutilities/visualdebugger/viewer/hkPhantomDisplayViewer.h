// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkutilities/hkPhantomDisplayViewer.obj).
// Draws phantom AABBs and shape-phantom geometry ("Phantoms", string 0xA96134, tag 0xBA8448). Layout (ctor 0x91CD70,
// dtor 0x91CE50): hkReferencedObject +0, hkProcess +0x08, world-listener +0x20 (hkWorldViewerBase, m_context +0x24),
// hkPhantomListener +0x28, hkWorldPostSimulationListener +0x2C, m_phantomShapesCreated +0x30; size 0x3C. Vtables:
// primary 0xA9D708, hkProcess part 0xA9D6F0, world-listener 0xA9D6E8, phantom listener 0xA9D6D4, post-simulation
// 0xA9D6C8. worldAdded/RemovedCallback 0x91CF10/0x91CF00 tail-call addWorld 0x91CCA0 / removeWorld 0x91CC30. Name
// src: Havok 5.
#ifndef HK_SDK_PHYSICS_HKUTILITIES_VISUALDEBUGGER_VIEWER_DYNAMICS_HKPHANTOMDISPLAYVIEWER_H
#define HK_SDK_PHYSICS_HKUTILITIES_VISUALDEBUGGER_VIEWER_DYNAMICS_HKPHANTOMDISPLAYVIEWER_H
#include <hkbase/hkBase.h>
#include <hkmath/hkMath.h>
#include <hkutilities/visualdebugger/viewer/hkWorldViewerBase.h>
#include <hkdynamics/world/listener/hkWorldPostSimulationListener.h>
#include <hkdynamics/Phantom/hkPhantomListener.h>
#include <hkdynamics/Phantom/hkPhantomType.h>
#include <hkvisualize/shape/hkDisplayAABB.h>
#include <hkbase/singleton/hkSingleton.h>

class hkDebugDisplayHandler;
class hkWorld;
class hkPhantom;
class hkStepInfo;

// FUNCTION PC1.2.1 0x0091CF90 XB1.2.1 ? PC1.2 0x00775300 PC1.1 0x0080EC70 PC1.0 0x0080EBA0 XB1.0 ?.
// Type location src: inferred.
class hkUserShapePhantomTypeIdentifier : public hkSingleton<hkUserShapePhantomTypeIdentifier>
{
public:
    // Name src: Havok.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_DECLARE_CLASS_ALLOCATOR(HK_MEMORY_CLASS_SINGLETON)
    HK_FORCE_INLINE hkUserShapePhantomTypeIdentifier() {}
    hkArray<hkPhantomType> m_shapePhantomTypes;  // +0x8. Name src: inferred
};

// Type location src: TDU PDB.
class hkPhantomDisplayViewer : public hkWorldViewerBase, public hkPhantomListener, public hkWorldPostSimulationListener
{
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0091CFE0 XB1.2.1 0x82843940 PC1.2 0x00775350 PC1.1 0x0080ECC0 PC1.0 0x0080EBF0 XB1.0 ?.
    static hkProcess* HK_CALL create(const hkArray<hkProcessContext*>& contexts);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0091D250 XB1.2.1 0x82843CF0 PC1.2 0x007755C0 PC1.1 0x0080EF30 PC1.0 0x0080EE60 XB1.0 ?.
    static void HK_CALL registerViewer();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0091CDD0 XB1.2.1 0x828436C8 PC1.2 0x00775140 PC1.1 0x0080EAB0 PC1.0 0x0080E9E0 XB1.0 ?.
    virtual int getProcessTag();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0091CE10 XB1.2.1 0x828436F0 PC1.2 0x00775180 PC1.1 0x0080EAF0 PC1.0 0x0080EA20 XB1.0 ?.
    virtual void init();
    // Name src: TDU PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static inline const char* getName() { return "Phantoms"; }
    // FUNCTION PC1.2.1 0x0091CD70 XB1.2.1 0x82843628 PC1.2 0x007750E0 PC1.1 0x0080EA50 PC1.0 0x0080E980 XB1.0 ?.
    hkPhantomDisplayViewer(const hkArray<hkProcessContext*>& contexts);
    // FUNCTION PC1.2.1 0x0091CE50 XB1.2.1 0x82843758 PC1.2 0x007751C0 PC1.1 0x0080EB30 PC1.0 0x0080EA60 XB1.0 ?.
    virtual ~hkPhantomDisplayViewer();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0091D040 XB1.2.1 0x82843A10 PC1.2 0x007753B0 PC1.1 0x0080ED20 PC1.0 0x0080EC50 XB1.0 ?.
    virtual void phantomAddedCallback(hkPhantom* phantom);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0091CD10 XB1.2.1 ? PC1.2 0x00775080 PC1.1 0x0080E9F0 PC1.0 0x0080E920 XB1.0 ?.
    virtual void phantomRemovedCallback(hkPhantom* phantom);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0091D270 XB1.2.1 0x82843D30 PC1.2 0x007755E0 PC1.1 0x0080EF50 PC1.0 0x0080EE80 XB1.0 ?.
    virtual void postSimulationCallback(hkWorld* world, const hkStepInfo& stepInfo);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0091CF10 XB1.2.1 0x82843860 PC1.2 0x00775280 PC1.1 0x0080EBF0 PC1.0 0x0080EB20 XB1.0 ?.
    virtual void worldAddedCallback(hkWorld* world);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0091CF00 XB1.2.1 0x82843858 PC1.2 0x00775270 PC1.1 0x0080EBE0 PC1.0 0x0080EB10 XB1.0 ?.
    virtual void worldRemovedCallback(hkWorld* world);
    // Name src: TDU PDB.
    // FUNCTION PC1.2.1 0x0091CCA0 XB1.2.1 0x82843490 PC1.2 0x00775010 PC1.1 0x0080E980 PC1.0 0x0080E8B0 XB1.0 ?.
    void addWorld(hkWorld* world);
    // Name src: TDU PDB.
    // FUNCTION PC1.2.1 0x0091CC30 XB1.2.1 0x828433F8 PC1.2 0x00774FA0 PC1.1 0x0080E910 PC1.0 0x0080E840 XB1.0 ?.
    void removeWorld(hkWorld* world);

    hkArray<hkPhantom*> m_phantomShapesCreated;  // +0x30. Name src: inferred
    static int m_tag;
};


#endif
