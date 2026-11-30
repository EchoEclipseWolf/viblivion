// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkutilities/hkRigidBodyInertiaViewer.obj).
// Draws the inertia tensor of every rigid body as a magenta box ("Tensor", string 0xA9D328, tag 0xBA841C). Layout
// (ctor 0x919D90, dtor 0x919E30): hkWorldViewerBase (0x28), hkEntityListener +0x28, hkWorldPostSimulationListener
// +0x2C, m_entitiesCreated +0x30, m_displayBoxes +0x3C (hkObjectArray of 0x70-byte hkDisplayBox); size 0x48. 1. Name
// src: Havok 5.
#ifndef HK_SDK_PHYSICS_HKUTILITIES_VISUALDEBUGGER_VIEWER_DYNAMICS_HKRIGIDBODYINERTIAVIEWER_H
#define HK_SDK_PHYSICS_HKUTILITIES_VISUALDEBUGGER_VIEWER_DYNAMICS_HKRIGIDBODYINERTIAVIEWER_H
#include <hkbase/hkBase.h>
#include <hkmath/hkMath.h>
#include <hkbase/htl/hkArray.h>
#include <hkbase/htl/hkObjectArray.h>
#include <hkutilities/visualdebugger/viewer/hkWorldViewerBase.h>
#include <hkdynamics/world/listener/hkWorldPostSimulationListener.h>
#include <hkdynamics/entity/hkEntityListener.h>
#include <hkvisualize/shape/hkDisplayBox.h>

class hkDebugDisplayHandler;
class hkWorld;
class hkRigidBody;
class hkEntity;
class hkStepInfo;

// Type location src: TDU PDB.
class hkRigidBodyInertiaViewer : public hkWorldViewerBase, public hkEntityListener, public hkWorldPostSimulationListener
{
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00919F80 XB1.2.1 0x8283F5B0 PC1.2 0x00772220 PC1.1 0x0080BC50 PC1.0 0x0080BBE0 XB1.0 ?.
    static hkProcess* HK_CALL create(const hkArray<hkProcessContext*>& contexts);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00919FB0 XB1.2.1 0x8283F618 PC1.2 0x00772250 PC1.1 0x0080BC80 PC1.0 0x0080BC10 XB1.0 ?.
    static void HK_CALL registerViewer();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00919DF0 XB1.2.1 0x8283F378 PC1.2 0x00772090 PC1.1 0x0080BAC0 PC1.0 0x0080BA50 XB1.0 ?.
    virtual int getProcessTag();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00919D40 XB1.2.1 0x8283F210 PC1.2 0x00771FB0 PC1.1 0x0080BA20 PC1.0 0x0080B990 XB1.0 ?.
    virtual void init();
    // Name src: TDU PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static inline const char* getName() { return "Tensor"; }
    // FUNCTION PC1.2.1 0x00919D90 XB1.2.1 0x8283F2D8 PC1.2 0x00772030 PC1.1 0x0080BA60 PC1.0 0x0080B9F0 XB1.0 ?.
    hkRigidBodyInertiaViewer(const hkArray<hkProcessContext*>& contexts);
    // FUNCTION PC1.2.1 0x00919E30 XB1.2.1 0x8283F3A0 PC1.2 0x007720D0 PC1.1 0x0080BB00 PC1.0 0x0080BA90 XB1.0 ?.
    virtual ~hkRigidBodyInertiaViewer();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x0091C620 XB1.2.1 ? PC1.2 F0x007749C0 PC1.1 F0x0080B920 PC1.0 F0x0080B850 XB1.0 ?.
    void addWorld(hkWorld* world);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void removeWorld(hkWorld* world);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    virtual void entityAddedCallback(hkEntity* entity);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    virtual void entityRemovedCallback(hkEntity* entity);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0091A000 XB1.2.1 0x8283F6C0 PC1.2 0x007722A0 PC1.1 0x0080BCD0 PC1.0 0x0080BC60 XB1.0 ?.
    virtual void postSimulationCallback(hkWorld* world, const hkStepInfo& stepInfo);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    virtual void worldAddedCallback(hkWorld* world);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    virtual void worldRemovedCallback(hkWorld* world);

    hkArray<hkRigidBody*> m_entitiesCreated;  // +0x30. Name src: inferred
    hkObjectArray<hkDisplayBox> m_displayBoxes;  // +0x3C. Name src: inferred
    static int m_tag;
};


#endif
