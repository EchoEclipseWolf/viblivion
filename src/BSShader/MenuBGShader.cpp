// File src: inferred.
#include "BSShader/BSRenderedTexture.h"
#include "BSShader/BSShaderManager.h"
#include "BSShader/MenuBGShader.h"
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
#include "Gamebryo2.0/CORELIBS/NiMain/NiRenderer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRenderTargetGroup.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiScreenElements.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTexture.h"
#include "Types.h"
#include "BSShader/BSShader.h"

// FUNCTION PC1.2.1 0x007B1DE0 XB1.2.1 0x826D4CE0 PC1.2 0x007C0970 PC1.1 0x00860BA0 PC1.0 0x00860A80 XB1.0 ?.

// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x007B1670 XB1.2.1 0x826D45B8 PC1.2 0x007C0200 PC1.1 0x00860450 PC1.0 0x00860290 XB1.0 ?.
bool MenuBGShader::LoadStagesAndPasses()
{
    NiPointer<NiD3DTextureStage> spStage;
    spPass94[0] = NiD3DPass::CreateNewPass();
    spStage = NiD3DTextureStage::CreateNewStage();
    BSShader::SetupDefaultStage(spStage, 0, D3DTADDRESS_CLAMP, D3DTEXF_LINEAR);
    spStage->SetFilterMode(NiTexturingProperty::FILTER_BILERP);
    spPass94[0]->SetStage(spPass94[0]->m_uiCurrentStage, spStage);
    spStage = NiD3DTextureStage::CreateNewStage();
    BSShader::SetupDefaultStage(spStage, 1, D3DTADDRESS_CLAMP, D3DTEXF_LINEAR);
    spStage->SetFilterMode(NiTexturingProperty::FILTER_NEAREST);
    spPass94[0]->SetStage(spPass94[0]->m_uiCurrentStage, spStage);
    {
        NiD3DPass* pPass = spPass94[0];
        if (!pPass->m_pkRenderStateGroup)
            pPass->m_pkRenderStateGroup = NiD3DRenderStateGroup::GetFreeRenderStateGroup();
        pPass->m_pkRenderStateGroup->SetRenderState(D3DRS_ZENABLE, 0, false);
    }
    {
        NiD3DPass* pPass = spPass94[0];
        if (!pPass->m_pkRenderStateGroup)
            pPass->m_pkRenderStateGroup = NiD3DRenderStateGroup::GetFreeRenderStateGroup();
        pPass->m_pkRenderStateGroup->SetRenderState(D3DRS_ZWRITEENABLE, 0, false);
    }
    {
        NiD3DPass* pPass = spPass94[0];
        if (!pPass->m_pkRenderStateGroup)
            pPass->m_pkRenderStateGroup = NiD3DRenderStateGroup::GetFreeRenderStateGroup();
        pPass->m_pkRenderStateGroup->SetRenderState(D3DRS_ALPHABLENDENABLE, 0, false);
    }
    {
        NiD3DPass* pPass = spPass94[0];
        if (!pPass->m_pkRenderStateGroup)
            pPass->m_pkRenderStateGroup = NiD3DRenderStateGroup::GetFreeRenderStateGroup();
        pPass->m_pkRenderStateGroup->SetRenderState(D3DRS_ALPHATESTENABLE, 0, false);
    }
    {
        NiD3DPass* pPass = spPass94[0];
        if (!pPass->m_pkRenderStateGroup)
            pPass->m_pkRenderStateGroup = NiD3DRenderStateGroup::GetFreeRenderStateGroup();
        pPass->m_pkRenderStateGroup->SetRenderState(D3DRS_COLORWRITEENABLE, 15, false);
    }
    SetPassShaders();
    return true;
}

// GLOBAL PC1.2.1 0x00B42D50 XB1.2.1 ? PC1.2 0x00B9E890 PC1.1 0x00B69210 PC1.0 0x00B4F590 XB1.0 ?. Name src: inferred
float g_fMenuBGBlendValue;

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x007B13A0 XB1.2.1 0x826D3DA8 PC1.2 0x007BFF30 PC1.1 0x00860130 PC1.0 0x0085FF50 XB1.0 ?.
bool MenuBGShader::SetupGeometry(NiGeometry* apGeometry)
{
    if (m_spVertexConstantMap == 0)
    {
        m_spVertexConstantMap = new NiD3DSCM_Vertex((NiD3DRenderer*)m_pkD3DRenderer);
        m_spVertexConstantMap->AddEntry("texRatio0", 0x10000007, 0, 6, 1, "", 0x10, 4, afTexRatio0, false);
    }
    if (m_spPixelConstantMap == 0)
    {
        m_spPixelConstantMap = new NiD3DSCM_Pixel((NiD3DRenderer*)m_pkD3DRenderer);
        m_spPixelConstantMap->AddEntry("Blend Value", 0x10000004, 0, 1, 1, "", 4, 4, &g_fMenuBGBlendValue, false);
    }
    return NiD3DShader::SetupGeometry(apGeometry);
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x007B1E00 XB1.2.1 0x826D4D30 PC1.2 0x007C0990 PC1.1 0x00860BC0 PC1.0 0x00860AA0 XB1.0 ?.
UInt32 MenuBGShader::UpdatePipeline(NiGeometry* apGeometry, const NiSkinInstance* apSkin, NiGeometryData::RendererData* apRendererData, const NiPropertyState* apState, const NiDynamicEffectState* apEffects, const NiTransform& arWorld, const NiBound& arWorldBound)
{
    ResetPasses();
    NiD3DPassPtr spPass;
    NiPointer<NiD3DTextureStage> spStage;
    if (!uiMode)
    {
        spPass = spPass94[0];
        spStage = (NiD3DTextureStage*)spPass->m_kStages.GetAt(0);
        spStage->SetTexture(spRenderedTexture7C->GetTexture());
        spStage = (NiD3DTextureStage*)spPass->m_kStages.GetAt(1);
        spStage->SetTexture((NiTexture*)pkTextureB4);
        m_kPasses.SetAt(m_uiPassCount, spPass);
        ++m_uiPassCount;
    }
    return 0;
}

// FUNCTION PC1.2.1 0x007B1C70 XB1.2.1 0x826D4050 PC1.2 0x007C0800 PC1.1 0x00860A40 PC1.0 0x00860920 XB1.0 ?.
MenuBGShader::MenuBGShader()
{
    uiMode = 0;
    bPadB0 = false;
    aspVertexShaders[0] = 0;
    aspPixelShaders[0] = 0;
    spPass94[0] = 0;
    m_bUsesNiRenderState = 1;
    pkTextureB4 = 0;
}

// Name src: inferred.
// FUNCTION PC1.2.1 0x007B1F20 XB1.2.1 0x826D4450 PC1.2 0x007C0AB0 PC1.1 0x00860D40 PC1.0 0x00860C20 XB1.0 ?.
BSShaderManager::SDInfo* MenuBGShader::CreateShader()
{
    MenuBGShader* pShader;
    BSShaderManager::SDInfo* pPair = new BSShaderManager::SDInfo;
    pPair->spShaderDecl = NiDX9ShaderDeclaration::Create(BSShaderManager::pRenderer, 2, 1);
    pPair->spShaderDecl->SetEntry(0, 0, 0, 2, 0);
    pPair->spShaderDecl->SetEntry(1, 7, 5, 1, 0);
    NiObject* pDecl = (NiDX9ShaderDeclaration*)pPair->spShaderDecl;
    if (pDecl)
        pDecl->IsKindOf(&NiObject::ms_RTTI);
    pShader = new MenuBGShader;
    pShader->Initialize();
    pShader->LoadShaders();
    pShader->LoadStagesAndPasses();
    pPair->spShader = pShader;
    ((BSShader*)(NiD3DShader*)pPair->spShader)->SetShaderDecl((NiD3DShaderDeclaration*)(NiDX9ShaderDeclaration*)pPair->spShaderDecl);
    return pPair;
}

// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x007B14C0 XB1.2.1 0x826D3F00 PC1.2 0x007C0050 PC1.1 0x008602A0 PC1.0 0x008600E0 XB1.0 ?.
void MenuBGShader::LoadShaders()
{
    char szName[0x104];
    char szPath[0x104];
    BSShader::tshader akVertex[1];
    BSShader::tshader akPixel[1];
    akVertex[0].pFilename = "imagespace\\1x\\v\\menuBG.v.hlsl";
    akVertex[0].pMacros[0].Name = 0;
    memset(&akVertex[0].pMacros[0].Definition, 0, BSSHADER_MACRO_TAIL(0, Definition));
    akPixel[0].pFilename = "imagespace\\1x\\p\\menuBG.p.hlsl";
    akPixel[0].pMacros[0].Name = 0;
    memset(&akPixel[0].pMacros[0].Definition, 0, BSSHADER_MACRO_TAIL(0, Definition));
    const char* pcVertexProfile = "vs_1_1";
    const char* pcPixelProfile = "ps_1_3";
    if (BSShaderManager::bHDR)
    {
        pcVertexProfile = "vs_2_0";
        pcPixelProfile = "ps_2_0";
    }
    for (SInt32 i = 0; i < 1; ++i)
    {
        if (akVertex[i].pFilename)
        {
            BSShader::MakePath(akVertex[i].pFilename, szPath);
            sprintf(szName, "MENUBG%03i.vso", i);
            aspVertexShaders[i] = BSShader::CompileVertexShaderHLSL(szPath, akVertex[i].pMacros, pcVertexProfile, szName, 0, 0);
        }
        if (akPixel[i].pFilename)
        {
            BSShader::MakePath(akPixel[i].pFilename, szPath);
            sprintf(szName, "MENUBG%03i.pso", i);
            aspPixelShaders[i] = BSShader::CompilePixelShaderHLSL(szPath, akPixel[i].pMacros, pcPixelProfile, szName, 0, 0);
        }
    }
}

// Loads a texture by path into the smart pointer and returns it.

// Name src: inferred.
// FUNCTION PC1.2.1 0x007B18C0 XB1.2.1 0x826D4828 PC1.2 0x007C0450 PC1.1 0x008606A0 PC1.0 0x00860580 XB1.0 ?.
void MenuBGShader::Render(NiGeometry* apGeometry, BSRenderedTexture** appSource, BSRenderedTexture** appTarget, bool abFullRect)
{
    float fRatioX;
    float fRatioY;
    if (g_bBlurP20Flag)
    {
        fRatioX = 1.0f;
        fRatioY = 1.0f;
    }
    else if (*appTarget)
    {
        UInt32 uiTargetWidth = (*appTarget)->GetWidth();
        UInt32 uiSourceWidth = (*appSource)->GetWidth();
        fRatioX = (float)uiTargetWidth / (float)uiSourceWidth;
        UInt32 uiTargetHeight = (*appTarget)->GetHeight();
        UInt32 uiSourceHeight = (*appSource)->GetHeight();
        fRatioY = (float)uiTargetHeight / (float)uiSourceHeight;
    }
    else
    {
        NiRenderTargetGroup* pGroup = ((NiD3DRenderer*)NiRenderer::GetRenderer())->GetDefaultRenderTargetGroup();
        UInt32 uiSourceWidth = (*appSource)->GetWidth();
        fRatioX = (float)pGroup->GetWidth(0) / (float)uiSourceWidth;
        pGroup = ((NiD3DRenderer*)NiRenderer::GetRenderer())->GetDefaultRenderTargetGroup();
        UInt32 uiSourceHeight = (*appSource)->GetHeight();
        fRatioY = (float)pGroup->GetHeight(0) / (float)uiSourceHeight;
    }
    NiRect<float> kRect;
    kRect.m_left = 0.0f;
    kRect.m_right = 1.0f;
    kRect.m_top = 1.0f;
    kRect.m_bottom = 0.0f;
    float fInvWidth = 0.5f / (float)((*appSource)->GetWidth());
    float fInvHeight = 0.5f / (float)((*appSource)->GetHeight());
    afTexRatio0[0] = fRatioX;
    afTexRatio0[1] = fRatioY;
    afTexRatio0[2] = fInvWidth + 0.0f;
    uiMode = 0;
    afTexRatio0[3] = 0.0f + fInvHeight;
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
    SetRenderedTexture(*appSource);
    if (!BSShaderManager::bHDR)
    {
        pkTextureB4 = BSShaderManager::GetTexture("Data\\Textures\\Menus\\Misc\\sepia.dds", 1, 0);
    }
    NiD3DRenderer* pRenderer = (NiD3DRenderer*)NiRenderer::GetRenderer();
    if (pRenderer->GetFrameState() == NiRenderer::FRAMESTATE_OUTSIDE_FRAME && pRenderer->GetOffScreenFrameState() == NiRenderer::FRAMESTATE_OUTSIDE_FRAME)
    {
        if (*appTarget)
            BSRenderedTexture::StartOffscreen(1, (*appTarget)->GetRenderTargetGroup());
        else
            BSRenderedTexture::Start(1, 0);
    }
    pRenderer = (NiD3DRenderer*)NiRenderer::GetRenderer();
    pRenderer->SetScreenSpaceCameraData((const NiRect<float>*)&kRect);
    ((NiScreenElements*)apGeometry)->Draw(NiRenderer::GetRenderer());
    pkTextureB4 = 0;
}

// FUNCTION PC1.2.1 0x007B1200 XB1.2.1 0x826D41D8 PC1.2 0x007BFD80 PC1.1 0x0085FFB0 PC1.0 0x0085FDD0 XB1.0 ?.
MenuBGShader::~MenuBGShader()
{
    aspVertexShaders[0] = 0;
    aspPixelShaders[0] = 0;
    spPass94[0] = 0;
    bFirstPass = 0;
    uiMode = 0;
    bPadB0 = false;
    pkTextureB4 = 0;
}

// Name src: inferred.
// FUNCTION PC1.2.1 F0x007AF510 XB1.2.1 ? PC1.2 F0x007BDFF0 PC1.1 F0x0085E290 PC1.0 0x008604E0 XB1.0 ?.
void MenuBGShader::SetPassShaders()
{
    spPass94[0]->m_spVertexShader = (NiD3DVertexShader*)aspVertexShaders[0];
    spPass94[0]->m_spPixelShader = (NiD3DPixelShader*)aspPixelShaders[0];
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x00977C50 XB1.2.1 ? PC1.2 F0x004B20C0 PC1.1 F0x004A0610 PC1.0 F0x00775F20 XB1.0 ?.
bool MenuBGShader::IsActive() const
{
    return 1;
}

// Name src: FNV PDB.
// FUNCTION PC1.2.1 F0x007AF800 XB1.2.1 ? PC1.2 F0x0081DCD0 PC1.1 F0x0085E580 PC1.0 F0x0085E3B0 XB1.0 ?.
void MenuBGShader::ClearPassStages()
{
    ClearPass(spPass94[0]);
}

// Name src: FNV PDB.
// FUNCTION PC1.2.1 F0x008000F0 XB1.2.1 ? PC1.2 F0x007BD5F0 PC1.1 F0x0085FF90 PC1.0 F0x00898D40 XB1.0 ?.
void MenuBGShader::ReloadShaders()
{
    LoadShaders();
    SetPassShaders();
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 F0x008052A0 XB1.2.1 ? PC1.2 F0x00813390 PC1.1 F0x00891490 PC1.0 0x008600C0 XB1.0 ?.
UInt32 MenuBGShader::PreProcessPipeline(NiGeometry* pkGeometry, const NiSkinInstance* pkSkin, NiGeometryData::RendererData* pkRendererData, const NiPropertyState* pkState, const NiDynamicEffectState* pkEffects, const NiTransform& kWorld, const NiBound& kWorldBound)
{
    m_pkD3DRenderState->ApplyWireframe((const NiWireframeProperty*)((NiPropertyState*)pkState)->GetAt(8));
    return 0;
}
