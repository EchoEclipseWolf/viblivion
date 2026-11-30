// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkutilities/hkSimulationIslandViewer.obj).
// Draws the AABB of every active (blue) and inactive (green) simulation island ("Simulation Islands", string
// 0xA9D2C0, tag 0xBA8418). Layout (ctor 0x9191D0, dtor 0x919290): hkWorldViewerBase (0x28),
// hkWorldPostSimulationListener +0x28, m_showActiveIslands +0x2C, m_showInactiveIslands +0x2D,
// m_inactiveIslandDisplayGeometries +0x30, m_activeIslandDisplayGeometries +0x3C; size 0x48. Vtables: primary
// 0xA9D2EC (~dtor ??_G 0x919460), hkProcess part 0xA9D2D4 (init = default ret 0x918000), world-listener part
// 0xA9D84C, post-simulation part 0xA9D2C8 (postSimulation 0x919490). 1; hierarchy from ctor/dtor vtable stores. Name
// src: Havok 5.
#ifndef HK_SDK_PHYSICS_HKUTILITIES_VISUALDEBUGGER_VIEWER_DYNAMICS_HKSIMULATIONISLANDVIEWER_H
#define HK_SDK_PHYSICS_HKUTILITIES_VISUALDEBUGGER_VIEWER_DYNAMICS_HKSIMULATIONISLANDVIEWER_H
#include <hkbase/hkBase.h>
#include <hkmath/hkMath.h>
#include <hkbase/htl/hkObjectArray.h>
#include <hkutilities/visualdebugger/viewer/hkWorldViewerBase.h>
#include <hkdynamics/world/listener/hkWorldPostSimulationListener.h>
#include <hkvisualize/shape/hkDisplayAABB.h>

class hkDebugDisplayHandler;
class hkWorld;
class hkStepInfo;

// Type location src: TDU PDB.
class hkSimulationIslandViewer : public hkWorldViewerBase, public hkWorldPostSimulationListener
{
public:
    HK_DECLARE_CLASS_ALLOCATOR(HK_MEMORY_CLASS_VDB)
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00919410 XB1.2.1 0x8283E808 PC1.2 0x00771780 PC1.1 0x0080B0F0 PC1.0 0x0080B020 XB1.0 ?.
    static hkProcess* HK_CALL create(const hkArray<hkProcessContext*>& contexts);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00919440 XB1.2.1 0x8283E870 PC1.2 0x007717B0 PC1.1 0x0080B120 PC1.0 0x0080B050 XB1.0 ?.
    static void HK_CALL registerViewer();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00919260 XB1.2.1 0x8283E5A0 PC1.2 0x007715D0 PC1.1 0x0080AF40 PC1.0 0x0080AE40 XB1.0 ?.
    virtual int getProcessTag();
    // Name src: TDU PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static HK_FORCE_INLINE const char* getName() { return "Simulation Islands"; }
    // FUNCTION PC1.2.1 0x009191D0 XB1.2.1 0x8283E4C8 PC1.2 0x00771540 PC1.1 0x0080AEB0 PC1.0 0x0080ADB0 XB1.0 ?.
    hkSimulationIslandViewer(const hkArray<hkProcessContext*>& contexts);
    // FUNCTION PC1.2.1 0x00919290 XB1.2.1 0x8283E5C0 PC1.2 0x00771600 PC1.1 0x0080AF70 PC1.0 0x0080AE70 XB1.0 ?.
    virtual ~hkSimulationIslandViewer();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00919490 XB1.2.1 0x8283E918 PC1.2 0x00771800 PC1.1 0x0080B170 PC1.0 0x0080B0A0 XB1.0 ?.
    virtual void postSimulationCallback(hkWorld* world, const hkStepInfo& stepInfo);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x0091E780 XB1.2.1 ? PC1.2 F0x007714E0 PC1.1 F0x0080FD90 PC1.0 F0x00810390 XB1.0 ?.
    virtual void worldAddedCallback(hkWorld* world);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    virtual void worldRemovedCallback(hkWorld* world);

    hkBool m_showActiveIslands;    // +0x2C. Name src: inferred
    hkBool m_showInactiveIslands;  // +0x2D. Name src: inferred
    hkObjectArray<hkDisplayAABB> m_inactiveIslandDisplayGeometries;  // +0x30. Name src: inferred
    hkObjectArray<hkDisplayAABB> m_activeIslandDisplayGeometries;    // +0x3C. Name src: inferred
    static int m_tag;
};


#endif
