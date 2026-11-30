// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiMain/NiCullingProcess.cpp).
#include <assert.h>
#include "BSShader/BSRenderedTexture.h"
#include "BSShader/TallGrassGroup.h"
#include "BSShader/DistantLODGroup.h"
#include "BSShader/BSTextureManager.h"
#include "BSShader/BSBatchRenderer.h"
#include "BSShader/BSShaderManager.h"
#include "BSShader/ShaderBuffer.h"
#include "BSShader/WaterShader.h"
#include "BSShader/WaterShaderDisplacement.h"
#include "BSShader/WaterShaderHeightMap.h"
#include "BSShared/BSCullingProcess.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAccumulator.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCamera.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCullingProcess.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiFrustumPlanes.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiGeometry.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRenderer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTList.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTPointerAllocator.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriShape.h"
#include <math.h>
#include "Oblivion/AI/HighProcess.h"
#include "Oblivion/AI/PlayerCharacter.h"
#include "TESShared/Settings/Setting.h"
#include "TESShared/TES.h"
#include "TESShared/TESObjectCELL.h"
#include "TESShared/TESWater.h"

class WadingWaterData;

// Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x0070DF30 XB1.2.1 0x825FEAE0 PC1.2 0x008D9640 PC1.1 0x00708670 PC1.0 0x00708850 XB1.0 ?.
NiCullingProcess::NiCullingProcess(NiVisibleArray* pkVisibleSet) :
    m_bUseVirtualAppend(false),
    m_kFrustum(0.0f,0.0f,0.0f,0.0f,0.0f,0.0f,false)
{
    m_pkVisibleSet = pkVisibleSet;
    m_pkCamera = 0;
}

// Name & args src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 0x0070E1A0 XB1.2.1 0x825FEE18 PC1.2 0x008D98B0 PC1.1 0x007088F0 PC1.0 0x00708AD0 XB1.0 ?.
void NiCullingProcess::Append(NiGeometry& kVisible)
{
    NiVisibleArray* visibleSet = m_pkVisibleSet;
    if (visibleSet)
    {
        if (m_bUseVirtualAppend)
        {
            AppendVirtual(&kVisible);
            return;
        }
        visibleSet->Add(kVisible);
        return;
    }

    NiAccumulator* psorter = NiRenderer::GetRenderer()->GetAccumulator();
    if (psorter && psorter->RegisterObject(&kVisible))
        return;
    kVisible.RenderImmediate(NiRenderer::GetRenderer());
}

// Name & args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x0070DFB0 XB1.2.1 0x825FEBB8 PC1.2 0x008D96C0 PC1.1 0x007086E0 PC1.0 0x007088C0 XB1.0 ?.
void NiCullingProcess::Process(NiAVObject* pkObject)
{
    if (!m_kPlanes.IsAnyPlaneActive())
    {
        pkObject->OnVisible(*this);
    }
    else
    {
        // Determine if the object is not visible by comparing its world
        // bound to each culling plane.
        unsigned int uiSaveActive = m_kPlanes.GetActivePlaneState();

        unsigned int i;
        for (i = 0; i < NiFrustumPlanes::MAX_PLANES; i++)
        {
            if (m_kPlanes.IsPlaneActive(i))
            {
                int iSide = pkObject->GetWorldBound().WhichSide(
                    m_kPlanes.GetPlane(i));

                if (iSide == NiPlane::NEGATIVE_SIDE)
                {
                    // The object is not visible since it is on the negative
                    // side of the plane.
                    break;
                }

                if (iSide == NiPlane::POSITIVE_SIDE)
                {
                    // The object is fully on the positive side of the plane,
                    // so there is no need to compare child objects to this
                    // plane.
                    m_kPlanes.DisablePlane(i);
                }
            }
        }

        if (i == NiFrustumPlanes::MAX_PLANES)
            pkObject->OnVisible(*this);

        m_kPlanes.SetActivePlaneState(uiSaveActive);
    }
}

// Donor contract: Process temporarily replaces the visible set supplied by
// the caller, preserves the process-owned set, copies the camera frustum,
// traverses the scene, and restores the prior process state before returning.
// Oblivion adds target-specific camera/visible-set transition calls around
// that same ownership contract; the assembly-derived body below retains the
// proven transition order where its target fields are mapped.
// Name & args src: Gamebryo 2.3.0.1. Locals src: OR PDB.
// FUNCTION PC1.2.1 0x0070E0A0 XB1.2.1 0x825FED30 PC1.2 0x008D97B0 PC1.1 0x00708800 PC1.0 0x007089E0 XB1.0 ?.
void NiCullingProcess::Process(const NiCamera* pkCamera, NiAVObject* pkScene, NiVisibleArray* pkVisibleSet)
{
    assert(pkCamera && pkScene);
    if (!pkCamera || !pkScene)
        return;

    m_pkCamera = pkCamera;
    SetFrustum(pkCamera->GetViewFrustum());

#if OBLIVION_VERSION >= OBLIVION_1_2_0214
    NiVisibleArray* pkSaveVisibleSet = 0;
#else
    NiVisibleArray* pkSaveVisibleSet;  // 1.0/1.1: no zero store; set only when pkVisibleSet
#endif
    if (pkVisibleSet)
    {
        pkSaveVisibleSet = m_pkVisibleSet;
        m_pkVisibleSet = pkVisibleSet;
    }

    NiPointer<NiAccumulator> spSorter;
    if (!m_pkVisibleSet)
    {
        spSorter = NiRenderer::GetRenderer()->GetAccumulator();
        if (spSorter)
            spSorter->StartAccumulating(pkCamera);
    }

    pkScene->Cull(*this);

    if (spSorter)
        spSorter->FinishAccumulating();

    if (pkVisibleSet)
        m_pkVisibleSet = pkSaveVisibleSet;
    m_pkCamera = 0;
}

// Name & args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (NIASSERT -> assert).
// FUNCTION PC1.2.1 0x0070E040 XB1.2.1 0x825FECB8 PC1.2 0x008D9750 PC1.1 0x007087A0 PC1.0 0x00708980 XB1.0 ?.
void NiCullingProcess::SetFrustum(const NiFrustum& kFrustum)
{
    assert(m_pkCamera);
    if (!m_pkCamera)
        return;

    m_kFrustum = kFrustum;
    m_kPlanes.Set(m_kFrustum, m_pkCamera->GetWorldTransform());

    m_kPlanes.EnableAllPlanes();
}

// FUNCTION PC1.2.1 0x0070E080 XB1.2.1 ? PC1.2 0x008D9790 PC1.1 0x007087E0 PC1.0 0x007089C0 XB1.0 ?.

// FUNCTION PC1.2.1 0x0049A1E0 XB1.2.1 0x821C7308 PC1.2 0x0049A060 PC1.1 0x004942B0 PC1.0 0x004943B0 XB1.0 ?.

// Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x0070DFA0 XB1.2.1 0x825FEA60 PC1.2 0x008D96B0 PC1.1 0x007086D0 PC1.0 0x007088B0 XB1.0 ?.
NiCullingProcess::~NiCullingProcess()
{
}

// FUNCTION PC1.2.1 0x0049A1D0 XB1.2.1 ? PC1.2 0x0049A050 PC1.1 0x0042F600 PC1.0 F0x00494340 XB1.0 ?.


// 1.0/1.1 copies of inline and template functions this file compiled, kept unfolded.
// FUNCTION PC1.2.1 - XB1.2.1 ? PC1.2 - PC1.1 0x0042F5F0 PC1.0 ? XB1.0 ?.
// FUNCTION PC1.2.1 - XB1.2.1 ? PC1.2 - PC1.1 0x0042F650 PC1.0 ? XB1.0 ?.
