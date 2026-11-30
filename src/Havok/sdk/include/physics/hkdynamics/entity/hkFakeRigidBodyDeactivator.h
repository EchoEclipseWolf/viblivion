// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkdynamics/hkFakeRigidBodyDeactivator.obj).
// The never-deactivate deactivator: one shared static instance installed by hkRigidBody::setDeactivator.
#ifndef HK_DYNAMICS_FAKE_RIGID_BODY_DEACTIVATOR_H
#define HK_DYNAMICS_FAKE_RIGID_BODY_DEACTIVATOR_H
#include <hkdynamics/entity/hkRigidBodyDeactivator.h>

// Type location src: TDU PDB.
class hkFakeRigidBodyDeactivator : public hkRigidBodyDeactivator
{
public:
    // Name src: TDU PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    hkFakeRigidBodyDeactivator();
    // Name src: TDU PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    hkFakeRigidBodyDeactivator(hkFinishLoadedObjectFlag);  // Reflection finish ctor.
	// Name src: OR PDB.
	// FUNCTION PC1.2.1 F0x008E9FE0 XB1.2.1 ? PC1.2 F0x007414A0 PC1.1 F0x007D0A80 PC1.0 F0x007D0A40 XB1.0 ?.
	virtual hkBool shouldDeactivateHighFrequency(const hkEntity*);
	// Name src: TDU PDB.
	// FUNCTION PC1.2.1 F0x008E9FD0 XB1.2.1 ? PC1.2 F0x00742250 PC1.1 F0x007D0A70 PC1.0 F0x007D0A30 XB1.0 ?.
	virtual hkBool shouldDeactivateLowFrequency(const hkEntity*);
	// Name src: TDU PDB.
	// FUNCTION PC1.2.1 F0x008ECC50 XB1.2.1 ? PC1.2 F0x007455B0 PC1.1 F0x00818790 PC1.0 F0x0063A1D0 XB1.0 ?.
	virtual hkRigidBodyDeactivator::DeactivatorType getRigidBodyDeactivatorType() const;
	// Name src: TDU PDB; body: 5.1 hkpFakeRigidBodyDeactivator.inl.
	// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
	static HK_FORCE_INLINE hkFakeRigidBodyDeactivator* HK_CALL getFakeRigidBodyDeactivator() { return &m_fakeRigidBodyDeactivator; }
	static hkFakeRigidBodyDeactivator m_fakeRigidBodyDeactivator;
};

#endif
