// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiMain/NiParticleMeshesData.cpp).
#include "Gamebryo2.0/CORELIBS/NiMain/NiAdditionalGeometryData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiColor.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiGeometryData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiObjectGroup.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiParticleMeshesData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiParticlesData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint2.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiQuaternion.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRenderer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStream.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTexture.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiViewerStrings.h"
#include <math.h>

// INIT PC1.2.1 0x00A0A710 XB1.2.1 ? PC1.2 0x00A067B0 PC1.1 0x009EA870 PC1.0 0x009D9220 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B401DC XB1.2.1 0x82A85A60 PC1.2 0x00BA5100 PC1.1 0x00B671B4 PC1.0 0x00B4D52C XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(NiParticleMeshesData, NiParticlesData);

// Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00740040 XB1.2.1 0x8263AE98 PC1.2 0x0090C410 PC1.1 0x007E58E0 PC1.0 0x007E5750 XB1.0 ?.
NiParticleMeshesData::NiParticleMeshesData()
{
    m_spParticleMeshes = new NiNode();
    m_bNeedsPropertyEffectUpdate = false;
}

// Name & args src: Gamebryo 1.2.2.6. Locals src: OR PDB.
// FUNCTION PC1.2.1 0x007401C0 XB1.2.1 0x8263AC80 PC1.2 0x0090C590 PC1.1 0x007E5A40 PC1.0 0x007E58B0 XB1.0 ?.
void NiParticleMeshesData::SetActiveVertexCount(UInt16 usActive)
{
    for (UInt16 i = usActive; i < m_usActive; ++i)
        m_spParticleMeshes->DetachChildAt(i);

    if (usActive <= m_usVertices)
        m_usActive = usActive;
    else
        m_usActive = m_usVertices;
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (NiAVObjectPtr -> NiPointer<NiAVObject>).
// FUNCTION PC1.2.1 0x00740240 XB1.2.1 0x8263AFA8 PC1.2 0x0090C610 PC1.1 0x007E5AB0 PC1.0 0x007E5920 XB1.0 ?.
void NiParticleMeshesData::RemoveParticle(UInt16 usParticle)
{
    unsigned short usLastParticle = m_usActive - 1;
    if (usParticle == usLastParticle)
    {
        m_spParticleMeshes->DetachChildAt(usLastParticle);
    }
    else
    {
        NiPointer<NiAVObject> spLastMesh = 
            m_spParticleMeshes->DetachChildAt(usLastParticle);
        m_spParticleMeshes->DetachChildAt(usParticle);
        m_spParticleMeshes->SetAt(usParticle, spLastMesh);
        spLastMesh = 0;
    }

    NiParticlesData::RemoveParticle(usParticle);
}

// Name & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (restructured).
// FUNCTION PC1.2.1 0x007403B0 XB1.2.1 ? PC1.2 0x0090C780 PC1.1 0x007E5C20 PC1.0 0x007E5A90 XB1.0 ?.
void NiParticleMeshesData::UpdateParticles()
{
    for (unsigned int i = 0; i < m_usActive; i++)
    {
        NiAVObject* pkMesh = m_spParticleMeshes->GetAt(i);
        if (pkMesh)
        {
            pkMesh->SetTranslate(m_pkVertex[i]);
            if (m_pkRotations)
                m_pkRotations[i].ToRotation(
                    pkMesh->m_kLocal.m_Rotate);
            pkMesh->m_kLocal.m_fScale = static_cast<float>(fabs(
                m_pfSizes[i] * m_pfRadii[i]));
        }
    }
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00740010 XB1.2.1 0x8263AC48 PC1.2 0x0090C3E0 PC1.1 0x007E58B0 PC1.0 0x007E5720 XB1.0 ?.
void NiParticleMeshesData::LoadBinary(NiStream& kStream)
{
    NiParticlesData::LoadBinary(kStream);

    kStream.ReadLinkID();   // m_spParticleMeshes    
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x007404D0 XB1.2.1 0x8263B328 PC1.2 0x0090C8A0 PC1.1 0x007E5D30 PC1.0 0x007E5BA0 XB1.0 ?.
void NiParticleMeshesData::LinkObject(NiStream& kStream)
{
    NiParticlesData::LinkObject(kStream);

    m_spParticleMeshes = (NiNode*) kStream.GetObjectFromLinkID();
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00740530 XB1.2.1 0x8263AD58 PC1.2 0x0090C900 PC1.1 0x007E5D90 PC1.0 0x007E5C00 XB1.0 ?.
bool NiParticleMeshesData::RegisterStreamables(NiStream& kStream)
{
    if (!NiParticlesData::RegisterStreamables(kStream))
    {
        return false;
    }

    m_spParticleMeshes->RegisterStreamables(kStream);

    return true;
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00740560 XB1.2.1 0x8263ADC0 PC1.2 0x0090C930 PC1.1 0x007E5DC0 PC1.0 0x007E5C30 XB1.0 ?.
void NiParticleMeshesData::SaveBinary(NiStream& kStream)
{
    NiParticlesData::SaveBinary(kStream);

    NiNode* pkNode = m_spParticleMeshes;
    kStream.SaveLinkID(pkNode);
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00740580 XB1.2.1 0x8263AE10 PC1.2 0x0090C950 PC1.1 0x007E5DE0 PC1.0 0x007E5C50 XB1.0 ?.
bool NiParticleMeshesData::IsEqual(NiObject* pkObject)
{
    if (!NiParticlesData::IsEqual(pkObject))
        return false;

    NiParticleMeshesData* pkPart = (NiParticleMeshesData*) pkObject;

    if (!m_spParticleMeshes->IsEqual(pkPart->m_spParticleMeshes))
    {
        return false;
    }

    return true;
}

// Name src: EXE. Args src: OR PDB. Body src: Gamebryo 1.2.2.6 (m_RTTI -> ms_RTTI).
// FUNCTION PC1.2.1 0x007405D0 XB1.2.1 0x8263B3C8 PC1.2 0x0090C9A0 PC1.1 0x007E5E30 PC1.0 0x007E5CA0 XB1.0 ?.
void NiParticleMeshesData::GetViewerStrings(NiViewerStringsArray* pkStrings)
{
    NiParticlesData::GetViewerStrings(pkStrings);

    pkStrings->Add(NiGetViewerString(NiParticleMeshesData::ms_RTTI.GetName()));
}

// FUNCTION PC1.2.1 0x007405B0 XB1.2.1 0x8263B378 PC1.2 0x0090C980 PC1.1 0x007E5E10 PC1.0 0x007E5C80 XB1.0 ?.

// Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00740110 XB1.2.1 0x8263AF00 PC1.2 0x0090C4E0 PC1.1 0x007E59A0 PC1.0 0x007E5810 XB1.0 ?.
NiParticleMeshesData::~NiParticleMeshesData()
{
    m_spParticleMeshes = 0;
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00740460 XB1.2.1 0x8263B2E8 PC1.2 0x0090C830 PC1.1 0x007E5CD0 PC1.0 0x007E5B40 XB1.0 ?.
NiObject* NiParticleMeshesData::CreateObject()
{
#ifndef T3D_NO_NIF_CONVERSION
// We now create an NiParticlesData object when in the old system, we
// would have created an NiRotatingParticlesData object
// Because the NiRotatingParticlesData added an optional array of 
// rotations, we need to flag the new NiParticlesData object inside a
// new creation function, so that inside of NiParticlesData::LoadBinary,
// we can look for the optional array of quaternions.
    NiParticleMeshesData* pkData = new NiParticleMeshesData;
    pkData->m_bIsOldRotatingParticlesObject = true;

    return pkData;
#else
    return new NiParticleMeshesData;
#endif
}
