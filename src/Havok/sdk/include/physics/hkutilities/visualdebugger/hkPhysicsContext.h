// File src: OR PDB (W:/Altar/Oblivion/Sources/Havok/sdk/include/physics/hkutilities/visualdebugger/hkPhysicsContext.h).
#ifndef HK_SDK_PHYSICS_HKUTILITIES_VISUALDEBUGGER_HKPHYSICSCONTEXT_H
#define HK_SDK_PHYSICS_HKUTILITIES_VISUALDEBUGGER_HKPHYSICSCONTEXT_H
#include <hkbase/hkBase.h>
#include <hkmath/hkMath.h>
#include <hkdynamics/action/hkActionListener.h>
#include <hkdynamics/constraint/hkConstraintListener.h>
#include <hkdynamics/entity/hkEntityListener.h>
#include <hkdynamics/Phantom/hkPhantomListener.h>
#include <hkvisualize/hkProcessContext.h>
#include <hkdynamics/world/listener/hkWorldDeletionListener.h>
class hkAction;
class hkConstraintInstance;
class hkEntity;
class hkPhantom;
class hkVisualDebugger;
class hkWorld;

// Havok 3.x declares it in hkPhysicsContext.h.
// Type location src: inferred.
class hkPhysicsContextWorldListener
{
public:
    virtual void worldAddedCallback(hkWorld*) = 0;    /* pure in 3.1: vtable 0xAA2B9C = purecall x2 (hkWorldViewerBase ctor 0x9491F0) */
    virtual void worldRemovedCallback(hkWorld*) = 0;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE hkPhysicsContextWorldListener() {}
};


// Type location src: OR PDB.
// CLASS hkPhysicsContext. Name src: TDU PDB
class hkPhysicsContext : public hkReferencedObject, public hkProcessContext, public hkWorldDeletionListener, public hkEntityListener, public hkPhantomListener, public hkConstraintListener, public hkActionListener
{
	friend class hkBroadphaseViewer;
	friend class hkConstraintViewer;
	friend class hkContactPointViewer;
	friend class hkConvexRadiusViewer;
	friend class hkForcedContactPointViewer;
	friend class hkPhantomDisplayViewer;
	friend class hkRigidBodyCentreOfMassViewer;
	friend class hkRigidBodyInertiaViewer;
	friend class hkShapeDisplayViewer;
	friend class hkSimulationIslandViewer;
	friend class hkSweptTransformDisplayViewer;
	friend class hkWorldMemoryViewer;
public:
    HK_DECLARE_CLASS_ALLOCATOR(HK_MEMORY_CLASS_VDB)
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008CB220 XB1.2.1 0x827DFDD8 PC1.2 0x007234E0 PC1.1 0x0079BEA0 PC1.0 0x0079C110 XB1.0 ?.
    hkPhysicsContext();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008CABF0 XB1.2.1 0x827DF368 PC1.2 0x00722EB0 PC1.1 0x0079B880 PC1.0 0x0079BAF0 XB1.0 ?.
    static void registerAllPhysicsProcesses();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008CB2C0 XB1.2.1 0x827DFEF0 PC1.2 0x00723580 PC1.1 0x0079BF40 PC1.0 0x0079C1B0 XB1.0 ?.
    virtual const char* getType();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008CB070 XB1.2.1 0x827DFB10 PC1.2 0x00723330 PC1.1 0x0079BD00 PC1.0 0x0079BF70 XB1.0 ?.
    void addWorld(hkWorld*);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008CAFF0 XB1.2.1 0x827DFA20 PC1.2 0x007232B0 PC1.1 0x0079BC80 PC1.0 0x0079BEF0 XB1.0 ?.
    void removeWorld(hkWorld*);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008CB120 XB1.2.1 0x827DFC18 PC1.2 0x007233E0 PC1.1 0x0079BDB0 PC1.0 0x0079C020 XB1.0 ?.
    void addWorldAddedListener(hkPhysicsContextWorldListener*);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008CAF40 XB1.2.1 ? PC1.2 0x00723200 PC1.1 0x0079BBD0 PC1.0 0x0079BE40 XB1.0 ?.
    void removeWorldAddedListener(hkPhysicsContextWorldListener*);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008CAF80 XB1.2.1 0x827DF970 PC1.2 0x00723240 PC1.1 0x0079BC10 PC1.0 0x0079BE80 XB1.0 ?.
    virtual void setOwner(hkVisualDebugger*);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008CB110 XB1.2.1 0x827DFC10 PC1.2 0x007233D0 PC1.1 0x0079BDA0 PC1.0 0x0079C010 XB1.0 ?.
    virtual void worldDeletedCallback(hkWorld*);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008CAC40 XB1.2.1 0x827DF3B8 PC1.2 0x00722F00 PC1.1 0x0079B8D0 PC1.0 0x0079BB40 XB1.0 ?.
    virtual void entityAddedCallback(hkEntity*);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008CAC60 XB1.2.1 0x827DF3E0 PC1.2 0x00722F20 PC1.1 0x0079B8F0 PC1.0 0x0079BB60 XB1.0 ?.
    virtual void entityRemovedCallback(hkEntity*);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008CAC70 XB1.2.1 0x827DF3F8 PC1.2 0x00722F30 PC1.1 0x0079B900 PC1.0 0x0079BB70 XB1.0 ?.
    virtual void phantomAddedCallback(hkPhantom*);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008CAC90 XB1.2.1 0x827DF420 PC1.2 0x00722F50 PC1.1 0x0079B920 PC1.0 0x0079BB90 XB1.0 ?.
    virtual void phantomRemovedCallback(hkPhantom*);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008CACA0 XB1.2.1 0x827DF438 PC1.2 0x00722F60 PC1.1 0x0079B930 PC1.0 0x0079BBA0 XB1.0 ?.
    virtual void constraintAddedCallback(hkConstraintInstance*);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008CACE0 XB1.2.1 0x827DF4B8 PC1.2 0x00722FA0 PC1.1 0x0079B970 PC1.0 0x0079BBE0 XB1.0 ?.
    virtual void constraintRemovedCallback(hkConstraintInstance*);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008CAD10 XB1.2.1 0x827DF528 PC1.2 0x00722FD0 PC1.1 0x0079B9A0 PC1.0 0x0079BC10 XB1.0 ?.
    virtual void actionAddedCallback(hkAction*);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008CAD30 XB1.2.1 0x827DF550 PC1.2 0x00722FF0 PC1.1 0x0079B9C0 PC1.0 0x0079BC30 XB1.0 ?.
    virtual void actionRemovedCallback(hkAction*);
protected:
    // FUNCTION PC1.2.1 0x008CB330 XB1.2.1 0x827DFF30 PC1.2 0x007235F0 PC1.1 0x0079BFB0 PC1.0 0x0079C220 XB1.0 ?.
    virtual ~hkPhysicsContext();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008CAD40 XB1.2.1 0x827DF568 PC1.2 0x00723000 PC1.1 0x0079B9D0 PC1.0 0x0079BC40 XB1.0 ?.
    void addForInspection(hkWorld*);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008CAE40 XB1.2.1 0x827DF738 PC1.2 0x00723100 PC1.1 0x0079BAD0 PC1.0 0x0079BD40 XB1.0 ?.
    void removeFromInspection(hkWorld*);
    hkArray<hkWorld*> m_worlds;  // +0x5C. Name src: OR PDB
    hkArray<hkPhysicsContextWorldListener*> m_addListeners;  // +0x68. Name src: OR PDB
};


#endif
