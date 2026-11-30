// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkdynamics/hkBackstepSimulation.obj).
// Obj). No user-declared destructor. Name src: TDU PDB vtable/ctor/dtor emitted in hkWorld.
#ifndef HK_SDK_PHYSICS_HKDYNAMICS_WORLD_SIMULATION_BACKSTEP_HKBACKSTEPSIMULATION_H
#define HK_SDK_PHYSICS_HKDYNAMICS_WORLD_SIMULATION_BACKSTEP_HKBACKSTEPSIMULATION_H
#include <hkinternal/dynamics/world/simulation/continuous/hkContinuousSimulation.h>

// Type location src: TDU PDB.
// CLASS hkBackstepSimulation. Name src: TDU PDB
class hkBackstepSimulation : public hkContinuousSimulation
{
public:
	// Type location src: inferred.
	enum BackstepMode { SIMPLE = 0, NON_PENETRATING = 1 };
	HK_DECLARE_CLASS_ALLOCATOR(HK_MEMORY_CLASS_BASE_CLASS)
	// Name src: TDU PDB.
	// FUNCTION PC1.2.1 - XB1.2.1 0x827A1C68 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
	hkBackstepSimulation(BackstepMode mode) : hkContinuousSimulation(1), m_backsteppingMode(mode) {}
	virtual void simulateToi(hkWorld* world, hkToiEvent& event, hkReal physicsDeltaTime);  // Vtable slot 11.
	BackstepMode m_backsteppingMode;  // +0x28. Name src: inferred
};


#endif
