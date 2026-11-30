// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkutilities/hkBroadphaseViewer.obj).
/* Havok 3.1 hkBroadphaseViewer: draws the broad phase AABBs ("Broadphase", tag 0xBA8460). Layout (ctor 0x91E7B0, dtor 0x91E860):
   hkWorldViewerBase (0x28), hkWorldPostSimulationListener subobject +0x28, m_broadPhaseDisplayGeometries (array of
   0x80-byte hkDisplayAABB, destroyed element by element) +0x2C; size 0x38.
   Vtables: primary 0xA9D8B8 (~dtor ??_G 0x91E950), hkProcess part 0xA9D8A0, world-listener part 0xA9D84C (shared with
   hkConstraintViewer), post-simulation part 0xA9D894 (postSimulation 0x91E9A0).
   Name src: Havok 5.1; hierarchy from ctor/dtor vtable stores. */
#ifndef HK_SDK_PHYSICS_HKUTILITIES_VISUALDEBUGGER_VIEWER_COLLIDE_HKBROADPHASEVIEWER_H
#define HK_SDK_PHYSICS_HKUTILITIES_VISUALDEBUGGER_VIEWER_COLLIDE_HKBROADPHASEVIEWER_H
#include <hkbase/hkBase.h>
#include <hkmath/hkMath.h>
#include <hkutilities/visualdebugger/viewer/hkWorldViewerBase.h>
#include <hkdynamics/world/listener/hkWorldPostSimulationListener.h>
#include <hkvisualize/shape/hkDisplayAABB.h>
#include <hkbase/htl/hkObjectArray.h>

class hkDebugDisplayHandler;
class hkWorld;
class hkStepInfo;

// Type location src: TDU PDB.
class hkBroadphaseViewer : public hkWorldViewerBase, public hkWorldPostSimulationListener
{
public:
	HK_DECLARE_CLASS_ALLOCATOR(HK_MEMORY_CLASS_TOOLS)
	// Name src: OR PDB.
	// FUNCTION PC1.2.1 0x0091E950 XB1.2.1 0x82845A28 PC1.2 0x00776C50 PC1.1 0x00810660 PC1.0 0x00810590 XB1.0 ?.
	static hkProcess* HK_CALL create(const hkArray<hkProcessContext*>& contexts);
	// Name src: OR PDB.
	// FUNCTION PC1.2.1 0x0091E980 XB1.2.1 0x82845A90 PC1.2 0x00776C80 PC1.1 0x00810690 PC1.0 0x008105C0 XB1.0 ?.
	static void HK_CALL registerViewer();
	// Name src: OR PDB.
	// FUNCTION PC1.2.1 0x0091E830 XB1.2.1 0x82845878 PC1.2 0x00776B30 PC1.1 0x00810540 PC1.0 0x00810470 XB1.0 ?.
	virtual int getProcessTag();
	// Name src: TDU PDB.
	// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
	static HK_FORCE_INLINE const char* getName() { return "Broadphase"; }
	// FUNCTION PC1.2.1 0x0091E7B0 XB1.2.1 0x828457B8 PC1.2 0x00776AB0 PC1.1 0x008104C0 PC1.0 0x008103F0 XB1.0 ?.
	hkBroadphaseViewer(const hkArray<hkProcessContext*>& contexts);
	// FUNCTION PC1.2.1 0x0091E860 XB1.2.1 0x82845898 PC1.2 0x00776B60 PC1.1 0x00810570 PC1.0 0x008104A0 XB1.0 ?.
	virtual ~hkBroadphaseViewer();
	// Name src: OR PDB.
	// FUNCTION PC1.2.1 0x0091E9A0 XB1.2.1 0x82845AD0 PC1.2 0x00776CA0 PC1.1 0x008106B0 PC1.0 0x008105E0 XB1.0 ?.
	virtual void postSimulationCallback(hkWorld* world, const hkStepInfo& stepInfo);
	// Name src: OR PDB.
	// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
	virtual void worldAddedCallback(hkWorld* world) {}
	// Name src: OR PDB.
	// FUNCTION PC1.2.1 F0x009266A0 XB1.2.1 ? PC1.2 F0x00742380 PC1.1 F0x004C06E0 PC1.0 F0x00465800 XB1.0 ?.
	virtual void worldRemovedCallback(hkWorld* world) {}
	hkObjectArray<hkDisplayAABB> m_broadPhaseDisplayGeometries;	// +0x2C. Name src: inferred
	static int m_tag;
};

#endif
