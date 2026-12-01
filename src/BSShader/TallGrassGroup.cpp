// File src: FNV PDB (d:/_fallout3/platforms/common/code/bsshader/tallgrassgroup.cpp).
#include "BSShader/BlurShader.h"
#include "BSShader/BlurShader_P20.h"
#include "BSShader/BoltShader.h"
#include "BSShader/BSShader.h"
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
#include "BSShader/TallGrassGroup.h"
#include "BSShader/DistantLODGroup.h"
#include "BSShader/BSTextureManager.h"
#include "BSShader/BSBatchRenderer.h"
#include "BSShader/BSShaderManager.h"
#include "BSShader/ShaderBuffer.h"
#include "BSShader/ShadowLightShader.h"
#include "BSShader/ShadowSceneLight.h"
#include "BSShader/ShadowSceneNode.h"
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
#include "RHI/D3DXMath.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DPass.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DRenderState.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DSCM_Pixel.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DSCM_Vertex.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DShader.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DShaderConstantMap.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DTextureStage.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiDirectionalLight.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiGeometry.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiLight.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPropertyState.h"
#include "Oblivion/BSFogProperty.h"
#include <stdio.h>
#include <string.h>
#include "Types.h"
#include "BSShader/TallGrassShaderProperty.h"

// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x00812980 XB1.2.1 0x8272E6B0 PC1.2 0x00821DB0 PC1.1 0x008BCD90 PC1.0 0x008BCB80 XB1.0 ?.
void TallGrassGroup::Clear()
{
    memset(plTerrainChunkSeed, 0, iMaxInstanceCount * 4);
    memset(pInstanceData, 0, iMaxInstanceCount * 16);
    for (SInt32 i = 0; i < iMaxInstanceCount; i++)
        ((float*)(pInstanceData + i * 16))[2] = -10.0f;
    g_iShaderVertexUsed -= iInstanceCount;
    iInstanceCount = 0;
    UpdateGroupBound();
}

// Name & args src: FNV PDB.
// FUNCTION PC1.2.1 0x00812660 XB1.2.1 ? PC1.2 0x00821A90 PC1.1 0x008BCAB0 PC1.0 0x008BC8A0 XB1.0 ?.
void TallGrassGroup::SetGrassParam(const TallGrassShaderProperty::GrassParam* apGrassParam)
{
    if (apGrassParam)
        memcpy(&kGrassParam, apGrassParam, sizeof(kGrassParam));
    {
        BSShaderProperty* pTarget = (BSShaderProperty*)(NiRefObject*)spGrassProperty;
        if (kGrassParam.bVertexLighting)
            pTarget->ulFlags |= 0x400;
        else
            pTarget->ulFlags &= ~0x400;
        pTarget->iLastRenderPassState = 0;
    }
    {
        BSShaderProperty* pTarget = (BSShaderProperty*)(NiRefObject*)spGrassProperty;
        if (kGrassParam.bUniformScaing)
            pTarget->ulFlags |= 0x800;
        else
            pTarget->ulFlags &= ~0x800;
        pTarget->iLastRenderPassState = 0;
    }
    {
        BSShaderProperty* pTarget = (BSShaderProperty*)(NiRefObject*)spGrassProperty;
        if (kGrassParam.bFitToSlope)
        {
            pTarget->iLastRenderPassState = 0;
            pTarget->ulFlags |= 0x1000;
        }
        else
        {
            pTarget->iLastRenderPassState = 0;
            pTarget->ulFlags &= ~0x1000;
        }
    }
}

// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x00812570 XB1.2.1 ? PC1.2 0x008219A0 PC1.1 0x008BC9C0 PC1.0 0x008BC7B0 XB1.0 ?.
UInt32 TallGrassGroup::Remove(UInt16 aiInstanceIndex)
{
    if (aiInstanceIndex < iInstanceCount)
    {
        if (aiInstanceIndex != iInstanceCount - 1)
        {
            ((D3DXVECTOR4*)pInstanceData)[aiInstanceIndex] = ((D3DXVECTOR4*)pInstanceData)[iInstanceCount - 1];
            ((UInt32*)plTerrainChunkSeed)[aiInstanceIndex] = ((UInt32*)plTerrainChunkSeed)[iInstanceCount - 1];
        }
        ((float*)((UInt32*)pInstanceData))[iInstanceCount * 4 - 4] = 0.0f;
        ((float*)((UInt32*)pInstanceData))[iInstanceCount * 4 - 3] = 0.0f;
        ((float*)((UInt32*)pInstanceData))[iInstanceCount * 4 - 2] = -10.0f;
        ((float*)((UInt32*)pInstanceData))[iInstanceCount * 4 - 1] = 0.0f;
        ((UInt32*)plTerrainChunkSeed)[iInstanceCount - 1] = 0;
        --iInstanceCount;
        --g_iShaderVertexUsed;
    }
    return iInstanceCount;
}

// Name & args src: FNV PDB.
// FUNCTION PC1.2.1 0x00812630 XB1.2.1 0x8272E388 PC1.2 0x00821A60 PC1.1 0x008BCA80 PC1.0 0x008BC870 XB1.0 ?.
UInt32 TallGrassGroup::RemoveTerrainChunk(SInt32 alTerrainChunkSeed)
{
    for (SInt32 i = (SInt32)iInstanceCount - 1; i >= 0; --i)
    {
        if (alTerrainChunkSeed == ((SInt32*)plTerrainChunkSeed)[i])
            Remove(i);
    }
    return iInstanceCount;
}

// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x008126D0 XB1.2.1 0x8272E4B0 PC1.2 0x00821B00 PC1.1 0x008BCB50 PC1.0 0x008BC940 XB1.0 ?.
void TallGrassGroup::UpdateGroupBound()
{
    float fInit = 5000000000.0f;
    if (!iInstanceCount)
        fInit = 0.0f;
    NiPoint3 kMin(fInit, fInit, fInit);
    fInit = -fInit;
    NiPoint3 kMax(fInit, fInit, fInit);
    for (SInt32 i = 0; iInstanceCount > i; i++)
    {
        if (!(kMin.x < ((D3DXVECTOR4*)pInstanceData)[i].x))
            kMin.x = ((D3DXVECTOR4*)pInstanceData)[i].x;
        if (!(kMax.x > ((D3DXVECTOR4*)pInstanceData)[i].x))
            kMax.x = ((D3DXVECTOR4*)pInstanceData)[i].x;
        if (!(kMin.y < ((D3DXVECTOR4*)pInstanceData)[i].y))
            kMin.y = ((D3DXVECTOR4*)pInstanceData)[i].y;
        if (!(kMax.y > ((D3DXVECTOR4*)pInstanceData)[i].y))
            kMax.y = ((D3DXVECTOR4*)pInstanceData)[i].y;
        if (!(kMin.z < ((D3DXVECTOR4*)pInstanceData)[i].z))
            kMin.z = ((D3DXVECTOR4*)pInstanceData)[i].z;
        if (!(kMax.z > ((D3DXVECTOR4*)pInstanceData)[i].z))
            kMax.z = ((D3DXVECTOR4*)pInstanceData)[i].z;
    }
    if (!spCachedGeometry || !spGrassGeometry)
        return;
    NiPoint3 kHalf = (kMax - kMin) * 0.5f;
    NiPoint3 center = kMin + kHalf;
    NiPoint3 kExtent = kMax - center;
    float fRadius = kExtent.Length() + spCachedGeometry->fBoundRadius;
    NiBound pbound;
    pbound.SetCenterAndRadius(center, fRadius);
    NiAVObject* pRawShape = spGrassGeometry;
    TallGrassTriShape* pShape = pRawShape->IsKindOf(&TallGrassTriShape::ms_RTTI) ? (TallGrassTriShape*)pRawShape : 0;
    if (pShape)
    {
        pShape->SetInstanceBound(pbound);
        pShape->SetInstanceCount(iInstanceCount);
    }
    else
    {
        TallGrassTriStrips* pStrips = (TallGrassTriStrips*)NiObject::DynamicCast(&TallGrassTriStrips::ms_RTTI, spGrassGeometry);
        if (pStrips)
        {
            pStrips->SetLocalBound(pbound);
            pStrips->SetInstanceCount(iInstanceCount);
        }
    }
}

// FUNCTION PC1.2.1 0x00812D60 XB1.2.1 0x8272E980 PC1.2 0x00822190 PC1.1 0x008BD190 PC1.0 0x008BCF80 XB1.0 ?.
TallGrassGroup::~TallGrassGroup()
{
#if OBLIVION_VERSION < OBLIVION_1_1_425
    // 1.0: the shader property and cached geometry are released first.
    spGrassProperty = 0;
    spCachedGeometry = 0;
#endif
    if (spGrassGeometry->GetParent())
        spGrassGeometry->GetParent()->DetachChild(spGrassGeometry);
    spGrassGeometry = 0;
#if OBLIVION_VERSION >= OBLIVION_1_1_425
    spGrassProperty = 0;
    spCachedGeometry = 0;
#endif
    Clear();
    if (pInstanceData)
    {
        delete pInstanceData;
        pInstanceData = 0;
    }
    delete (UInt32*)plTerrainChunkSeed;
    plTerrainChunkSeed = 0;
}

// Builds a pool of grass instances for a shape description.
// Args src: FNV PDB.
// FUNCTION PC1.2.1 0x008129F0 XB1.2.1 0x8272E768 PC1.2 0x00821E20 PC1.1 0x008BCE10 PC1.0 0x008BCC00 XB1.0 ?.
TallGrassGroup::TallGrassGroup(TallGrassShaderProperty::CachedGeometry* apCachedGeometry, SInt32 aiCellX, SInt32 aiCellY, bool abLowDetail) : spGrassGeometry(0), spCachedGeometry(0), spGrassProperty(0)
{
    bLowDetail = abLowDetail;
    iMaxInstanceCount = (UInt16)apCachedGeometry->iMaxInstanceCount;
    spCachedGeometry = apCachedGeometry;
    iCellCoord[0] = aiCellX;
    iCellCoord[1] = aiCellY;
    plTerrainChunkSeed = new UInt32[iMaxInstanceCount];
    pInstanceData = (UInt8*)new D3DXVECTOR4[iMaxInstanceCount];
    Clear();
    spGrassGeometry = 0;
    NiGeometryData* pData = (NiGeometryData*)(NiObject*)apCachedGeometry->spTriGeomData;
    if (apCachedGeometry->bTristrip == 1)
        spGrassGeometry = new TallGrassTriStrips((NiTriStripsData*)pData);
    else
        spGrassGeometry = new TallGrassTriShape((NiTriShapeData*)pData);
    NiProperty* pProperty;
    if (BSShaderManager::eShaderLevel >= 2 && BSShaderManager::bHDR)
        pProperty = (NiProperty*)(NiObject*)apCachedGeometry->spAlphaBlend;
    else
        pProperty = (NiProperty*)(NiObject*)apCachedGeometry->spAlphaNoBlend;
    if (pProperty)
        spGrassGeometry->AttachProperty(pProperty);
    if ((NiProperty*)(NiObject*)apCachedGeometry->spStencil)
        spGrassGeometry->AttachProperty((NiProperty*)(NiObject*)apCachedGeometry->spStencil);
    TallGrassShaderProperty* pGrass = new TallGrassShaderProperty();
    pGrass->spBaseTexture = apCachedGeometry->spBaseTexture;
    pGrass->pGroup = this;
    if (abLowDetail)
        pGrass->ulFlags |= 4;
    else
        pGrass->ulFlags &= ~4;
    pGrass->iLastRenderPassState = 0;
    if (apCachedGeometry->bBillboard)
        pGrass->ulFlags |= 0x2000;
    else
        pGrass->ulFlags &= ~0x2000;
    pGrass->iLastRenderPassState = 0;
    spGrassGeometry->AttachProperty(pGrass);
    spGrassProperty = pGrass;
    BSShaderManager::SDInfo* pEntry = BSShaderManager::GetSDInfo(2);
    ((NiGeometry*)(NiAVObject*)spGrassGeometry)->m_spShader = (NiShader*)pEntry->spShader.m_pObject;
    ((NiShader*)pEntry->spShader.m_pObject)->SetupGeometry((NiGeometry*)(NiAVObject*)spGrassGeometry);
    UInt32 uiVertices = apCachedGeometry->iVertices * apCachedGeometry->iMaxInstanceCount;
    NiAdditionalGeometryData* pAdditional = new NiAdditionalGeometryData(uiVertices, 1);
    pAdditional->SetDataBlockCount(1);
    pAdditional->SetDataBlock(0, (UInt8*)apCachedGeometry->pInstanceIndex, uiVertices * 4, false);
    pAdditional->SetDataStream(0, 0, 0, 1, uiVertices, 4, 4);
    ((NiGeometry*)(NiAVObject*)spGrassGeometry)->GetModelData()->SetAdditionalGeometryData(pAdditional);
}
