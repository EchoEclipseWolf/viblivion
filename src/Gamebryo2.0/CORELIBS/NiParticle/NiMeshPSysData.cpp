// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiParticle/NiMeshPSysData.cpp).
#include <assert.h>
#include "Gamebryo2.0/CORELIBS/NiMain/NiAdditionalGeometryData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAVObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCloningProcess.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiColor.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiGeometryData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiObjectGroup.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiParticlesData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint2.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRenderer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStream.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTexture.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiViewerStrings.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiMeshPSysData.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiParticlePCH.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiPSysData.h"
#include <new>
#include "SDK/BSMemory/MemoryHeap.h"

// INIT PC1.2.1 0x00A0FE70 XB1.2.1 ? PC1.2 0x00A0BE90 PC1.1 0x009E8A80 PC1.0 0x009D7450 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B41C4C XB1.2.1 0x82A863C8 PC1.2 0x00BA65D0 PC1.1 0x00B66994 PC1.0 0x00B4CD14 XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(NiMeshPSysData, NiPSysData);

// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline NiMeshPSysData::NiMeshPSysData()
    : m_spParticleMeshes(0)
{
}

// Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0075D5C0 XB1.2.1 0x8265A120 PC1.2 0x00922BF0 PC1.1 0x007B0A30 PC1.0 0x007B0BA0 XB1.0 ?.
NiMeshPSysData::~NiMeshPSysData() throw()
{
    // Delete Each of the pools
    while(m_kPools.GetSize() > 0)
    {
        delete m_kPools.RemoveEnd();
    }
}

// Name & args src: Gamebryo 1.2.2.6. Locals src: OR PDB.
// FUNCTION PC1.2.1 F0x00523B10 XB1.2.1 ? PC1.2 F0x00532A20 PC1.1 F0x00519CA0 PC1.0 F0x0051A2B0 XB1.0 ?.
template <>
inline void NiTArray<NiPointer<NiAVObject> >::SetSize(unsigned int uiMaxSize)
{
    if (uiMaxSize == m_usMaxSize)
        return;
    if (uiMaxSize < m_usSize)
    {
        for (unsigned short i = static_cast<unsigned short>(uiMaxSize);
            i < m_usSize; i++)
        {
            if (m_pBase[i])
            {
                m_pBase[i] = 0;
                m_usESize--;
            }
        }
        m_usSize = static_cast<unsigned short>(uiMaxSize);
    }
    NiPointer<NiAVObject>* old = m_pBase;
    m_usMaxSize = static_cast<unsigned short>(uiMaxSize);
    if (uiMaxSize > 0)
    {
        m_pBase = new NiPointer<NiAVObject>[uiMaxSize];
        for (unsigned short i = 0; i < m_usSize; i++)
            m_pBase[i] = old[i];
        for (unsigned short i = m_usSize; i < m_usMaxSize; i++)
            m_pBase[i] = 0;
    }
    else
    {
        m_pBase = 0;
    }
    delete[] old;
}

// Name & args src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 F0x004E4A10 XB1.2.1 ? PC1.2 F0x008A81B0 PC1.1 F0x0042AED0 PC1.0 F0x00404F60 XB1.0 ?.
template <>
inline void NiTArray<NiTArray<NiPointer<NiAVObject> >*>::SetSize(unsigned int uiMaxSize)
{
    if (uiMaxSize == m_usMaxSize)
        return;
    if (uiMaxSize < m_usSize)
    {
        for (unsigned short i = static_cast<unsigned short>(uiMaxSize);
            i < m_usSize; i++)
        {
            if (m_pBase[i])
            {
                m_pBase[i] = 0;
                m_usESize--;
            }
        }
        m_usSize = static_cast<unsigned short>(uiMaxSize);
    }
    NiTArray<NiPointer<NiAVObject> >** old = m_pBase;
    m_usMaxSize = static_cast<unsigned short>(uiMaxSize);
    if (uiMaxSize > 0)
    {
        m_pBase = new NiTArray<NiPointer<NiAVObject> >*[uiMaxSize];
        unsigned short i;
        for (i = 0; i < m_usSize; i++)
            m_pBase[i] = old[i];
        for (i = m_usSize; i < m_usMaxSize; i++)
            m_pBase[i] = 0;
    }
    else
    {
        m_pBase = 0;
    }
    delete[] old;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 F0x0042BB90 XB1.2.1 ? PC1.2 F0x00431060 PC1.1 F0x0087EDA0 PC1.0 F0x0070D8E0 XB1.0 ?.
template <>
inline void NiTArray<NiTArray<NiPointer<NiAVObject> >*>::SetAt(
    unsigned int index, NiTArray<NiPointer<NiAVObject> >* const& element)
{
    if (index >= m_usSize)
    {
        m_usSize = static_cast<unsigned short>(index + 1);
        if (element)
            ++m_usESize;
    }
    else if (element)
    {
        if (!m_pBase[index])
            ++m_usESize;
    }
    else if (m_pBase[index])
    {
        --m_usESize;
    }
    m_pBase[index] = element;
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 2.3.0.1 (NiAVObjectPtr -> NiPointer<NiAVObject>; NiAVObjectPtr -> NiPointer<NiAVObject>).
// FUNCTION PC1.2.1 0x0075D9B0 XB1.2.1 0x8265A570 PC1.2 0x00922FE0 PC1.1 0x007B0DE0 PC1.0 0x007B0F50 XB1.0 ?.
void NiMeshPSysData::RemoveParticle(UInt16 usParticle) throw()
{
    unsigned short usLastParticle = GetNumParticles() - 1;

    // Get this particles generation
    unsigned short usGeneration = m_pkParticleInfo[usParticle].m_usGeneration;

    NiPSysData::RemoveParticle(usParticle);

    NiPointer<NiAVObject> spRemovedParticle;

    if (usParticle == usLastParticle)
    {
        spRemovedParticle = m_spParticleMeshes->DetachChildAt(usLastParticle);
    }
    else
    {
        NiPointer<NiAVObject> spLastMesh = m_spParticleMeshes->DetachChildAt(
            usLastParticle);

        spRemovedParticle = m_spParticleMeshes->DetachChildAt(usParticle);

        m_spParticleMeshes->SetAt(usParticle, spLastMesh);
        spLastMesh = NULL;
    }

    // Add the particle to the appropriate pool it will be deleted if the
    // pool is full
    AddToPool(usGeneration, spRemovedParticle);
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0075D660 XB1.2.1 ? PC1.2 0x00922C90 PC1.1 0x007B0AC0 PC1.0 0x007B0C30 XB1.0 ?.
void NiMeshPSysData::ResolveAddedParticles()
{
    for (unsigned short us = m_usAddedParticlesBase;
        us < m_usAddedParticlesBase + m_usNumAddedParticles; us++)
    {
        NiAVObject* pkMesh = m_spParticleMeshes->GetAt(us);
        if (pkMesh)
        {
            pkMesh->SetAppCulled(false);
        }
    }

    NiPSysData::ResolveAddedParticles();
}

// Name & args src: Gamebryo 1.2.2.6. Locals src: OR PDB.
// FUNCTION PC1.2.1 0x0075D6C0 XB1.2.1 0x82659EA0 PC1.2 0x00922CF0 PC1.1 0x007B0B10 PC1.0 0x007B0C80 XB1.0 ?.
void NiMeshPSysData::SetActiveVertexCount(UInt16 usActive)
{
    for (UInt16 us = usActive; us < m_usActive; ++us)
        m_spParticleMeshes->DetachChildAt(us);
    if (usActive <= m_usVertices)
        m_usActive = usActive;
    else
        m_usActive = m_usVertices;
}

// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x0075D910 XB1.2.1 0x8265A448 PC1.2 0x00922F40 PC1.1 0x007B0D40 PC1.0 0x007B0EB0 XB1.0 ?.
void NiMeshPSysData::AddToPool(UInt32 generation, NiPointer<NiAVObject> mesh)
    throw()
{
    if (generation >= m_kPools.GetSize())
        return;
    if (!m_kPools.GetAt(generation))
        return;
    if (m_kPools.GetAt(generation)->m_usSize < m_kPools.GetAt(generation)->m_usMaxSize)
        m_kPools.GetAt(generation)->Add(mesh);
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (+unsigned int uiLoop;; -unsigned int; NiAVObjectPtr -> NiPointer<NiAVObject>; NiAVObjectPtr -> NiPointer<NiAVObject>).
// FUNCTION PC1.2.1 0x0075DB40 XB1.2.1 0x8265A298 PC1.2 0x00923170 PC1.1 0x007B0F60 PC1.0 0x007B10D0 XB1.0 ?.
void NiMeshPSysData::SetNumGenerations(UInt32 uiNumGenerations)
{
    // Removing Pools
    if (uiNumGenerations < m_kPools.GetSize())
    {
        while (m_kPools.GetSize() > uiNumGenerations)
        {
            delete m_kPools.RemoveEnd();
        }
    } // Adding Pools
    else if (uiNumGenerations > m_kPools.GetSize())
    {
        unsigned int uiOldSize = m_kPools.GetSize();

        m_kPools.SetSize(uiNumGenerations);

        // Allocate the New Pools.
        unsigned int uiLoop;
        for (uiLoop = uiOldSize; uiLoop < uiNumGenerations; uiLoop++)
        {
           // Create the Pool
            NiTArray<NiPointer<NiAVObject> >* pkPool = new NiTArray<NiPointer<NiAVObject> >;
            pkPool->SetSize(m_uiDefaultPoolSize);

            m_kPools.SetAt(uiLoop, pkPool);
        }

    }
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0075D740 XB1.2.1 ? PC1.2 0x00922D70 PC1.1 0x007B0B80 PC1.0 0x007B0CF0 XB1.0 ?.
void NiMeshPSysData::CopyMembers(NiMeshPSysData* pkDest, NiCloningProcess& kCloning)
{
    NiPSysData::CopyMembers(pkDest, kCloning);

    pkDest->m_spParticleMeshes = (NiNode*) m_spParticleMeshes->CreateClone(
        kCloning);

    pkDest->SetFillPoolsOnLoad(m_bFillPoolsOnLoad);
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0075DC20 XB1.2.1 0x8265A810 PC1.2 0x00923250 PC1.1 0x007B1040 PC1.0 0x007B11B0 XB1.0 ?.
NiObject* NiMeshPSysData::CreateClone(NiCloningProcess& kCloning)
{
    NiMeshPSysData* pkClone = new NiMeshPSysData;
    CopyMembers(pkClone, kCloning);
    return pkClone;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0075D7D0 XB1.2.1 0x82659F78 PC1.2 0x00922E00 PC1.1 0x007B0C00 PC1.0 0x007B0D70 XB1.0 ?.
void NiMeshPSysData::ProcessClone(NiCloningProcess& kCloning)
{
    NiPSysData::ProcessClone(kCloning);

    m_spParticleMeshes->ProcessClone(kCloning);
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (NiAVObjectPtr -> NiPointer<NiAVObject>; NiAVObjectPtr -> NiPointer<NiAVObject>).
// FUNCTION PC1.2.1 0x0075DCA0 XB1.2.1 0x8265A890 PC1.2 0x009232D0 PC1.1 0x007B10C0 PC1.0 0x007B1230 XB1.0 ?.
void NiMeshPSysData::LoadBinary(NiStream& kStream)
{
    NiPSysData::LoadBinary(kStream);

    if(kStream.GetFileVersion() <= NiStream::GetVersion(10,1,0,0))
    {
        // Assume a pool is equal to the max number of particles
        m_uiDefaultPoolSize = GetMaxNumParticles();

        // Assume one generation
        SetNumGenerations(1);
    }
    else
    {
        // Load the Default Pool Size
        NiStreamLoadBinary(kStream, m_uiDefaultPoolSize);

        // Load Fill Pools on Load
        NiBool bFill;
        NiStreamLoadBinary(kStream, bFill);
        m_bFillPoolsOnLoad = (bFill != 0);

        unsigned int uiNumGenerations;
        unsigned int uiGenerationPoolSize;

        NiStreamLoadBinary(kStream, uiNumGenerations);

        m_kPools.SetSize(uiNumGenerations);

        for (unsigned int uiLoop = 0; uiLoop < uiNumGenerations; uiLoop++)
        {
            NiStreamLoadBinary(kStream, uiGenerationPoolSize);

            if (uiGenerationPoolSize > 0)
            {
                // Create the Pool
                NiTArray<NiPointer<NiAVObject> >* pkPool = new NiTArray<NiPointer<NiAVObject> >;
                pkPool->SetSize(uiGenerationPoolSize);

                m_kPools.SetAt(uiLoop, pkPool);
            }
        }
    }

    kStream.ReadLinkID();   // m_spParticleMeshes
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0075D850 XB1.2.1 0x8265A3F8 PC1.2 0x00922E80 PC1.1 0x007B0C80 PC1.0 0x007B0DF0 XB1.0 ?.
void NiMeshPSysData::LinkObject(NiStream& kStream)
{
    NiPSysData::LinkObject(kStream);

    m_spParticleMeshes = (NiNode*) kStream.GetObjectFromLinkID();
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0075D8B0 XB1.2.1 0x82659FC8 PC1.2 0x00922EE0 PC1.1 0x007B0CE0 PC1.0 0x007B0E50 XB1.0 ?.
bool NiMeshPSysData::RegisterStreamables(NiStream& kStream)
{
    if (!NiPSysData::RegisterStreamables(kStream))
    {
        return false;
    }

    m_spParticleMeshes->RegisterStreamables(kStream);

    return true;
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0075DE00 XB1.2.1 0x8265AA18 PC1.2 0x00923430 PC1.1 0x007B1220 PC1.0 0x007B1390 XB1.0 ?.
void NiMeshPSysData::SaveBinary(NiStream& kStream)
{
    NiPSysData::SaveBinary(kStream);

    // Save the Default Pool Size
    NiStreamSaveBinary(kStream, m_uiDefaultPoolSize);

    // Save Fill Pools on Load
    NiStreamSaveBinary(kStream, (NiBool)m_bFillPoolsOnLoad);

    // Save the number of pools
    NiStreamSaveBinary(kStream, m_kPools.GetSize());

    // Save the size of each pool
    for (unsigned int uiLoop = 0; uiLoop < m_kPools.GetSize(); uiLoop++)
    {
        if (m_kPools.GetAt(uiLoop))
            NiStreamSaveBinary(kStream, 
                m_kPools.GetAt(uiLoop)->GetAllocatedSize());
        else
            NiStreamSaveBinary(kStream, 0);
    }

    //

    kStream.SaveLinkID(m_spParticleMeshes);
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0075D8E0 XB1.2.1 0x8265A030 PC1.2 0x00922F10 PC1.1 0x007B0D10 PC1.0 0x007B0E80 XB1.0 ?.
bool NiMeshPSysData::IsEqual(NiObject* pkObject)
{
    if (!NiPSysData::IsEqual(pkObject))
    {
        return false;
    }

    NiMeshPSysData* pkDest = (NiMeshPSysData*) pkObject;

    if (!m_spParticleMeshes->IsEqual(pkDest->m_spParticleMeshes))
    {
        return false;
    }

    return true;
}

// Name src: EXE. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x0075DF00 XB1.2.1 0x8265AB58 PC1.2 0x00923530 PC1.1 0x007B1310 PC1.0 0x007B1480 XB1.0 ?.
void NiMeshPSysData::GetViewerStrings(NiViewerStringsArray* pkStrings)
{
    NiPSysData::GetViewerStrings(pkStrings);

    pkStrings->Add(NiGetViewerString(NiMeshPSysData::ms_RTTI.GetName()));
}

// FUNCTION PC1.2.1 0x0075D990 XB1.2.1 0x8265A520 PC1.2 0x00922FC0 PC1.1 0x007B0DC0 PC1.0 0x007B0F30 XB1.0 ?.

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0075D7F0 XB1.2.1 0x8265A3B0 PC1.2 0x00922E20 PC1.1 0x007B0C20 PC1.0 0x007B0D90 XB1.0 ?.
NiObject* NiMeshPSysData::CreateObject()
{
    return new NiMeshPSysData;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x009FEC70 XB1.2.1 ? PC1.2 0x009FE990 PC1.1 0x009D5560 PC1.0 0x009C4CB0 XB1.0 ?.
