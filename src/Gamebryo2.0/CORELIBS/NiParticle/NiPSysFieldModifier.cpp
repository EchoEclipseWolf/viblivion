// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiParticle/NiPSysFieldModifier.cpp).
#include <assert.h>
#include "Gamebryo2.0/CORELIBS/NiMain/NiAVObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCloningProcess.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStream.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiViewerStrings.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiParticlePCH.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiPSysFieldModifier.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiPSysModifier.h"
#include "SDK/BSMemory/MemoryHeap.h"
#include <string.h>

// INIT PC1.2.1 0x00A10350 XB1.2.1 ? PC1.2 0x00A0C370 PC1.1 0x009EB640 PC1.0 0x009D9FF0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B41E68 XB1.2.1 0x82A863D0 PC1.2 0x00BA67E8 PC1.1 0x00B675BC PC1.0 0x00B4D93C XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(NiPSysFieldModifier, NiPSysModifier);

// Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0075E800 XB1.2.1 0x8265AEA0 PC1.2 0x00923DB0 PC1.1 0x008114E0 PC1.0 0x00811410 XB1.0 ?.
NiPSysFieldModifier::NiPSysFieldModifier() : 
    m_pkFieldObj(NULL), m_fMagnitude(0.0f), m_fAttenuation(0.0f), 
    m_bUseMaxDistance(false), m_fMaxDistance(0.0f)
{
    m_fMaxDistanceSqr = 0.0f;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0075E830 XB1.2.1 0x8265AF00 PC1.2 0x00923DE0 PC1.1 0x00811510 PC1.0 0x00811440 XB1.0 ?.
void NiPSysFieldModifier::CopyMembers(NiPSysFieldModifier* pkDest, NiCloningProcess& kCloning)
{
    NiPSysModifier::CopyMembers(pkDest, kCloning);

    pkDest->m_pkFieldObj = m_pkFieldObj;
    pkDest->m_fMagnitude = m_fMagnitude;
    pkDest->m_fAttenuation = m_fAttenuation;;
    pkDest->m_bUseMaxDistance = m_bUseMaxDistance;
    pkDest->m_fMaxDistance = m_fMaxDistance;
    pkDest->m_fMaxDistanceSqr = m_fMaxDistanceSqr;
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0075E920 XB1.2.1 0x8265B0D0 PC1.2 0x00923ED0 PC1.1 0x008115E0 PC1.0 0x00811530 XB1.0 ?.
void NiPSysFieldModifier::LoadBinary(NiStream& kStream)
{
    NiPSysModifier::LoadBinary(kStream);

    kStream.ReadLinkID();   // m_pkFieldObj
    NiStreamLoadBinary(kStream, m_fMagnitude);
    NiStreamLoadBinary(kStream, m_fAttenuation);

    NiBool kBool;
    NiStreamLoadBinary(kStream, kBool);
    m_bUseMaxDistance = (kBool != 0);

    NiStreamLoadBinary(kStream, m_fMaxDistance);
    m_fMaxDistanceSqr = m_fMaxDistance * m_fMaxDistance;
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0075E9E0 XB1.2.1 0x8265B1B8 PC1.2 0x00923F90 PC1.1 0x008116A0 PC1.0 0x008115F0 XB1.0 ?.
void NiPSysFieldModifier::SaveBinary(NiStream& kStream)
{
    NiPSysModifier::SaveBinary(kStream);

    kStream.SaveLinkID(m_pkFieldObj);
    NiStreamSaveBinary(kStream, m_fMagnitude);
    NiStreamSaveBinary(kStream, m_fAttenuation);

    NiBool kBool = m_bUseMaxDistance;
    NiStreamSaveBinary(kStream, kBool);

    NiStreamSaveBinary(kStream, m_fMaxDistance);
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0075E890 XB1.2.1 0x8265AF68 PC1.2 0x00923E40 PC1.1 0x00811550 PC1.0 0x008114A0 XB1.0 ?.
bool NiPSysFieldModifier::IsEqual(NiObject* pkObject)
{
    if (!NiPSysModifier::IsEqual(pkObject))
    {
        return false;
    }

    NiPSysFieldModifier* pkDest = (NiPSysFieldModifier*) pkObject;

    if ((m_pkFieldObj && !pkDest->m_pkFieldObj) ||
        (!m_pkFieldObj && pkDest->m_pkFieldObj) ||
        (m_pkFieldObj && pkDest->m_pkFieldObj &&
            !m_pkFieldObj->IsEqual(pkDest->m_pkFieldObj)))
    {
        return false;
    }

    if (pkDest->m_fMagnitude != m_fMagnitude ||
        pkDest->m_fAttenuation != m_fAttenuation ||
        pkDest->m_bUseMaxDistance != m_bUseMaxDistance ||
        pkDest->m_fMaxDistance != m_fMaxDistance )
    {
        return false;
    }

    return true;
}

// Name src: EXE. Args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x0075EAA0 XB1.2.1 0x8265B290 PC1.2 0x00924050 PC1.1 0x00811750 PC1.0 0x008116A0 XB1.0 ?.
void NiPSysFieldModifier::GetViewerStrings(NiViewerStringsArray* pkStrings)
{
    NiPSysModifier::GetViewerStrings(pkStrings);

    pkStrings->Add(NiGetViewerString(NiPSysFieldModifier::ms_RTTI.GetName()));

    const char* pcFieldObj;
    if (m_pkFieldObj)
    {
        pcFieldObj = m_pkFieldObj->GetName();
    }
    else
    {
        pcFieldObj = "None";
    }
    pkStrings->Add(NiGetViewerString("Field Object", pcFieldObj));
    pkStrings->Add(NiGetViewerString("Magnitude", m_fMagnitude));
    pkStrings->Add(NiGetViewerString("Attenuation", m_fAttenuation));
    pkStrings->Add(NiGetViewerString("Use Max Distance", m_bUseMaxDistance));
    pkStrings->Add(NiGetViewerString("Max Distance", m_fMaxDistance));
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00753800 XB1.2.1 0x8265B068 PC1.2 F0x00919740 PC1.1 F0x007A73A0 PC1.0 F0x007A8D00 XB1.0 ?.
void NiPSysFieldModifier::ProcessClone(NiCloningProcess& kCloning)
{
    NiPSysModifier::ProcessClone(kCloning);

    NiObject* pkClone;
    bool bCloned = kCloning.m_pkCloneMap->GetAt(this, pkClone);
    assert(bCloned);
    NiPSysFieldModifier* pkDest = (NiPSysFieldModifier*) pkClone;

    if (m_pkFieldObj)
    {
        bCloned = kCloning.m_pkCloneMap->GetAt(m_pkFieldObj, pkClone);
        if (bCloned)
        {
            assert(m_pkFieldObj->GetRTTI() == pkClone->GetRTTI());
            pkDest->m_pkFieldObj = (NiAVObject*) pkClone;
        }
        else
        {
            pkDest->m_pkFieldObj = m_pkFieldObj;
        }
    }
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0075E870 XB1.2.1 0x82655138 PC1.2 0x00923E20 PC1.1 F0x007AC120 PC1.0 0x00811480 XB1.0 ?.
void NiPSysFieldModifier::LinkObject(NiStream& kStream)
{
    NiPSysModifier::LinkObject(kStream);

    m_pkFieldObj = (NiAVObject*) kStream.GetObjectFromLinkID();
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x006EC2C0 XB1.2.1 ? PC1.2 F0x0091C400 PC1.1 F0x00770820 PC1.0 F0x007AF4B0 XB1.0 ?.
bool NiPSysFieldModifier::RegisterStreamables(NiStream& kStream)
{
    return NiPSysModifier::RegisterStreamables(kStream);
}
