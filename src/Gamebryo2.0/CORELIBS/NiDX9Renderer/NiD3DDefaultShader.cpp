// File src: Gamebryo 1.2.2.6 (CoreLibs/NiDX9Renderer/NiD3DDefaultShader.cpp).
#include <assert.h>
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DPass.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DRendererPCH.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DShader.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DShaderConstantMap.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiDX9LightManager.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiGeometry.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRenderer.h"

// INIT PC1.2.1 0x00A109F0 XB1.2.1 ? PC1.2 0x00A05670 PC1.1 0x009D9620 PC1.0 0x009C7FD0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B4257C XB1.2.1 0x82AEF058 PC1.2 0x00BA3974 PC1.1 0x00B00BDC PC1.0 0x00AE6F24 XB1.0 ?. Name src: Gamebryo 1.2.2.6
const NiRTTI NiD3DDefaultShader::ms_RTTI(
    "NiD3DDefaultShader", &NiD3DShader::ms_RTTI);

// Name & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (m_bInitialized -> m_bIsRenderSet; true -> 1; pkRenderer -> renderer; pkRenderer -> renderer).
// FUNCTION PC1.2.1 0x0076C7A0 XB1.2.1 0x829D7450 PC1.2 0x008A5760 PC1.1 0x006D1440 PC1.0 0x006D1410 XB1.0 ?.
bool NiD3DDefaultShader::Initialize(NiD3DRenderer* renderer)
{
    if (m_bIsRenderSet == 1 && renderer == m_pkD3DRenderer)
        return true;
    if (!NiD3DShader::Initialize(renderer))
        return false;

    InitializeDeviceCaps();

    return true;
}

// Name & args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x0076C9A0 XB1.2.1 ? PC1.2 0x008A58E0 PC1.1 0x006D1630 PC1.0 0x006D1630 XB1.0 ?.
UInt32 NiD3DDefaultShader::PreProcessPipeline(NiGeometry* pkGeometry, const NiSkinInstance* pkSkin, NiGeometryData::RendererData* pkRendererData, const NiPropertyState* pkState, const NiDynamicEffectState* pkEffects, const NiTransform& kWorld, const NiBound& kWorldBound)
{
    // Update the render state
    m_pkD3DRenderState->UpdateRenderState(pkState);

// Xenon handles lights via shaders and does not have a light manager.
#if !defined(_XENON)
    // Update the light state
    m_pkD3DRenderer->GetLightManager()->SetState(pkEffects, 
        pkState->GetTexturing(), pkState->GetVertexColor());
#endif

    unsigned int uiRet = NiD3DShader::PreProcessPipeline(pkGeometry, pkSkin, 
        pkRendererData, pkState, pkEffects, kWorld, kWorldBound);

    // Save lighting state in case lighting needs to be disabled
#if !defined(_XENON)
    m_uiOldLightingValue = 
        m_pkD3DRenderState->GetRenderState(D3DRS_LIGHTING);
#endif  //#if !defined(_XENON)

    return uiRet;
}

// Name src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 0x0076D200 XB1.2.1 0x829D7C70 PC1.2 0x008A5EF0 PC1.1 0x006D1E10 PC1.0 0x006D1E10 XB1.0 ?.
UInt32 NiD3DDefaultShader::ConstructPipeline(NiGeometry* pkGeometry, const NiSkinInstance* pkSkin, NiGeometryData::RendererData* pkRendererData, const NiPropertyState* pkState, const NiDynamicEffectState* pkEffects, const NiTransform& kWorld, const NiBound& kWorldBound)
{
    NiGeometryBufferData* pkBuffData = (NiGeometryBufferData*)pkRendererData;

    // Make sure we have the rendering information we need.
    if (pkGeometry == NULL)
    {
        if (pkBuffData == NULL || !pkBuffData->IsVBChipValid() ||
            pkState == NULL)
        {
            return 0xFFFFFFFF;
        }
    }
    else if (pkBuffData == NULL)
        return 0xFFFFFFFF;

    assert(pkGeometry == NULL || pkGeometry->GetModelData() != NULL);

    // Query properties and effects for textures
    const NiTexturingProperty* pkTexProp = pkState->GetTexturing();
    const NiTexturingProperty::Map* pkBaseMap = NULL;
    const NiTexturingProperty::Map* pkDetailMap = NULL;
    const NiTexturingProperty::Map* pkDarkMap = NULL;
    const NiTexturingProperty::BumpMap* pkBumpMap = NULL;
    const NiTexturingProperty::Map* pkGlowMap = NULL;
    const NiTexturingProperty::Map* pkGlossMap = NULL;

    unsigned short usNumTextureSets = 0;

    if (pkBuffData == NULL)
    {
        pkBuffData = (NiGeometryBufferData*)
            pkGeometry->GetModelData()->GetRendererData();
    }
    assert(pkBuffData != NULL);

    if (pkGeometry == NULL ||
        pkGeometry->GetModelData()->GetConsistency() == NiGeometryData::STATIC)
    {
        usNumTextureSets = (UInt8)(pkBuffData->GetFlags() >> 24);
    }
    else
    {
        usNumTextureSets = pkGeometry->GetTextureSets();
    }

    m_uiMaxTextureIndex = 0;
    if (usNumTextureSets != 0)
    {
        pkBaseMap = pkTexProp->GetBaseMap();
        m_uiMaxTextureIndex = usNumTextureSets - 1;
    }

    // Default pipeline only considers one map except for decal maps
    unsigned int uiNumBaseMaps =
        (pkBaseMap && pkBaseMap->GetTexture() != 0 ? 1 : 0);
    bool bModulate =
        pkTexProp->GetApplyMode() != NiTexturingProperty::APPLY_REPLACE;

    if (bModulate || uiNumBaseMaps > 0)
    {
        OpenNewPass(D3DBLEND_ZERO, D3DBLEND_SRCCOLOR, false, false);

        NiD3DTextureStage* pkStage;
        if (uiNumBaseMaps > 0)
        {
            unsigned short usTextureSet = pkBaseMap->GetTextureIndex();
            if (usTextureSet > m_uiMaxTextureIndex)
                usTextureSet = (unsigned short)m_uiMaxTextureIndex;
            pkStage = AddTextureStage(pkBaseMap, usTextureSet);
            if (bModulate)
            {
                pkStage->GetTextureStageGroup()->SetStageState(
                    D3DTSS_COLOROP, D3DTOP_MODULATE);
                pkStage->GetTextureStageGroup()->SetStageState(
                    D3DTSS_COLORARG2, D3DTA_DIFFUSE);
                pkStage->GetTextureStageGroup()->SetStageState(
                    D3DTSS_ALPHAOP, D3DTOP_MODULATE);
                pkStage->GetTextureStageGroup()->SetStageState(
                    D3DTSS_ALPHAARG2, D3DTA_DIFFUSE);
            }
            else
            {
                pkStage->GetTextureStageGroup()->SetStageState(
                    D3DTSS_COLOROP, D3DTOP_SELECTARG1);
                pkStage->GetTextureStageGroup()->SetStageState(
                    D3DTSS_ALPHAOP, D3DTOP_SELECTARG1);
            }
        }
        else
        {
            pkStage = AddTextureStage(NULL, 0);
            pkStage->GetTextureStageGroup()->SetStageState(
                D3DTSS_COLOROP, D3DTOP_SELECTARG1);
            pkStage->GetTextureStageGroup()->SetStageState(
                D3DTSS_ALPHAOP, D3DTOP_SELECTARG1);
        }

        ClosePass(pkBaseMap);
    }

    return 0;
}

// Name src: Gamebryo 1.2.2.6. Args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x0076D360 XB1.2.1 0x829D7E78 PC1.2 0x008A6050 PC1.1 0x006D1F90 PC1.0 0x006D1F90 XB1.0 ?.
UInt32 NiD3DDefaultShader::UpdatePipeline(NiGeometry* pkGeometry, const NiSkinInstance* pkSkin, NiGeometryData::RendererData* pkRendererData, const NiPropertyState* pkState, const NiDynamicEffectState* pkEffects, const NiTransform& kWorld, const NiBound& kWorldBound)
{
    // Clear out values from the last run
    ResetPasses();

    NiGeometryBufferData* pkBuffData = (NiGeometryBufferData*)pkRendererData;
    return ConstructPipeline(pkGeometry, pkSkin, pkBuffData, pkState, 
        pkEffects, kWorld, kWorldBound);
}

// Name src: Gamebryo 1.2.2.6. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x0076C7D0 XB1.2.1 ? PC1.2 0x008A5790 PC1.1 0x006D1470 PC1.0 0x006D1440 XB1.0 ?.
UInt32 NiD3DDefaultShader::PostProcessPipeline(NiGeometry* pkGeometry, const NiSkinInstance* pkSkin, NiGeometryData::RendererData* pkRendererData, const NiPropertyState* pkState, const NiDynamicEffectState* pkEffects, const NiTransform& kWorld, const NiBound& kWorldBound)
{
    // Restore lighting state in case lighting needs to be disabled
#if !defined(_XENON)
    m_pkD3DRenderState->SetRenderState(D3DRS_LIGHTING, m_uiOldLightingValue);
#endif  //#if !defined(_XENON)

    return NiD3DShader::PostProcessPipeline(pkGeometry, pkSkin, 
        pkRendererData, pkState, pkEffects, kWorld, kWorldBound);
}

// FUNCTION PC1.2.1 0x0076D040 XB1.2.1 0x829D7A30 PC1.2 0x008A5D30 PC1.1 0x006D1C80 PC1.0 0x006D1C80 XB1.0 ?.
NiD3DDefaultShader::NiD3DDefaultShader() :
    m_peFogPassArray(0),
    m_uiFogPassArraySize(0),
    m_pkLastState(NULL)
{
}

// Name src: EXE.
// FUNCTION PC1.2.1 0x0076C960 XB1.2.1 0x829D7538 PC1.2 0x008A58A0 PC1.1 0x006D15F0 PC1.0 0x006D15F0 XB1.0 ?.
// FUNCTION PC1.2.1 0x0076C760 XB1.2.1 0x829D7408 PC1.2 0x008A5740 PC1.1 0x006D1410 PC1.0 0x006D13E0 XB1.0 ?.
NiD3DDefaultShader::~NiD3DDefaultShader()
{
    operator delete(m_peFogPassArray);
}

// Name src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 F0x0060D0A0 XB1.2.1 ? PC1.2 F0x009569D0 PC1.1 F0x005287E0 PC1.0 F0x00463110 XB1.0 ?.
void NiD3DDefaultShader::NextFrame()
{
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (restructured).
// FUNCTION PC1.2.1 0x0076C820 XB1.2.1 0x829D75A0 PC1.2 0x008A57E0 PC1.1 0x006D14C0 PC1.0 0x006D1490 XB1.0 ?.
void NiD3DDefaultShader::PackTextureTransform(const NiMatrix3& kTexMatrix, NiD3DTextureStage* pkStage)
{
    D3DMATRIX& kMat = pkStage->m_kTextureTransformation;

    pkStage->m_bTextureTransform = true;
    pkStage->m_pkTextureStageGroup->SetStageState(
        D3DTSS_TEXTURETRANSFORMFLAGS, D3DTTFF_COUNT2, false);
    kMat._11 = kTexMatrix.GetEntry(0, 0);
    kMat._21 = kTexMatrix.GetEntry(0, 1);
    kMat._31 = kTexMatrix.GetEntry(0, 2);
    kMat._41 = 0.0f;
    kMat._12 = kTexMatrix.GetEntry( 1,0 ); 
    kMat._22 = kTexMatrix.GetEntry( 1,1 ); 
    kMat._32 = kTexMatrix.GetEntry( 1,2 ); 
    kMat._42 = 0.0f;
    kMat._13 = kMat._23 = kMat._33 = kMat._43 = 0.0f;
    kMat._14 = kMat._24 = kMat._34 = kMat._44 = 0.0f;
}

// Name & args & locals src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x0076CEF0 XB1.2.1 0x829D7918 PC1.2 0x008A5BE0 PC1.1 0x006D1AB0 PC1.0 0x006D1AB0 XB1.0 ?.
void NiD3DDefaultShader::ClosePass(const NiTexturingProperty::Map* pkBaseMap)
{
    if (m_spCurrentPass == NULL)
        return;

    if (m_bBaseTextureAlphaNeeded && pkBaseMap != NULL)
    {
        unsigned short usTextureSet = pkBaseMap->GetTextureIndex();
        if (usTextureSet > m_uiMaxTextureIndex)
            usTextureSet = m_uiMaxTextureIndex;
        NiD3DTextureStage* pkAlpha = AddTextureStage(pkBaseMap,
            usTextureSet);

        if (pkAlpha)
        {
            pkAlpha->m_pkTextureStageGroup->SetStageState(D3DTSS_COLOROP,
                D3DTOP_SELECTARG2, false);
            if (m_bBaseTextureAlphaNeeded)
            {
                pkAlpha->m_pkTextureStageGroup->SetStageState(
                    D3DTSS_ALPHAOP, D3DTOP_MODULATE, false);
                pkAlpha->m_pkTextureStageGroup->SetStageState(
                    D3DTSS_ALPHAARG2, D3DTA_DIFFUSE, false);
            }
            else
            {
                pkAlpha->m_pkTextureStageGroup->SetStageState(
                    D3DTSS_ALPHAOP, D3DTOP_SELECTARG1, false);
            }
        }
    }

    m_spCurrentPass = NULL;

    m_uiRemainingStages = 0;
    m_uiRemainingTextures = 0;

    m_uiPassCount++;
}

#if !defined(XENON) && OBLIVION_VERSION >= OBLIVION_1_2_0214
// 1.2 change: moved out of line; before 1.2 it is an inline in NiD3DTextureStage.h.
// Name src: Gamebryo 1.2.2.6. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x0076C910 XB1.2.1 - PC1.2 0x007BD6D0 PC1.1 0x006D15A0 PC1.0 0x006D15A0 XB1.0 -.
void NiD3DTextureStage::SetTexture(NiTexture* pkTexture)
{
    m_pkTexture = pkTexture;
}
#endif

// Name & args & locals src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x0076CA10 XB1.2.1 0x829D7650 PC1.2 0x008A5950 PC1.1 0x006D16A0 PC1.0 0x006D16A0 XB1.0 ?.
NiD3DTextureStage* NiD3DDefaultShader::AddTextureStage(const NiTexturingProperty::Map* pkMap, unsigned int uiIndex)
{
    // Check for room in pass
    if (m_spCurrentPass == NULL ||
        m_spCurrentPass->CheckFreeStages(1, (pkMap == NULL ? 0 : 1)) == false)
    {
        return NULL;
    }

    NiPointer<NiD3DTextureStage> spStage = NiD3DTextureStage::CreateNewStage();
    NiD3DTextureStage* pkStage = spStage;
    pkStage->m_pkTextureStageGroup->SetStageState(D3DTSS_RESULTARG, D3DTA_CURRENT, false);

    if (pkMap == NULL || pkMap->GetTexture() == NULL)
    {
        pkStage->m_pkTextureStageGroup->SetStageState(D3DTSS_COLOROP, D3DTOP_SELECTARG1, false);
        pkStage->m_pkTextureStageGroup->SetStageState(D3DTSS_COLORARG1, D3DTA_DIFFUSE, false);
        pkStage->m_pkTextureStageGroup->SetStageState(D3DTSS_COLORARG2, D3DTA_CURRENT, false);
        if (m_bVertexColorAlphaNeeded)
        {
            pkStage->m_pkTextureStageGroup->SetStageState(D3DTSS_ALPHAOP, D3DTOP_SELECTARG1, false);
            m_bVertexColorAlphaNeeded = false;
        }
        else
        {
            pkStage->m_pkTextureStageGroup->SetStageState(D3DTSS_ALPHAOP, D3DTOP_SELECTARG2, false);
        }
        pkStage->m_pkTextureStageGroup->SetStageState(D3DTSS_ALPHAARG1, D3DTA_DIFFUSE, false);
        pkStage->m_pkTextureStageGroup->SetStageState(D3DTSS_ALPHAARG2, D3DTA_CURRENT, false);

        if (m_uiRemainingTextures != 0)
            m_uiRemainingTextures--;
    }
    else
    {
        NiTexture* pkTex = pkMap->GetTexture();
        assert(pkTex);
        pkStage->SetTexture(pkTex);

        pkStage->m_pkTextureStageGroup->SetStageState(D3DTSS_TEXCOORDINDEX, uiIndex, false);
        pkStage->m_pkTextureStageGroup->SetStageState(D3DTSS_COLOROP, D3DTOP_SELECTARG1, false);
        pkStage->m_pkTextureStageGroup->SetStageState(D3DTSS_COLORARG1, D3DTA_TEXTURE, false);
        pkStage->m_pkTextureStageGroup->SetStageState(D3DTSS_COLORARG2, D3DTA_CURRENT, false);
        pkStage->m_pkTextureStageGroup->SetStageState(D3DTSS_ALPHAOP, D3DTOP_SELECTARG2, false);
        pkStage->m_pkTextureStageGroup->SetStageState(D3DTSS_ALPHAARG1, D3DTA_TEXTURE, false);
        if (m_bVertexColorAlphaNeeded)
        {
            pkStage->m_pkTextureStageGroup->SetStageState(D3DTSS_ALPHAARG2, D3DTA_DIFFUSE, false);
            m_bVertexColorAlphaNeeded = false;
        }
        else
        {
            pkStage->m_pkTextureStageGroup->SetStageState(D3DTSS_ALPHAARG2, D3DTA_CURRENT, false);
        }

        pkStage->SetFilterMode(pkMap->GetFilterMode());
        pkStage->SetClampMode(pkMap->GetClampMode());

        NiTextureTransform* pkTexTransform = 
            ((NiTexturingProperty::Map*)pkMap)->GetTextureTransform();
        // Check pointer, not value
        if (pkTexTransform == NULL)
        {
            pkStage->m_bTextureTransform = false;
            pkStage->m_pkTextureStageGroup->SetStageState(D3DTSS_TEXTURETRANSFORMFLAGS, D3DTTFF_DISABLE, false);
        }
        else
        {
            PackTextureTransform(*pkTexTransform->GetMatrix(), pkStage);
        }
        m_uiRemainingTextures--;
    }

    m_uiRemainingStages--;

    m_spCurrentPass->AppendStage(pkStage);

    return pkStage;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (restructured).
// FUNCTION PC1.2.1 0x0076D0A0 XB1.2.1 0x829D7A80 PC1.2 0x008A5D90 PC1.1 0x006D1CA0 PC1.0 0x006D1CA0 XB1.0 ?.
void NiD3DDefaultShader::OpenNewPass(D3DBLEND eSrcBlend, D3DBLEND eDestBlend, bool bReturnBaseTextureAlpha, bool bReturnVertexColorAlpha)
{
    if (m_spCurrentPass != NULL)
        return;

    m_spCurrentPass = NiD3DPass::CreateNewPass();
    // Oblivion addition: every default-shader pass writes RGB only (0x76D0A0).
    m_spCurrentPass->SetRenderState(D3DRS_COLORWRITEENABLE,
        D3DCOLORWRITEENABLE_RED | D3DCOLORWRITEENABLE_GREEN |
        D3DCOLORWRITEENABLE_BLUE, true);
    m_kPasses.SetAtGrow(m_uiPassCount, m_spCurrentPass);

    if (m_uiPassCount != 0)
    {
        if (eSrcBlend == D3DBLEND_ONE && eDestBlend == D3DBLEND_ZERO)
        {
            m_spCurrentPass->SetRenderState(D3DRS_ALPHABLENDENABLE, FALSE, 
                true);
        }
        else
        {
            m_spCurrentPass->SetRenderState(D3DRS_SRCBLEND, eSrcBlend);
            m_spCurrentPass->SetRenderState(D3DRS_DESTBLEND, eDestBlend);
            m_spCurrentPass->SetRenderState(D3DRS_ALPHABLENDENABLE, TRUE, 
                true);
        }
    }

    m_bBaseTextureAlphaNeeded = bReturnBaseTextureAlpha;
    m_bVertexColorAlphaNeeded = bReturnVertexColorAlpha;
    m_uiRemainingStages = NiD3DPass::ms_uiMaxTextureBlendStages;
    m_uiRemainingTextures = NiD3DPass::ms_uiMaxSimultaneousTextures;

    if (m_bBaseTextureAlphaNeeded)
    {
        m_uiRemainingStages--;
        m_uiRemainingTextures--;
    }
}

// Quick decals are gone from this Gamebryo version; the setter is kept as a no-op.
// Name & args src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 F0x0068F970 XB1.2.1 ? PC1.2 F0x0060CEB0 PC1.1 F0x004C06E0 PC1.0 F0x00465800 XB1.0 ?.
void NiD3DDefaultShader::UseQuickDecals(bool bQuickDecals)
{
}
