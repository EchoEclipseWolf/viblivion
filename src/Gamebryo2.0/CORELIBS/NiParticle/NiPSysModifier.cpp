// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiParticle/NiPSysModifier.cpp).
#include <assert.h>
#include "Gamebryo2.0/CORELIBS/NiMain/NiAVObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCloningProcess.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStream.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiViewerStrings.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiParticlePCH.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiParticleSystem.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiPSysData.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiPSysModifier.h"
#include "SDK/BSMemory/MemoryHeap.h"
#include <string.h>

// GLOBAL PC1.2.1 0x00A86530 XB1.2.1 0x8204AB9C PC1.2 0x00A9E598 PC1.1 0x00A59160 PC1.0 0x00A485F8 XB1.0 ?. Name src: Gamebryo 1.2.2.6
const float NiPSysModifier::ms_fEpsilon = 0.0001f;

// INIT PC1.2.1 0x00A0BE60 XB1.2.1 ? PC1.2 0x00A07E80 PC1.1 0x009E4C00 PC1.0 0x009D35D0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B40D08 XB1.2.1 0x82A860EC PC1.2 0x00BA568C PC1.1 0x00B659F4 PC1.0 0x00B4BD74 XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(NiPSysModifier, NiObject);

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x006E7270 XB1.2.1 ? PC1.2 F0x009741F0 PC1.1 F0x00774AF0 PC1.0 F0x0072AB40 XB1.0 ?.
bool NiPSysModifier::RegisterStreamables(NiStream& kStream)
{
    return NiObject::RegisterStreamables(kStream);
}

// Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00752BF0 XB1.2.1 0x8264C730 PC1.2 0x00918210 PC1.1 0x007A6AC0 PC1.0 0x007A6C10 XB1.0 ?.
NiPSysModifier::NiPSysModifier() : m_pcName(NULL), m_uiOrder(0),
    m_pkTarget(NULL), m_bActive(true)
{
}

// Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00752C20 XB1.2.1 0x8264C788 PC1.2 0x00918240 PC1.1 0x007A6AF0 PC1.0 0x007A6C40 XB1.0 ?.
NiPSysModifier::~NiPSysModifier()
{
    delete[] m_pcName;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00752C40 XB1.2.1 0x8264C930 PC1.2 0x00918260 PC1.1 0x007A6B10 PC1.0 0x007A6C60 XB1.0 ?.
void NiPSysModifier::CopyMembers(
    NiPSysModifier* pkDest, NiCloningProcess& kCloning)
{
    NiObject::CopyMembers(pkDest, kCloning);
    pkDest->SetName(m_pcName);
    pkDest->m_uiOrder = m_uiOrder;
    pkDest->m_bActive = m_bActive;
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00752D80 XB1.2.1 0x8264C9B0 PC1.2 0x009183A0 PC1.1 0x007A6C20 PC1.0 0x007A6D70 XB1.0 ?.
void NiPSysModifier::ProcessClone(NiCloningProcess& kCloning)
{
    NiObject::ProcessClone(kCloning);

    NiObject* pkClone;
    bool bCloned = kCloning.m_pkCloneMap->GetAt(this, pkClone);
    assert(bCloned);
    NiPSysModifier* pkDest = (NiPSysModifier*) pkClone;

    bCloned = kCloning.m_pkCloneMap->GetAt(m_pkTarget, pkClone);
    assert(bCloned);
    pkDest->m_pkTarget = (NiParticleSystem*) pkClone;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x0060CF60 XB1.2.1 ? PC1.2 0x005A4610 PC1.1 0x005A7320 PC1.0 0x00597010 XB1.0 ?.
void NiPSysModifier::Initialize(NiPSysData* pkData,
    unsigned short usNewParticle)
{
    // Default implementation does nothing.
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x0060D0A0 XB1.2.1 ? PC1.2 F0x009569D0 PC1.1 F0x005287E0 PC1.0 F0x00463110 XB1.0 ?.
void NiPSysModifier::HandleReset()
{
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006FAB60 XB1.2.1 0x825A6A00 PC1.2 0x007B3800 PC1.1 0x00721270 PC1.0 0x00721540 XB1.0 ?.
void NiPSysModifier::SetActive(bool bActive)
{
    m_bActive = bActive;
}

// FUNCTION PC1.2.1 0x00752D40 XB1.2.1 0x8264C8C8 PC1.2 0x00918360 PC1.1 0x007A6BE0 PC1.0 0x007A6D30 XB1.0 ?.

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00752DC0 XB1.2.1 0x8264CA18 PC1.2 0x009183E0 PC1.1 0x007A6C60 PC1.0 0x007A6DB0 XB1.0 ?.
void NiPSysModifier::LoadBinary(NiStream& kStream)
{
    NiObject::LoadBinary(kStream);

    kStream.LoadCString(m_pcName);
    NiStreamLoadBinary(kStream, m_uiOrder);
    kStream.ReadLinkID();   // m_pkTarget
    NiBool bActive;
    NiStreamLoadBinary(kStream, bActive);
    m_bActive = (bActive == 0) ? false : true;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00752CB0 XB1.2.1 0x8264C7D0 PC1.2 0x009182D0 PC1.1 0x007A6B40 PC1.0 0x007A6C90 XB1.0 ?.
void NiPSysModifier::LinkObject(NiStream& kStream)
{
    NiObject::LinkObject(kStream);

    kStream.GetObjectFromLinkID();  // m_pkTarget
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00752E40 XB1.2.1 0x8264CAC8 PC1.2 0x00918460 PC1.1 0x007A6CE0 PC1.0 0x007A6E30 XB1.0 ?.
void NiPSysModifier::SaveBinary(NiStream& kStream)
{
    NiObject::SaveBinary(kStream);

    assert(m_pcName);
    kStream.SaveCString(m_pcName);
    NiStreamSaveBinary(kStream, m_uiOrder);
    kStream.SaveLinkID(m_pkTarget);
    NiStreamSaveBinary(kStream, NiBool(m_bActive));
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00752CD0 XB1.2.1 0x8264C808 PC1.2 0x009182F0 PC1.1 0x007A6B60 PC1.0 0x007A6CB0 XB1.0 ?.
bool NiPSysModifier::IsEqual(NiObject* pkObject)
{
    if (!NiObject::IsEqual(pkObject))
    {
        return false;
    }

    NiPSysModifier* pkDest = (NiPSysModifier*) pkObject;
    if (!m_pcName || !pkDest->m_pcName ||
        (m_pcName && pkDest->m_pcName &&
            strcmp(m_pcName, pkDest->m_pcName) != 0))
    {
        return false;
    }

    if (m_uiOrder != pkDest->m_uiOrder ||
        m_bActive != pkDest->m_bActive)
    {
        return false;
    }

    return true;
}

// Name src: EXE. Args src: OR PDB. Body src: Gamebryo 2.3.0.1 (NIASSERT -> assert; m_kName -> m_pcName; m_kName -> m_pcName).
// FUNCTION PC1.2.1 0x00752EC0 XB1.2.1 0x8264CB80 PC1.2 0x009184E0 PC1.1 0x007A6D60 PC1.0 0x007A6EB0 XB1.0 ?.
void NiPSysModifier::GetViewerStrings(NiViewerStringsArray* pkStrings)
{
    NiObject::GetViewerStrings(pkStrings);

    pkStrings->Add(NiGetViewerString(NiPSysModifier::ms_RTTI.GetName()));

    assert(m_pcName.Exists());
    pkStrings->Add(NiGetViewerString("Name", (const char*)m_pcName));
    pkStrings->Add(NiGetViewerString("Order", m_uiOrder));
    pkStrings->Add(NiGetViewerString("Active", m_bActive));
}
