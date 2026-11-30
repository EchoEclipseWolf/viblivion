// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiParticle/NiPSysVolumeEmitter.cpp).
#include <assert.h>
#include "Gamebryo2.0/CORELIBS/NiMain/NiAVObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCloningProcess.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStream.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTransform.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiViewerStrings.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiParticlePCH.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiParticleSystem.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiPSysEmitter.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiPSysModifier.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiPSysVolumeEmitter.h"
#include "SDK/BSMemory/MemoryHeap.h"
#include <string.h>

// INIT PC1.2.1 0x00A0BFF0 XB1.2.1 ? PC1.2 0x00A08010 PC1.1 0x009E9B20 PC1.0 0x009D84D0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B40D60 XB1.2.1 0x82A860F4 PC1.2 0x00BA56E4 PC1.1 0x00B66E54 PC1.0 0x00B4D1CC XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(NiPSysVolumeEmitter, NiPSysEmitter);

// Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00752FD0 XB1.2.1 0x8264CCB0 PC1.2 0x009185F0 PC1.1 0x007DBE50 PC1.0 0x007DBE00 XB1.0 ?.
NiPSysVolumeEmitter::NiPSysVolumeEmitter() throw() : m_pkEmitterObj(NULL)
{
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x007530C0 XB1.2.1 0x8264CEC8 PC1.2 0x009186D0 PC1.1 0x007DBF30 PC1.0 0x007DBEE0 XB1.0 ?.
void NiPSysVolumeEmitter::ComputeInitialPositionAndVelocity(NiPoint3& kPosition, NiPoint3& kVelocity)
{
    // Modify velocity and position based on emitter object transforms.
    if (m_pkEmitterObj)
    {
        NiTransform kEmitter = m_pkEmitterObj->GetWorldTransform();
        NiTransform kPSys = m_pkTarget->GetWorldTransform();
        NiTransform kInvPSys;
        kPSys.Invert(kInvPSys);
        NiTransform kEmitterToPSys = kInvPSys * kEmitter;

        ComputeVolumeInitialPositionAndVelocity(kEmitterToPSys, 
            kPosition, kVelocity);
    }
    else
    {
        NiTransform kEmitterToPSys;
        kEmitterToPSys.MakeIdentity();
        ComputeVolumeInitialPositionAndVelocity(kEmitterToPSys, 
            kPosition, kVelocity);
    }
}

// Name src: Gamebryo 2.3.0.1. Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006FE300 XB1.2.1 0x825AA988 PC1.2 0x007B6F90 PC1.1 0x00761D40 PC1.0 0x00761E70 XB1.0 ?.
void NiPSysVolumeEmitter::SetEmitterObj(NiAVObject* pkEmitterObj)
{
    m_pkEmitterObj = pkEmitterObj;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00753000 XB1.2.1 0x8264CCF8 PC1.2 0x00918620 PC1.1 0x007DBE80 PC1.0 0x007DBE30 XB1.0 ?.
void NiPSysVolumeEmitter::CopyMembers(NiPSysVolumeEmitter* pkDest, NiCloningProcess& kCloning)
{
    NiPSysEmitter::CopyMembers(pkDest, kCloning);
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00753180 XB1.2.1 0x8264CE60 PC1.2 0x00918790 PC1.1 0x007DBFF0 PC1.0 0x007DBFA0 XB1.0 ?.
void NiPSysVolumeEmitter::ProcessClone(NiCloningProcess& kCloning)
{
    NiPSysEmitter::ProcessClone(kCloning);

    NiObject* pkClone;
    bool bCloned = kCloning.m_pkCloneMap->GetAt(this, pkClone);
    assert(bCloned);
    NiPSysVolumeEmitter* pkDest = (NiPSysVolumeEmitter*) pkClone;

    if (m_pkEmitterObj)
    {
        bCloned = kCloning.m_pkCloneMap->GetAt(m_pkEmitterObj, pkClone);
        if (bCloned)
        {
            assert(m_pkEmitterObj->GetRTTI() == pkClone->GetRTTI());
            pkDest->m_pkEmitterObj = (NiAVObject*) pkClone;
        }
        else
        {
            pkDest->m_pkEmitterObj = m_pkEmitterObj;
        }
    }
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00753010 XB1.2.1 0x8264CD00 PC1.2 0x00918630 PC1.1 0x007DBE90 PC1.0 0x007DBE40 XB1.0 ?.
void NiPSysVolumeEmitter::LoadBinary(NiStream& kStream)
{
    NiPSysEmitter::LoadBinary(kStream);

    kStream.ReadLinkID();   // m_pkEmitterObj
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00753030 XB1.2.1 0x8264CD38 PC1.2 0x00918650 PC1.1 0x007DBEB0 PC1.0 0x007DBE60 XB1.0 ?.
void NiPSysVolumeEmitter::LinkObject(NiStream& kStream)
{
    NiPSysEmitter::LinkObject(kStream);

    m_pkEmitterObj = (NiAVObject*) kStream.GetObjectFromLinkID();
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00753060 XB1.2.1 0x8264CD80 PC1.2 0x00918670 PC1.1 0x007DBED0 PC1.0 0x007DBE80 XB1.0 ?.
void NiPSysVolumeEmitter::SaveBinary(NiStream& kStream)
{
    NiPSysEmitter::SaveBinary(kStream);

    kStream.SaveLinkID(m_pkEmitterObj);
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00753080 XB1.2.1 0x8264CDD0 PC1.2 0x00918690 PC1.1 0x007DBEF0 PC1.0 0x007DBEA0 XB1.0 ?.
bool NiPSysVolumeEmitter::IsEqual(NiObject* pkObject)
{
    if (!NiPSysEmitter::IsEqual(pkObject))
    {
        return false;
    }

    NiPSysVolumeEmitter* pkDest = (NiPSysVolumeEmitter*) pkObject;

    if ((m_pkEmitterObj && !pkDest->m_pkEmitterObj) ||
        (!m_pkEmitterObj && pkDest->m_pkEmitterObj))
    {
        return false;
    }

    return true;
}

// Name src: EXE. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x007531E0 XB1.2.1 0x8264CF90 PC1.2 0x009187F0 PC1.1 0x007DC050 PC1.0 0x007DC000 XB1.0 ?.
void NiPSysVolumeEmitter::GetViewerStrings(NiViewerStringsArray* pkStrings)
{
    NiPSysEmitter::GetViewerStrings(pkStrings);

    pkStrings->Add(NiGetViewerString(NiPSysVolumeEmitter::ms_RTTI.GetName()));
    if (m_pkEmitterObj)
    {
        pkStrings->Add(NiGetViewerString("Emitter Object", m_pkEmitterObj
            ->GetName()));
    }
}

// Name src: Gamebryo 2.0. Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00753050 XB1.2.1 ? PC1.2 F0x008E6380 PC1.1 F0x007A8AB0 PC1.0 F0x0075F5C0 XB1.0 ?.
bool NiPSysVolumeEmitter::RegisterStreamables(NiStream& kStream)
{
    return NiPSysEmitter::RegisterStreamables(kStream);
}
