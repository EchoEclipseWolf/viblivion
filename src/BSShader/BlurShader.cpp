// File src: inferred.
#include "BSShader/BlurShader.h"
#include "BSShader/BSRenderedTexture.h"
#include "BSShader/BSShaderManager.h"
#include "BSShader/TallGrassGroup.h"
#include "BSShader/DistantLODGroup.h"
#include "BSShader/BSTextureManager.h"
#include "BSShader/BSBatchRenderer.h"
#include "BSShader/BSShaderManager.h"
#include "BSShader/ShaderBuffer.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DPass.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DRenderStateGroup.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DSCM_Pixel.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DSCM_Vertex.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DShader.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DShaderConstantMap.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DTextureStage.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiGeometry.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint3.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRenderer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRenderTargetGroup.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiScreenElements.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTexture.h"
#include <malloc.h>
#include <math.h>
#include "TESShared/MessageHandler.h"
#include "SDK/BSMemory/MemoryHeap.h"
#include <string.h>
#include "TESShared/RegionSystem/TESRegion.h"
#include "TESShared/RegionSystem/TESRegionData.h"
#include "TESShared/RegionSystem/TESRegionDataGrass.h"
#include "TESShared/RegionSystem/TESRegionDataLandscape.h"
#include "TESShared/RegionSystem/TESRegionDataManager.h"
#include "TESShared/RegionSystem/TESRegionDataMap.h"
#include "TESShared/RegionSystem/TESRegionDataSound.h"
#include "TESShared/RegionSystem/TESRegionDataWeather.h"
#include "TESShared/RegionSystem/TESRegionGrassObject.h"
#include "TESShared/RegionSystem/TESRegionGrassObjectList.h"
#include "TESShared/RegionSystem/TESRegionList.h"
#include "TESShared/TESDataHandler.h"
#include "TESShared/TESFile.h"
#include "TESShared/TESGrass.h"
#include "TESShared/TESLand.h"
#include "TESShared/TESObjectCELL.h"
#include "Types.h"
#include "BSShader/BSShader.h"

// GLOBAL PC1.2.1 0x00B2C1E4 XB1.2.1 ? PC1.2 0x00B27054 PC1.1 0x00AE7660 PC1.0 0x00AD2050 XB1.0 ?. Name src: OR PDB
BlurShader::eBlendType BlurShader::iBlendType = BlurShader::BLEND_BASE_BLUR;

// FUNCTION PC1.2.1 0x007B0BD0 XB1.2.1 0x826CFC58 PC1.2 0x007BF750 PC1.1 0x0085F990 PC1.0 0x0085F7D0 XB1.0 ?.
BlurShader::BlurShader()
{
    m_iBlendType = 0;
    uiMode = 0;
    pkTextureE0 = 0;
    for (SInt32 i = 0; i < 3; ++i)
    {
        apkVertexShaders[i] = 0;
        apkPixelShaders[i] = 0;
    }
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x007B0D20 XB1.2.1 0x826D07F0 PC1.2 0x007BF8A0 PC1.1 0x0085FAD0 PC1.0 0x0085F910 XB1.0 ?.
UInt32 BlurShader::UpdatePipeline(NiGeometry* apGeometry, const NiSkinInstance* apSkin, NiGeometryData::RendererData* apRendererData, const NiPropertyState* apState, const NiDynamicEffectState* apEffects, const NiTransform& arWorld, const NiBound& arWorldBound)
{
    ResetPasses();
    NiPointer<NiD3DTextureStage> spStage;
    switch (uiMode)
    {
    case 0:
        spStage = (NiD3DTextureStage*)spPass[0]->m_kStages.GetAt(0);
        spStage->SetTexture(spRenderedTexture7C->GetTexture());
        spStage->SetFilterMode(NiTexturingProperty::FILTER_BILERP);
        break;
    case 1:
        for (int iIndex = 0; iIndex < 4; ++iIndex)
        {
            spStage = (NiD3DTextureStage*)spPass[0]->m_kStages.GetAt(iIndex);
            NiRenderedTexture* pTexture = spRenderedTexture7C ? spRenderedTexture7C->m_spRenderedTexture : NiPointer<NiRenderedTexture>();
            spStage->m_pkTexture = pTexture;
            spStage->SetFilterMode(NiTexturingProperty::FILTER_NEAREST);
        }
        break;
    case 2:
        spStage = (NiD3DTextureStage*)spPass[0]->m_kStages.GetAt(0);
        spStage->SetTexture(spRenderedTexture7C->GetTexture());
        spStage->SetFilterMode(NiTexturingProperty::FILTER_BILERP);
        if (pkTextureE0)
        {
            spStage = (NiD3DTextureStage*)spPass[0]->m_kStages.GetAt(1);
            spStage->SetTexture(pkTextureE0);
            spStage->SetFilterMode(NiTexturingProperty::FILTER_NEAREST);
        }
        break;
    }
    spPass[0]->m_spVertexShader = (NiD3DVertexShader*)apkVertexShaders[uiMode];
    spPass[0]->m_spPixelShader = (NiD3DPixelShader*)apkPixelShaders[uiMode];
    if (m_iBlendType != 5 && m_iBlendType != 2 && m_iBlendType != 4)
        spPass[0]->SetRenderState(D3DRS_ALPHABLENDENABLE, 0, false);
    else
    {
        spPass[0]->SetRenderState(D3DRS_ALPHABLENDENABLE, 1, false);
        spPass[0]->SetRenderState(D3DRS_SRCBLEND, D3DBLEND_ONE, false);
        spPass[0]->SetRenderState(D3DRS_DESTBLEND, D3DBLEND_ONE, false);
    }
    m_kPasses.SetAt(m_uiPassCount, spPass[0]);
    ++m_uiPassCount;
    return 0;
}

// FUNCTION PC1.2.1 0x007B0D00 XB1.2.1 0x826CFD78 PC1.2 0x007BF880 PC1.1 0x0085FAB0 PC1.0 0x0085F8F0 XB1.0 ?.

// Name src: inferred.
// FUNCTION PC1.2.1 0x007B1070 XB1.2.1 0x826CFEF8 PC1.2 0x007BFBF0 PC1.1 0x0085FE20 PC1.0 0x0085FC60 XB1.0 ?.
BSShaderManager::SDInfo* BlurShader::CreateShader()
{
    BlurShader* pShader;
    BSShaderManager::SDInfo* pPair = new BSShaderManager::SDInfo;
    pPair->spShaderDecl = NiDX9ShaderDeclaration::Create(BSShaderManager::pRenderer, 2, 1);
    pPair->spShaderDecl->SetEntry(0, 0, 0, 2, 0);
    pPair->spShaderDecl->SetEntry(1, 7, 5, 1, 0);
    NiObject* pDecl = (NiDX9ShaderDeclaration*)pPair->spShaderDecl;
    if (pDecl)
        pDecl->IsKindOf(&NiObject::ms_RTTI);
    pShader = new BlurShader;
    pShader->Initialize();
    pShader->LoadShaders();
    pShader->LoadStagesAndPasses();
    pPair->spShader = pShader;
    ((BSShader*)(NiD3DShader*)pPair->spShader)->SetShaderDecl((NiD3DShaderDeclaration*)(NiDX9ShaderDeclaration*)pPair->spShaderDecl);
    return pPair;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x007E9C00 XB1.2.1 0x82728060 PC1.2 0x007BEA00 PC1.1 F0x0088FCB0 PC1.0 0x0085EA70 XB1.0 ?.
bool BlurShader::IsActive() const
{
    return BSShaderManager::bBlurShader;
}

// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x007E9AE0 XB1.2.1 0x826CF570 PC1.2 0x007F8D00 PC1.1 0x0088FBA0 PC1.0 0x0088F920 XB1.0 ?.
void BlurShader::ReloadShaders()
{
    LoadShaders();
}

// GLOBAL PC1.2.1 0x00B2C1F0 XB1.2.1 ? PC1.2 0x00B27060 PC1.1 0x00AE7670 PC1.0 0x00AD2060 XB1.0 ?. Name src: inferred
float g_aafBlurTableB0[5][4] = {
    { 0.0f, 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.333f, 0.666f, 1.0f },
    { -0.0f, -0.333f, -0.666f, -1.0f },
    { 0.0f, 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f, 0.0f },
};
// GLOBAL PC1.2.1 0x00B2C250 XB1.2.1 ? PC1.2 0x00B270C0 PC1.1 0x00AE76D0 PC1.0 0x00AD20C0 XB1.0 ?. Name src: inferred
float g_aafBlurTableC0[5][4] = {
    { 0.0f, 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.333f, 0.666f, 1.0f },
    { -0.0f, -0.333f, -0.666f, -1.0f },
};

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x007B0070 XB1.2.1 0x826CFDC8 PC1.2 0x007BEBF0 PC1.1 0x0085EE60 PC1.0 0x0085ECA0 XB1.0 ?.
UInt32 BlurShader::PreProcessPipeline(NiGeometry* apGeometry, const NiSkinInstance* apSkin, NiGeometryData::RendererData* apRendererData, const NiPropertyState* apState, const NiDynamicEffectState* apEffects, const NiTransform& arWorld, const NiBound& arWorldBound)
{
    if (m_iBlendType < 5)
    {
        float* pB = afXTexCoordOffsets;
        float* pC = afYTexCoordOffsets;
        pB[0] = g_aafBlurTableB0[m_iBlendType][0] * g_fBlurP20Radius;
        pC[0] = g_aafBlurTableC0[m_iBlendType][0] * g_fBlurP20Radius;
        pB[1] = g_aafBlurTableB0[m_iBlendType][1] * g_fBlurP20Radius;
        pC[1] = g_aafBlurTableC0[m_iBlendType][1] * g_fBlurP20Radius;
        pB[2] = g_aafBlurTableB0[m_iBlendType][2] * g_fBlurP20Radius;
        pC[2] = g_aafBlurTableC0[m_iBlendType][2] * g_fBlurP20Radius;
        pB[3] = g_aafBlurTableB0[m_iBlendType][3] * g_fBlurP20Radius;
        pC[3] = g_aafBlurTableC0[m_iBlendType][3] * g_fBlurP20Radius;
    }
    m_pkD3DRenderState->ApplyWireframe((const NiWireframeProperty*)((NiPropertyState*)apState)->GetAt(8));
    return 0;
}

// GLOBAL PC1.2.1 0x00B2C2C4 XB1.2.1 ? PC1.2 0x00B27134 PC1.1 0x00AE7744 PC1.0 0x00AD2134 XB1.0 ?. Name src: inferred
float g_afBlurBlendW[4] = { 1.0f, 1.0f, 1.0f, 1.0f };
// GLOBAL PC1.2.1 0x00B2C2D4 XB1.2.1 ? PC1.2 0x00B27144 PC1.1 0x00AE7754 PC1.0 0x00AD2144 XB1.0 ?. Name src: inferred
float g_afBlurTexRatio0[4] = { 1.0f, 1.0f, 1.0f, 1.0f };
// GLOBAL PC1.2.1 0x00B2C2E4 XB1.2.1 ? PC1.2 0x00B27154 PC1.1 0x00AE7764 PC1.0 0x00AD2154 XB1.0 ?. Name src: inferred
float g_afBlurTexRatio1[4] = { 1.0f, 1.0f, 1.0f, 1.0f };

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x007AFEA0 XB1.2.1 0x826CF7A8 PC1.2 0x007BEA20 PC1.1 0x0085EC40 PC1.0 0x0085EA80 XB1.0 ?.
bool BlurShader::SetupGeometry(NiGeometry* apGeometry)
{
    if (m_spPixelConstantMap == 0)
    {
        m_spPixelConstantMap = new NiD3DSCM_Pixel((NiD3DRenderer*)m_pkD3DRenderer);
        m_spPixelConstantMap->AddEntry("blendW", 0x10000007, 0, 0, 1, "", 0x10, 4, g_afBlurBlendW, false);
        m_spPixelConstantMap->AddEntry("alphaAdd", 0x10000007, 0, 2, 1, "", 0x10, 4, afAlphaAdd, false);
    }
    if (m_spVertexConstantMap == 0)
    {
        m_spVertexConstantMap = new NiD3DSCM_Vertex((NiD3DRenderer*)m_pkD3DRenderer);
        m_spVertexConstantMap->AddEntry("x texcoord offsets", 0x10000007, 0, 4, 1, "", 0x10, 4, afXTexCoordOffsets, false);
        m_spVertexConstantMap->AddEntry("y texcoord offsets", 0x10000007, 0, 5, 1, "", 0x10, 4, afYTexCoordOffsets, false);
        m_spVertexConstantMap->AddEntry("texRatio0", 0x10000007, 0, 6, 1, "", 0x10, 4, g_afBlurTexRatio0, false);
        m_spVertexConstantMap->AddEntry("texRatio1", 0x10000007, 0, 7, 1, "", 0x10, 4, g_afBlurTexRatio1, false);
    }
    return NiD3DShader::SetupGeometry(apGeometry);
}

// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x007B06C0 XB1.2.1 0x826CFA18 PC1.2 0x007BF240 PC1.1 0x0085F4A0 PC1.0 0x0085F2E0 XB1.0 ?.
void BlurShader::LoadShaders()
{
    BSShader::tshader akVertex[3];
    akVertex[0].pFilename = "imagespace\\1x\\v\\base.v.hlsl";
    akVertex[0].pMacros[0].Name = 0;
    akVertex[0].pMacros[0].Definition = 0;
    akVertex[0].pMacros[1].Name = 0;
    memset(&akVertex[0].pMacros[1].Definition, 0, BSSHADER_MACRO_TAIL(1, Definition));
    akVertex[1].pFilename = "imagespace\\1x\\v\\base.v.hlsl";
    akVertex[1].pMacros[0].Name = "TEX4";
    akVertex[1].pMacros[0].Definition = "";
    akVertex[1].pMacros[1].Name = 0;
    akVertex[1].pMacros[1].Definition = 0;
    memset(&akVertex[1].pMacros[2], 0, BSSHADER_MACRO_TAIL(2, Name));
    akVertex[2].pFilename = "imagespace\\1x\\v\\base.v.hlsl";
    akVertex[2].pMacros[0].Name = "TEX2";
    akVertex[2].pMacros[0].Definition = "";
    akVertex[2].pMacros[1].Name = 0;
    akVertex[2].pMacros[1].Definition = 0;
    memset(&akVertex[2].pMacros[2], 0, BSSHADER_MACRO_TAIL(2, Name));
    BSShader::tshader akPixel[3];
    akPixel[0].pFilename = "imagespace\\1x\\p\\copy.p.hlsl";
    akPixel[0].pMacros[0].Name = "ALPHAMULT";
    akPixel[0].pMacros[0].Definition = "";
    akPixel[0].pMacros[1].Name = 0;
    akPixel[0].pMacros[1].Definition = 0;
    memset(&akPixel[0].pMacros[2], 0, BSSHADER_MACRO_TAIL(2, Name));
    akPixel[1].pFilename = "imagespace\\1x\\p\\blur.p.hlsl";
    akPixel[1].pMacros[0].Name = 0;
    akPixel[1].pMacros[0].Definition = 0;
    akPixel[1].pMacros[1].Name = 0;
    memset(&akPixel[1].pMacros[1].Definition, 0, BSSHADER_MACRO_TAIL(1, Definition));
    akPixel[2].pFilename = "imagespace\\1x\\p\\blend.p.hlsl";
    akPixel[2].pMacros[0].Name = "SOURCECONST_DESTCONST";
    akPixel[2].pMacros[0].Definition = "";
    akPixel[2].pMacros[1].Name = 0;
    akPixel[2].pMacros[1].Definition = 0;
    memset(&akPixel[2].pMacros[2], 0, BSSHADER_MACRO_TAIL(2, Name));
    char szPath[0x104];
    char szName[0x104];
    for (SInt32 i = 0; i < 3; ++i)
    {
        if (akVertex[i].pFilename)
        {
            BSShader::MakePath(akVertex[i].pFilename, szPath);
            sprintf(szName, "ISBLUR1%03i.vso", i);
            apkVertexShaders[i] = BSShader::CompileVertexShaderHLSL(szPath, akVertex[i].pMacros, "vs_1_1", szName, 0, 0);
        }
        if (akPixel[i].pFilename)
        {
            BSShader::MakePath(akPixel[i].pFilename, szPath);
            sprintf(szName, "ISBLUR1%03i.pso", i);
            apkPixelShaders[i] = BSShader::CompilePixelShaderHLSL(szPath, akPixel[i].pMacros, "ps_1_3", szName, 0, 0);
        }
    }
}

// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x007B09A0 XB1.2.1 0x826D0608 PC1.2 0x007BF520 PC1.1 0x0085F760 PC1.0 0x0085F5A0 XB1.0 ?.
bool BlurShader::LoadStagesAndPasses()
{
    spPass[0] = NiD3DPass::CreateNewPass();
    for (UInt32 i = 0; i < 4; ++i)
    {
        NiPointer<NiD3DTextureStage> spStage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spStage, i, D3DTADDRESS_CLAMP, D3DTEXF_LINEAR);
        spPass[0]->SetStage(spPass[0]->m_uiCurrentStage, spStage);
    }
    NiD3DVertexShader* pVertexShader = apkVertexShaders[uiMode];
    spPass[0]->m_spVertexShader = pVertexShader;
    NiD3DPixelShader* pPixelShader = apkPixelShaders[uiMode];
    spPass[0]->m_spPixelShader = pPixelShader;
    {
        NiD3DPass* pPass = spPass[0];
        if (!pPass->m_pkRenderStateGroup)
            pPass->m_pkRenderStateGroup = NiD3DRenderStateGroup::GetFreeRenderStateGroup();
        pPass->m_pkRenderStateGroup->SetRenderState(D3DRS_ZENABLE, 0, false);
    }
    {
        NiD3DPass* pPass = spPass[0];
        if (!pPass->m_pkRenderStateGroup)
            pPass->m_pkRenderStateGroup = NiD3DRenderStateGroup::GetFreeRenderStateGroup();
        pPass->m_pkRenderStateGroup->SetRenderState(D3DRS_ZWRITEENABLE, 0, false);
    }
    {
        NiD3DPass* pPass = spPass[0];
        if (!pPass->m_pkRenderStateGroup)
            pPass->m_pkRenderStateGroup = NiD3DRenderStateGroup::GetFreeRenderStateGroup();
        pPass->m_pkRenderStateGroup->SetRenderState(D3DRS_ALPHABLENDENABLE, 0, false);
    }
    {
        NiD3DPass* pPass = spPass[0];
        if (!pPass->m_pkRenderStateGroup)
            pPass->m_pkRenderStateGroup = NiD3DRenderStateGroup::GetFreeRenderStateGroup();
        pPass->m_pkRenderStateGroup->SetRenderState(D3DRS_ALPHATESTENABLE, 0, false);
    }
    {
        NiD3DPass* pPass = spPass[0];
        if (!pPass->m_pkRenderStateGroup)
            pPass->m_pkRenderStateGroup = NiD3DRenderStateGroup::GetFreeRenderStateGroup();
        pPass->m_pkRenderStateGroup->SetRenderState(D3DRS_COLORWRITEENABLE, 7, false);
    }
    return true;
}

// Name src: inferred.
// FUNCTION PC1.2.1 0x007B0170 XB1.2.1 0x826D0060 PC1.2 0x007BECF0 PC1.1 0x0085EF60 PC1.0 0x0085EDA0 XB1.0 ?.
void BlurShader::Render(NiGeometry* apGeometry, BSRenderedTexture** appSource, BSRenderedTexture** appTarget, bool abFullRect) throw()
{
    BSRenderedTexture* pTempA = BSShaderManager::pTextureManager->BorrowRenderedTexture(BSShaderManager::pRenderer, BSTextureManager::TEX_BLUR_BUFFER);
    BSRenderedTexture* pTempB = BSShaderManager::pTextureManager->BorrowRenderedTexture(BSShaderManager::pRenderer, BSTextureManager::TEX_BLUR_BUFFER);
    NiRenderTargetGroup* pGroup = ((NiD3DRenderer*)NiRenderer::GetRenderer())->GetDefaultRenderTargetGroup();
    UInt32 uiTextureWidth = (*appSource)->GetWidth();
    float fRatioX = (float)pGroup->GetWidth(0) / (float)uiTextureWidth;
    pGroup = ((NiD3DRenderer*)NiRenderer::GetRenderer())->GetDefaultRenderTargetGroup();
    UInt32 uiTextureHeight = (*appSource)->GetHeight();
    float fRatioY = (float)pGroup->GetHeight(0) / (float)uiTextureHeight;
    UInt32 uiClear = BSShaderManager::bSLIMode ? 7 : 0;
    NiRect<float> kRect;
    kRect.m_left = 0.0f;
    kRect.m_right = 1.0f;
    kRect.m_top = 1.0f;
    kRect.m_bottom = 0.0f;
    afAlphaAdd[0] = afAlphaAdd[1] = afAlphaAdd[2] = afAlphaAdd[3] = 0.0f;
    if (g_uiBlurP20PassCount > 0)
    {
        g_afBlurTexRatio0[0] = fRatioX;
        g_afBlurTexRatio0[1] = fRatioY;
        g_afBlurTexRatio0[2] = 0.0f;
        g_afBlurTexRatio0[3] = 1.0f - fRatioY;
        m_iBlendType = 0;
        uiMode = 0;
        SetRenderedTexture(*appSource);
        BSRenderedTexture::StartOffscreen(1, pTempA->GetRenderTargetGroup());
        NiD3DRenderer* pRenderer = (NiD3DRenderer*)NiRenderer::GetRenderer();
        pRenderer->SetScreenSpaceCameraData(0);
        ((NiScreenElements*)apGeometry)->Draw(NiRenderer::GetRenderer());
        BSRenderedTexture::StopOffscreen();
        g_afBlurTexRatio0[0] = 1.0f;
        g_afBlurTexRatio0[1] = 1.0f;
        UInt32 i = 0;
        g_afBlurTexRatio0[2] = 0.0f;
        g_afBlurTexRatio0[3] = 0.0f;
        g_afBlurTexRatio1[2] = 0.0f;
        g_afBlurTexRatio1[3] = 0.0f;
        g_afBlurTexRatio1[0] = 1.0f;
        g_afBlurTexRatio1[1] = 1.0f;
        for (; i < g_uiBlurP20PassCount; ++i)
        {
            BSRenderedTexture::StartOffscreen(uiClear, pTempB->GetRenderTargetGroup());
            pRenderer = (NiD3DRenderer*)NiRenderer::GetRenderer();
            pRenderer->SetScreenSpaceCameraData(0);
            SetRenderedTexture(pTempA);
            m_iBlendType = 1;
            uiMode = 1;
            ((NiScreenElements*)apGeometry)->Draw(NiRenderer::GetRenderer());
            m_iBlendType = 2;
            ((NiScreenElements*)apGeometry)->Draw(NiRenderer::GetRenderer());
            BSRenderedTexture::StopOffscreen();
            BSRenderedTexture::StartOffscreen(uiClear, pTempA->GetRenderTargetGroup());
            pRenderer = (NiD3DRenderer*)NiRenderer::GetRenderer();
            pRenderer->SetScreenSpaceCameraData(0);
            SetRenderedTexture(pTempB);
            m_iBlendType = 3;
            ((NiScreenElements*)apGeometry)->Draw(NiRenderer::GetRenderer());
            m_iBlendType = 4;
            ((NiScreenElements*)apGeometry)->Draw(NiRenderer::GetRenderer());
            BSRenderedTexture::StopOffscreen();
        }
    }
    m_iBlendType = 0;
    uiMode = 2;
    SetRenderedTexture(pTempA);
    NiRenderedTexture* pSourceTexture = (*appSource) ? (*appSource)->m_spRenderedTexture : NiPointer<NiRenderedTexture>(0);
    pkTextureE0 = pSourceTexture;
    g_afBlurTexRatio0[0] = 1.0f;
    g_afBlurTexRatio0[1] = 1.0f;
    g_afBlurTexRatio0[2] = 0.0f;
    g_afBlurTexRatio0[3] = 0.0f;
    g_afBlurTexRatio1[0] = fRatioX;
    g_afBlurTexRatio1[1] = fRatioY;
    g_afBlurTexRatio1[2] = 0.0f;
    g_afBlurTexRatio1[3] = 1.0f - fRatioY;
    switch (BlurShader::iBlendType)
    {
    case BlurShader::BLEND_BASE_ONLY:
        g_afBlurBlendW[0] = 0.0f;
        g_afBlurBlendW[1] = 1.0f;
        break;
    case BlurShader::BLEND_BLUR_ONLY:
        g_afBlurBlendW[0] = 1.0f;
        g_afBlurBlendW[1] = 0.0f;
        break;
    default:
        g_afBlurBlendW[0] = 1.0f;
        g_afBlurBlendW[1] = 1.0f;
        break;
    }
    if (abFullRect)
    {
        kRect.m_right = 1.0f;
        kRect.m_top = 1.0f;
    }
    else
    {
        kRect.m_right = fRatioX;
        kRect.m_top = fRatioY;
    }
    if (*appTarget)
        BSRenderedTexture::StartOffscreen(1, (*appTarget)->GetRenderTargetGroup());
    else
        BSRenderedTexture::Start(1, 0);
    NiD3DRenderer* pRenderer = (NiD3DRenderer*)NiRenderer::GetRenderer();
    pRenderer->SetScreenSpaceCameraData((const NiRect<float>*)&kRect);
    ((NiScreenElements*)apGeometry)->Draw(NiRenderer::GetRenderer());
    if (*appTarget)
        BSRenderedTexture::StopOffscreen();
    pkTextureE0 = 0;
    BSShaderManager::pTextureManager->ReturnRenderedTexture(pTempA);
    BSShaderManager::pTextureManager->ReturnRenderedTexture(pTempB);
}

// FUNCTION PC1.2.1 0x007AFD40 XB1.2.1 0x826CF580 PC1.2 0x007BE8B0 PC1.1 0x0085EB00 PC1.0 0x0085E930 XB1.0 ?.
BlurShader::~BlurShader()
{
    pkTextureE0 = 0;
    for (UInt32 i = 0; i < 3; ++i)
    {
        apkVertexShaders[i] = 0;
        apkPixelShaders[i] = 0;
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x007AFE90 XB1.2.1 0x827E52C8 PC1.2 0x007BEA10 PC1.1 0x00417FB0 PC1.0 0x00803500 XB1.0 ?.
REGION_DATA_ID TESRegionDataGrass::GetID() const
{
    return REGION_DATA_GRASS_ID;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x007AFE90 XB1.2.1 ? PC1.2 F0x007BEA10 PC1.1 F0x00417FB0 PC1.0 F0x00803500 XB1.0 ?.
SInt32 BlurShader::GetShaderType()
{
    return 6;
}
