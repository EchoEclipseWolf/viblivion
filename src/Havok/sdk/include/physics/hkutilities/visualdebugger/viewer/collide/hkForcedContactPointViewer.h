// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkutilities/hkForcedContactPointViewer.obj).
// Contact point viewer that also forces the contact callbacks every step ("ForcedContactPoints"). A sibling of
// hkContactPointViewer, not a subclass: hkWorldViewerBase + hkCollisionListener, size 0x2C. The dtor 0x91D890 stores
// only its own vtables, runs its own world loop, resets the hkCollisionListener vtable and tail-jumps to
// ~hkWorldViewerBase. Vtables: primary 0xA9D7C4, hkProcess part 0xA9D7AC, world-listener part 0xA9D7FC,
// hkCollisionListener part 0xA9D798. Name src: EXE.
#ifndef HK_SDK_PHYSICS_HKUTILITIES_VISUALDEBUGGER_VIEWER_COLLIDE_HKFORCEDCONTACTPOINTVIEWER_H
#define HK_SDK_PHYSICS_HKUTILITIES_VISUALDEBUGGER_VIEWER_COLLIDE_HKFORCEDCONTACTPOINTVIEWER_H
#include <hkbase/hkBase.h>
#include <hkmath/hkMath.h>
#include <hkutilities/visualdebugger/viewer/hkWorldViewerBase.h>
#include <hkdynamics/collide/hkCollisionListener.h>
#include <hkutilities/visualdebugger/hkPhysicsContext.h>
#include <hkdynamics/world/hkWorld.h>

// Type location src: OR PDB.
// CLASS hkForcedContactPointViewer. Name src: EXE
class hkForcedContactPointViewer : public hkWorldViewerBase, public hkCollisionListener
{
public:
	// Name src: OR PDB.
	// FUNCTION PC1.2.1 0x0091DB00 XB1.2.1 0x82844840 PC1.2 0x00775EA0 PC1.1 0x0080F880 PC1.0 0x0080F750 XB1.0 ?.
	static hkProcess* HK_CALL create(const hkArray<hkProcessContext*>& contexts);
	// Name src: OR PDB.
	// FUNCTION PC1.2.1 0x0091DB30 XB1.2.1 0x828448A8 PC1.2 0x00775ED0 PC1.1 0x0080F8B0 PC1.0 0x0080F780 XB1.0 ?.
	static void HK_CALL registerViewer();
	// Name src: OR PDB.
	// FUNCTION PC1.2.1 0x0091D860 XB1.2.1 ? PC1.2 0x00775C00 PC1.1 0x0080F5A0 PC1.0 0x0080F470 XB1.0 ?.
	virtual int getProcessTag();
	// Name src: OR PDB.
	// FUNCTION PC1.2.1 F0x0091DF60 XB1.2.1 ? PC1.2 F0x00771060 PC1.1 0x0080F5D0 PC1.0 0x0080F4A0 XB1.0 ?.
	virtual void init();
	// Name src: TDU PDB.
	// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
	static HK_FORCE_INLINE const char* getName() { return "ForcedContactPoints"; }
	// Name src: TDU PDB.
	// FUNCTION PC1.2.1 - XB1.2.1 0x82844688 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
	hkForcedContactPointViewer(const hkArray<hkProcessContext*>& contexts);
	// FUNCTION PC1.2.1 0x0091D890 XB1.2.1 0x82844718 PC1.2 0x00775C30 PC1.1 0x0080F610 PC1.0 0x0080F4E0 XB1.0 ?.
	virtual ~hkForcedContactPointViewer();
	// Name src: OR PDB.
	// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
	virtual void worldAddedCallback(hkWorld* world);
	// Name src: OR PDB.
	// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
	virtual void worldRemovedCallback(hkWorld* world);
	// Name src: OR PDB.
	// FUNCTION PC1.2.1 0x0091D9D0 XB1.2.1 0x82844200 PC1.2 0x00775D70 PC1.1 0x0080F750 PC1.0 0x0080F620 XB1.0 ?.
	virtual void contactPointAddedCallback(hkContactPointAddedEvent& event);
	// Name src: OR PDB.
	// FUNCTION PC1.2.1 0x0091D900 XB1.2.1 ? PC1.2 0x00775CA0 PC1.1 0x0080F680 PC1.0 0x0080F550 XB1.0 ?.
	virtual void contactPointConfirmedCallback(hkContactPointConfirmedEvent& event);
	// Name src: OR PDB.
	// FUNCTION PC1.2.1 F0x009266A0 XB1.2.1 ? PC1.2 F0x00742380 PC1.1 F0x004C06E0 PC1.0 F0x00465800 XB1.0 ?.
	virtual void contactPointRemovedCallback(hkContactPointRemovedEvent& event);
	// Name src: OR PDB.
	// FUNCTION PC1.2.1 0x0091D7E0 XB1.2.1 0x82844620 PC1.2 0x00775B80 PC1.1 0x0080F520 PC1.0 0x0080F3F0 XB1.0 ?.
	virtual void contactProcessCallback(hkContactProcessEvent& event);
	static int m_tag;
};

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void hkForcedContactPointViewer::worldRemovedCallback(hkWorld* world)
{
	world->removeCollisionListener(this);
}

#endif
