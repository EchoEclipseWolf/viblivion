// File src: FNV PDB (d:/_fallout3/platforms/common/code/bsshader/distantlodgroup.cpp).
#include "BSShader/BlurShader.h"
#include "BSShader/BlurShader_P20.h"
#include "BSShader/BoltShader.h"
#include "BSShader/ImageSpaceManager.h"
#include "BSShader/BSRenderedTexture.h"
#include "BSShader/BSShader.h"
#include "BSShader/BSShaderAccumulator.h"
#include "BSShader/BSShaderManager.h"
#include "BSShader/BSShaderProperty.h"
#include "BSShader/CopyShader.h"
#include "BSShader/DebugShader.h"
#include "BSShader/DistantLODShader.h"
#include "BSShader/GeometryDecalShader.h"
#include "BSShader/GethitShader.h"
#include "BSShader/HairShader.h"
#include "BSShader/HDRShader.h"
#include "BSShader/Lighting30Shader.h"
#include "BSShader/MapShader.h"
#include "BSShader/MenuBGShader.h"
#include "BSShader/ParallaxShader.h"
#include "BSShader/ParticleShader.h"
#include "BSShader/PrecipitationShader.h"
#include "BSShader/RefractionShader.h"
#include "BSShader/ShaderBuffer.h"
#include "BSShader/TallGrassGroup.h"
#include "BSShader/DistantLODGroup.h"
#include "BSShader/BSTextureManager.h"
#include "BSShader/BSBatchRenderer.h"
#include "BSShader/BSShaderManager.h"
#include "BSShader/ShaderBuffer.h"
#include "BSShader/ShadowLightShader.h"
#include "BSShader/ShadowSceneLight.h"
#include "BSShader/SkinShader.h"
#include "BSShader/SkyShader.h"
#include "BSShader/SpeedTreeBranchShader.h"
#include "BSShader/SpeedTreeFrondShader.h"
#include "BSShader/SpeedTreeLeafShader.h"
#include "BSShader/TallGrassShader.h"
#include "BSShader/TallGrassTriShape.h"
#include "BSShader/TallGrassTriStrips.h"
#include "BSShader/WaterShader.h"
#include "BSShader/WaterShaderDisplacement.h"
#include "BSShader/WaterShaderHeightMap.h"
#include "BSShared/BSArchive.h"
#include "BSShared/BSCullingProcess.h"
#include "BSShared/BSStream.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DDefines.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DPass.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DRendererPCH.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DRenderStateGroup.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DSCM_Pixel.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DSCM_Vertex.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DShader.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DShaderConstantMap.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DTextureStage.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DTextureStageGroup.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiDX9PixelFormat.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiDX9Renderer.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiDX9TextureData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAccumulator.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAdditionalGeometryData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAlphaProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAVObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiBackToFrontAccumulator.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiBillboardNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCamera.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiDepthStencilBuffer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiDynamicEffectState.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiFrustumPlanes.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiGeometry.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPixelData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPixelFormat.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPropertyState.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRenderer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRenderTargetGroup.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiScreenElements.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiScreenElementsData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSourceCubeMap.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSourceTexture.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTexture.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTexturingProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTList.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTPointerAllocator.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriBasedGeom.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriShapeData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriShapeDynamicData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriStrips.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriStripsData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriStripsDynamicData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTStringMap.h"
#include "Gamebryo2.0/CORELIBS/NiSystem/NiBinaryStream.h"
#include "Gamebryo2.0/CORELIBS/NiSystem/NiCriticalSection.h"
#include "Gamebryo2.0/CORELIBS/NiSystem/NiFile.h"
#include <math.h>
#include <new>
#include "Oblivion/Magic/MagicShaderHitEffect.h"
#include "SDK/BSMemory/MemoryHeap.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "TESShared/FileIO/BSFile.h"
#include "TESShared/IOManager.h"
#include "TESShared/TESObjectREFR.h"
#include "TESShared/TESObjectTREE.h"
#include <windows.h>




// FUNCTION PC1.2.1 0x00802E00 XB1.2.1 0x8275A668 PC1.2 0x00812350 PC1.1 0x0089A050 PC1.0 0x008B7F10 XB1.0 ?.
DistantLODGroup::DistantLODGroup(DistantLODShaderProperty::CachedGeometry* apCachedGeometry, UInt32 aiCellChunk, bool abLowDetail) : m_pShape(0), pInfo(0), spProperty(0)
{
    m_usCount = (UInt16)apCachedGeometry->iMaxInstanceCount;
    pInfo = apCachedGeometry;
    uiCellChunk = aiCellChunk;
    m_pVertices = (UInt8*)new D3DXVECTOR4[m_usCount];
    m_pWeights = new UInt32[m_usCount];
    float fZero = 0.0f;
    for (SInt32 i = 0; i < m_usCount; i++)
    {
        ((D3DXVECTOR4*)m_pVertices)[i].x = fZero;
        ((D3DXVECTOR4*)m_pVertices)[i].y = fZero;
        ((D3DXVECTOR4*)m_pVertices)[i].z = fZero;
        ((D3DXVECTOR4*)m_pVertices)[i].w = fZero;
        m_pWeights[i] = 0;
    }
    usUsed = m_usCount;
    for (SInt32 i = 0; i < usUsed; i++)
    {
        ((D3DXVECTOR4*)m_pVertices)[i].z = fZero;
        ((D3DXVECTOR4*)m_pVertices)[i].w = fZero;
        m_pWeights[i] = 0;
    }
    usUsed = 0;
    UpdateGroupBound();
    m_pShape = 0;
    NiAVObject* pShape;
    if (apCachedGeometry->bTristrip == 1)
    {
        NiTriStripsData* pStripsData = (NiTriStripsData*)(NiObject*)apCachedGeometry->spTriGeomData;
        pShape = new TallGrassTriStrips(pStripsData);
    }
    else
    {
        NiTriShapeData* pShapeData = (NiTriShapeData*)(NiObject*)apCachedGeometry->spTriGeomData;
        pShape = new TallGrassTriShape(pShapeData);
    }
    m_pShape = pShape;
    NiProperty* pProperty;
    if (BSShaderManager::eShaderLevel < 2)
        pProperty = (NiProperty*)(NiObject*)apCachedGeometry->spAlphaNoBlend;
    else
        pProperty = (NiProperty*)(NiObject*)apCachedGeometry->spAlphaBlend;
    if (pProperty)
        m_pShape->AttachProperty(pProperty);
    if ((NiProperty*)(NiObject*)apCachedGeometry->spStencil)
        m_pShape->AttachProperty((NiProperty*)(NiObject*)apCachedGeometry->spStencil);
    DistantLODShaderProperty* pLOD = new DistantLODShaderProperty();
    pLOD->spBaseTexture = apCachedGeometry->spBaseTexture;
    pLOD->pGroup = this;
    if (abLowDetail)
        pLOD->ulFlags |= 4;
    else
        pLOD->ulFlags &= ~4;
    pLOD->iLastRenderPassState = 0;
    if (apCachedGeometry->bBillboard)
        pLOD->ulFlags |= 0x2000;
    else
        pLOD->ulFlags &= ~0x2000;
    pLOD->iLastRenderPassState = 0;
    m_pShape->AttachProperty(pLOD);
    spProperty = pLOD;
    BSShaderManager::SDInfo* pEntry = BSShaderManager::GetSDInfo(3);
    ((NiGeometry*)(NiAVObject*)m_pShape)->SetShader((NiShader*)(NiD3DShader*)pEntry->spShader);
    ((NiShader*)(NiD3DShader*)pEntry->spShader)->SetupGeometry((NiGeometry*)(NiAVObject*)m_pShape);
    NiGeometryData* pData = ((NiGeometry*)(NiAVObject*)m_pShape)->GetModelData();
    if (!pData || !pData->GetAdditionalGeometryData())
    {
        UInt32 uiVertices = apCachedGeometry->iVertices * apCachedGeometry->iMaxInstanceCount;
        NiAdditionalGeometryData* pAdditional = new NiAdditionalGeometryData(uiVertices, 1);
        pAdditional->SetDataBlockCount(1);
        pAdditional->SetDataBlock(0, (UInt8*)apCachedGeometry->pInstanceIndex, uiVertices * 4, false);
        pAdditional->SetDataStream(0, 0, 0, 1, uiVertices, 4, 4);
        ((NiGeometry*)(NiAVObject*)m_pShape)->GetModelData()->SetAdditionalGeometryData(pAdditional);
    }
}

// FUNCTION PC1.2.1 0x00803210 XB1.2.1 0x8275A918 PC1.2 0x00812760 PC1.1 0x0089A460 PC1.0 0x008B8320 XB1.0 ?.
DistantLODGroup::~DistantLODGroup()
{
    spProperty = 0;
    pInfo = 0;
    if (m_pShape->GetParent())
        m_pShape->GetParent()->DetachChild(m_pShape);
    m_pShape = 0;
    Clear();
    if (m_pVertices)
    {
        delete m_pVertices;
        m_pVertices = 0;
    }
    delete m_pWeights;
    m_pWeights = 0;
}

// Name & args src: FNV PDB.
// FUNCTION PC1.2.1 0x00802A90 XB1.2.1 ? PC1.2 0x00811FE0 PC1.1 0x00899D50 PC1.0 0x008B7C10 XB1.0 ?.
void DistantLODGroup::SetDistantLODParam(const DistantLODShaderProperty::DistantLODParam* apDistantLODParam)
{
    if (apDistantLODParam)
        kInfo = *apDistantLODParam;
    BSShaderProperty* pFirst = spProperty;
    pFirst->ulFlags &= ~0x400;
    pFirst->iLastRenderPassState = 0;
    BSShaderProperty* pSecond = spProperty;
    pSecond->ulFlags &= ~0x800;
    pSecond->iLastRenderPassState = 0;
    BSShaderProperty* pThird = spProperty;
    pThird->ulFlags &= ~0x1000;
    pThird->iLastRenderPassState = 0;
}

// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x00802DB0 XB1.2.1 ? PC1.2 0x00812300 PC1.1 0x0089A010 PC1.0 0x008B7ED0 XB1.0 ?.
void DistantLODGroup::Clear()
{
    SInt32 i = 0;
    if (i < usUsed)
    {
        float fZero = 0.0f;
        UInt32 uiOffset = 0;
        do
        {
            *(float*)(m_pVertices + uiOffset + 8) = fZero;
            *(float*)(m_pVertices + uiOffset + 12) = fZero;
            m_pWeights[i] = 0;
            i++;
            uiOffset += 0x10;
        }
        while (i < usUsed);
    }
    usUsed = 0;
    UpdateGroupBound();
}

// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x00802AE0 XB1.2.1 0x8275A3F0 PC1.2 0x00812030 PC1.1 0x00899DC0 PC1.0 0x008B7C80 XB1.0 ?.
void DistantLODGroup::UpdateGroupBound()
{
    float fInit = 5000000000.0f;
    if (!usUsed)
        fInit = 0.0f;
    NiPoint3 kMin(fInit, fInit, fInit);
    fInit = -fInit;
    NiPoint3 kMax(fInit, fInit, fInit);
    for (SInt32 i = 0; usUsed > i; i++)
    {
        if (((D3DXVECTOR4*)m_pVertices)[i].z > -2147483648.0f)
        {
            if (!(kMin.x < ((D3DXVECTOR4*)m_pVertices)[i].x))
                kMin.x = ((D3DXVECTOR4*)m_pVertices)[i].x;
            if (!(kMax.x > ((D3DXVECTOR4*)m_pVertices)[i].x))
                kMax.x = ((D3DXVECTOR4*)m_pVertices)[i].x;
            if (!(kMin.y < ((D3DXVECTOR4*)m_pVertices)[i].y))
                kMin.y = ((D3DXVECTOR4*)m_pVertices)[i].y;
            if (!(kMax.y > ((D3DXVECTOR4*)m_pVertices)[i].y))
                kMax.y = ((D3DXVECTOR4*)m_pVertices)[i].y;
            if (!(kMin.z < ((D3DXVECTOR4*)m_pVertices)[i].z))
                kMin.z = ((D3DXVECTOR4*)m_pVertices)[i].z;
            if (!(kMax.z > ((D3DXVECTOR4*)m_pVertices)[i].z))
                kMax.z = ((D3DXVECTOR4*)m_pVertices)[i].z;
        }
    }
    if (!pInfo || !m_pShape)
        return;
    NiPoint3 kHalf = (kMax - kMin) * 0.5f;
    NiPoint3 center = kMin + kHalf;
    NiPoint3 kExtent = kMax - center;
    float fRadius = kExtent.Length() + pInfo->fBoundRadius;
    NiBound pbound;
    pbound.SetCenterAndRadius(center, fRadius);
    NiAVObject* pRawShape = m_pShape;
    TallGrassTriShape* pShape = pRawShape->IsKindOf(&TallGrassTriShape::ms_RTTI) ? (TallGrassTriShape*)pRawShape : 0;
    if (pShape)
    {
        pShape->SetInstanceBound(pbound);
        pShape->SetInstanceCount(usUsed);
    }
    else
    {
        TallGrassTriStrips* pStrips = (TallGrassTriStrips*)NiObject::DynamicCast(&TallGrassTriStrips::ms_RTTI, m_pShape);
        if (pStrips)
        {
            pStrips->SetLocalBound(pbound);
            pStrips->SetInstanceCount(usUsed);
        }
    }
}
