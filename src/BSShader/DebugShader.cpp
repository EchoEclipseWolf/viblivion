// File src: FNV PDB (d:/_fallout3/platforms/common/code/bsshader/debugshader.cpp).
#include "BSShader/BSRenderedTexture.h"
#include "BSShader/BSShaderManager.h"
#include "BSShader/DebugShader.h"
#include "BSShader/TallGrassGroup.h"
#include "BSShader/DistantLODGroup.h"
#include "BSShader/BSTextureManager.h"
#include "BSShader/BSBatchRenderer.h"
#include "BSShader/BSShaderManager.h"
#include "BSShader/Lighting30Shader.h"
#include "BSShader/ShaderBuffer.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DPass.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DShader.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DShaderConstantMap.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiDX9Renderer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiColor.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiGeometry.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMath.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRect.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRenderTargetGroup.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiScreenElements.h"
#include "Types.h"

// FUNCTION PC1.2.1 0x007FA870 XB1.2.1 0x82716B40 PC1.2 0x00809B10 PC1.1 0x008AC630 PC1.0 0x008ABAC0 XB1.0 ?.

// Name src: Gamebryo 1.2.2.6. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x007F9B40 XB1.2.1 0x82715E28 PC1.2 0x00808DD0 PC1.1 0x008AB990 PC1.0 0x008AAE20 XB1.0 ?.
bool DebugShader::SetupGeometry(NiGeometry* apGeometry)
{
    return NiD3DDefaultShader::SetupGeometry(apGeometry);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x007F9D00 XB1.2.1 0x82716068 PC1.2 0x00808FA0 PC1.1 0x008ABB30 PC1.0 0x008AAFC0 XB1.0 ?.
SInt32 DebugShader::GetShaderType()
{
    return 0x15;
}

// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x007FA460 XB1.2.1 0x82715F68 PC1.2 0x00809700 PC1.1 0x008AC290 PC1.0 0x008AB720 XB1.0 ?.
void DebugShader::ReloadShaders()
{
    LoadShaders();
}

// Four dwords set by the debug shader's caller. Names unknown.

// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x007FA910 XB1.2.1 0x82716C18 PC1.2 0x00809BB0 PC1.1 0x008AC6D0 PC1.0 0x008ABB60 XB1.0 ?.
BSShaderManager::SDInfo* DebugShader::CreateShader()
{
    DebugShader* pshader;
    BSShaderManager::SDInfo* pPair = new BSShaderManager::SDInfo;
    pPair->spShaderDecl = NiDX9ShaderDeclaration::Create(BSShaderManager::pRenderer, 2, 1);
    pPair->spShaderDecl->SetEntry(0, 0, 0, 2, 0);
    pPair->spShaderDecl->SetEntry(1, 7, 5, 1, 0);
    NiObject* pDecl = (NiDX9ShaderDeclaration*)pPair->spShaderDecl;
    if (pDecl)
        pDecl->IsKindOf(&NiObject::ms_RTTI);
    pshader = new DebugShader;
    pshader->Initialize();
    pshader->LoadShaders();
    pshader->LoadStagesAndPasses();
    pshader->SetShaderDecl((NiD3DShaderDeclaration*)(NiDX9ShaderDeclaration*)pPair->spShaderDecl);
    pPair->spShader = pshader;
    return pPair;
}

// Name src: Gamebryo 1.2.2.6. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x007FA890 XB1.2.1 0x82716B90 PC1.2 0x00809B30 PC1.1 0x008AC650 PC1.0 0x008ABAE0 XB1.0 ?.
UInt32 DebugShader::UpdatePipeline(NiGeometry* apGeometry, const NiSkinInstance* apSkin, NiGeometryData::RendererData* apBuffData, const NiPropertyState* apState, const NiDynamicEffectState* apEffects, const NiTransform& aWorld, const NiBound& aWorldBound)
{
    ResetPasses();
    NiD3DPass* pPass = spPass[0];
    pPass->m_kStages.GetAt(0)->m_pkTexture = (NiTexture*)spTextureToRender[curTexIdx];
    m_kPasses.SetAt(m_uiPassCount, spPass[0]);
    ++m_uiPassCount;
    return 0;
}

// FUNCTION PC1.2.1 0x007FA730 XB1.2.1 0x82715F70 PC1.2 0x008099D0 PC1.1 0x008AC500 PC1.0 0x008AB990 XB1.0 ?.
DebugShader::DebugShader()
{
    spVertexShader = 0;
    spPixelShader = 0;
    spScreenTriShape = 0;
    for (UInt32 i = 0; i < 0x10; ++i)
        spTextureToRender[i] = 0;
    m_bUsesNiRenderState = true;
}

// Name & locals src: FNV PDB.
// FUNCTION PC1.2.1 0x007FA090 XB1.2.1 0x82715E30 PC1.2 0x00809330 PC1.1 0x008ABEC0 PC1.0 0x008AB350 XB1.0 ?.
void DebugShader::LoadShaders()
{
    BSShader::tshader vertexShaderParams;
    vertexShaderParams.pFilename = "imagespace\\1x\\v\\base_old.v.hlsl";
    vertexShaderParams.pMacros[0].Name = 0;
    vertexShaderParams.pMacros[0].Definition = 0;
    vertexShaderParams.pMacros[1].Name = 0;
    memset(&vertexShaderParams.pMacros[1].Definition, 0, BSSHADER_MACRO_TAIL(1, Definition));
    char ptempFName[0x104];
    char pcacheFName[0x104];
    BSShader::MakePath(vertexShaderParams.pFilename, ptempFName);
    sprintf(pcacheFName, "DEBUG.vso");
    spVertexShader = (NiRefObject*)BSShader::CompileVertexShaderHLSL(ptempFName, vertexShaderParams.pMacros, "vs_1_1", pcacheFName, 0, 0);
    BSShader::tshader pixelShaderParams
;
    pixelShaderParams
.pFilename = "imagespace\\1x\\p\\copy.p.hlsl";
    pixelShaderParams
.pMacros[0].Name = 0;
    pixelShaderParams
.pMacros[0].Definition = 0;
    pixelShaderParams
.pMacros[1].Name = 0;
    memset(&pixelShaderParams
.pMacros[1].Definition, 0, 0x3C);
    BSShader::MakePath(pixelShaderParams
.pFilename, ptempFName);
    sprintf(pcacheFName, "DEBUG.pso");
    spPixelShader = (NiRefObject*)BSShader::CompilePixelShaderHLSL(ptempFName, pixelShaderParams
.pMacros, "ps_1_3", pcacheFName, 0, 0);
}

// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x007FA220 XB1.2.1 0x827166C8 PC1.2 0x008094C0 PC1.1 0x008AC050 PC1.0 0x008AB4E0 XB1.0 ?.
bool DebugShader::LoadStagesAndPasses()
{
    spPass[0] = NiD3DPass::CreateNewPass();
    NiPointer<NiD3DTextureStage> spStage = NiD3DTextureStage::CreateNewStage();
    BSShader::SetupDefaultStage(spStage, 0, D3DTADDRESS_CLAMP, D3DTEXF_LINEAR);
    spStage->SetFilterMode(NiTexturingProperty::FILTER_NEAREST);
    spPass[0]->SetStage(spPass[0]->m_uiCurrentStage, spStage);
    spPass[0]->m_spVertexShader = (NiD3DVertexShader*)(NiRefObject*)spVertexShader;
    spPass[0]->m_spPixelShader = (NiD3DPixelShader*)(NiRefObject*)spPixelShader;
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
        pPass->m_pkRenderStateGroup->SetRenderState(D3DRS_SRCBLEND, D3DBLEND_ONE, false);
    }
    {
        NiD3DPass* pPass = spPass[0];
        if (!pPass->m_pkRenderStateGroup)
            pPass->m_pkRenderStateGroup = NiD3DRenderStateGroup::GetFreeRenderStateGroup();
        pPass->m_pkRenderStateGroup->SetRenderState(D3DRS_DESTBLEND, D3DBLEND_ONE, false);
    }
    {
        NiD3DPass* pPass = spPass[0];
        if (!pPass->m_pkRenderStateGroup)
            pPass->m_pkRenderStateGroup = NiD3DRenderStateGroup::GetFreeRenderStateGroup();
        pPass->m_pkRenderStateGroup->SetRenderState(D3DRS_COLORWRITEENABLE, 15, false);
    }
    return true;
}

// Name & args src: FNV PDB.
// FUNCTION PC1.2.1 0x007FA470 XB1.2.1 0x827168D8 PC1.2 0x00809710 PC1.1 0x008AC2A0 PC1.0 0x008AB730 XB1.0 ?.
void DebugShader::SetTextureToRender(NiTexture* apTexture)
{
    SInt32 iSlot = -1;
    for (UInt32 i = 0; i < 0x10 && iSlot == -1; ++i)
    {
        if (!spTextureToRender[i])
            iSlot = i;
    }
    if (iSlot == -1)
        return;
    if (NiIsKindOf(NiSourceTexture, apTexture))
        spTextureToRender[iSlot] = apTexture;
    else if (NiIsKindOf(NiRenderedTexture, apTexture))
        spTextureToRender[iSlot] = apTexture;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x007FA580 XB1.2.1 0x827169E8 PC1.2 0x00809820 PC1.1 0x008AC380 PC1.0 0x008AB810 XB1.0 ?.
bool DebugShader::Initialize()
{
    bool bResult = BSShader::Initialize();
    NiScreenElements* pQuad = new NiScreenElements(new NiScreenElementsData(false, false, 1, 1, 1, 4, 1, 2, 1));
    spScreenTriShape = pQuad;
    ((NiScreenElementsData*)(NiGeometryData*)spScreenTriShape->GetModelData())->Insert(4, 0, 0);
    ((NiScreenElementsData*)(NiGeometryData*)spScreenTriShape->GetModelData())->SetRectangle(0, -1.0f, 1.0f, 2.0f, -2.0f);
    ((NiScreenElementsData*)(NiGeometryData*)spScreenTriShape->GetModelData())->UpdateBound();
    ((NiScreenElementsData*)(NiGeometryData*)spScreenTriShape->GetModelData())->SetTextures(0, 0, 0.0f, 0.0f, 1.0f, 1.0f);
    spScreenTriShape->UpdateProperties();
    spScreenTriShape->Update(0.0f, true);
    return bResult;
}

// Draws every queued debug texture as a tile of a 4x4 grid on screen.
// Name & args src: FNV PDB.
// FUNCTION PC1.2.1 0x007F9D10 XB1.2.1 0x82716298 PC1.2 0x00808FB0 PC1.1 0x008ABB40 PC1.0 0x008AAFD0 XB1.0 ?.
void DebugShader::RenderEffect(BSRenderedTexture* apDstBuffer)
{
    float fWidth;
    float fHeight;
    if (apDstBuffer)
    {
        fWidth = (float)(apDstBuffer->GetWidth());
        fHeight = (float)(apDstBuffer->GetHeight());
    }
    else
    {
        NiRenderTargetGroup* pGroup = NiRenderer::GetRenderer()->GetDefaultRenderTargetGroup();
        fWidth = (float)pGroup->GetWidth(0);
        pGroup = NiRenderer::GetRenderer()->GetDefaultRenderTargetGroup();
        fHeight = (float)pGroup->GetHeight(0);
    }
    float fScaleX = (fHeight / fWidth) / max(1.0f, fHeight / fWidth);
    float fScaleY = 1.0f / max(1.0f, fHeight / fWidth);
    NiRect<float> tempviewport;
    tempviewport.m_left = 0.05f;
    curTexIdx = 0;
    tempviewport.m_right = fScaleX;
    tempviewport.m_top = fScaleY - 0.05f;
    tempviewport.m_bottom = 0.0f;
    do
    {
        if (spTextureToRender[curTexIdx])
        {
            float fTexWidth = (float)spTextureToRender[curTexIdx]->GetWidth();
            float fTexHeight = (float)spTextureToRender[curTexIdx]->GetHeight();
            float fTileWidth = (fTexWidth / fTexHeight) / max(1.0f, fTexWidth / fTexHeight);
            float fTileHeight = 1.0f / max(1.0f, fTexWidth / fTexHeight);
            UInt32 uiRow = curTexIdx >> 2;
            UInt32 uiColumn = curTexIdx & 3;
#if OBLIVION_VERSION >= OBLIVION_1_2_0214
            ((NiScreenElementsData*)(NiGeometryData*)spScreenTriShape->GetModelData())->SetRectangle(0,
                (float)uiColumn * 0.5 - 1.0, (double)(uiRow * -0.5f) + 1.0, fTileWidth * 0.49f, fTileHeight * -0.49f);
#else
            float fRowOff = uiRow * -0.5f;
            ((NiScreenElementsData*)(NiGeometryData*)spScreenTriShape->GetModelData())->SetRectangle(0,
                (float)uiColumn * 0.5f - 1.0f, fRowOff + 1.0f, fTileWidth * 0.49f, fTileHeight * -0.49f);
#endif
            ((NiScreenElementsData*)(NiGeometryData*)spScreenTriShape->GetModelData())->UpdateBound();
            spScreenTriShape->m_spShader = this;
            SetupGeometry(spScreenTriShape);
            NiD3DRenderer* pRenderer = (NiD3DRenderer*)NiRenderer::GetRenderer();
            pRenderer->SetScreenSpaceCameraData(&tempviewport);
            ((NiScreenElements*)spScreenTriShape)->Draw(NiRenderer::GetRenderer());
            spTextureToRender[curTexIdx] = 0;
            spScreenTriShape->m_spShader = 0;
        }
        ++curTexIdx;
    }
    while (curTexIdx < 0x10);
}

// FUNCTION PC1.2.1 0x007F9B50 XB1.2.1 0x82716070 PC1.2 0x00808DF0 PC1.1 0x008AB9A0 PC1.0 0x008AAE30 XB1.0 ?.
DebugShader::~DebugShader()
{
    spVertexShader = 0;
    spPixelShader = 0;
    spScreenTriShape = 0;
    for (UInt32 i = 0; i < 16; ++i)
        spTextureToRender[i] = 0;
}

// Name src: Gamebryo 1.2.2.6. Args src: FNV PDB.
// FUNCTION PC1.2.1 F0x007DF570 XB1.2.1 ? PC1.2 0x00808DE0 PC1.1 F0x00886FC0 PC1.0 F0x00888B00 XB1.0 ?.
UInt32 DebugShader::PreProcessPipeline(NiGeometry* apGeometry, const NiSkinInstance* apSkin, NiGeometryData::RendererData* apBuffData, const NiPropertyState* apState, const NiDynamicEffectState* apEffects, const NiTransform& aWorld, const NiBound& aWorldBound)
{
    return NiD3DShader::PreProcessPipeline(apGeometry, apSkin, apBuffData, apState, apEffects, aWorld, aWorldBound);
}
