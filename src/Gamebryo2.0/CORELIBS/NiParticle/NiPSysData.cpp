// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiParticle/NiPSysData.cpp).
#include <assert.h>
#include "Gamebryo2.0/CORELIBS/NiMain/NiAdditionalGeometryData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCloningProcess.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiColor.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiGeometryData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiObjectGroup.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiParticlesData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint2.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiQuaternion.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRenderer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStream.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTexture.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiViewerStrings.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiParticlePCH.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiPSysData.h"
#include <memory.h>
#include <new>
#include "SDK/BSMemory/MemoryHeap.h"

// GLOBAL PC1.2.1 0x00A877E8 XB1.2.1 ? PC1.2 0x00A9F850 PC1.1 0x00A5A364 PC1.0 0x00A497FC XB1.0 ?. Name src: Gamebryo 1.2.2.6
const UInt16 NiPSysData::INVALID_PARTICLE = 65535;


// INIT PC1.2.1 0x00A0EED0 XB1.2.1 ? PC1.2 0x00A0AEF0 PC1.1 0x009E7AE0 PC1.0 0x009D64B0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B41864 XB1.2.1 0x82A86288 PC1.2 0x00BA61E8 PC1.1 0x00B665AC PC1.0 0x00B4C92C XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(NiPSysData, NiParticlesData);

// Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x007597F0 XB1.2.1 0x8264DB30 PC1.2 0x0091EE30 PC1.1 0x007ACED0 PC1.0 0x007ACF80 XB1.0 ?.
NiPSysData::NiPSysData() : m_pkParticleInfo(NULL), m_pfRotationSpeeds(NULL),
    m_usNumAddedParticles(0), m_usAddedParticlesBase(0)
{
}

// FUNCTION PC1.2.1 0x00759830 XB1.2.1 0x8264DB80 PC1.2 0x0091EE70 PC1.1 0x007ACF40 PC1.0 0x007ACFF0 XB1.0 ?.
NiPSysData::~NiPSysData()
{
    operator delete[](m_pkParticleInfo);
    operator delete[](m_pfRotationSpeeds);
}

// Name & args src: Gamebryo 1.2.2.6. Locals src: OR PDB. Body src: Gamebryo 2.3.0.1 (NIASSERT -> assert).
// FUNCTION PC1.2.1 0x00759860 XB1.2.1 0x8264DBD0 PC1.2 0x0091EEA0 PC1.1 0x007ACF70 PC1.0 0x007AD020 XB1.0 ?.
void NiPSysData::RemoveParticle(UInt16 usParticle)
{
    unsigned short usLastParticle = GetNumParticles() - 1;

    NiParticlesData::RemoveParticle(usParticle);

    if (usParticle != usLastParticle)
    {
        assert(m_pkParticleInfo);
        m_pkParticleInfo[usParticle] = m_pkParticleInfo[usLastParticle];
        if (m_pfRotationSpeeds)
        {
            m_pfRotationSpeeds[usParticle] =
                m_pfRotationSpeeds[usLastParticle];
        }
    }
}

// Name & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (m_usActive -> m_usActiveVertices).
// FUNCTION PC1.2.1 0x007598C0 XB1.2.1 0x8264DC60 PC1.2 0x0091EF00 PC1.1 0x007ACFC0 PC1.0 0x007AD070 XB1.0 ?.
void NiPSysData::ResolveAddedParticles()
{
    if (m_usActive < m_usAddedParticlesBase)
    {
        // Some particles were removed; fill array so that it is packed.
        unsigned short usIndex = m_usActive;
        m_usActive = m_usAddedParticlesBase + m_usNumAddedParticles;
        while (usIndex < m_usAddedParticlesBase &&
            m_usActive > m_usAddedParticlesBase)
        {
            RemoveParticle(usIndex++);
        }

        // If more particles were removed than were added, adjust number
        // of particles appropriately.
        if (usIndex < m_usAddedParticlesBase)
        {
            m_usActive = usIndex;
        }
    }
    else
    {
        // m_usActive should never be greater than m_usAddedParticlesBase.
        assert(m_usActiveVertices == m_usAddedParticlesBase);
        m_usActive += m_usNumAddedParticles;
    }

    m_usNumAddedParticles = 0;
    m_usAddedParticlesBase = m_usActive;
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00759D80 XB1.2.1 0x8264E2C0 PC1.2 0x0091F3C0 PC1.1 0x007AD4C0 PC1.0 0x007AD590 XB1.0 ?.
NiObject* NiPSysData::CreateClone(NiCloningProcess& kCloning)
{
    NiPSysData* pkClone = new NiPSysData;
    CopyMembers(pkClone, kCloning);
    return pkClone;
}

// Name & args src: Gamebryo 1.2.2.6. Locals src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 0x00759940 XB1.2.1 0x8264DF20 PC1.2 0x0091EF80 PC1.1 0x007AD030 PC1.0 0x007AD0E0 XB1.0 ?.
void NiPSysData::CopyMembers(NiPSysData* pkDest, NiCloningProcess& kCloning)
{
    NiObject::CopyMembers(pkDest, kCloning);

    // NiGeometryData does not implement this function, so copy its data here.
    NiPoint3* pkVertex = new NiPoint3[m_usVertices];
    unsigned int uiByteSize = m_usVertices * sizeof(NiPoint3);
    memcpy(pkVertex, m_pkVertex, uiByteSize);
    NiPoint3* pkNormal = NULL;
    if (m_pkNormal)
    {
        pkNormal = new NiPoint3[m_usVertices];
        memcpy(pkNormal, m_pkNormal, uiByteSize);
    }
    NiColorA* pkColor = NULL;
    if (m_pkColor)
    {
        pkColor = new NiColorA[m_usVertices];
        uiByteSize = m_usVertices * sizeof(*pkColor);
        memcpy(pkColor, m_pkColor, uiByteSize);
    }
    ((NiGeometryData*) pkDest)->Replace(m_usVertices, pkVertex, pkNormal,
        pkColor, NULL, 0, NiGeometryData::NBT_METHOD_NONE);

    // NiParticlesData does not implement this function, so copy its data
    // here.
    NiQuaternion* pkRotations = NULL;
    if (m_pkRotations)
    {
        pkRotations = new NiQuaternion[m_usVertices];
        uiByteSize = m_usVertices * sizeof(*pkRotations);
        memcpy(pkRotations, m_pkRotations, uiByteSize);
    }
    ((NiParticlesData*) pkDest)->ReplaceRotations(pkRotations);
    float* pfSizes = new float[m_usVertices];
    uiByteSize = m_usVertices * sizeof(float);
    memcpy(pfSizes, m_pfSizes, uiByteSize);

    ((NiParticlesData*) pkDest)->ReplaceSizes(pfSizes);
    float* pfRadii = new float[m_usVertices];
    memcpy(pfRadii, m_pfRadii, uiByteSize);

    ((NiParticlesData*) pkDest)->ReplaceRadii(pfRadii);
    pkDest->m_usActive = m_usActive;
    if (m_pfRotationAngles)
    {
        float* pfAngles = new float[m_usVertices];
        memcpy(pfAngles, m_pfRotationAngles, uiByteSize);
        ((NiParticlesData*) pkDest)->ReplaceRotationAngles(pfAngles);
    }
    if (m_pkRotationAxes)
    {
        NiPoint3* pfAxes = new NiPoint3[m_usVertices];
        uiByteSize = m_usVertices * sizeof(*pfAxes);
        memcpy(pfAxes, m_pkRotationAxes, uiByteSize);
        ((NiParticlesData*) pkDest)->ReplaceRotationAxes(pfAxes);
    }

    // Copy data for NiPSysData here.
    NiParticleInfo* pkParticleInfo = NULL;
    if (m_pkParticleInfo)
    {
        pkParticleInfo = new NiParticleInfo[m_usVertices];
        uiByteSize = m_usVertices * sizeof(*pkParticleInfo);
        memcpy(pkParticleInfo, m_pkParticleInfo, uiByteSize);
    }
    pkDest->Replace(pkParticleInfo);
    float* pfRotationSpeeds = NULL;
    if (m_pfRotationSpeeds)
    {
        pfRotationSpeeds = new float[m_usVertices];
        uiByteSize = m_usVertices * sizeof(*pfRotationSpeeds);
        memcpy(pfRotationSpeeds, m_pfRotationSpeeds, uiByteSize);
    }
    pkDest->ReplaceRotationSpeeds(pfRotationSpeeds);
    pkDest->m_usNumAddedParticles = m_usNumAddedParticles;
    pkDest->m_usAddedParticlesBase = m_usAddedParticlesBase;
    pkDest->m_kBound = m_kBound;
}

// Name & args src: Gamebryo 1.2.2.6. Locals src: OR PDB.
// FUNCTION PC1.2.1 0x00759DE0 XB1.2.1 0x8264E330 PC1.2 0x0091F420 PC1.1 0x007AD520 PC1.0 0x007AD5F0 XB1.0 ?.
void NiPSysData::LoadBinary(NiStream& kStream)
{
    NiParticlesData::LoadBinary(kStream);
    if (kStream.GetFileVersion() < 0x0A030005 && m_pkRotations)
    {
        m_pfRotationAngles = new float[m_usVertices];
        m_pkRotationAxes = new NiPoint3[m_usVertices];
        for (UInt16 us = 0; us < m_usVertices; ++us)
            m_pkRotations[us].ToAngleAxis(m_pfRotationAngles[us], m_pkRotationAxes[us]);
        ReplaceRotations(0);
    }
    m_pkParticleInfo = new NiParticleInfo[m_usVertices];
    for (UInt16 us = 0; us < m_usVertices; ++us)
        m_pkParticleInfo[us].LoadBinary(kStream);
    if (kStream.GetFileVersion() >= 0x14000002)
    {
        NiBool bHasRotationSpeeds;
        NiStreamLoadBinary(kStream, bHasRotationSpeeds);
        if (bHasRotationSpeeds)
        {
            m_pfRotationSpeeds = new float[m_usVertices];
            NiStreamLoadBinary(kStream, m_pfRotationSpeeds, m_usVertices);
        }
    }
    else if (m_pfRotationAngles)
    {
        m_pfRotationSpeeds = new float[m_usVertices];
        memset(m_pfRotationSpeeds, 0, m_usVertices * sizeof(float));
    }
    NiStreamLoadBinary(kStream, m_usNumAddedParticles);
    NiStreamLoadBinary(kStream, m_usAddedParticlesBase);
}

// Name & args src: Gamebryo 1.2.2.6. Locals src: OR PDB. Body src: Gamebryo 2.3.0.1 (NIASSERT -> assert).
// FUNCTION PC1.2.1 0x00759FF0 XB1.2.1 0x8264E5B0 PC1.2 0x0091F630 PC1.1 0x007AD710 PC1.0 0x007AD7E0 XB1.0 ?.
void NiPSysData::SaveBinary(NiStream& kStream)
{
    NiParticlesData::SaveBinary(kStream);

    assert(m_pkParticleInfo);
    for (unsigned short us = 0; us < m_usVertices; us++)
    {
        m_pkParticleInfo[us].SaveBinary(kStream);
    }

    NiBool bHasRotationSpeeds = (m_pfRotationSpeeds != NULL);
    NiStreamSaveBinary(kStream, bHasRotationSpeeds);
    if (bHasRotationSpeeds)
    {
        NiStreamSaveBinary(kStream, m_pfRotationSpeeds, m_usVertices);
    }

    NiStreamSaveBinary(kStream, m_usNumAddedParticles);
    NiStreamSaveBinary(kStream, m_usAddedParticlesBase);
}

// Name & args src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x00759C90 XB1.2.1 0x8264DDB0 PC1.2 0x0091F2D0 PC1.1 0x007AD3D0 PC1.0 0x007AD4A0 XB1.0 ?.
bool NiPSysData::IsEqual(NiObject* pkObject)
{
    if (!NiParticlesData::IsEqual(pkObject))
        return false;
    NiPSysData* pkDest = static_cast<NiPSysData*>(pkObject);
    if ((m_pfRotationSpeeds && !pkDest->m_pfRotationSpeeds) ||
        (!m_pfRotationSpeeds && pkDest->m_pfRotationSpeeds))
        return false;
    for (UInt16 us = 0; us < m_usActive; ++us)
    {
        if (!m_pkParticleInfo[us].IsEqual(pkDest->m_pkParticleInfo[us]))
            return false;
        if (m_pfRotationSpeeds)
        {
            if (m_pfRotationSpeeds[us] != pkDest->m_pfRotationSpeeds[us])
                return false;
        }
    }
    if (m_usNumAddedParticles == pkDest->m_usNumAddedParticles &&
        m_usAddedParticlesBase == pkDest->m_usAddedParticlesBase)
        return true;
    return false;
}

// Name src: EXE. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x0075A0E0 XB1.2.1 0x8264E6C8 PC1.2 0x0091F720 PC1.1 0x007AD7F0 PC1.0 0x007AD8C0 XB1.0 ?.
void NiPSysData::GetViewerStrings(NiViewerStringsArray* pkStrings)
{
    NiParticlesData::GetViewerStrings(pkStrings);

    pkStrings->Add(NiGetViewerString(NiPSysData::ms_RTTI.GetName()));
    pkStrings->Add(NiGetViewerString("m_pkParticleInfo", m_pkParticleInfo));
    pkStrings->Add(NiGetViewerString("m_pfRotationSpeeds",
        m_pfRotationSpeeds));
    pkStrings->Add(NiGetViewerString("NumAddedParticles",
        m_usNumAddedParticles));
    pkStrings->Add(NiGetViewerString("AddedParticlesBase",
        m_usAddedParticlesBase));
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0071FDC0 XB1.2.1 0x8264DDA8 PC1.2 0x008EB740 PC1.1 0x00731780 PC1.0 0x007AD480 XB1.0 ?.
void NiPSysData::LinkObject(NiStream& kStream)
{
    NiParticlesData::LinkObject(kStream);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0071FDD0 XB1.2.1 0x8260D488 PC1.2 0x008EB750 PC1.1 0x00731790 PC1.0 0x007AD490 XB1.0 ?.
bool NiPSysData::RegisterStreamables(NiStream& kStream)
{
    return NiParticlesData::RegisterStreamables(kStream);
}

// FUNCTION PC1.2.1 0x00759D40 XB1.2.1 0x8264DEB0 PC1.2 0x0091F380 PC1.1 0x007AD480 PC1.0 0x007AD550 XB1.0 ?.

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00759C50 XB1.2.1 0x8264DD30 PC1.2 0x0091F290 PC1.1 0x007AD390 PC1.0 0x007AD440 XB1.0 ?.
NiObject* NiPSysData::CreateObject()
{
    return new NiPSysData;
}
