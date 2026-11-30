// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkutilities/hkContactPointViewer.obj).
// Draws contact points and normals ("ContactPoints"). Layout (create 0x91E010, dtor 0x91DFA0): hkWorldViewerBase
// (0x28, see that header) followed by the hkCollisionListener subobject at +0x28; size 0x2C. Vtables: primary
// 0xA9D81C (~dtor ??_G 0x91E060, calcStatistics), hkProcess part 0xA9D804, world-listener part 0xA9D7FC (worldAdded
// 0x91DB50, worldRemoved 0x91DB80), hkCollisionListener part 0xA9D7E8. Name src: Havok 5.
#ifndef HK_SDK_PHYSICS_HKUTILITIES_VISUALDEBUGGER_VIEWER_COLLIDE_HKCONTACTPOINTVIEWER_H
#define HK_SDK_PHYSICS_HKUTILITIES_VISUALDEBUGGER_VIEWER_COLLIDE_HKCONTACTPOINTVIEWER_H
#include <hkbase/hkBase.h>
#include <hkmath/hkMath.h>
#include <hkutilities/visualdebugger/viewer/hkWorldViewerBase.h>
#include <hkdynamics/collide/hkCollisionListener.h>
#include <hkutilities/visualdebugger/hkPhysicsContext.h>
#include <hkdynamics/world/hkWorld.h>

class hkDebugDisplayHandler;
class hkWorld;

// Type location src: TDU PDB.
class hkContactPointViewer : public hkWorldViewerBase, public hkCollisionListener
{
public:
	// Name src: OR PDB.
	// FUNCTION PC1.2.1 0x0091E060 XB1.2.1 0x82844EB0 PC1.2 0x00776390 PC1.1 0x0080FD40 PC1.0 0x0080FC70 XB1.0 ?.
	static hkProcess* HK_CALL create(const hkArray<hkProcessContext*>& contexts);
	// Name src: OR PDB.
	// FUNCTION PC1.2.1 0x0091E090 XB1.2.1 0x82844F18 PC1.2 0x007763C0 PC1.1 0x0080FD70 PC1.0 0x0080FCA0 XB1.0 ?.
	static void HK_CALL registerViewer();
	// Name src: OR PDB.
	// FUNCTION PC1.2.1 0x0091DF30 XB1.2.1 ? PC1.2 0x00770FF0 PC1.1 0x0080FC50 PC1.0 0x0080FB80 XB1.0 ?.
	virtual int getProcessTag();
	// Name src: OR PDB.
	// FUNCTION PC1.2.1 0x0091DF60 XB1.2.1 0x82844D18 PC1.2 0x00771060 PC1.1 F0x0080F5D0 PC1.0 F0x0080F4A0 XB1.0 ?.
	virtual void init();
	// Name src: TDU PDB.
	// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
	static HK_FORCE_INLINE const char* getName() { return "ContactPoints"; }
	// Name src: TDU PDB.
	// FUNCTION PC1.2.1 - XB1.2.1 0x82844C88 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
	HK_FORCE_INLINE hkContactPointViewer(const hkArray<hkProcessContext*>& contexts) : hkWorldViewerBase(contexts) {}
	// Name src: TDU PDB.
	// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
	virtual ~hkContactPointViewer();
	// Name src: OR PDB.
	// FUNCTION PC1.2.1 0x0091DB50 XB1.2.1 ? PC1.2 0x007758A0 PC1.1 0x0080F210 PC1.0 0x0080F7A0 XB1.0 ?.
	virtual void worldAddedCallback(hkWorld* world);
	// Name src: OR PDB.
	// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
	virtual void worldRemovedCallback(hkWorld* world);
	// Name src: OR PDB.
	// FUNCTION PC1.2.1 0x0091DBB0 XB1.2.1 0x82844908 PC1.2 0x00775F20 PC1.1 0x0080F8D0 PC1.0 0x0080F800 XB1.0 ?.
	virtual void contactPointAddedCallback(hkContactPointAddedEvent& event);
	// Name src: OR PDB.
	// FUNCTION PC1.2.1 F0x009266A0 XB1.2.1 ? PC1.2 F0x00742380 PC1.1 F0x004C06E0 PC1.0 F0x00465800 XB1.0 ?.
	virtual void contactPointConfirmedCallback(hkContactPointConfirmedEvent& event);
	// Name src: OR PDB.
	// FUNCTION PC1.2.1 F0x009266A0 XB1.2.1 ? PC1.2 F0x00742380 PC1.1 F0x004C06E0 PC1.0 F0x00465800 XB1.0 ?.
	virtual void contactPointRemovedCallback(hkContactPointRemovedEvent& event);
	// Name src: OR PDB.
	// FUNCTION PC1.2.1 0x0091DEB0 XB1.2.1 0x82844C20 PC1.2 0x00776220 PC1.1 0x0080FBD0 PC1.0 0x0080FB00 XB1.0 ?.
	virtual void contactProcessCallback(hkContactProcessEvent& event);
	static int m_tag;
};

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void hkContactPointViewer::worldRemovedCallback(hkWorld* world)
{
	world->removeCollisionListener(this);
}

// Name src: TDU PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline hkContactPointViewer::~hkContactPointViewer()
{
	if (m_context)
	{
		for (int i = 0; i < m_context->m_worlds.getSize(); i++)
		{
			worldRemovedCallback(m_context->m_worlds[i]);
		}
	}
}

#endif
