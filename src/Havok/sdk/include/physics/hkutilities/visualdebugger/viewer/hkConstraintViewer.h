// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkutilities/hkConstraintViewer.obj).
/* Havok 3.1 hkConstraintViewer: draws every constraint ("Constraints", tag 0xBA845C). Layout (ctor 0x91E3F0, dtor 0x91E4A0):
   hkWorldViewerBase (0x28), hkWorldPostSimulationListener subobject +0x28, m_constraints +0x2C; size 0x38.
   Vtables: primary 0xA9D86C (~dtor ??_G 0x91E730), hkProcess part 0xA9D854, world-listener part 0xA9D84C
   (worldAdded 0x91E780, worldRemoved 0x9191A0), post-simulation part 0xA9D840 (postSimulation 0x91E540).
   Name src: Havok 5.1; hierarchy from ctor/dtor vtable stores. */
#ifndef HK_SDK_PHYSICS_HKUTILITIES_VISUALDEBUGGER_VIEWER_DYNAMICS_HKCONSTRAINTVIEWER_H
#define HK_SDK_PHYSICS_HKUTILITIES_VISUALDEBUGGER_VIEWER_DYNAMICS_HKCONSTRAINTVIEWER_H
#include <hkbase/hkBase.h>
#include <hkmath/hkMath.h>
#include <hkutilities/visualdebugger/viewer/hkWorldViewerBase.h>
#include <hkdynamics/world/listener/hkWorldPostSimulationListener.h>

class hkDebugDisplayHandler;
class hkWorld;
class hkConstraintInstance;
class hkStepInfo;

// Type location src: TDU PDB.
class hkConstraintViewer : public hkWorldViewerBase, public hkWorldPostSimulationListener
{
public:
	HK_DECLARE_CLASS_ALLOCATOR(HK_MEMORY_CLASS_TOOLS)
	// Name src: OR PDB.
	// FUNCTION PC1.2.1 0x0091E730 XB1.2.1 0x82845710 PC1.2 0x00776A60 PC1.1 0x00810470 PC1.0 0x00810340 XB1.0 ?.
	static hkProcess* HK_CALL create(const hkArray<hkProcessContext*>& contexts);
	// Name src: OR PDB.
	// FUNCTION PC1.2.1 0x0091E760 XB1.2.1 0x82845778 PC1.2 0x00776A90 PC1.1 0x008104A0 PC1.0 0x00810370 XB1.0 ?.
	static void HK_CALL registerViewer();
	// Name src: OR PDB.
	// FUNCTION PC1.2.1 0x0091E470 XB1.2.1 0x82845350 PC1.2 0x007767A0 PC1.1 0x008101B0 PC1.0 0x00810080 XB1.0 ?.
	virtual int getProcessTag();
	// Name src: TDU PDB.
	// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
	static HK_FORCE_INLINE const char* getName() { return "Constraints"; }
	// FUNCTION PC1.2.1 0x0091E3F0 XB1.2.1 0x82845290 PC1.2 0x00776720 PC1.1 0x00810130 PC1.0 0x00810000 XB1.0 ?.
	hkConstraintViewer(const hkArray<hkProcessContext*>& contexts);
	// FUNCTION PC1.2.1 0x0091E4A0 XB1.2.1 0x82845370 PC1.2 0x007767D0 PC1.1 0x008101E0 PC1.0 0x008100B0 XB1.0 ?.
	virtual ~hkConstraintViewer();
	// Name src: OR PDB.
	// FUNCTION PC1.2.1 0x0091E540 XB1.2.1 0x82845460 PC1.2 0x00776870 PC1.1 0x00810280 PC1.0 0x00810150 XB1.0 ?.
	virtual void postSimulationCallback(hkWorld* world, const hkStepInfo& stepInfo);
	// Name src: OR PDB.
	// FUNCTION PC1.2.1 0x0091E780 XB1.2.1 ? PC1.2 0x007714E0 PC1.1 0x0080FD90 PC1.0 0x00810390 XB1.0 ?.
	virtual void worldAddedCallback(hkWorld* world);
	// Name src: OR PDB.
	// FUNCTION PC1.2.1 0x009191A0 XB1.2.1 ? PC1.2 0x00771510 PC1.1 0x0080FDC0 PC1.0 0x008103C0 XB1.0 ?.
	virtual void worldRemovedCallback(hkWorld* world);
	// Name src: OR PDB.
	// FUNCTION PC1.2.1 0x0091E120 XB1.2.1 0x82844FA8 PC1.2 0x00776450 PC1.1 0x0080FE60 PC1.0 0x0080FD30 XB1.0 ?.
	void draw(hkConstraintInstance* constraint, hkDebugDisplayHandler* displayHandler);
	hkArray<hkConstraintInstance*> m_constraints;	// +0x2C. Name src: inferred
	static int m_tag;
};

#endif
