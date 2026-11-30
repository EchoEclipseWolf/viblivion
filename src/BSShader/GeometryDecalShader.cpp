// File src: FNV PDB (d:/_fallout3/platforms/common/code/bsshader/geometrydecalshader.cpp).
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
#include "BSShader/GeometryDecalShaderProperty.h"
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
#include "BSShader/SkinShader.h"
#include "BSShader/SkyShader.h"
#include "BSShader/SpeedTreeBranchShader.h"
#include "BSShader/SpeedTreeFrondShader.h"
#include "BSShader/SpeedTreeLeafShader.h"
#include "BSShader/TallGrassShader.h"
#include "BSShader/WaterShader.h"
#include "BSShader/WaterShaderDisplacement.h"
#include "BSShader/WaterShaderHeightMap.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DPass.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DSCM_Pixel.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DSCM_Vertex.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DShader.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DShaderConstantMap.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DShaderConstantMapEntry.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DTextureStage.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiGeometry.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSmartPointer.h"
#include "Types.h"

// FUNCTION PC1.2.1 0x00805F00 XB1.2.1 0x8271F8A0 PC1.2 0x00815450 PC1.1 0x008A3A20 PC1.0 0x008A2EC0 XB1.0 ?.

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00805070 XB1.2.1 ? PC1.2 0x008145E0 PC1.1 0x00806DA0 PC1.0 0x008A1FA0 XB1.0 ?.
SInt32 GeometryDecalShader::GetShaderType()
{
    return 0x17;
}

// INIT PC1.2.1 0x00A11DB0 XB1.2.1 ? PC1.2 0x00A05380 PC1.1 0x009EE9B0 PC1.0 0x009DD360 XB1.0 ?.
// DEST PC1.2.1 0x00A27970 XB1.2.1 ? PC1.2 0x00A27010 PC1.1 0x009FB430 PC1.0 0x009E9DC0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B47604 XB1.2.1 ? PC1.2 0x00BA3184 PC1.1 0x00B6D584 PC1.0 0x00B538FC XB1.0 ?. Name src: FNV PDB
NiPointer<NiDX9ShaderDeclaration> GeometryDecalShader::spShaderDecl;

// INIT PC1.2.1 0x00A11DC0 XB1.2.1 ? PC1.2 0x00A05390 PC1.1 0x009EE9C0 PC1.0 0x009DD370 XB1.0 ?.
// DEST PC1.2.1 0x00A279A0 XB1.2.1 ? PC1.2 0x00A27040 PC1.1 0x009FB460 PC1.0 0x009E9DF0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B47608 XB1.2.1 ? PC1.2 0x00BA3188 PC1.1 0x00B6D590 PC1.0 0x00B53908 XB1.0 ?. Name src: FNV PDB
NiPointer<NiDX9ShaderDeclaration> GeometryDecalShader::spSkinnedShaderDecl;

// INIT PC1.2.1 0x00A11DD0 XB1.2.1 ? PC1.2 0x00A053A0 PC1.1 0x009EE9D0 PC1.0 0x009DD380 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B475FC XB1.2.1 ? PC1.2 0x00BA317C PC1.1 0x00B6D588 PC1.0 0x00B53900 XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(GeometryDecalShader, NiD3DDefaultShader);

// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x00805D60 XB1.2.1 0x8271EAB8 PC1.2 0x008152B0 PC1.1 0x008A3890 PC1.0 0x008A2D30 XB1.0 ?.
void GeometryDecalShader::ClearPassStages()
{
    for (UInt32 i = 0; i < 2; ++i)
        ClearPass(aspPasses7C[i]);
}

// Configures the two decal passes with their stages, shaders and render states.
// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x00805740 XB1.2.1 0x8271F228 PC1.2 0x00814C90 PC1.1 0x008A3260 PC1.0 0x008A2700 XB1.0 ?.
void GeometryDecalShader::PresetPasses()
{
    NiD3DPassPtr pPass;
    NiPointer<NiD3DTextureStage> spStage;
    {
        pPass = aspPasses7C[0];
        if (pPass->GetStageCount() < 2)
        {
            spStage = NiD3DTextureStage::CreateNewStage();
            BSShader::SetupDefaultStage(spStage, 0, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
            pPass->AppendStage(spStage);
            spStage = NiD3DTextureStage::CreateNewStage();
            BSShader::SetupDefaultStage(spStage, 1, D3DTADDRESS_CLAMP, D3DTEXF_LINEAR);
            pPass->AppendStage(spStage);
        }
        pPass->m_spVertexShader = (NiD3DVertexShader*)aspVertexShaders[0];
        pPass->m_spPixelShader = (NiD3DPixelShader*)aspPixelShaders[0];
    if (!pPass->m_pkRenderStateGroup)
        pPass->m_pkRenderStateGroup = NiD3DRenderStateGroup::GetFreeRenderStateGroup();
    pPass->m_pkRenderStateGroup->SetRenderState(D3DRS_COLORWRITEENABLE, 15, false);
    if (!pPass->m_pkRenderStateGroup)
        pPass->m_pkRenderStateGroup = NiD3DRenderStateGroup::GetFreeRenderStateGroup();
    pPass->m_pkRenderStateGroup->SetRenderState(D3DRS_ALPHABLENDENABLE, 1, false);
    if (!pPass->m_pkRenderStateGroup)
        pPass->m_pkRenderStateGroup = NiD3DRenderStateGroup::GetFreeRenderStateGroup();
    pPass->m_pkRenderStateGroup->SetRenderState(D3DRS_SRCBLEND, D3DBLEND_DESTCOLOR, false);
    if (!pPass->m_pkRenderStateGroup)
        pPass->m_pkRenderStateGroup = NiD3DRenderStateGroup::GetFreeRenderStateGroup();
    pPass->m_pkRenderStateGroup->SetRenderState(D3DRS_DESTBLEND, D3DBLEND_INVSRCALPHA, false);
#ifdef XENON
    if (!pPass->m_pkRenderStateGroup)
        pPass->m_pkRenderStateGroup = NiD3DRenderStateGroup::GetFreeRenderStateGroup();
    pPass->m_pkRenderStateGroup->SetRenderState(D3DRS_HIGHPRECISIONBLENDENABLE, 1, false);
#endif
    if (!pPass->m_pkRenderStateGroup)
        pPass->m_pkRenderStateGroup = NiD3DRenderStateGroup::GetFreeRenderStateGroup();
    pPass->m_pkRenderStateGroup->SetRenderState(D3DRS_ALPHATESTENABLE, 1, false);
    if (!pPass->m_pkRenderStateGroup)
        pPass->m_pkRenderStateGroup = NiD3DRenderStateGroup::GetFreeRenderStateGroup();
    pPass->m_pkRenderStateGroup->SetRenderState(D3DRS_ALPHAFUNC, D3DCMP_GREATER, false);
    if (!pPass->m_pkRenderStateGroup)
        pPass->m_pkRenderStateGroup = NiD3DRenderStateGroup::GetFreeRenderStateGroup();
    pPass->m_pkRenderStateGroup->SetRenderState(D3DRS_ALPHAREF, 0, false);
    if (!pPass->m_pkRenderStateGroup)
        pPass->m_pkRenderStateGroup = NiD3DRenderStateGroup::GetFreeRenderStateGroup();
    pPass->m_pkRenderStateGroup->SetRenderState(D3DRS_ZENABLE, 1, false);
    if (!pPass->m_pkRenderStateGroup)
        pPass->m_pkRenderStateGroup = NiD3DRenderStateGroup::GetFreeRenderStateGroup();
    pPass->m_pkRenderStateGroup->SetRenderState(D3DRS_ZFUNC, BS_ZFUNC_LESSEQUAL, false);
    if (!pPass->m_pkRenderStateGroup)
        pPass->m_pkRenderStateGroup = NiD3DRenderStateGroup::GetFreeRenderStateGroup();
    pPass->m_pkRenderStateGroup->SetRenderState(D3DRS_ZWRITEENABLE, 0, false);
    if (!pPass->m_pkRenderStateGroup)
        pPass->m_pkRenderStateGroup = NiD3DRenderStateGroup::GetFreeRenderStateGroup();
    pPass->m_pkRenderStateGroup->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    }
    {
        pPass = aspPasses7C[1];
        if (pPass->GetStageCount() < 2)
        {
            spStage = NiD3DTextureStage::CreateNewStage();
            BSShader::SetupDefaultStage(spStage, 0, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
            pPass->AppendStage(spStage);
            spStage = NiD3DTextureStage::CreateNewStage();
            BSShader::SetupDefaultStage(spStage, 1, D3DTADDRESS_CLAMP, D3DTEXF_LINEAR);
            pPass->AppendStage(spStage);
        }
        pPass->m_spVertexShader = (NiD3DVertexShader*)aspVertexShaders[1];
        pPass->m_spPixelShader = (NiD3DPixelShader*)aspPixelShaders[1];
    if (!pPass->m_pkRenderStateGroup)
        pPass->m_pkRenderStateGroup = NiD3DRenderStateGroup::GetFreeRenderStateGroup();
    pPass->m_pkRenderStateGroup->SetRenderState(D3DRS_COLORWRITEENABLE, 15, false);
    if (!pPass->m_pkRenderStateGroup)
        pPass->m_pkRenderStateGroup = NiD3DRenderStateGroup::GetFreeRenderStateGroup();
    pPass->m_pkRenderStateGroup->SetRenderState(D3DRS_ALPHABLENDENABLE, 1, false);
    if (!pPass->m_pkRenderStateGroup)
        pPass->m_pkRenderStateGroup = NiD3DRenderStateGroup::GetFreeRenderStateGroup();
    pPass->m_pkRenderStateGroup->SetRenderState(D3DRS_SRCBLEND, D3DBLEND_DESTCOLOR, false);
    if (!pPass->m_pkRenderStateGroup)
        pPass->m_pkRenderStateGroup = NiD3DRenderStateGroup::GetFreeRenderStateGroup();
    pPass->m_pkRenderStateGroup->SetRenderState(D3DRS_DESTBLEND, D3DBLEND_INVSRCALPHA, false);
#ifdef XENON
    if (!pPass->m_pkRenderStateGroup)
        pPass->m_pkRenderStateGroup = NiD3DRenderStateGroup::GetFreeRenderStateGroup();
    pPass->m_pkRenderStateGroup->SetRenderState(D3DRS_HIGHPRECISIONBLENDENABLE, 1, false);
#endif
    if (!pPass->m_pkRenderStateGroup)
        pPass->m_pkRenderStateGroup = NiD3DRenderStateGroup::GetFreeRenderStateGroup();
    pPass->m_pkRenderStateGroup->SetRenderState(D3DRS_ALPHATESTENABLE, 1, false);
    if (!pPass->m_pkRenderStateGroup)
        pPass->m_pkRenderStateGroup = NiD3DRenderStateGroup::GetFreeRenderStateGroup();
    pPass->m_pkRenderStateGroup->SetRenderState(D3DRS_ALPHAFUNC, D3DCMP_GREATER, false);
    if (!pPass->m_pkRenderStateGroup)
        pPass->m_pkRenderStateGroup = NiD3DRenderStateGroup::GetFreeRenderStateGroup();
    pPass->m_pkRenderStateGroup->SetRenderState(D3DRS_ALPHAREF, 0, false);
    if (!pPass->m_pkRenderStateGroup)
        pPass->m_pkRenderStateGroup = NiD3DRenderStateGroup::GetFreeRenderStateGroup();
    pPass->m_pkRenderStateGroup->SetRenderState(D3DRS_ZENABLE, 1, false);
    if (!pPass->m_pkRenderStateGroup)
        pPass->m_pkRenderStateGroup = NiD3DRenderStateGroup::GetFreeRenderStateGroup();
    pPass->m_pkRenderStateGroup->SetRenderState(D3DRS_ZFUNC, BS_ZFUNC_LESSEQUAL, false);
    if (!pPass->m_pkRenderStateGroup)
        pPass->m_pkRenderStateGroup = NiD3DRenderStateGroup::GetFreeRenderStateGroup();
    pPass->m_pkRenderStateGroup->SetRenderState(D3DRS_ZWRITEENABLE, 0, false);
    if (!pPass->m_pkRenderStateGroup)
        pPass->m_pkRenderStateGroup = NiD3DRenderStateGroup::GetFreeRenderStateGroup();
    pPass->m_pkRenderStateGroup->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    }
}

// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x00805D40 XB1.2.1 0x8271F860 PC1.2 0x00815290 PC1.1 0x008A3870 PC1.0 0x008A2D10 XB1.0 ?.
void GeometryDecalShader::ReloadShaders()
{
    LoadShaders();
    PresetPasses();
}

// GLOBAL PC1.2.1 0x00B42E8C XB1.2.1 ? PC1.2 0x00B9E9CC PC1.1 0x00B68E28 PC1.0 0x00B4F170 XB1.0 ?. Name src: inferred
extern void (*g_pfnShaderLog)(const char*, ...);

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x00805F20 XB1.2.1 0x8271F8F0 PC1.2 0x00815470 PC1.1 0x008A3A40 PC1.0 0x008A2EE0 XB1.0 ?.
UInt32 GeometryDecalShader::UpdatePipeline(NiGeometry* apGeometry, const NiSkinInstance* apSkin, NiGeometryData::RendererData* apRendererData, const NiPropertyState* apState, const NiDynamicEffectState* apEffects, const NiTransform& arWorld, const NiBound& arWorldBound)
{
    BSShaderProperty* pProperty = (BSShaderProperty*)apState->GetShade();
    BSShaderLightingProperty* pOwner = (BSShaderLightingProperty*)((!pProperty ? false : pProperty->GetShaderPropertyType() == 3) ? pProperty : 0);
    ResetPasses();
    UInt32 uiSkinned = apSkin != 0;
    NiD3DPass* pPass = aspPasses7C[uiSkinned];
    DECAL_DATA* pDecal = pOwner->GetFirstDecal();
    switch (uiSkinned)
    {
    case 1:
        spWorldViewProjEntry->m_bActive = false;
        spSkinWorldViewProjEntry->m_bActive = true;
        spBoneMatrix3Entry->m_bActive = true;
        break;
    default:
        spWorldViewProjEntry->m_bActive = true;
        spSkinWorldViewProjEntry->m_bActive = false;
        spBoneMatrix3Entry->m_bActive = false;
        break;
    }
    m_spVertexConstantMap->SortByEnabled();
    switch (pDecal->cSubTexture)
    {
    case 0:
        g_afDecalOffset[0] = NiColorA(0.0f, 0.5f, 0.0f, 0.5f);
        break;
    case 1:
        g_afDecalOffset[0] = NiColorA(0.5f, 0.5f, 0.0f, 0.5f);
        break;
    case 2:
        g_afDecalOffset[0] = NiColorA(0.0f, 0.5f, 0.5f, 0.5f);
        break;
    case 3:
        g_afDecalOffset[0] = NiColorA(0.5f, 0.5f, 0.5f, 0.5f);
        break;
    default:
        if (g_pfnShaderLog)
            g_pfnShaderLog("Invalid sub texture in decal", 0);
        break;
    }
    g_afDecalCount[0] = 1.0f;
    g_akDecalFade[0].r = 1.0f - pow(pDecal->fTimer, 10);
    if (apSkin)
        m_spShaderDecl = (NiDX9ShaderDeclaration*)GeometryDecalShader::spSkinnedShaderDecl;
    else
        m_spShaderDecl = (NiDX9ShaderDeclaration*)GeometryDecalShader::spShaderDecl;
    NiTexture* pTexture = *(NiTexture**)pOwner->GetFirstDecal();
    pPass->GetStage(1)->m_pkTexture = pTexture;
    m_kPasses.SetAt(m_uiPassCount, NiD3DPassPtr(pPass));
    m_uiPassCount++;
    return 0;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x00806490 XB1.2.1 0x8271FE80 PC1.2 0x008159E0 PC1.1 0x008A3FC0 PC1.0 0x008A3460 XB1.0 ?.
bool GeometryDecalShader::SetupGeometry(NiGeometry* apGeometry)
{
    BSShaderProperty* pProperty = (BSShaderProperty*)apGeometry->GetProperty(NiProperty::SHADE);
    int iMatch = 0;
    if (pProperty)
        iMatch = pProperty->GetShaderPropertyType() == 3;
    if (!iMatch)
    {
        if (pProperty)
        {
            apGeometry->RemoveProperty(4);
        }
        BSShaderProperty* pNew = new GeometryDecalShaderProperty;
        apGeometry->AttachProperty(pNew);
        if (!pNew->SetupGeometry(apGeometry))
        {
            apGeometry->DetachProperty(pNew);
            return false;
        }
    }
    return true;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x008052C0 XB1.2.1 0x8271EEA8 PC1.2 0x00814810 PC1.1 0x008A2E00 PC1.0 0x008A22A0 XB1.0 ?.
UInt32 GeometryDecalShader::SetupTransformations(NiGeometry* geometry, const NiSkinInstance* skin, const NiSkinPartition::Partition* partition, NiGeometryData::RendererData* rendererData, const NiPropertyState* state, const NiDynamicEffectState* effects, const NiTransform& world, const NiBound& worldBound)
{
    if (skin)
    {
        if (!partition)
            return 0;
        if (m_uiCurrentPass == 0)
            BSShaderManager::pRenderer->CalculateBoneMatrices((NiSkinInstance*)skin, world, false, 3, true);
        m_pkD3DRenderState->SetBoneCount(partition->m_usBonesPerVertex);
    }
    m_pkD3DRenderer->SetModelTransform(world, false);
    return 0;
}

// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x00805080 XB1.2.1 0x8271E7C8 PC1.2 0x008145F0 PC1.1 0x008A2B10 PC1.0 0x008A1FB0 XB1.0 ?.
void GeometryDecalShader::CreateConstantMaps()
{
    if (m_spPixelConstantMap == 0)
    {
        m_spPixelConstantMap = new NiD3DSCM_Pixel((NiD3DRenderer*)m_pkD3DRenderer);
        m_spPixelConstantMap->AddEntry("Decal Offset", 0x10000007, 0, 0xF, 1, "", 0x10, 4, g_afDecalOffset, false);
        m_spPixelConstantMap->AddEntry("Decal Count", 0x10000007, 0, 0xE, 1, "", 0x10, 4, g_afDecalCount, false);
    }
    if (m_spVertexConstantMap == 0)
    {
        m_spVertexConstantMap = new NiD3DSCM_Vertex((NiD3DRenderer*)m_pkD3DRenderer);
        m_spVertexConstantMap->AddEntry("WorldViewProjTranspose", 0x20000009, 0, 0, 4, 0, 0, 0, 0, false);
        spWorldViewProjEntry = m_spVertexConstantMap->GetEntry("WorldViewProjTranspose");
        m_spVertexConstantMap->AddPredefinedEntry("SkinWorldViewProjTranspose", 0x20000009, 1, "");
        spSkinWorldViewProjEntry = m_spVertexConstantMap->GetEntry("SkinWorldViewProjTranspose");
        m_spVertexConstantMap->AddEntry("DecalCount", 0x10000007, 0, 0x1E, 1, "", 0x10, 4, g_afDecalCount, false);
        m_spVertexConstantMap->AddEntry("BoneMatrix3", 0x20000009, 0x80000, 0x2A, 0x18, 0, 0, 0, 0, false);
        spBoneMatrix3Entry = m_spVertexConstantMap->GetEntry("BoneMatrix3");
        m_spVertexConstantMap->AddEntry("decal fade", 0x10000007, 0, 0x1F, 1, "", 0x10, 4, &g_akDecalFade[0].r, false);
    }
}

// FUNCTION PC1.2.1 0x00805D90 XB1.2.1 0x8271EB00 PC1.2 0x008152E0 PC1.1 0x008A38C0 PC1.0 0x008A2D60 XB1.0 ?.
GeometryDecalShader::GeometryDecalShader()
{
    m_bUsesNiRenderState = true;
    spWorldViewProjEntry = 0;
    spSkinWorldViewProjEntry = 0;
    spBoneMatrix3Entry = 0;
    for (UInt32 i = 0; i < 2; ++i)
        aspPasses7C[i] = 0;
}

// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x00805670 XB1.2.1 0x8271F158 PC1.2 0x00814BC0 PC1.1 0x008A31A0 PC1.0 0x008A2640 XB1.0 ?.
bool GeometryDecalShader::LoadStagesAndPasses()
{
    for (UInt32 i = 0; i < 2; ++i)
        aspPasses7C[i] = NiD3DPass::CreateNewPass();
    PresetPasses();
    return true;
}

// FUNCTION PC1.2.1 0x00804DE0 XB1.2.1 0x8271EBB8 PC1.2 0x00814350 PC1.1 0x008A28A0 PC1.0 0x008A1D30 XB1.0 ?.
GeometryDecalShader::~GeometryDecalShader()
{
    spWorldViewProjEntry = 0;
    spSkinWorldViewProjEntry = 0;
    spBoneMatrix3Entry = 0;
    for (UInt32 i = 0; i < 2; i++)
    {
        aspPasses7C[i] = 0;
        aspVertexShaders[i] = 0;
        aspPixelShaders[i] = 0;
    }
    GeometryDecalShader::spShaderDecl = 0;
    GeometryDecalShader::spSkinnedShaderDecl = 0;
}

// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x00805320 XB1.2.1 0x8271EF30 PC1.2 0x00814870 PC1.1 0x008A2E60 PC1.0 0x008A2300 XB1.0 ?.
void GeometryDecalShader::LoadShaders()
{
    BSShader::tshader kVertex;
    kVertex.pFilename = "lighting\\2x\\v\\decal.v.hlsl";
    kVertex.pMacros[0].Name = "DECAL";
    kVertex.pMacros[0].Definition = "";
    kVertex.pMacros[1].Name = "GEOMDECAL";
    kVertex.pMacros[1].Definition = "";
    kVertex.pMacros[2].Name = "MAXDECALS";
    kVertex.pMacros[2].Definition = "1";
    kVertex.pMacros[3].Name = 0;
    memset(&kVertex.pMacros[3].Definition, 0, BSSHADER_MACRO_TAIL(3, Definition));
    char ptempFName[0x104];
    char pcacheFName
[0x104];
    BSShader::MakePath(kVertex.pFilename, ptempFName);
    sprintf(pcacheFName
, "GDECAL.vso");
    aspVertexShaders[0] = BSShader::CompileVertexShaderHLSL(ptempFName, kVertex.pMacros, "vs_1_1", pcacheFName
, 0, 0);
    BSShader::tshader kSkinVertex;
    kSkinVertex.pFilename = "lighting\\2x\\v\\decal.v.hlsl";
    kSkinVertex.pMacros[0].Name = "DECAL";
    kSkinVertex.pMacros[0].Definition = "";
    kSkinVertex.pMacros[1].Name = "GEOMDECAL";
    kSkinVertex.pMacros[1].Definition = "";
    kSkinVertex.pMacros[2].Name = "MAXDECALS";
    kSkinVertex.pMacros[2].Definition = "1";
    kSkinVertex.pMacros[3].Name = "SKIN";
    kSkinVertex.pMacros[3].Definition = "";
    kSkinVertex.pMacros[4].Name = 0;
    memset(&kSkinVertex.pMacros[4].Definition, 0, BSSHADER_MACRO_TAIL(4, Definition));
    BSShader::MakePath(kSkinVertex.pFilename, ptempFName);
    sprintf(pcacheFName
, "GDECALS.vso");
    aspVertexShaders[1] = BSShader::CompileVertexShaderHLSL(ptempFName, kSkinVertex.pMacros, "vs_1_1", pcacheFName
, 0, 0);
    const char* pcProfile = "ps_1_3";
    if (BSShaderManager::eShaderLevel >= 2)
        pcProfile = "ps_2_0";
    BSShader::tshader kPixel;
    kPixel.pFilename = "lighting\\2x\\p\\decal.p.hlsl";
    kPixel.pMacros[0].Name = "DECAL";
    kPixel.pMacros[0].Definition = "";
    kPixel.pMacros[1].Name = "GEOMDECAL";
    kPixel.pMacros[1].Definition = "";
    kPixel.pMacros[2].Name = "MAXDECALS";
    kPixel.pMacros[2].Definition = "1";
    kPixel.pMacros[3].Name = 0;
    memset(&kPixel.pMacros[3].Definition, 0, BSSHADER_MACRO_TAIL(3, Definition));
    BSShader::MakePath(kPixel.pFilename, ptempFName);
    sprintf(pcacheFName
, "GDECAL.pso");
    aspPixelShaders[0] = BSShader::CompilePixelShaderHLSL(ptempFName, kPixel.pMacros, pcProfile, pcacheFName
, 0, 0);
    aspPixelShaders[1] = aspPixelShaders[0];
}

// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x00806210 XB1.2.1 0x8271FC48 PC1.2 0x00815760 PC1.1 0x008A3D60 PC1.0 0x008A3200 XB1.0 ?.
BSShaderManager::SDInfo* GeometryDecalShader::CreateShader()
{
    GeometryDecalShader* pshader;
    BSShaderManager::SDInfo* pPair = new BSShaderManager::SDInfo;
    GeometryDecalShader::spShaderDecl = NiDX9ShaderDeclaration::Create(BSShaderManager::pRenderer, 2, 1);
    pPair->spShaderDecl = (NiDX9ShaderDeclaration*)GeometryDecalShader::spShaderDecl;
    GeometryDecalShader::spSkinnedShaderDecl = NiDX9ShaderDeclaration::Create(BSShaderManager::pRenderer, 4, 1);
    pPair->spShaderDecl->SetEntry(0, 0, 0, 2, 0);
    pPair->spShaderDecl->SetEntry(1, 3, 3, 2, 0);
    GeometryDecalShader::spSkinnedShaderDecl->SetEntry(0, 0, 0, 2, 0);
    GeometryDecalShader::spSkinnedShaderDecl->SetEntry(1, 1, 1, 3, 0);
    GeometryDecalShader::spSkinnedShaderDecl->SetEntry(2, 2, 2, 4, 0);
    GeometryDecalShader::spSkinnedShaderDecl->SetEntry(3, 3, 3, 2, 0);
    NiObject* pDecl = (NiDX9ShaderDeclaration*)pPair->spShaderDecl;
    if (pDecl)
        pDecl->IsKindOf(&NiObject::ms_RTTI);
    pshader = new GeometryDecalShader;
    pshader->Initialize();
    pshader->LoadShaders();
    pshader->LoadStagesAndPasses();
    pshader->CreateConstantMaps();
    pshader->SetShaderDecl((NiD3DShaderDeclaration*)(NiDX9ShaderDeclaration*)pPair->spShaderDecl);
    pPair->spShader = pshader;
    return pPair;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x008052A0 XB1.2.1 0x826D1828 PC1.2 F0x00813390 PC1.1 F0x00891490 PC1.0 F0x008600C0 XB1.0 ?.
UInt32 GeometryDecalShader::PreProcessPipeline(NiGeometry* pkGeometry, const NiSkinInstance* pkSkin, NiGeometryData::RendererData* pkRendererData, const NiPropertyState* pkState, const NiDynamicEffectState* pkEffects, const NiTransform& kWorld, const NiBound& kWorldBound)
{
    m_pkD3DRenderState->ApplyWireframe((const NiWireframeProperty*)((NiPropertyState*)pkState)->GetAt(8));
    return 0;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 F0x007E2D40 XB1.2.1 ? PC1.2 F0x007EE570 PC1.1 F0x00886F90 PC1.0 F0x00888AF0 XB1.0 ?.
bool GeometryDecalShader::Initialize()
{
    return BSShader::Initialize();
}
