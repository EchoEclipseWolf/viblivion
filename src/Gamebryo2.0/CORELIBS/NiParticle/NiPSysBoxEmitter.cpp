// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiParticle/NiPSysBoxEmitter.cpp).
#include "Gamebryo2.0/CORELIBS/NiMain/NiAVObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCloningProcess.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStream.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTransform.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiViewerStrings.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiParticlePCH.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiPSysBoxEmitter.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiPSysModifier.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiPSysVolumeEmitter.h"
#include "SDK/BSMemory/MemoryHeap.h"
#include <stdlib.h>
#include <string.h>

// INIT PC1.2.1 0x00A0B1E0 XB1.2.1 ? PC1.2 0x00A07200 PC1.1 0x009DE5C0 PC1.0 0x009CCF70 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B409EC XB1.2.1 0x82A8609C PC1.2 0x00BA5370 PC1.1 0x00B63714 PC1.0 0x00B49A94 XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(NiPSysBoxEmitter, NiPSysVolumeEmitter);

// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
NiPSysBoxEmitter::NiPSysBoxEmitter() throw()
    : m_fEmitterWidth(0.0f), m_fEmitterHeight(0.0f),
      m_fEmitterDepth(0.0f)
{
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0074D120 XB1.2.1 0x82643EE0 PC1.2 0x009125F0 PC1.1 0x00762250 PC1.0 0x00762390 XB1.0 ?.
void NiPSysBoxEmitter::ComputeVolumeInitialPositionAndVelocity(NiTransform& kEmitterToPSys, NiPoint3& kPosition, NiPoint3& kVelocity)
{
    // Compute random initial position in Box.
    kPosition = NiPoint3(
        m_fEmitterWidth * (NiUnitRandom() - 0.5f),
        m_fEmitterHeight * (NiUnitRandom() - 0.5f),
        m_fEmitterDepth * (NiUnitRandom() - 0.5f));
   
    // Update position.
    kPosition = kEmitterToPSys * kPosition;

    // Update velocity.
    kVelocity = kEmitterToPSys.m_Rotate * kVelocity;

}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0074D270 XB1.2.1 0x82643FD0 PC1.2 0x00912750 PC1.1 0x007623C0 PC1.0 0x007624D0 XB1.0 ?.
NiObject* NiPSysBoxEmitter::CreateClone(NiCloningProcess& kCloning)
{
    NiPSysBoxEmitter* pkClone = new NiPSysBoxEmitter;
    CopyMembers(pkClone, kCloning);
    return pkClone;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiPSysBoxEmitter::CopyMembers(
    NiPSysBoxEmitter* dest, NiCloningProcess& cloning)
{
    NiPSysVolumeEmitter::CopyMembers(dest, cloning);
    dest->m_fEmitterWidth = m_fEmitterWidth;
    dest->m_fEmitterHeight = m_fEmitterHeight;
    dest->m_fEmitterDepth = m_fEmitterDepth;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x0074CBC0 XB1.2.1 0x82647EE0 PC1.2 0x009126D0 PC1.1 0x00762330 PC1.0 0x00761E00 XB1.0 ?.
void NiPSysBoxEmitter::ProcessClone(NiCloningProcess& kCloning)
{
    NiPSysVolumeEmitter::ProcessClone(kCloning);

}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0074D2D0 XB1.2.1 0x82644058 PC1.2 0x009127B0 PC1.1 0x00762420 PC1.0 0x00762530 XB1.0 ?.
NiObject* NiPSysBoxEmitter::CreateObject()
{
    return new NiPSysBoxEmitter;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0074D310 XB1.2.1 0x826440D0 PC1.2 0x009127F0 PC1.1 0x00762460 PC1.0 0x00762570 XB1.0 ?.
void NiPSysBoxEmitter::LoadBinary(NiStream& kStream)
{
    NiPSysVolumeEmitter::LoadBinary(kStream);

    NiStreamLoadBinary(kStream, m_fEmitterWidth);
    NiStreamLoadBinary(kStream, m_fEmitterHeight);
    NiStreamLoadBinary(kStream, m_fEmitterDepth);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0074D200 XB1.2.1 ? PC1.2 0x009126E0 PC1.1 F0x00762340 PC1.0 F0x007621B0 XB1.0 ?.
void NiPSysBoxEmitter::LinkObject(NiStream& kStream)
{
    NiPSysVolumeEmitter::LinkObject(kStream);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x0074CF40 XB1.2.1 ? PC1.2 F0x00912080 PC1.1 F0x00762350 PC1.0 F0x00761E10 XB1.0 ?.
bool NiPSysBoxEmitter::RegisterStreamables(NiStream& kStream)
{
    return NiPSysVolumeEmitter::RegisterStreamables(kStream);
}

// FUNCTION PC1.2.1 F0x00752C20 XB1.2.1 ? PC1.2 F0x00918240 PC1.1 F0x007A6AF0 PC1.0 F0x007A6C40 XB1.0 ?.
NiPSysBoxEmitter::~NiPSysBoxEmitter()
{
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0074D390 XB1.2.1 0x82644160 PC1.2 0x00912870 PC1.1 0x007624E0 PC1.0 0x007625F0 XB1.0 ?.
void NiPSysBoxEmitter::SaveBinary(NiStream& kStream)
{
    NiPSysVolumeEmitter::SaveBinary(kStream);

    NiStreamSaveBinary(kStream, m_fEmitterWidth);
    NiStreamSaveBinary(kStream, m_fEmitterHeight);
    NiStreamSaveBinary(kStream, m_fEmitterDepth);
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0074D210 XB1.2.1 0x82643E50 PC1.2 0x009126F0 PC1.1 0x00762360 PC1.0 0x00762470 XB1.0 ?.
bool NiPSysBoxEmitter::IsEqual(NiObject* pkObject)
{
    if (!NiPSysVolumeEmitter::IsEqual(pkObject))
    {
        return false;
    }

    NiPSysBoxEmitter* pkDest = (NiPSysBoxEmitter*) pkObject;

    if (m_fEmitterWidth != pkDest->m_fEmitterWidth ||
        m_fEmitterHeight != pkDest->m_fEmitterHeight ||
        m_fEmitterDepth != pkDest->m_fEmitterDepth)
    {
        return false;
    }

    return true;
}

// Name src: EXE. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x0074D410 XB1.2.1 0x826441F0 PC1.2 0x009128F0 PC1.1 0x00762560 PC1.0 0x00762670 XB1.0 ?.
void NiPSysBoxEmitter::GetViewerStrings(NiViewerStringsArray* pkStrings)
{
    NiPSysVolumeEmitter::GetViewerStrings(pkStrings);

    pkStrings->Add(NiGetViewerString(NiPSysBoxEmitter::ms_RTTI.GetName()));
    pkStrings->Add(NiGetViewerString("Width", m_fEmitterWidth));
    pkStrings->Add(NiGetViewerString("Height", m_fEmitterHeight));
    pkStrings->Add(NiGetViewerString("Depth", m_fEmitterDepth));
}
