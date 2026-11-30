// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiMain/NiDrawSceneUtility.cpp).
#include "Gamebryo2.0/CORELIBS/NiMain/NiAccumulator.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCamera.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCullingProcess.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiGeometry.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRenderer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiVisibleArray.h"

// Name & locals src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 0x0070BF30 XB1.2.1 0x825FE7F0 PC1.2 0x008D7640 PC1.1 0x00702850 PC1.0 0x00702AB0 XB1.0 ?.
void NiDrawVisibleArrayAppend(NiVisibleArray& kArray)
{
    NiRenderer* pkRenderer = NiRenderer::GetRenderer();
    if (!pkRenderer)
        return;

    NiPointer<NiAccumulator> spSorter = pkRenderer->GetAccumulator();
    if (spSorter)
    {
        spSorter->RegisterObjectArray(kArray);
    }
    else
    {
        const unsigned int uiQuantity = kArray.GetCount();
        for (unsigned int i = 0; i < uiQuantity; i++)
            kArray.GetAt(i).RenderImmediate(pkRenderer);
    }
}

// Name & locals src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 0x0070C000 XB1.2.1 0x825FE8E0 PC1.2 0x008D7710 PC1.1 0x00702900 PC1.0 0x00702B60 XB1.0 ?.
void NiDrawVisibleArray(NiCamera* pkCamera, NiVisibleArray& kArray)
{
    NiRenderer* pkRenderer = NiRenderer::GetRenderer();
    if (!pkRenderer || !pkCamera)
        return;

    NiPointer<NiAccumulator> spSorter = pkRenderer->GetAccumulator();
    if (spSorter)
        spSorter->StartAccumulating(pkCamera);
    NiDrawVisibleArrayAppend(kArray);
    if (spSorter)
        spSorter->FinishAccumulating();
}

// Name & args src: Gamebryo 2.3.0.1. Locals src: OR PDB.
// FUNCTION PC1.2.1 0x0070C0B0 XB1.2.1 0x825FE9A0 PC1.2 0x008D77C0 PC1.1 0x007029A0 PC1.0 0x00702C00 XB1.0 ?.
void NiDrawScene(NiCamera* pkCamera, NiAVObject* pkScene,
    NiCullingProcess& kCuller, NiVisibleArray* pkVisibleSet)
{
    NiRenderer* pkRenderer = NiRenderer::GetRenderer();
    if (!pkRenderer || !pkCamera || !pkScene)
        return;

    if (!pkVisibleSet)
        pkVisibleSet = kCuller.GetVisibleSet();

    pkRenderer->SetCameraData(pkCamera);
    if (pkVisibleSet)
    {
        pkVisibleSet->m_uiCurrentSize = 0;
        kCuller.Process(pkCamera, pkScene, pkVisibleSet);
        NiDrawVisibleArray(pkCamera, *pkVisibleSet);
    }
    else
    {
        kCuller.Process(pkCamera, pkScene, 0);
    }
}
