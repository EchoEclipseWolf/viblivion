// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiParticle/NiPSysSphereEmitter.cpp).
#include "Gamebryo2.0/CORELIBS/NiMain/NiAVObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCloningProcess.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStream.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTransform.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiViewerStrings.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiParticlePCH.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiPSysModifier.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiPSysSphereEmitter.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiPSysVolumeEmitter.h"
#include "SDK/BSMemory/MemoryHeap.h"
#include <stdlib.h>
#include <string.h>

// INIT PC1.2.1 0x00A0B050 XB1.2.1 ? PC1.2 0x00A07070 PC1.1 0x009DE430 PC1.0 0x009CCDE0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B40968 XB1.2.1 0x82A860BC PC1.2 0x00BA52EC PC1.1 0x00B636B0 PC1.0 0x00B49A30 XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(NiPSysSphereEmitter, NiPSysVolumeEmitter);

// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
NiPSysSphereEmitter::NiPSysSphereEmitter() throw()
    : m_fEmitterRadius(0.0f)
{
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0074CE30 XB1.2.1 0x82647B88 PC1.2 0x00912310 PC1.1 0x00761F90 PC1.0 0x007620C0 XB1.0 ?.
void NiPSysSphereEmitter::ComputeVolumeInitialPositionAndVelocity(NiTransform& kEmitterToPSys, NiPoint3& kPosition, NiPoint3& kVelocity)
{
    // Compute random initial position in Sphere.
    // Compute random initial position in Cylinder.   
    float fRadius = m_fEmitterRadius * NiUnitRandom();
    float fPhi = NiUnitRandom() * NI_TWO_PI;
    float fTheta = NiUnitRandom() * NI_TWO_PI;

    float fSinTheta, fCosTheta, fSinPhi, fCosPhi;
    NiSinCos(fPhi, fSinPhi, fCosPhi);
    NiSinCos(fTheta, fSinTheta, fCosTheta);

    kPosition.x = fRadius * fSinTheta * fCosPhi;
    kPosition.y = fRadius * fSinTheta * fSinPhi;
    kPosition.z = fRadius * fCosTheta;
  
    // Update position.
    kPosition = kEmitterToPSys * kPosition;

    // Update velocity.
    kVelocity = kEmitterToPSys.m_Rotate * kVelocity;

}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0074CF90 XB1.2.1 0x82647C98 PC1.2 0x00912460 PC1.1 0x007620C0 PC1.0 0x00762200 XB1.0 ?.
NiObject* NiPSysSphereEmitter::CreateClone(NiCloningProcess& kCloning)
{
    NiPSysSphereEmitter* pkClone = new NiPSysSphereEmitter;
    CopyMembers(pkClone, kCloning);
    return pkClone;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiPSysSphereEmitter::CopyMembers(
    NiPSysSphereEmitter* dest, NiCloningProcess& cloning)
{
    NiPSysVolumeEmitter::CopyMembers(dest, cloning);
    dest->m_fEmitterRadius = m_fEmitterRadius;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0074CFE0 XB1.2.1 0x82647D08 PC1.2 0x009124B0 PC1.1 0x00762110 PC1.0 0x00762250 XB1.0 ?.
NiObject* NiPSysSphereEmitter::CreateObject()
{
    return new NiPSysSphereEmitter;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0074D010 XB1.2.1 0x82647D78 PC1.2 0x009124E0 PC1.1 0x00762140 PC1.0 0x00762280 XB1.0 ?.
void NiPSysSphereEmitter::LoadBinary(NiStream& kStream)
{
    NiPSysVolumeEmitter::LoadBinary(kStream);

    NiStreamLoadBinary(kStream, m_fEmitterRadius);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0074D050 XB1.2.1 0x82647DD8 PC1.2 0x00912520 PC1.1 0x00762180 PC1.0 0x007622C0 XB1.0 ?.
void NiPSysSphereEmitter::SaveBinary(NiStream& kStream)
{
    NiPSysVolumeEmitter::SaveBinary(kStream);

    NiStreamSaveBinary(kStream, m_fEmitterRadius);
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0074CF50 XB1.2.1 0x82647B18 PC1.2 0x00912420 PC1.1 0x00762080 PC1.0 0x007621C0 XB1.0 ?.
bool NiPSysSphereEmitter::IsEqual(NiObject* pkObject)
{
    if (!NiPSysVolumeEmitter::IsEqual(pkObject))
    {
        return false;
    }

    NiPSysSphereEmitter* pkDest = (NiPSysSphereEmitter*) pkObject;

    if (m_fEmitterRadius != pkDest->m_fEmitterRadius)
    {
        return false;
    }

    return true;
}

// Name src: EXE. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x0074D090 XB1.2.1 0x82647E38 PC1.2 0x00912560 PC1.1 0x007621C0 PC1.0 0x00762300 XB1.0 ?.
void NiPSysSphereEmitter::GetViewerStrings(NiViewerStringsArray* pkStrings)
{
    NiPSysVolumeEmitter::GetViewerStrings(pkStrings);

    pkStrings->Add(NiGetViewerString(NiPSysSphereEmitter::ms_RTTI.GetName()));
    pkStrings->Add(NiGetViewerString("Radius", m_fEmitterRadius));
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x0074CBC0 XB1.2.1 ? PC1.2 F0x009126D0 PC1.1 F0x00762330 PC1.0 F0x00761E00 XB1.0 ?.
void NiPSysSphereEmitter::ProcessClone(NiCloningProcess& kCloning)
{
    NiPSysVolumeEmitter::ProcessClone(kCloning);

}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x0074D200 XB1.2.1 ? PC1.2 F0x009126E0 PC1.1 F0x00762340 PC1.0 0x007621B0 XB1.0 ?.
void NiPSysSphereEmitter::LinkObject(NiStream& kStream)
{
    NiPSysVolumeEmitter::LinkObject(kStream);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0074CF40 XB1.2.1 ? PC1.2 F0x00912080 PC1.1 F0x00762350 PC1.0 F0x00761E10 XB1.0 ?.
bool NiPSysSphereEmitter::RegisterStreamables(NiStream& kStream)
{
    return NiPSysVolumeEmitter::RegisterStreamables(kStream);
}

// FUNCTION PC1.2.1 F0x00752C20 XB1.2.1 ? PC1.2 F0x00918240 PC1.1 F0x007A6AF0 PC1.0 F0x007A6C40 XB1.0 ?.
NiPSysSphereEmitter::~NiPSysSphereEmitter()
{
}
