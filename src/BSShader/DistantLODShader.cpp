// File src: FNV PDB (d:/_fallout3/platforms/common/code/bsshader/distantlodshader.cpp).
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
#include "TESShared/GridDistant.h"
#include "BSShader/TallGrassShaderProperty.h"

// FUNCTION PC1.2.1 0x00811EB0 XB1.2.1 0x8272D4A8 PC1.2 0x008212E0 PC1.1 0x008B08D0 PC1.0 0x008AFD60 XB1.0 ?.

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00810F00 XB1.2.1 0x8272CAC0 PC1.2 0x00820330 PC1.1 0x008AF960 PC1.0 0x008AEDF0 XB1.0 ?.
SInt32 DistantLODShader::GetShaderType()
{
    return 0x12;
}

// GLOBAL PC1.2.1 0x00B4780C XB1.2.1 0x82A8BD60 PC1.2 0x00BA338C PC1.1 0x00B6D770 PC1.0 0x00B53AE8 XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(DistantLODShader, NiD3DDefaultShader);

// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x00811C10 XB1.2.1 0x8272D288 PC1.2 0x00821040 PC1.1 0x008B0660 PC1.0 0x008AFAF0 XB1.0 ?.
void DistantLODShader::ClearPassStages()
{
    ClearPass(aspPasses[0]);
}

// Name & args src: FNV PDB.
// FUNCTION PC1.2.1 0x00810F10 XB1.2.1 0x8272CAC8 PC1.2 0x00820340 PC1.1 0x008AF970 PC1.0 0x008AEE00 XB1.0 ?.
void DistantLODShader::SetCurrentPass(UInt32 aPass, UInt8 aFirstPass)
{
    uiValue84 = aPass;
    ucFlag88 = aFirstPass;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x00810F30 XB1.2.1 0x8272CAD8 PC1.2 0x00820360 PC1.1 0x008AF990 PC1.0 0x008AEE20 XB1.0 ?.
void DistantLODShader::RecreateRendererData()
{
    if (m_spShaderDecl)
    {
        NiPointer<NiD3DVertexShader>* ppVertexShader = apkVertexShaders;
        UInt32 iCount = 4;
        do
        {
            if (*ppVertexShader)
                (*ppVertexShader)->RecreateRendererData();
            ++ppVertexShader;
        }
        while (--iCount);
    }
    NiPointer<NiD3DPixelShader>* ppPixelShader = apkPixelShaders;
    UInt32 iCount = 2;
    do
    {
        if (*ppPixelShader)
            (*ppPixelShader)->RecreateRendererData();
        ++ppPixelShader;
    }
    while (--iCount);
    NiD3DShader::RecreateRendererData();
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x00811250 XB1.2.1 0x8272D4F8 PC1.2 0x00820680 PC1.1 0x008AFCE0 PC1.0 0x008AF170 XB1.0 ?.
UInt32 DistantLODShader::PreProcessPipeline(NiGeometry* pkGeometry, const NiSkinInstance* pkSkin, NiGeometryData::RendererData* pkRendererData, const NiPropertyState* pkState, const NiDynamicEffectState* pkEffects, const NiTransform& kWorld, const NiBound& kWorldBound)
{
    NiPropertyState* pState = (NiPropertyState*)pkState;
    m_pkD3DRenderState->ApplyAlpha((const NiAlphaProperty*)pState->GetAt(0));
    m_pkD3DRenderState->ApplyStencil((const NiStencilProperty*)pState->GetAt(5));
    m_pkD3DRenderState->ApplyZBuffer((const NiZBufferProperty*)pState->GetAt(9));
    m_pkD3DRenderState->ApplyWireframe((const NiWireframeProperty*)pState->GetAt(8));
    return 0;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x00810F90 XB1.2.1 0x8272CB70 PC1.2 0x008203C0 PC1.1 0x008AF9E0 PC1.0 0x008AEE70 XB1.0 ?.
bool DistantLODShader::SetupGeometry(NiGeometry* apGeometry)
{
    if (m_spVertexConstantMap == 0)
    {
        m_spVertexConstantMap = new NiD3DSCM_Vertex((NiD3DRenderer*)m_pkD3DRenderer);
        m_spVertexConstantMap->AddEntry("WorldViewProjTranspose", 0x20000009, 0, 0, 4, 0, 0, 0, 0, false);
        m_spVertexConstantMap->AddEntry("Diffuse Light direction", 0x10000007, 0, 4, 1, "", 0x10, 4, afDiffuseLightDirection, false);
        m_spVertexConstantMap->AddEntry("Diffuse Light color", 0x10000007, 0, 5, 1, "", 0x10, 4, afDiffuseLightColor, false);
        m_spVertexConstantMap->AddEntry("ambient color", 0x10000007, 0, 0xD, 1, "", 0x10, 4, afAmbientColor, false);
        m_spVertexConstantMap->AddEntry("eye vector", 0x10000007, 0, 0xE, 1, "", 0x10, 4, afEyeVector, false);
        m_spVertexConstantMap->AddEntry("eye right vector", 0x10000007, 0, 9, 1, "", 0x10, 4, afEyeRightVector, false);
        m_spVertexConstantMap->AddEntry("alpha param param", 0x10000007, 0, 0xC, 1, "", 0x10, 4, &GridDistantArray::fFadeStart, false);
        m_spVertexConstantMap->AddEntry("fogparam", 0x10000007, 0, 0xB, 1, "", 0x10, 4, &BSShaderLightingProperty::pShaderLightConstants[26], false);
        m_spVertexConstantMap->AddEntry("fogcolor", 0x10000007, 0, 0xA, 1, "", 0x10, 4, &BSShaderLightingProperty::pShaderLightConstants[27], false);
        m_spVertexConstantMap->AddEntry("instance data", 0x10000009, 0, 0x14, usInstanceCount, "", usInstanceCount << 4, 4, pvInstanceData, false);
        pkInstanceDataEntry = m_spVertexConstantMap->GetEntry("instance data");
    }
    if (m_spPixelConstantMap == 0)
    {
        m_spPixelConstantMap = new NiD3DSCM_Pixel((NiD3DRenderer*)m_pkD3DRenderer);
        m_spPixelConstantMap->AddEntry("alpha test ref", 0x10000007, 0, 3, 1, "", 0x10, 4, afAlphaTestRef, false);
    }
    return NiD3DShader::SetupGeometry(apGeometry);
}

// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x00812470 XB1.2.1 0x8272E1A8 PC1.2 0x008218A0 PC1.1 0x008B0F10 PC1.0 0x008B03A0 XB1.0 ?.
bool DistantLODShader::LoadStagesAndPasses()
{
    aspPasses[0] = NiD3DPass::CreateNewPass();
    PresetStages();
    return 1;
}

// Name src: inferred.
// FUNCTION PC1.2.1 0x008115C0 XB1.2.1 0x8272D918 PC1.2 0x008209F0 PC1.1 0x008B0010 PC1.0 0x008AF4A0 XB1.0 ?.
void DistantLODShader::UpdateInstanceData(void* apProperty)
{
    DistantLODGroup* pGroup = ((DistantLODShaderProperty*)apProperty)->pGroup;
    SInt32 iCount = pGroup->m_usCount;
    memcpy(pvInstanceData, pGroup->m_pVertices, iCount << 4);
    UInt16 usActive = pGroup->usUsed;
    NiTriBasedGeomData* pModel = (NiTriBasedGeomData*)((NiGeometry*)(NiAVObject*)pGroup->m_pShape)->GetModelData();
    UInt16 usArg;
    if (usActive == iCount)
        usArg = pModel->GetTriangleCount();
    else
        usArg = pGroup->pInfo->usInstanceTriCount * usActive;
    pModel->SetActiveTriangleCount(usArg);
    if (pkInstanceDataEntry)
        pkInstanceDataEntry->m_uiRegisterCount = pGroup->usUsed;
}

// Args src: FNV PDB.
// FUNCTION PC1.2.1 0x00811C20 XB1.2.1 0x8272D2A0 PC1.2 0x00821050 PC1.1 0x008B0670 PC1.0 0x008AFB00 XB1.0 ?.
DistantLODShader::DistantLODShader(NiD3DShaderDeclaration* apShaderDecl)
{
    for (int i = 0; i < 4; ++i)
        afAmbientColor[i] = 0.0f;
    for (int i = 0; i < 4; ++i)
        afDiffuseLightDirection[i] = 0.0f;
    for (int i = 0; i < 4; ++i)
        afDiffuseLightColor[i] = 0.0f;
    for (int i = 0; i < 4; ++i)
        afAlphaTestRef[i] = 0.0f;
    for (int i = 0; i < 4; ++i)
        afEyeVector[i] = 0.0f;
    for (int i = 0; i < 4; ++i)
        afEyeRightVector[i] = 0.0f;
    for (int i = 0; i < 4; ++i)
        apkVertexShaders[i] = 0;
    for (int i = 0; i < 2; ++i)
        apkPixelShaders[i] = 0;
    m_spShaderDecl = apShaderDecl;
    fPad80 = 0.0f;
    *(NiColorA*)afAmbientColor = NiColorA::BLACK;
    if (BSShaderManager::eShaderLevel >= 2)
        usInstanceCount = 0xE4;
    else
        usInstanceCount = 0x50;
#if OBLIVION_VERSION < OBLIVION_1_2_0214 || defined(XENON)
    pvInstanceData = NiAlloc(D3DXVECTOR4, usInstanceCount);
#else
    pvInstanceData = new D3DXVECTOR4[usInstanceCount];
#endif
    pkInstanceDataEntry = 0;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x008112A0 XB1.2.1 0x8272D560 PC1.2 0x008206D0 PC1.1 0x008AFD20 PC1.0 0x008AF1B0 XB1.0 ?.
UInt32 DistantLODShader::SetupTransformations(NiGeometry* geometry, const NiSkinInstance* skin, const NiSkinPartition::Partition* partition, NiGeometryData::RendererData* rendererData, const NiPropertyState* state, const NiDynamicEffectState* effects, const NiTransform& world, const NiBound& worldBound)
{
    m_pkD3DRenderer->SetModelTransform(world, false);
    const float* pfWorld = (const float*)&world;
    D3DXMATRIX kMatrix;
    D3DXMATRIX kInverse;
    kMatrix._11 = pfWorld[12] * pfWorld[0];
    kMatrix._12 = pfWorld[3] * pfWorld[12];
    kMatrix._13 = pfWorld[6] * pfWorld[12];
    kMatrix._21 = pfWorld[1] * pfWorld[12];
    kMatrix._22 = pfWorld[4] * pfWorld[12];
    kMatrix._23 = pfWorld[7] * pfWorld[12];
    kMatrix._31 = pfWorld[2] * pfWorld[12];
    kMatrix._32 = pfWorld[5] * pfWorld[12];
    kMatrix._33 = pfWorld[8] * pfWorld[12];
    kMatrix._41 = pfWorld[9];
    kMatrix._42 = pfWorld[10];
    kMatrix._43 = pfWorld[11];
    kMatrix._14 = 0.0f;
    kMatrix._24 = 0.0f;
    kMatrix._34 = 0.0f;
    kMatrix._44 = 1.0f;
    D3DXMatrixInverse(&kInverse, 0, &kMatrix);
    BSShaderProperty* pProperty = (BSShaderProperty*)state->GetShade();
    SInt32 uiMatch = !pProperty ? 0 : pProperty->GetShaderPropertyType() == 2;
    BSShaderProperty* pShaderProperty = uiMatch ? pProperty : 0;
    if (pShaderProperty)
    {
        UInt8 ucSceneIndex = pShaderProperty->ulFlags >> 28;
        ShadowSceneNode* pScene = BSShaderManager::GetShadowSceneNode(ucSceneIndex);
        NiLight* pLight = pScene->pSunLight->GetLight();
        if (pLight)
        {
            NiPoint3 kDir = ((NiDirectionalLight*)pLight)->GetWorldDirection();
            kDir.Unitize();
            NiColor kAmb = pLight->GetAmbientColor();
            *(NiColorA*)afAmbientColor = NiColorA(kAmb.r, kAmb.g, kAmb.b, 1.0f);
            NiColor kDiff = pLight->GetDiffuseColor();
            *(NiColorA*)afDiffuseLightColor = NiColorA(kDiff.r, kDiff.g, kDiff.b, 1.0f);
            *(NiColorA*)afDiffuseLightDirection = NiColorA(-kDir.x, -kDir.y, -kDir.z, 1.0f);
        }
        *(NiColorA*)afEyeVector = BSShaderLightingProperty::pShaderLightConstants[29];
        *(NiColorA*)afEyeRightVector = BSShaderLightingProperty::pShaderLightConstants[28];
    }
    return NiD3DShader::SetupTransformations(geometry, skin, partition, rendererData, state, effects, world, worldBound);
}

// GLOBAL PC1.2.1 0x00B2E148 XB1.2.1 ? PC1.2 0x00B29060 PC1.1 0x00AE7BD4 PC1.0 0x00AD25C4 XB1.0 ?. Name src: inferred
float g_fDistantLODAlphaRef = 0.45f;
// A constant in .rdata (1.2 too).
// GLOBAL PC1.2.1 0x00A8C690 XB1.2.1 0x820BD96C PC1.2 0x00A87640 PC1.1 - PC1.0 - XB1.0 ?. Name src: inferred
extern const float g_fDistantLODNoFog = 1e+06f;

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x00811ED0 XB1.2.1 0x8272DD38 PC1.2 0x00821300 PC1.1 0x008B0930 PC1.0 0x008AFDC0 XB1.0 ?.
UInt32 DistantLODShader::UpdatePipeline(NiGeometry* apGeometry, const NiSkinInstance* apSkin, NiGeometryData::RendererData* apRendererData, const NiPropertyState* apState, const NiDynamicEffectState* apEffects, const NiTransform& arWorld, const NiBound& arWorldBound)
{
    ResetPasses();
    BSShaderProperty* pProperty = (BSShaderProperty*)apState->GetShade();
    UInt32 uiMatch = !pProperty ? 0 : pProperty->GetShaderPropertyType() == 2;
    if (!uiMatch)
        return 0;
    if (BSShaderManager::bLiteBrite)
        SetLightColorSlot(0, NiColorA(1.0f, 1.0f, 1.0f, 1.0f));
    float fZero = 0.0f;
    if (apState->GetAlpha())
    {
        *(NiColorA*)afAlphaTestRef = NiColorA(g_fDistantLODAlphaRef, fZero, fZero, fZero);
    }
    else
    {
        *(NiColorA*)afAlphaTestRef = NiColorA::BLACK;
    }
    BSFogProperty* pFog = (BSFogProperty*)apState->GetFog();
    if (pFog)
    {
        float fNear = pFog->Start;
        float fFar = pFog->End;
        NiColor kColor = pFog->GetFogColor();
        float fDiff = fFar - fNear;
        BSShaderLightingProperty::pShaderLightConstants[26] = NiColorA(fFar, fDiff, fZero, fZero);
        BSShaderLightingProperty::pShaderLightConstants[27] = NiColorA(kColor.r, kColor.g, kColor.b, fZero);
    }
    else
    {
        BSShaderLightingProperty::pShaderLightConstants[26] = NiColorA(g_fDistantLODNoFog, fZero, fZero, fZero);
        BSShaderLightingProperty::pShaderLightConstants[27] = NiColorA::BLACK;
    }
    NiTexture* pTarget = ((DistantLODShaderProperty*)pProperty)->spBaseTexture;
    UpdateInstanceData(pProperty);
    UInt32 uiVertexIndex = 0;
    UInt32 uiPixelIndex = 0;
    if (BSShaderManager::eShaderLevel >= 2)
    {
        uiVertexIndex = 2;
        uiPixelIndex = 1;
    }
    NiPointer<NiD3DTextureStage> spStage;
    spStage = aspPasses[0]->GetStage(0);
    spStage->SetTexture(pTarget);
    NiD3DPass* pPass = aspPasses[0];
    NiD3DVertexShader* pVertexShader;
    if (pProperty->GetFlag(0x2000))
        pVertexShader = apkVertexShaders[(UInt16)uiVertexIndex + 1];
    else
        pVertexShader = apkVertexShaders[(UInt16)uiVertexIndex];
    pPass->SetVertexShader(pVertexShader);
    aspPasses[0]->SetPixelShader((NiD3DPixelShader*)apkPixelShaders[(UInt16)uiPixelIndex]);
    if ((UInt16)BSShaderManager::usRenderMode == 4)
    {
        aspPasses[0]->SetRenderState(D3DRS_STENCILENABLE, 1, false);
        aspPasses[0]->SetRenderState(D3DRS_STENCILFUNC, D3DCMP_ALWAYS, false);
        aspPasses[0]->SetRenderState(D3DRS_STENCILPASS, D3DSTENCILOP_INCR, false);
        aspPasses[0]->SetRenderState(D3DRS_STENCILFAIL, D3DSTENCILOP_KEEP, false);
        aspPasses[0]->SetRenderState(D3DRS_STENCILZFAIL, D3DSTENCILOP_KEEP, false);
    }
    else
    aspPasses[0]->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    m_kPasses.SetAt(m_uiPassCount, aspPasses[0]);
    ++m_uiPassCount;
    return 0;
}

// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x00811640 XB1.2.1 0x8272CFA0 PC1.2 0x00820A70 PC1.1 0x008B0090 PC1.0 0x008AF520 XB1.0 ?.
void DistantLODShader::LoadShaders()
{
    BSShader::tshader pvs1Shader[4];
    BSShader::tshader pps1Shader
[2];
    char ptempFName[0x104];
    char pcacheFName[0x104];
    pvs1Shader[0].pFilename = "tallgrass\\1x\\v\\DistantLOD.v.hlsl";
    pvs1Shader[0].pMacros[0].Name = 0;
    memset(&pvs1Shader[0].pMacros[0].Definition, 0, BSSHADER_MACRO_TAIL(0, Definition));
    pvs1Shader[1].pFilename = "tallgrass\\1x\\v\\DistantLOD.v.hlsl";
    pvs1Shader[1].pMacros[0].Name = "BILLBOARD";
    pvs1Shader[1].pMacros[0].Definition = 0;
    pvs1Shader[1].pMacros[1].Name = 0;
    memset(&pvs1Shader[1].pMacros[1].Definition, 0, BSSHADER_MACRO_TAIL(1, Definition));
    pvs1Shader[2].pFilename = "tallgrass\\1x\\v\\DistantLOD.v.hlsl";
    pvs1Shader[2].pMacros[0].Name = "VS_2_0";
    pvs1Shader[2].pMacros[0].Definition = 0;
    pvs1Shader[2].pMacros[1].Name = 0;
    memset(&pvs1Shader[2].pMacros[1].Definition, 0, BSSHADER_MACRO_TAIL(1, Definition));
    pvs1Shader[3].pFilename = "tallgrass\\1x\\v\\DistantLOD.v.hlsl";
    pvs1Shader[3].pMacros[0].Name = "VS_2_0";
    pvs1Shader[3].pMacros[0].Definition = 0;
    pvs1Shader[3].pMacros[1].Name = "BILLBOARD";
    pvs1Shader[3].pMacros[1].Definition = 0;
    pvs1Shader[3].pMacros[2].Name = 0;
    memset(&pvs1Shader[3].pMacros[2].Definition, 0, BSSHADER_MACRO_TAIL(2, Definition));
    pps1Shader
[0].pFilename = "tallgrass\\1x\\p\\highDetail.p.hlsl";
    pps1Shader
[0].pMacros[0].Name = 0;
    pps1Shader
[0].pMacros[0].Definition = 0;
    pps1Shader
[0].pMacros[1].Name = 0;
    memset(&pps1Shader
[0].pMacros[1].Definition, 0, 0x3C);
    pps1Shader
[1].pFilename = "tallgrass\\1x\\p\\highDetail.p.hlsl";
    pps1Shader
[1].pMacros[0].Name = "PS_2_0";
    pps1Shader
[1].pMacros[0].Definition = 0;
    pps1Shader
[1].pMacros[1].Name = 0;
    pps1Shader
[1].pMacros[1].Definition = 0;
    memset(&pps1Shader
[1].pMacros[2].Name, 0, 0x38);
    if (BSShaderManager::eShaderLevel == 1)
    {
        for (SInt32 i = 0; i < 2; ++i)
        {
            BSShader::MakePath(pvs1Shader[i].pFilename, ptempFName);
            sprintf(pcacheFName, "DISTLOD1%03i.vso", i);
            apkVertexShaders[i] = BSShader::CompileVertexShaderHLSL(ptempFName, pvs1Shader[i].pMacros, "vs_1_1", pcacheFName, 0, 0);
        }
        BSShader::MakePath(pps1Shader
[0].pFilename, ptempFName);
        sprintf(pcacheFName, "DISTLOD1%03i.pso", 0);
        apkPixelShaders[0] = BSShader::CompilePixelShaderHLSL(ptempFName, pps1Shader
[0].pMacros, "ps_1_3", pcacheFName, 0, 0);
    }
    else
    {
        for (SInt32 i = 2; i < 4; ++i)
        {
            BSShader::MakePath(pvs1Shader[i].pFilename, ptempFName);
            sprintf(pcacheFName, "DISTLOD2%03i.vso", i);
            apkVertexShaders[i] = BSShader::CompileVertexShaderHLSL(ptempFName, pvs1Shader[i].pMacros, "vs_2_0", pcacheFName, 0, 0);
        }
        BSShader::MakePath(pps1Shader
[1].pFilename, ptempFName);
        sprintf(pcacheFName, "DISTLOD2%03i.pso", 1);
        apkPixelShaders[1] = BSShader::CompilePixelShaderHLSL(ptempFName, pps1Shader
[1].pMacros, "ps_2_0", pcacheFName, 0, 0);
    }
}

// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x00811A30 XB1.2.1 0x8272DB48 PC1.2 0x00820E60 PC1.1 0x008B0480 PC1.0 0x008AF910 XB1.0 ?.
void DistantLODShader::PresetStages()
{
    NiPointer<NiD3DTextureStage> spStage = NiD3DTextureStage::CreateNewStage();
    BSShader::SetupDefaultStage(spStage, 0, D3DTADDRESS_CLAMP, D3DTEXF_LINEAR);
    aspPasses[0]->SetStage(aspPasses[0]->m_uiCurrentStage, spStage);
    aspPasses[0]->m_spVertexShader = (NiD3DVertexShader*)apkVertexShaders[0];
    aspPasses[0]->m_spPixelShader = (NiD3DPixelShader*)apkPixelShaders[0];
    if (BSShaderManager::eShaderLevel >= 2)
        aspPasses[0]->SetRenderState(D3DRS_ALPHAREF, 10, false);
    aspPasses[0]->SetRenderState(D3DRS_COLORWRITEENABLE, 7, false);
    aspPasses[0]->SetRenderState(D3DRS_ALPHABLENDENABLE, 0, false);
    aspPasses[0]->SetRenderState(D3DRS_ZENABLE, 1, false);
    aspPasses[0]->SetRenderState(D3DRS_ZFUNC, BS_ZFUNC_LESSEQUAL, false);
    aspPasses[0]->SetRenderState(D3DRS_ZWRITEENABLE, 1, false);
#ifdef XENON
    aspPasses[0]->SetRenderState(D3DRS_HIGHPRECISIONBLENDENABLE, 0, false);
#endif
}

// FUNCTION PC1.2.1 0x00810DB0 XB1.2.1 0x8272C8A0 PC1.2 0x008201E0 PC1.1 0x008AF810 PC1.0 0x008AECA0 XB1.0 ?.
DistantLODShader::~DistantLODShader()
{
    for (UInt32 i = 0; i < 4; ++i)
        apkVertexShaders[i] = 0;
    for (UInt32 i = 0; i < 2; ++i)
        apkPixelShaders[i] = 0;
    pkInstanceDataEntry = 0;
    delete pvInstanceData;
}

// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x008122A0 XB1.2.1 0x8272D9A0 PC1.2 0x008216D0 PC1.1 0x008B0D60 PC1.0 0x008B01F0 XB1.0 ?.
BSShaderManager::SDInfo* DistantLODShader::CreateShader()
{
    DistantLODShader* pshader;
    BSShaderManager::SDInfo* pPair = new BSShaderManager::SDInfo;
    pPair->spShaderDecl = NiDX9ShaderDeclaration::Create(BSShaderManager::pRenderer, 4, 1);
    pPair->spShaderDecl->SetEntry(0, 0, 0, 2, 0);
    pPair->spShaderDecl->SetEntry(1, 5, 4, 3, 0);
    pPair->spShaderDecl->SetEntry(2, 7, 5, 1, 0);
    pPair->spShaderDecl->SetEntry(0, 3, 6, 0x80000000, 0, 5, 1, 0);
    NiObject* pDecl = (NiObject*)(NiDX9ShaderDeclaration*)pPair->spShaderDecl;
    if (pDecl)
    {
        bool bKind = pDecl->IsKindOf(&NiObject::ms_RTTI);
        pDecl = bKind ? pDecl : 0;
    }
    pshader = new DistantLODShader((NiD3DShaderDeclaration*)pDecl);
    pshader->Initialize();
    pshader->LoadShaders();
    pshader->LoadStagesAndPasses();
    pPair->spShader = pshader;
    ((DistantLODShader*)(NiD3DShader*)pPair->spShader)->SetShaderDecl((NiD3DShaderDeclaration*)(NiDX9ShaderDeclaration*)pPair->spShaderDecl);
    return pPair;
}

// Name & args src: FNV PDB.
// FUNCTION PC1.2.1 0x00812510 XB1.2.1 ? PC1.2 F0x00811EB0 PC1.1 0x008BC960 PC1.0 0x008BC750 XB1.0 ?.
bool TallGrassGroup::Add(const UInt32* apInstanceData, UInt32 alTerrainChunkSeed)
{
    if (iInstanceCount == iMaxInstanceCount || !apInstanceData)
        return false;
    memcpy(((UInt32*)pInstanceData) + iInstanceCount * 4, apInstanceData, 16);
    ((UInt32*)plTerrainChunkSeed)[iInstanceCount] = alTerrainChunkSeed;
    iInstanceCount += 1;
    return true;
}

// Name src: FNV PDB.
// FUNCTION PC1.2.1 F0x0080DD90 XB1.2.1 ? PC1.2 F0x007FF350 PC1.1 F0x008943F0 PC1.0 F0x0088BAB0 XB1.0 ?.
void DistantLODShader::ReloadShaders()
{
    LoadShaders();
}
