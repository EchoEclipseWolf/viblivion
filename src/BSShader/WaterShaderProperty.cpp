// File src: FNV PDB (d:/_fallout3/platforms/common/code/bsshader/watershaderproperty.cpp).
#include "BSShader/ImageSpaceManager.h"
#include "BSShader/BSRenderedTexture.h"
#include "BSShader/BSShaderAccumulator.h"
#include "BSShader/BSShaderProperty.h"
#include "BSShader/TallGrassGroup.h"
#include "BSShader/DistantLODGroup.h"
#include "BSShader/BSTextureManager.h"
#include "BSShader/BSBatchRenderer.h"
#include "BSShader/BSShaderManager.h"
#include "BSShader/ShaderBuffer.h"
#include "BSShader/ShadowSceneLight.h"
#include "BSShader/SpeedTreeBranchShader.h"
#include "BSShader/TallGrassTriShape.h"
#include "BSShader/TallGrassTriStrips.h"
#include "BSShader/WaterShaderProperty.h"
#include "BSShared/BSArchive.h"
#include "BSShared/BSCullingProcess.h"
#include "BSShared/BSStream.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DDefines.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DPass.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DTextureStage.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiDX9PixelFormat.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAdditionalGeometryData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAlphaProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAVObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiBillboardNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCamera.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiDepthStencilBuffer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiDynamicEffectState.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiFrustumPlanes.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPixelData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPixelFormat.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPropertyState.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRenderer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRenderTargetGroup.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSourceCubeMap.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSourceTexture.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTexturingProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTList.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriShapeData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriShapeDynamicData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriStrips.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriStripsData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriStripsDynamicData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTStringMap.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiViewerStrings.h"
#include "Gamebryo2.0/CORELIBS/NiSystem/NiBinaryStream.h"
#include "Gamebryo2.0/CORELIBS/NiSystem/NiCriticalSection.h"
#include "Gamebryo2.0/CORELIBS/NiSystem/NiFile.h"
#include <math.h>
#include <new>
#include "Oblivion/Magic/MagicShaderHitEffect.h"
#include "SDK/BSMemory/MemoryHeap.h"
#include <stdio.h>
#include <stdlib.h>
#include "TESShared/FileIO/BSFile.h"
#include "TESShared/IOManager.h"
#include "TESShared/TESObjectREFR.h"
#include "TESShared/TESObjectTREE.h"
#include <windows.h>

// FUNCTION PC1.2.1 0x0085BCB0 XB1.2.1 0x82765590 PC1.2 0x0086B0E0 PC1.1 0x00905750 PC1.0 0x00905590 XB1.0 ?.

// INIT PC1.2.1 0x00A11F60 XB1.2.1 ? PC1.2 0x00A05530 PC1.1 0x009EEBA0 PC1.0 0x009DD550 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B47848 XB1.2.1 0x82A8BD74 PC1.2 0x00BA33C8 PC1.1 0x00B6D814 PC1.0 0x00B53B8C XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(WaterShaderProperty, BSShaderProperty);

// Set when the geometry's material is named "lava".
// GLOBAL PC1.2.1 0x00B47844 XB1.2.1 0x82A8BD70 PC1.2 0x00BA33C4 PC1.1 0x00B6D810 PC1.0 0x00B53B88 XB1.0 ?. Name src: inferred
bool g_bWaterShaderFlag;

// FUNCTION PC1.2.1 0x0085BBE0 XB1.2.1 0x82765478 PC1.2 0x0086B010 PC1.1 0x00905630 PC1.0 0x00905470 XB1.0 ?.
WaterShaderProperty::WaterShaderProperty()
{
    pDisplacementNormalMap = 0;
    bDisplacement = 0;
    g_bWaterShaderFlag = false;
    fBlendRadius = 1.0f;
    bLOD = 0;
    bUseDepth = 0;
    uwTexOffsetY = 0;
    uwTexOffsetX = 0;
    fBlendNormalsAmount = 0.0f;
    bInWater = 0;
    bIsMoving = 0;
}

// Name src: EXE. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x0085BE50 XB1.2.1 0x827656F8 PC1.2 0x0086B280 PC1.1 0x009058D0 PC1.0 0x00905710 XB1.0 ?.
void WaterShaderProperty::GetViewerStrings(NiViewerStringsArray* apStrings)
{
    BSShaderProperty::GetViewerStrings(apStrings);
    apStrings->Add(NiGetViewerString(ms_RTTI.GetName()));
}

// Name src: Gamebryo 1.2.2.6. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x0085BCE0 XB1.2.1 0x827655F0 PC1.2 0x0086B110 PC1.1 0x00905770 PC1.0 0x009055B0 XB1.0 ?.
NiObject* WaterShaderProperty::CreateClone(NiCloningProcess& arCloneData)
{
    WaterShaderProperty* pClone = new WaterShaderProperty;
    CopyMembers(pClone, arCloneData);
    return pClone;
}

// Name & args src: FNV PDB.
// FUNCTION PC1.2.1 0x0085BD60 XB1.2.1 0x82765640 PC1.2 0x0086B190 PC1.1 0x009057E0 PC1.0 0x00905620 XB1.0 ?.
BSShaderProperty::RenderPassList* WaterShaderProperty::GetRenderPasses(NiGeometry* apGeom, SInt32 aiEnabledPasses, UInt32* asCount, bool abUpdateList)
{
    UInt32 uiCount = pRenderPassList.m_uiCount;
    if (!uiCount)
    {
        UInt32 uiPass;
        if (bDisplacement)
            uiPass = BSSM_WATER_WADING;
        else if (g_bWaterShaderFlag)
            uiPass = BSSM_WATER_LAVA;
        else
            uiPass = bLOD ? BSSM_WATER_LOD : BSSM_WATER;
        RenderPass* pPass = new RenderPass(apGeom, uiPass, 1, 0, 0);
        pRenderPassList.AddHead(pPass);
    }
    return &pRenderPassList;
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x0085BC40 XB1.2.1 0x827654F8 PC1.2 0x0086B070 PC1.1 0x009056B0 PC1.0 0x009054F0 XB1.0 ?.
void WaterShaderProperty::CopyMembers(WaterShaderProperty* pDest, NiCloningProcess& arCloneData)
{
    BSShaderProperty::CopyMembers(pDest, arCloneData);
    pDest->pDisplacementNormalMap = pDisplacementNormalMap;
    pDest->bDisplacement = bDisplacement;
    pDest->bLOD = bLOD;
    pDest->bUseDepth = bUseDepth;
    pDest->uwTexOffsetX = uwTexOffsetX;
    pDest->uwTexOffsetY = uwTexOffsetY;
    pDest->fBlendRadius = fBlendRadius;
    pDest->fBlendNormalsAmount = fBlendNormalsAmount;
    pDest->bInWater = bInWater;
    pDest->bIsMoving = bIsMoving;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x0073D5D0 XB1.2.1 ? PC1.2 F0x0090AE30 PC1.1 F0x008024D0 PC1.0 F0x00802360 XB1.0 ?.
SInt32 WaterShaderProperty::GetShaderPropertyType()
{
    return 12;
}
// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 F0x006FDFF0 XB1.2.1 ? PC1.2 F0x00986350 PC1.1 F0x00905740 PC1.0 F0x00905580 XB1.0 ?.
bool WaterShaderProperty::SetupGeometry(NiGeometry* apGeometry)
{
    return true;
}
