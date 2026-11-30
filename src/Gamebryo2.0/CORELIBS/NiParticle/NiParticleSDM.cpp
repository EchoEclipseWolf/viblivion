// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiParticle/NiParticleSDM.cpp).
#include "Gamebryo2.0/CORELIBS/NiMain/NiStream.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiMeshParticleSystem.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiMeshPSysData.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiParticlePCH.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiParticleSDM.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiParticleSystem.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiPSysAgeDeathModifier.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiPSysAirFieldAirFrictionCtlr.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiPSysAirFieldInheritVelocityCtlr.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiPSysAirFieldModifier.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiPSysAirFieldSpreadCtlr.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiPSysBombModifier.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiPSysBoundUpdateModifier.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiPSysBoxEmitter.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiPSysColliderManager.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiPSysColorModifier.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiPSysCylinderEmitter.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiPSysData.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiPSysDragFieldModifier.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiPSysDragModifier.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiPSysEmitterCtlr.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiPSysEmitterCtlrData.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiPSysEmitterDeclinationCtlr.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiPSysEmitterDeclinationVarCtlr.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiPSysEmitterInitialRadiusCtlr.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiPSysEmitterLifeSpanCtlr.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiPSysEmitterPlanarAngleCtlr.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiPSysEmitterPlanarAngleVarCtlr.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiPSysEmitterSpeedCtlr.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiPSysFieldAttenuationCtlr.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiPSysFieldMagnitudeCtlr.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiPSysFieldMaxDistanceCtlr.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiPSysGravityFieldModifier.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiPSysGravityModifier.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiPSysGravityStrengthCtlr.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiPSysGrowFadeModifier.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiPSysInitialRotAngleCtlr.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiPSysInitialRotAngleVarCtlr.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiPSysInitialRotSpeedCtlr.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiPSysInitialRotSpeedVarCtlr.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiPSysMeshEmitter.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiPSysMeshUpdateModifier.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiPSysModifierActiveCtlr.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiPSysPlanarCollider.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiPSysPositionModifier.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiPSysRadialFieldModifier.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiPSysResetOnLoopCtlr.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiPSysRotationModifier.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiPSysSpawnModifier.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiPSysSphereEmitter.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiPSysSphericalCollider.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiPSysTurbulenceFieldModifier.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiPSysUpdateCtlr.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiPSysVortexFieldModifier.h"
#include "Gamebryo2.0/CORELIBS/NiSystem/NiStaticDataManager.h"

// GLOBAL PC1.2.1 0x00B407C0 XB1.2.1 ? PC1.2 0x00BA5144 PC1.1 0x00B62538 PC1.0 0x00B488D0 XB1.0 ?. Name src: Gamebryo 2.3.0.1
bool NiParticleSDM::ms_bInitialized = false;

// Name src: Gamebryo 2.3.0.1. Locals src: OR PDB. GLOBAL PC1.2.1 0x00B40818 XB1.2.1 ? PC1.2 0x00BA519C PC1.1 0x00B62594 PC1.0 0x00B4892C XB1.0 ? `NiParticleSDM::NiParticleSDM'::`2'::siCounter
// FUNCTION PC1.2.1 0x00749280 XB1.2.1 ? PC1.2 0x0090E920 PC1.1 0x00721A80 PC1.0 0x00721D00 XB1.0 ?.
NiParticleSDM::NiParticleSDM()
{
    static int siCounter = 0;
    if (siCounter++ == 0)
    {
        NiStaticDataManager::AddLibrary(NiParticleSDM::Init,
            NiParticleSDM::Shutdown);
    }
}

// Bethesda replaced NiPSysUpdateTask::_SDMInit with a statically defined
// task pool and records the creating thread for parallel particle updates.
// Name src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 0x00748D20 XB1.2.1 0x82641508 PC1.2 0x0090E3C0 PC1.1 0x00721520 PC1.0 0x007217A0 XB1.0 ?.
void NiParticleSDM::Init()
{
    NiImplementSDMInitCheck();

    NiStream::RegisterLoader("NiMeshParticleSystem", NiMeshParticleSystem::CreateObject);
    NiStream::RegisterLoader("NiMeshPSysData", NiMeshPSysData::CreateObject);
    NiStream::RegisterLoader("NiParticleSystem", NiParticleSystem::CreateObject);
    NiStream::RegisterLoader("NiPSysAirFieldAirFrictionCtlr", NiPSysAirFieldAirFrictionCtlr::CreateObject);
    NiStream::RegisterLoader("NiPSysAirFieldInheritVelocityCtlr", NiPSysAirFieldInheritVelocityCtlr::CreateObject);
    NiStream::RegisterLoader("NiPSysAirFieldModifier", NiPSysAirFieldModifier::CreateObject);
    NiStream::RegisterLoader("NiPSysAirFieldSpreadCtlr", NiPSysAirFieldSpreadCtlr::CreateObject);
    NiStream::RegisterLoader("NiPSysAgeDeathModifier", NiPSysAgeDeathModifier::CreateObject);
    NiStream::RegisterLoader("NiPSysBombModifier", NiPSysBombModifier::CreateObject);
    NiStream::RegisterLoader("NiPSysBoundUpdateModifier", NiPSysBoundUpdateModifier::CreateObject);
    NiStream::RegisterLoader("NiPSysBoxEmitter", NiPSysBoxEmitter::CreateObject);
    NiStream::RegisterLoader("NiPSysColliderManager", NiPSysColliderManager::CreateObject);
    NiStream::RegisterLoader("NiPSysColorModifier", NiPSysColorModifier::CreateObject);
    NiStream::RegisterLoader("NiPSysCylinderEmitter", NiPSysCylinderEmitter::CreateObject);
    NiStream::RegisterLoader("NiPSysData", NiPSysData::CreateObject);
    NiStream::RegisterLoader("NiPSysDragFieldModifier", NiPSysDragFieldModifier::CreateObject);
    NiStream::RegisterLoader("NiPSysDragModifier", NiPSysDragModifier::CreateObject);
    NiStream::RegisterLoader("NiPSysEmitterCtlr", NiPSysEmitterCtlr::CreateObject);
    NiStream::RegisterLoader("NiPSysEmitterCtlrData", NiPSysEmitterCtlrData::CreateObject);
    NiStream::RegisterLoader("NiPSysEmitterDeclinationCtlr", NiPSysEmitterDeclinationCtlr::CreateObject);
    NiStream::RegisterLoader("NiPSysEmitterDeclinationVarCtlr", NiPSysEmitterDeclinationVarCtlr::CreateObject);
    NiStream::RegisterLoader("NiPSysEmitterInitialRadiusCtlr", NiPSysEmitterInitialRadiusCtlr::CreateObject);
    NiStream::RegisterLoader("NiPSysEmitterLifeSpanCtlr", NiPSysEmitterLifeSpanCtlr::CreateObject);
    NiStream::RegisterLoader("NiPSysEmitterPlanarAngleCtlr", NiPSysEmitterPlanarAngleCtlr::CreateObject);
    NiStream::RegisterLoader("NiPSysEmitterPlanarAngleVarCtlr", NiPSysEmitterPlanarAngleVarCtlr::CreateObject);
    NiStream::RegisterLoader("NiPSysEmitterSpeedCtlr", NiPSysEmitterSpeedCtlr::CreateObject);
    NiStream::RegisterLoader("NiPSysFieldAttenuationCtlr", NiPSysFieldAttenuationCtlr::CreateObject);
    NiStream::RegisterLoader("NiPSysFieldMagnitudeCtlr", NiPSysFieldMagnitudeCtlr::CreateObject);
    NiStream::RegisterLoader("NiPSysFieldMaxDistanceCtlr", NiPSysFieldMaxDistanceCtlr::CreateObject);
    NiStream::RegisterLoader("NiPSysGravityModifier", NiPSysGravityModifier::CreateObject);
    NiStream::RegisterLoader("NiPSysGravityFieldModifier", NiPSysGravityFieldModifier::CreateObject);
    NiStream::RegisterLoader("NiPSysGravityStrengthCtlr", NiPSysGravityStrengthCtlr::CreateObject);
    NiStream::RegisterLoader("NiPSysGrowFadeModifier", NiPSysGrowFadeModifier::CreateObject);
    NiStream::RegisterLoader("NiPSysInitialRotAngleCtlr", NiPSysInitialRotAngleCtlr::CreateObject);
    NiStream::RegisterLoader("NiPSysInitialRotAngleVarCtlr", NiPSysInitialRotAngleVarCtlr::CreateObject);
    NiStream::RegisterLoader("NiPSysInitialRotSpeedCtlr", NiPSysInitialRotSpeedCtlr::CreateObject);
    NiStream::RegisterLoader("NiPSysInitialRotSpeedVarCtlr", NiPSysInitialRotSpeedVarCtlr::CreateObject);
    NiStream::RegisterLoader("NiPSysMeshEmitter", NiPSysMeshEmitter::CreateObject);
    NiStream::RegisterLoader("NiPSysMeshUpdateModifier", NiPSysMeshUpdateModifier::CreateObject);
    NiStream::RegisterLoader("NiPSysModifierActiveCtlr", NiPSysModifierActiveCtlr::CreateObject);
    NiStream::RegisterLoader("NiPSysPlanarCollider", NiPSysPlanarCollider::CreateObject);
    NiStream::RegisterLoader("NiPSysPositionModifier", NiPSysPositionModifier::CreateObject);
    NiStream::RegisterLoader("NiPSysRadialFieldModifier", NiPSysRadialFieldModifier::CreateObject);
    NiStream::RegisterLoader("NiPSysResetOnLoopCtlr", NiPSysResetOnLoopCtlr::CreateObject);
    NiStream::RegisterLoader("NiPSysRotationModifier", NiPSysRotationModifier::CreateObject);
    NiStream::RegisterLoader("NiPSysSpawnModifier", NiPSysSpawnModifier::CreateObject);
    NiStream::RegisterLoader("NiPSysSphereEmitter", NiPSysSphereEmitter::CreateObject);
    NiStream::RegisterLoader("NiPSysSphericalCollider", NiPSysSphericalCollider::CreateObject);
    NiStream::RegisterLoader("NiPSysTurbulenceFieldModifier", NiPSysTurbulenceFieldModifier::CreateObject);
    NiStream::RegisterLoader("NiPSysUpdateCtlr", NiPSysUpdateCtlr::CreateObject);
    NiStream::RegisterLoader("NiPSysVortexFieldModifier", NiPSysVortexFieldModifier::CreateObject);

    NiParticleSystem::SetMainThreadID(GetCurrentThreadId());
}

// Name src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 0x00749060 XB1.2.1 0x82641270 PC1.2 0x0090E700 PC1.1 0x00721860 PC1.0 0x00721AE0 XB1.0 ?.
void NiParticleSDM::Shutdown()
{
    NiImplementSDMShutdownCheck();

    NiStream::UnregisterLoader("NiMeshParticleSystem");
    NiStream::UnregisterLoader("NiMeshPSysData");
    NiStream::UnregisterLoader("NiParticleSystem");
    NiStream::UnregisterLoader("NiPSysAirFieldAirFrictionCtlr");
    NiStream::UnregisterLoader("NiPSysAirFieldInheritVelocityCtlr");
    NiStream::UnregisterLoader("NiPSysAirFieldModifier");
    NiStream::UnregisterLoader("NiPSysAirFieldSpreadCtlr");
    NiStream::UnregisterLoader("NiPSysAgeDeathModifier");
    NiStream::UnregisterLoader("NiPSysBombModifier");
    NiStream::UnregisterLoader("NiPSysBoundUpdateModifier");
    NiStream::UnregisterLoader("NiPSysBoxEmitter");
    NiStream::UnregisterLoader("NiPSysColliderManager");
    NiStream::UnregisterLoader("NiPSysColorModifier");
    NiStream::UnregisterLoader("NiPSysCylinderEmitter");
    NiStream::UnregisterLoader("NiPSysData");
    NiStream::UnregisterLoader("NiPSysDragFieldModifier");
    NiStream::UnregisterLoader("NiPSysDragModifier");
    NiStream::UnregisterLoader("NiPSysEmitterCtlr");
    NiStream::UnregisterLoader("NiPSysEmitterCtlrData");
    NiStream::UnregisterLoader("NiPSysEmitterDeclinationCtlr");
    NiStream::UnregisterLoader("NiPSysEmitterDeclinationVarCtlr");
    NiStream::UnregisterLoader("NiPSysEmitterInitialRadiusCtlr");
    NiStream::UnregisterLoader("NiPSysEmitterLifeSpanCtlr");
    NiStream::UnregisterLoader("NiPSysEmitterPlanarAngleCtlr");
    NiStream::UnregisterLoader("NiPSysEmitterPlanarAngleVarCtlr");
    NiStream::UnregisterLoader("NiPSysEmitterSpeedCtlr");
    NiStream::UnregisterLoader("NiPSysFieldAttenuationCtlr");
    NiStream::UnregisterLoader("NiPSysFieldMagnitudeCtlr");
    NiStream::UnregisterLoader("NiPSysFieldMaxDistanceCtlr");
    NiStream::UnregisterLoader("NiPSysGravityModifier");
    NiStream::UnregisterLoader("NiPSysGravityFieldModifier");
    NiStream::UnregisterLoader("NiPSysGravityStrengthCtlr");
    NiStream::UnregisterLoader("NiPSysGrowFadeModifier");
    NiStream::UnregisterLoader("NiPSysInitialRotAngleCtlr");
    NiStream::UnregisterLoader("NiPSysInitialRotAngleVarCtlr");
    NiStream::UnregisterLoader("NiPSysInitialRotSpeedCtlr");
    NiStream::UnregisterLoader("NiPSysInitialRotSpeedVarCtlr");
    NiStream::UnregisterLoader("NiPSysMeshEmitter");
    NiStream::UnregisterLoader("NiPSysMeshUpdateModifier");
    NiStream::UnregisterLoader("NiPSysModifierActiveCtlr");
    NiStream::UnregisterLoader("NiPSysPlanarCollider");
    NiStream::UnregisterLoader("NiPSysPositionModifier");
    NiStream::UnregisterLoader("NiPSysRadialFieldModifier");
    NiStream::UnregisterLoader("NiPSysResetOnLoopCtlr");
    NiStream::UnregisterLoader("NiPSysRotationModifier");
    NiStream::UnregisterLoader("NiPSysSpawnModifier");
    NiStream::UnregisterLoader("NiPSysSphereEmitter");
    NiStream::UnregisterLoader("NiPSysSphericalCollider");
    NiStream::UnregisterLoader("NiPSysTurbulenceFieldModifier");
    NiStream::UnregisterLoader("NiPSysUpdateCtlr");
    NiStream::UnregisterLoader("NiPSysVortexFieldModifier");
}
