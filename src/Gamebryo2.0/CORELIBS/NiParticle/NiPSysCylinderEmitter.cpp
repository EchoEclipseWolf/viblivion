// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiParticle/NiPSysCylinderEmitter.cpp).
#include "Gamebryo2.0/CORELIBS/NiMain/NiAVObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCloningProcess.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStream.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTransform.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiViewerStrings.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiParticlePCH.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiPSysCylinderEmitter.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiPSysModifier.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiPSysVolumeEmitter.h"
#include "SDK/BSMemory/MemoryHeap.h"
#include <stdlib.h>
#include <string.h>

// INIT PC1.2.1 0x00A0AEC0 XB1.2.1 ? PC1.2 0x00A06EE0 PC1.1 0x009DE2A0 PC1.0 0x009CCC50 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B40944 XB1.2.1 0x82A860C4 PC1.2 0x00BA52C8 PC1.1 0x00B6364C PC1.0 0x00B499CC XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(NiPSysCylinderEmitter, NiPSysVolumeEmitter);

// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
NiPSysCylinderEmitter::NiPSysCylinderEmitter() throw()
    : m_fEmitterRadius(0.0f), m_fEmitterHeight(0.0f)
{
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0074CAD0 XB1.2.1 0x82647F68 PC1.2 0x00911F90 PC1.1 0x00761C30 PC1.0 0x00761D30 XB1.0 ?.
void NiPSysCylinderEmitter::ComputeVolumeInitialPositionAndVelocity(NiTransform& kEmitterToPSys, NiPoint3& kPosition, NiPoint3& kVelocity)
{
    // Compute random initial position in Cylinder.   
    float fRadius = m_fEmitterRadius * NiUnitRandom();
    float fPhi = NiUnitRandom() * NI_TWO_PI;

    float fSinPhi, fCosPhi;
    NiSinCos(fPhi, fSinPhi, fCosPhi);
    
    kPosition.x = fRadius * fCosPhi;
    kPosition.y = fRadius * fSinPhi;
    kPosition.z = (NiUnitRandom()- 0.5f) * m_fEmitterHeight ;

    // Update position.
    kPosition = kEmitterToPSys * kPosition;

    // Update velocity.
    kVelocity = kEmitterToPSys.m_Rotate * kVelocity;

}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0074CC20 XB1.2.1 0x82648058 PC1.2 0x009120E0 PC1.1 0x00761D60 PC1.0 0x00761E90 XB1.0 ?.
NiObject* NiPSysCylinderEmitter::CreateClone(NiCloningProcess& kCloning)
{
    NiPSysCylinderEmitter* pkClone = new NiPSysCylinderEmitter;
    CopyMembers(pkClone, kCloning);
    return pkClone;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiPSysCylinderEmitter::CopyMembers(
    NiPSysCylinderEmitter* dest, NiCloningProcess& cloning)
{
    NiPSysVolumeEmitter::CopyMembers(dest, cloning);
    dest->m_fEmitterRadius = m_fEmitterRadius;
    dest->m_fEmitterHeight = m_fEmitterHeight;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0074CC70 XB1.2.1 0x826480D8 PC1.2 0x00912130 PC1.1 0x00761DC0 PC1.0 0x00761EF0 XB1.0 ?.
NiObject* NiPSysCylinderEmitter::CreateObject()
{
    return new NiPSysCylinderEmitter;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0074CCA0 XB1.2.1 0x82648150 PC1.2 0x00912180 PC1.1 0x00761E00 PC1.0 0x00761F30 XB1.0 ?.
void NiPSysCylinderEmitter::LoadBinary(NiStream& kStream)
{
    NiPSysVolumeEmitter::LoadBinary(kStream);

    NiStreamLoadBinary(kStream, m_fEmitterRadius);
    NiStreamLoadBinary(kStream, m_fEmitterHeight);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0074CD00 XB1.2.1 0x826481C0 PC1.2 0x009121E0 PC1.1 0x00761E60 PC1.0 0x00761F90 XB1.0 ?.
void NiPSysCylinderEmitter::SaveBinary(NiStream& kStream)
{
    NiPSysVolumeEmitter::SaveBinary(kStream);

    NiStreamSaveBinary(kStream, m_fEmitterRadius);
    NiStreamSaveBinary(kStream, m_fEmitterHeight);
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0074CBD0 XB1.2.1 0x82647EE8 PC1.2 0x00912090 PC1.1 0x00761D00 PC1.0 0x00761E20 XB1.0 ?.
bool NiPSysCylinderEmitter::IsEqual(NiObject* pkObject)
{
    if (!NiPSysVolumeEmitter::IsEqual(pkObject))
    {
        return false;
    }

    NiPSysCylinderEmitter* pkDest = (NiPSysCylinderEmitter*) pkObject;

    if (m_fEmitterRadius != pkDest->m_fEmitterRadius ||
        m_fEmitterHeight != pkDest->m_fEmitterHeight)
    {
        return false;
    }

    return true;
}

// Name src: EXE. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x0074CD60 XB1.2.1 0x82648230 PC1.2 0x00912240 PC1.1 0x00761EC0 PC1.0 0x00761FF0 XB1.0 ?.
void NiPSysCylinderEmitter::GetViewerStrings(NiViewerStringsArray* pkStrings)
{
    NiPSysVolumeEmitter::GetViewerStrings(pkStrings);

    pkStrings->Add(NiGetViewerString(
        NiPSysCylinderEmitter::ms_RTTI.GetName()));
    pkStrings->Add(NiGetViewerString("Radius", m_fEmitterRadius));
    pkStrings->Add(NiGetViewerString("Height", m_fEmitterHeight));
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x0074D200 XB1.2.1 ? PC1.2 F0x009126E0 PC1.1 F0x00762340 PC1.0 F0x007621B0 XB1.0 ?.
void NiPSysCylinderEmitter::LinkObject(NiStream& kStream)
{
    NiPSysVolumeEmitter::LinkObject(kStream);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x0074CF40 XB1.2.1 ? PC1.2 0x00912080 PC1.1 F0x00762350 PC1.0 F0x00761E10 XB1.0 ?.
bool NiPSysCylinderEmitter::RegisterStreamables(NiStream& kStream)
{
    return NiPSysVolumeEmitter::RegisterStreamables(kStream);
}


// FUNCTION PC1.2.1 F0x00752C20 XB1.2.1 ? PC1.2 F0x00918240 PC1.1 F0x007A6AF0 PC1.0 F0x007A6C40 XB1.0 ?.
NiPSysCylinderEmitter::~NiPSysCylinderEmitter()
{
}

// Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
// FUNCTION PC1.2.1 0x0053D460 XB1.2.1 ? PC1.2 0x0053D4D0 PC1.1 0x00531DC0 PC1.0 0x00532370 XB1.0 ?.

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0074CBC0 XB1.2.1 ? PC1.2 F0x009126D0 PC1.1 F0x00762330 PC1.0 F0x00761E00 XB1.0 ?.
void NiPSysCylinderEmitter::ProcessClone(NiCloningProcess& kCloning)
{
    NiPSysVolumeEmitter::ProcessClone(kCloning);

}
