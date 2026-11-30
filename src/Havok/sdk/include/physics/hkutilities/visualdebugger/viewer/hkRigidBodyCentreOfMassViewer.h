// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkutilities/hkRigidBodyCentreOfMassViewer.obj).
// Draws the three body axes through every non-fixed rigid body's centre of mass ("CentreOfMass", string 0xA9D624, tag
// 0xBA8444). Layout (as hkSweptTransformDisplayViewer): hkWorldViewerBase (0x28), hkEntityListener +0x28,
// hkWorldPostSimulationListener +0x2C, m_entitiesCreated +0x30, size 0x3C (ctor 0x91C9D0, dtor 0x91CAB0). Vtables:
// primary 0xA9D6B0 (~dtor ??_G 0x91CC00), hkProcess part 0xA9D698, world-listener 0xA9D350, entity listener 0xA9D684,
// post-simulation 0xA9D678. 1. Name src: Havok 5.
#ifndef HK_SDK_PHYSICS_HKUTILITIES_VISUALDEBUGGER_VIEWER_DYNAMICS_HKRIGIDBODYCENTREOFMASSVIEWER_H
#define HK_SDK_PHYSICS_HKUTILITIES_VISUALDEBUGGER_VIEWER_DYNAMICS_HKRIGIDBODYCENTREOFMASSVIEWER_H
#include <hkbase/hkBase.h>
#include <hkmath/hkMath.h>
#include <hkbase/htl/hkArray.h>
#include <hkutilities/visualdebugger/viewer/hkWorldViewerBase.h>
#include <hkdynamics/world/listener/hkWorldPostSimulationListener.h>
#include <hkdynamics/entity/hkEntityListener.h>
class hkDebugDisplayHandler;
class hkWorld;
class hkRigidBody;
class hkEntity;
class hkStepInfo;

// Type location src: TDU PDB.
class hkRigidBodyCentreOfMassViewer : public hkWorldViewerBase, public hkEntityListener, public hkWorldPostSimulationListener
{
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0091CBB0 XB1.2.1 0x828432E8 PC1.2 0x00774F20 PC1.1 0x0080E890 PC1.0 0x0080E7C0 XB1.0 ?.
    static hkProcess* HK_CALL create(const hkArray<hkProcessContext*>& contexts);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0091CBE0 XB1.2.1 0x82843350 PC1.2 0x00774F50 PC1.1 0x0080E8C0 PC1.0 0x0080E7F0 XB1.0 ?.
    static void HK_CALL registerViewer();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0091CA30 XB1.2.1 0x82843148 PC1.2 F0x00772090 PC1.1 0x0080E700 PC1.0 0x0080E650 XB1.0 ?.
    virtual int getProcessTag();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0091CA70 XB1.2.1 0x82843170 PC1.2 0x00774E10 PC1.1 0x0080E740 PC1.0 0x0080E690 XB1.0 ?.
    virtual void init();
    // Name src: TDU PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static inline const char* getName() { return "CentreOfMass"; }
    // FUNCTION PC1.2.1 0x0091C9D0 XB1.2.1 0x828430A8 PC1.2 0x00774D70 PC1.1 0x0080E6A0 PC1.0 0x0080E5F0 XB1.0 ?.
    hkRigidBodyCentreOfMassViewer(const hkArray<hkProcessContext*>& contexts);
    // FUNCTION PC1.2.1 0x0091CAB0 XB1.2.1 0x828431D8 PC1.2 0x00774E50 PC1.1 0x0080E780 PC1.0 0x0080E6D0 XB1.0 ?.
    virtual ~hkRigidBodyCentreOfMassViewer();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0091C620 XB1.2.1 0x82842B90 PC1.2 0x007749C0 PC1.1 0x0080B920 PC1.0 0x0080B850 XB1.0 ?.
    void addWorld(hkWorld* world);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00919C40 XB1.2.1 0x828429E8 PC1.2 0x007748C0 PC1.1 0x0080E2F0 PC1.0 0x0080E280 XB1.0 ?.
    void removeWorld(hkWorld* world);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0091CB70 XB1.2.1 ? PC1.2 0x00771FF0 PC1.1 0x0080E850 PC1.0 0x0080E780 XB1.0 ?.
    virtual void entityAddedCallback(hkEntity* entity);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0091C720 XB1.2.1 ? PC1.2 0x00774AC0 PC1.1 0x0080E3F0 PC1.0 0x0080B950 XB1.0 ?.
    virtual void entityRemovedCallback(hkEntity* entity);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0091C760 XB1.2.1 0x82842D38 PC1.2 0x00774B00 PC1.1 0x0080E430 PC1.0 0x0080E380 XB1.0 ?.
    virtual void postSimulationCallback(hkWorld* world, const hkStepInfo& stepInfo);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0091CB60 XB1.2.1 ? PC1.2 0x00774F10 PC1.1 0x0080E840 PC1.0 0x0080B9E0 XB1.0 ?.
    virtual void worldAddedCallback(hkWorld* world);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00919D80 XB1.2.1 ? PC1.2 0x00774F00 PC1.1 0x0080E830 PC1.0 0x0080B9D0 XB1.0 ?.
    virtual void worldRemovedCallback(hkWorld* world);

    hkArray<hkRigidBody*> m_entitiesCreated;  // +0x30. Name src: inferred
    static int m_tag;
};


#endif
