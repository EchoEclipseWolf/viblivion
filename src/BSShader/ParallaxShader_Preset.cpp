// File src: FNV PDB (d:/_fallout3/platforms/common/code/bsshader/parallaxshader_preset.cpp).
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
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DGeometryGroupManager.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DPass.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DRenderState.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DRenderStateGroup.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DShader.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DShaderConstantMap.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DTextureStage.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiDX9PixelFormat.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiDX9TextureManager.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiGeometryBufferData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAdditionalGeometryData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAlphaProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAVObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiBillboardNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCamera.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiColor.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiDepthStencilBuffer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiDynamicEffectState.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiFrustumPlanes.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiGeometry.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMaterialProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPixelData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPixelFormat.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPropertyState.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRenderer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRenderTargetGroup.h"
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
#include "Gamebryo2.0/CORELIBS/NiSystem/NiBinaryStream.h"
#include "Gamebryo2.0/CORELIBS/NiSystem/NiCriticalSection.h"
#include "Gamebryo2.0/CORELIBS/NiSystem/NiFile.h"
#include <math.h>
#include <new>
#include "Oblivion/BSFogProperty.h"
#include "Oblivion/Magic/MagicShaderHitEffect.h"
#include "SDK/BSMemory/MemoryHeap.h"
#include <stdio.h>
#include <stdlib.h>
#include "TESShared/FileIO/BSFile.h"
#include "TESShared/IOManager.h"
#include "TESShared/TESObjectREFR.h"
#include "TESShared/TESObjectTREE.h"
#include <windows.h>

// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x008649A0 XB1.2.1 0x8276E8D8 PC1.2 0x00873E00 PC1.1 0x0090BEC0 PC1.0 0x0090B9F0 XB1.0 ?.
bool ParallaxShader::LoadStagesAndPasses()
{
    for (UInt32 i = 0; i < 60; ++i)
        g_aspParallaxPasses[i] = NiD3DPass::CreateNewPass();
    PresetPasses();
    return true;
}

// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x00864950 XB1.2.1 0x8276E838 PC1.2 0x00873DB0 PC1.1 0x0090BE80 PC1.0 0x0090B9B0 XB1.0 ?.
void ParallaxShader::PresetPasses()
{
    PresetADPasses_2x();
    PresetADTPasses_2x();
    PresetADTSPasses_2x();
    PresetDiffusePtPasses_2x();
    PresetTexturePasses_2x();
    PresetSpecularPasses_2x();
}

// Builds the two shadow depth passes.
// Name & locals src: FNV PDB.
// FUNCTION PC1.2.1 0x008717B0 XB1.2.1 0x8277C750 PC1.2 0x00880C10 PC1.1 0x009192C0 PC1.0 0x00918DF0 XB1.0 ?.
void ParallaxShader::PresetTexturePasses_2x()
{
    NiPointer<NiD3DPass> sppass;
    NiPointer<NiD3DTextureStage> spstage;
    sppass = g_aspParallaxPasses[52];
    if (sppass->GetStageCount() < 1)
    {
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 0, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->AppendStage(spstage);
    }
    sppass->SetVertexShader(apkVertexShaders[0x1C]);
    sppass->SetPixelShader(apkPixelShaders[0x16]);
    sppass->SetRenderState(D3DRS_ALPHABLENDENABLE, 1, false);
    sppass->SetRenderState(D3DRS_SRCBLEND, D3DBLEND_DESTCOLOR, false);
    sppass->SetRenderState(D3DRS_DESTBLEND, D3DBLEND_ZERO, false);
    sppass->SetRenderState(D3DRS_ALPHATESTENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ZENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZFUNC, D3DCMP_EQUAL, false);
    sppass->SetRenderState(D3DRS_ZWRITEENABLE, 0, false);
    sppass->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    g_auiPassKey[BSSM_TEXTURE_Px] = 0x20002;
    g_auiPassValue[BSSM_TEXTURE_Px] = 0x100;
    sppass = g_aspParallaxPasses[53];
    if (sppass->GetStageCount() < 1)
    {
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 0, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->AppendStage(spstage);
    }
    sppass->SetVertexShader(apkVertexShaders[0x1D]);
    sppass->SetPixelShader(apkPixelShaders[0x16]);
    sppass->SetRenderState(D3DRS_ALPHABLENDENABLE, 1, false);
    sppass->SetRenderState(D3DRS_SRCBLEND, D3DBLEND_DESTCOLOR, false);
    sppass->SetRenderState(D3DRS_DESTBLEND, D3DBLEND_ZERO, false);
    sppass->SetRenderState(D3DRS_ALPHATESTENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ZENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZFUNC, D3DCMP_EQUAL, false);
    sppass->SetRenderState(D3DRS_ZWRITEENABLE, 0, false);
    sppass->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    g_auiPassKey[BSSM_TEXTURE_SPx] = 0x60008;
    g_auiPassValue[BSSM_TEXTURE_SPx] = 0x100;
}

// Builds the first sixteen parallax passes.
// Name & locals src: FNV PDB.
// FUNCTION PC1.2.1 0x00864A60 XB1.2.1 0x8276E9A8 PC1.2 0x00873EC0 PC1.1 0x0090BF70 PC1.0 0x0090BAA0 XB1.0 ?.
void ParallaxShader::PresetADPasses_2x()
{
    NiPointer<NiD3DPass> sppass;
    sppass = 0;
    NiPointer<NiD3DTextureStage> spstage;
    spstage = 0;
    sppass = g_aspParallaxPasses[0];
    if (sppass->GetStageCount() < 7)
    {
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 0, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->SetStage(0, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 1, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->SetStage(1, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 2, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->SetStage(2, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 3, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->SetStage(3, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 4, D3DTADDRESS_CLAMP, D3DTEXF_NONE);
        spstage->SetTexture(g_spAttenuationXY);
        sppass->SetStage(4, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 5, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->SetStage(5, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 6, D3DTADDRESS_CLAMP, D3DTEXF_NONE);
        sppass->SetStage(6, spstage);
    }
    sppass->SetVertexShader(apkVertexShaders[16]);
    sppass->SetPixelShader(apkPixelShaders[12]);
    sppass->SetRenderState(D3DRS_ALPHABLENDENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ALPHATESTENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ZENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZFUNC, BS_ZFUNC_LESSEQUAL, false);
    sppass->SetRenderState(D3DRS_ZWRITEENABLE, 1, false);
    sppass->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    g_auiPassKey[BSSM_AD2_Px] = 0x39082;
    g_auiPassValue[BSSM_AD2_Px] = 0x11c;
    sppass = g_aspParallaxPasses[1];
    if (sppass->m_uiStageCount < 7)
    {
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 0, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->SetStage(0, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 1, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->SetStage(1, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 2, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->SetStage(2, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 3, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->SetStage(3, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 4, D3DTADDRESS_CLAMP, D3DTEXF_NONE);
        spstage->SetTexture(g_spAttenuationXY);
        sppass->SetStage(4, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 5, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->SetStage(5, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 6, D3DTADDRESS_CLAMP, D3DTEXF_NONE);
        sppass->SetStage(6, spstage);
    }
    sppass->SetVertexShader(apkVertexShaders[16]);
    sppass->SetPixelShader(apkPixelShaders[13]);
    sppass->SetRenderState(D3DRS_ALPHABLENDENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ALPHATESTENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ZENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZFUNC, BS_ZFUNC_LESSEQUAL, false);
    sppass->SetRenderState(D3DRS_ZWRITEENABLE, 1, false);
    sppass->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    g_auiPassKey[BSSM_AD2_GPx] = 0x39082;
    g_auiPassValue[BSSM_AD2_GPx] = 0x19c;
    sppass = g_aspParallaxPasses[2];
    if (sppass->m_uiStageCount < 7)
    {
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 0, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->SetStage(0, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 1, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->SetStage(1, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 2, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->SetStage(2, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 3, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->SetStage(3, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 4, D3DTADDRESS_CLAMP, D3DTEXF_NONE);
        spstage->SetTexture(g_spAttenuationXY);
        sppass->SetStage(4, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 5, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->SetStage(5, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 6, D3DTADDRESS_CLAMP, D3DTEXF_NONE);
        sppass->SetStage(6, spstage);
    }
    sppass->SetVertexShader(apkVertexShaders[17]);
    sppass->SetPixelShader(apkPixelShaders[12]);
    sppass->SetRenderState(D3DRS_ALPHABLENDENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ALPHATESTENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ZENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZFUNC, BS_ZFUNC_LESSEQUAL, false);
    sppass->SetRenderState(D3DRS_ZWRITEENABLE, 1, false);
    sppass->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    g_auiPassKey[BSSM_AD2_SPx] = 0x79088;
    g_auiPassValue[BSSM_AD2_SPx] = 0x11c;
    sppass = g_aspParallaxPasses[3];
    if (sppass->m_uiStageCount < 7)
    {
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 0, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->SetStage(0, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 1, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->SetStage(1, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 2, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->SetStage(2, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 3, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->SetStage(3, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 4, D3DTADDRESS_CLAMP, D3DTEXF_NONE);
        spstage->SetTexture(g_spAttenuationXY);
        sppass->SetStage(4, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 5, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->SetStage(5, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 6, D3DTADDRESS_CLAMP, D3DTEXF_NONE);
        sppass->SetStage(6, spstage);
    }
    sppass->SetVertexShader(apkVertexShaders[17]);
    sppass->SetPixelShader(apkPixelShaders[13]);
    sppass->SetRenderState(D3DRS_ALPHABLENDENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ALPHATESTENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ZENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZFUNC, BS_ZFUNC_LESSEQUAL, false);
    sppass->SetRenderState(D3DRS_ZWRITEENABLE, 1, false);
    sppass->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    g_auiPassKey[BSSM_AD2_SGPx] = 0x79088;
    g_auiPassValue[BSSM_AD2_SGPx] = 0x19c;
    sppass = g_aspParallaxPasses[4];
    if (sppass->m_uiStageCount < 7)
    {
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 0, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->SetStage(0, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 1, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->SetStage(1, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 2, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->SetStage(2, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 3, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->SetStage(3, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 4, D3DTADDRESS_CLAMP, D3DTEXF_NONE);
        spstage->SetTexture(g_spAttenuationXY);
        sppass->SetStage(4, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 5, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->SetStage(5, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 6, D3DTADDRESS_CLAMP, D3DTEXF_NONE);
        sppass->SetStage(6, spstage);
    }
    sppass->SetVertexShader(apkVertexShaders[18]);
    sppass->SetPixelShader(apkPixelShaders[14]);
    sppass->SetRenderState(D3DRS_ALPHABLENDENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ALPHATESTENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ZENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZFUNC, BS_ZFUNC_LESSEQUAL, false);
    sppass->SetRenderState(D3DRS_ZWRITEENABLE, 1, false);
    sppass->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    g_auiPassKey[BSSM_AD2_PxShp] = 0x390f2;
    g_auiPassValue[BSSM_AD2_PxShp] = 0x11c;
    sppass = g_aspParallaxPasses[5];
    if (sppass->m_uiStageCount < 7)
    {
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 0, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->SetStage(0, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 1, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->SetStage(1, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 2, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->SetStage(2, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 3, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->SetStage(3, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 4, D3DTADDRESS_CLAMP, D3DTEXF_NONE);
        spstage->SetTexture(g_spAttenuationXY);
        sppass->SetStage(4, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 5, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->SetStage(5, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 6, D3DTADDRESS_CLAMP, D3DTEXF_NONE);
        sppass->SetStage(6, spstage);
    }
    sppass->SetVertexShader(apkVertexShaders[18]);
    sppass->SetPixelShader(apkPixelShaders[15]);
    sppass->SetRenderState(D3DRS_ALPHABLENDENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ALPHATESTENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ZENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZFUNC, BS_ZFUNC_LESSEQUAL, false);
    sppass->SetRenderState(D3DRS_ZWRITEENABLE, 1, false);
    sppass->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    g_auiPassKey[BSSM_AD2_GPxShp] = 0x390f2;
    g_auiPassValue[BSSM_AD2_GPxShp] = 0x19c;
    sppass = g_aspParallaxPasses[6];
    if (sppass->m_uiStageCount < 7)
    {
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 0, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->SetStage(0, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 1, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->SetStage(1, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 2, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->SetStage(2, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 3, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->SetStage(3, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 4, D3DTADDRESS_CLAMP, D3DTEXF_NONE);
        spstage->SetTexture(g_spAttenuationXY);
        sppass->SetStage(4, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 5, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->SetStage(5, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 6, D3DTADDRESS_CLAMP, D3DTEXF_NONE);
        sppass->SetStage(6, spstage);
    }
    sppass->SetVertexShader(apkVertexShaders[19]);
    sppass->SetPixelShader(apkPixelShaders[14]);
    sppass->SetRenderState(D3DRS_ALPHABLENDENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ALPHATESTENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ZENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZFUNC, BS_ZFUNC_LESSEQUAL, false);
    sppass->SetRenderState(D3DRS_ZWRITEENABLE, 1, false);
    sppass->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    g_auiPassKey[BSSM_AD2_SPxShp] = 0x790f8;
    g_auiPassValue[BSSM_AD2_SPxShp] = 0x11c;
    sppass = g_aspParallaxPasses[7];
    if (sppass->m_uiStageCount < 7)
    {
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 0, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->SetStage(0, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 1, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->SetStage(1, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 2, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->SetStage(2, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 3, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->SetStage(3, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 4, D3DTADDRESS_CLAMP, D3DTEXF_NONE);
        spstage->SetTexture(g_spAttenuationXY);
        sppass->SetStage(4, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 5, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->SetStage(5, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 6, D3DTADDRESS_CLAMP, D3DTEXF_NONE);
        sppass->SetStage(6, spstage);
    }
    sppass->SetVertexShader(apkVertexShaders[19]);
    sppass->SetPixelShader(apkPixelShaders[15]);
    sppass->SetRenderState(D3DRS_ALPHABLENDENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ALPHATESTENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ZENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZFUNC, BS_ZFUNC_LESSEQUAL, false);
    sppass->SetRenderState(D3DRS_ZWRITEENABLE, 1, false);
    sppass->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    g_auiPassKey[BSSM_AD2_SPxShp] = 0x790f8;
    g_auiPassValue[BSSM_AD2_SPxShp] = 0x19c;
    sppass = g_aspParallaxPasses[8];
    if (sppass->m_uiStageCount < 7)
    {
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 0, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->SetStage(0, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 1, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->SetStage(1, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 2, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->SetStage(2, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 3, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->SetStage(3, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 4, D3DTADDRESS_CLAMP, D3DTEXF_NONE);
        spstage->SetTexture(g_spAttenuationXY);
        sppass->SetStage(4, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 5, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->SetStage(5, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 6, D3DTADDRESS_CLAMP, D3DTEXF_NONE);
        sppass->SetStage(6, spstage);
    }
    sppass->SetVertexShader(apkVertexShaders[20]);
    sppass->SetPixelShader(apkPixelShaders[16]);
    sppass->SetRenderState(D3DRS_ALPHABLENDENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ALPHATESTENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ZENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZFUNC, BS_ZFUNC_LESSEQUAL, false);
    sppass->SetRenderState(D3DRS_ZWRITEENABLE, 1, false);
    sppass->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    g_auiPassKey[BSSM_AD3_Px] = 0x3b082;
    g_auiPassValue[BSSM_AD3_Px] = 0x13c;
    sppass = g_aspParallaxPasses[9];
    if (sppass->m_uiStageCount < 7)
    {
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 0, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->SetStage(0, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 1, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->SetStage(1, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 2, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->SetStage(2, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 3, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->SetStage(3, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 4, D3DTADDRESS_CLAMP, D3DTEXF_NONE);
        spstage->SetTexture(g_spAttenuationXY);
        sppass->SetStage(4, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 5, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->SetStage(5, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 6, D3DTADDRESS_CLAMP, D3DTEXF_NONE);
        sppass->SetStage(6, spstage);
    }
    sppass->SetVertexShader(apkVertexShaders[20]);
    sppass->SetPixelShader(apkPixelShaders[17]);
    sppass->SetRenderState(D3DRS_ALPHABLENDENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ALPHATESTENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ZENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZFUNC, BS_ZFUNC_LESSEQUAL, false);
    sppass->SetRenderState(D3DRS_ZWRITEENABLE, 1, false);
    sppass->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    g_auiPassKey[BSSM_AD3_GPx] = 0x3b082;
    g_auiPassValue[BSSM_AD3_GPx] = 0x1bc;
    sppass = g_aspParallaxPasses[10];
    if (sppass->m_uiStageCount < 7)
    {
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 0, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->SetStage(0, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 1, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->SetStage(1, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 2, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->SetStage(2, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 3, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->SetStage(3, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 4, D3DTADDRESS_CLAMP, D3DTEXF_NONE);
        spstage->SetTexture(g_spAttenuationXY);
        sppass->SetStage(4, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 5, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->SetStage(5, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 6, D3DTADDRESS_CLAMP, D3DTEXF_NONE);
        sppass->SetStage(6, spstage);
    }
    sppass->SetVertexShader(apkVertexShaders[21]);
    sppass->SetPixelShader(apkPixelShaders[16]);
    sppass->SetRenderState(D3DRS_ALPHABLENDENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ALPHATESTENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ZENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZFUNC, BS_ZFUNC_LESSEQUAL, false);
    sppass->SetRenderState(D3DRS_ZWRITEENABLE, 1, false);
    sppass->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    g_auiPassKey[BSSM_AD3_SPx] = 0x7b088;
    g_auiPassValue[BSSM_AD3_SPx] = 0x13c;
    sppass = g_aspParallaxPasses[11];
    if (sppass->m_uiStageCount < 7)
    {
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 0, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->SetStage(0, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 1, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->SetStage(1, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 2, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->SetStage(2, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 3, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->SetStage(3, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 4, D3DTADDRESS_CLAMP, D3DTEXF_NONE);
        spstage->SetTexture(g_spAttenuationXY);
        sppass->SetStage(4, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 5, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->SetStage(5, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 6, D3DTADDRESS_CLAMP, D3DTEXF_NONE);
        sppass->SetStage(6, spstage);
    }
    sppass->SetVertexShader(apkVertexShaders[21]);
    sppass->SetPixelShader(apkPixelShaders[17]);
    sppass->SetRenderState(D3DRS_ALPHABLENDENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ALPHATESTENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ZENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZFUNC, BS_ZFUNC_LESSEQUAL, false);
    sppass->SetRenderState(D3DRS_ZWRITEENABLE, 1, false);
    sppass->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    g_auiPassKey[BSSM_AD3_SGPx] = 0x7b088;
    g_auiPassValue[BSSM_AD3_SGPx] = 0x1bc;
    sppass = g_aspParallaxPasses[12];
    if (sppass->m_uiStageCount < 7)
    {
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 0, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->SetStage(0, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 1, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->SetStage(1, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 2, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->SetStage(2, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 3, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->SetStage(3, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 4, D3DTADDRESS_CLAMP, D3DTEXF_NONE);
        spstage->SetTexture(g_spAttenuationXY);
        sppass->SetStage(4, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 5, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->SetStage(5, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 6, D3DTADDRESS_CLAMP, D3DTEXF_NONE);
        sppass->SetStage(6, spstage);
    }
    sppass->SetVertexShader(apkVertexShaders[22]);
    sppass->SetPixelShader(apkPixelShaders[18]);
    sppass->SetRenderState(D3DRS_ALPHABLENDENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ALPHATESTENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ZENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZFUNC, BS_ZFUNC_LESSEQUAL, false);
    sppass->SetRenderState(D3DRS_ZWRITEENABLE, 1, false);
    sppass->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    g_auiPassKey[BSSM_AD3_PxShp] = 0x3b0f2;
    g_auiPassValue[BSSM_AD3_PxShp] = 0x13c;
    sppass = g_aspParallaxPasses[13];
    if (sppass->m_uiStageCount < 7)
    {
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 0, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->SetStage(0, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 1, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->SetStage(1, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 2, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->SetStage(2, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 3, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->SetStage(3, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 4, D3DTADDRESS_CLAMP, D3DTEXF_NONE);
        spstage->SetTexture(g_spAttenuationXY);
        sppass->SetStage(4, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 5, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->SetStage(5, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 6, D3DTADDRESS_CLAMP, D3DTEXF_NONE);
        sppass->SetStage(6, spstage);
    }
    sppass->SetVertexShader(apkVertexShaders[22]);
    sppass->SetPixelShader(apkPixelShaders[19]);
    sppass->SetRenderState(D3DRS_ALPHABLENDENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ALPHATESTENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ZENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZFUNC, BS_ZFUNC_LESSEQUAL, false);
    sppass->SetRenderState(D3DRS_ZWRITEENABLE, 1, false);
    sppass->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    g_auiPassKey[BSSM_AD3_GPxShp] = 0x3b0f2;
    g_auiPassValue[BSSM_AD3_GPxShp] = 0x1bc;
    sppass = g_aspParallaxPasses[14];
    if (sppass->m_uiStageCount < 7)
    {
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 0, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->SetStage(0, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 1, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->SetStage(1, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 2, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->SetStage(2, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 3, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->SetStage(3, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 4, D3DTADDRESS_CLAMP, D3DTEXF_NONE);
        spstage->SetTexture(g_spAttenuationXY);
        sppass->SetStage(4, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 5, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->SetStage(5, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 6, D3DTADDRESS_CLAMP, D3DTEXF_NONE);
        sppass->SetStage(6, spstage);
    }
    sppass->SetVertexShader(apkVertexShaders[23]);
    sppass->SetPixelShader(apkPixelShaders[18]);
    sppass->SetRenderState(D3DRS_ALPHABLENDENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ALPHATESTENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ZENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZFUNC, BS_ZFUNC_LESSEQUAL, false);
    sppass->SetRenderState(D3DRS_ZWRITEENABLE, 1, false);
    sppass->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    g_auiPassKey[BSSM_AD3_SPxShp] = 0x7b0f8;
    g_auiPassValue[BSSM_AD3_SPxShp] = 0x13c;
    sppass = g_aspParallaxPasses[15];
    if (sppass->m_uiStageCount < 7)
    {
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 0, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->SetStage(0, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 1, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->SetStage(1, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 2, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->SetStage(2, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 3, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->SetStage(3, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 4, D3DTADDRESS_CLAMP, D3DTEXF_NONE);
        spstage->SetTexture(g_spAttenuationXY);
        sppass->SetStage(4, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 5, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->SetStage(5, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 6, D3DTADDRESS_CLAMP, D3DTEXF_NONE);
        sppass->SetStage(6, spstage);
    }
    sppass->SetVertexShader(apkVertexShaders[23]);
    sppass->SetPixelShader(apkPixelShaders[19]);
    sppass->SetRenderState(D3DRS_ALPHABLENDENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ALPHATESTENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ZENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZFUNC, BS_ZFUNC_LESSEQUAL, false);
    sppass->SetRenderState(D3DRS_ZWRITEENABLE, 1, false);
    sppass->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    g_auiPassKey[BSSM_AD3_SGPxShp] = 0x7b0f8;
    g_auiPassValue[BSSM_AD3_SGPxShp] = 0x1bc;
}

// Builds the next sixteen parallax passes.
// Name & locals src: FNV PDB.
// FUNCTION PC1.2.1 0x00868910 XB1.2.1 0x82772DA0 PC1.2 0x00877D70 PC1.1 0x0090FFC0 PC1.0 0x0090FAF0 XB1.0 ?.
void ParallaxShader::PresetADTPasses_2x()
{
    NiPointer<NiD3DPass> sppass;
    NiPointer<NiD3DTextureStage> spstage;
    spstage = 0;
    sppass = g_aspParallaxPasses[16];
    if (sppass->GetStageCount() < 8)
    {
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 0, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->SetStage(0, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 1, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->SetStage(1, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 2, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->SetStage(2, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 3, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->SetStage(3, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 4, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->SetStage(4, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 5, D3DTADDRESS_CLAMP, D3DTEXF_NONE);
        spstage->SetTexture(g_spAttenuationXY);
        sppass->SetStage(5, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 6, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->SetStage(6, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 7, D3DTADDRESS_CLAMP, D3DTEXF_NONE);
        sppass->SetStage(7, spstage);
    }
    sppass->SetVertexShader(apkVertexShaders[0]);
    sppass->SetPixelShader(apkPixelShaders[0]);
    sppass->SetRenderState(D3DRS_ALPHABLENDENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ALPHATESTENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ZENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZFUNC, BS_ZFUNC_LESSEQUAL, false);
    sppass->SetRenderState(D3DRS_ZWRITEENABLE, 1, false);
    sppass->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    g_auiPassKey[BSSM_ADT_Px] = 0x38082;
    g_auiPassValue[BSSM_ADT_Px] = 0x10c;
    sppass = g_aspParallaxPasses[17];
    if (sppass->GetStageCount() < 8)
    {
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 0, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->SetStage(0, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 1, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->SetStage(1, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 2, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->SetStage(2, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 3, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->SetStage(3, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 4, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->SetStage(4, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 5, D3DTADDRESS_CLAMP, D3DTEXF_NONE);
        spstage->SetTexture(g_spAttenuationXY);
        sppass->SetStage(5, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 6, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->SetStage(6, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 7, D3DTADDRESS_CLAMP, D3DTEXF_NONE);
        sppass->SetStage(7, spstage);
    }
    sppass->SetVertexShader(apkVertexShaders[0]);
    sppass->SetPixelShader(apkPixelShaders[1]);
    sppass->SetRenderState(D3DRS_ALPHABLENDENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ALPHATESTENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ZENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZFUNC, BS_ZFUNC_LESSEQUAL, false);
    sppass->SetRenderState(D3DRS_ZWRITEENABLE, 1, false);
    sppass->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    g_auiPassKey[BSSM_ADT_GPx] = 0x38082;
    g_auiPassValue[BSSM_ADT_GPx] = 0x18c;
    sppass = g_aspParallaxPasses[18];
    if (sppass->GetStageCount() < 8)
    {
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 0, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->SetStage(0, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 1, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->SetStage(1, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 2, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->SetStage(2, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 3, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->SetStage(3, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 4, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->SetStage(4, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 5, D3DTADDRESS_CLAMP, D3DTEXF_NONE);
        spstage->SetTexture(g_spAttenuationXY);
        sppass->SetStage(5, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 6, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->SetStage(6, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 7, D3DTADDRESS_CLAMP, D3DTEXF_NONE);
        sppass->SetStage(7, spstage);
    }
    sppass->SetVertexShader(apkVertexShaders[1]);
    sppass->SetPixelShader(apkPixelShaders[0]);
    sppass->SetRenderState(D3DRS_ALPHABLENDENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ALPHATESTENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ZENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZFUNC, BS_ZFUNC_LESSEQUAL, false);
    sppass->SetRenderState(D3DRS_ZWRITEENABLE, 1, false);
    sppass->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    g_auiPassKey[BSSM_ADT_SPx] = 0x78088;
    g_auiPassValue[BSSM_ADT_SPx] = 0x10c;
    sppass = g_aspParallaxPasses[19];
    if (sppass->GetStageCount() < 8)
    {
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 0, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->SetStage(0, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 1, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->SetStage(1, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 2, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->SetStage(2, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 3, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->SetStage(3, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 4, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->SetStage(4, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 5, D3DTADDRESS_CLAMP, D3DTEXF_NONE);
        spstage->SetTexture(g_spAttenuationXY);
        sppass->SetStage(5, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 6, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->SetStage(6, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 7, D3DTADDRESS_CLAMP, D3DTEXF_NONE);
        sppass->SetStage(7, spstage);
    }
    sppass->SetVertexShader(apkVertexShaders[1]);
    sppass->SetPixelShader(apkPixelShaders[1]);
    sppass->SetRenderState(D3DRS_ALPHABLENDENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ALPHATESTENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ZENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZFUNC, BS_ZFUNC_LESSEQUAL, false);
    sppass->SetRenderState(D3DRS_ZWRITEENABLE, 1, false);
    sppass->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    g_auiPassKey[BSSM_ADT_SGPx] = 0x78088;
    g_auiPassValue[BSSM_ADT_SGPx] = 0x18c;
    sppass = g_aspParallaxPasses[20];
    if (sppass->GetStageCount() < 8)
    {
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 0, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->SetStage(0, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 1, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->SetStage(1, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 2, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->SetStage(2, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 3, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->SetStage(3, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 4, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->SetStage(4, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 5, D3DTADDRESS_CLAMP, D3DTEXF_NONE);
        spstage->SetTexture(g_spAttenuationXY);
        sppass->SetStage(5, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 6, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->SetStage(6, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 7, D3DTADDRESS_CLAMP, D3DTEXF_NONE);
        sppass->SetStage(7, spstage);
    }
    sppass->SetVertexShader(apkVertexShaders[2]);
    sppass->SetPixelShader(apkPixelShaders[2]);
    sppass->SetRenderState(D3DRS_ALPHABLENDENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ALPHATESTENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ZENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZFUNC, BS_ZFUNC_LESSEQUAL, false);
    sppass->SetRenderState(D3DRS_ZWRITEENABLE, 1, false);
    sppass->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    g_auiPassKey[BSSM_ADT_PxShp] = 0x380f2;
    g_auiPassValue[BSSM_ADT_PxShp] = 0x10c;
    sppass = g_aspParallaxPasses[21];
    if (sppass->GetStageCount() < 8)
    {
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 0, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->SetStage(0, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 1, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->SetStage(1, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 2, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->SetStage(2, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 3, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->SetStage(3, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 4, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->SetStage(4, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 5, D3DTADDRESS_CLAMP, D3DTEXF_NONE);
        spstage->SetTexture(g_spAttenuationXY);
        sppass->SetStage(5, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 6, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->SetStage(6, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 7, D3DTADDRESS_CLAMP, D3DTEXF_NONE);
        sppass->SetStage(7, spstage);
    }
    sppass->SetVertexShader(apkVertexShaders[2]);
    sppass->SetPixelShader(apkPixelShaders[3]);
    sppass->SetRenderState(D3DRS_ALPHABLENDENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ALPHATESTENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ZENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZFUNC, BS_ZFUNC_LESSEQUAL, false);
    sppass->SetRenderState(D3DRS_ZWRITEENABLE, 1, false);
    sppass->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    g_auiPassKey[BSSM_ADT_GPxShp] = 0x380f2;
    g_auiPassValue[BSSM_ADT_GPxShp] = 0x18c;
    sppass = g_aspParallaxPasses[22];
    if (sppass->GetStageCount() < 8)
    {
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 0, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->SetStage(0, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 1, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->SetStage(1, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 2, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->SetStage(2, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 3, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->SetStage(3, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 4, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->SetStage(4, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 5, D3DTADDRESS_CLAMP, D3DTEXF_NONE);
        spstage->SetTexture(g_spAttenuationXY);
        sppass->SetStage(5, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 6, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->SetStage(6, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 7, D3DTADDRESS_CLAMP, D3DTEXF_NONE);
        sppass->SetStage(7, spstage);
    }
    sppass->SetVertexShader(apkVertexShaders[3]);
    sppass->SetPixelShader(apkPixelShaders[2]);
    sppass->SetRenderState(D3DRS_ALPHABLENDENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ALPHATESTENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ZENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZFUNC, BS_ZFUNC_LESSEQUAL, false);
    sppass->SetRenderState(D3DRS_ZWRITEENABLE, 1, false);
    sppass->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    g_auiPassKey[BSSM_ADT_GPxShp] = 0x780f8;
    g_auiPassValue[BSSM_ADT_GPxShp] = 0x10c;
    sppass = g_aspParallaxPasses[23];
    if (sppass->GetStageCount() < 8)
    {
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 0, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->SetStage(0, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 1, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->SetStage(1, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 2, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->SetStage(2, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 3, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->SetStage(3, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 4, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->SetStage(4, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 5, D3DTADDRESS_CLAMP, D3DTEXF_NONE);
        spstage->SetTexture(g_spAttenuationXY);
        sppass->SetStage(5, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 6, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->SetStage(6, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 7, D3DTADDRESS_CLAMP, D3DTEXF_NONE);
        sppass->SetStage(7, spstage);
    }
    sppass->SetVertexShader(apkVertexShaders[3]);
    sppass->SetPixelShader(apkPixelShaders[3]);
    sppass->SetRenderState(D3DRS_ALPHABLENDENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ALPHATESTENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ZENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZFUNC, BS_ZFUNC_LESSEQUAL, false);
    sppass->SetRenderState(D3DRS_ZWRITEENABLE, 1, false);
    sppass->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    g_auiPassKey[BSSM_ADT_SGPxShp] = 0x780f8;
    g_auiPassValue[BSSM_ADT_SGPxShp] = 0x18c;
    sppass = g_aspParallaxPasses[24];
    if (sppass->GetStageCount() < 8)
    {
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 0, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->SetStage(0, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 1, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->SetStage(1, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 2, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->SetStage(2, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 3, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->SetStage(3, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 4, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->SetStage(4, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 5, D3DTADDRESS_CLAMP, D3DTEXF_NONE);
        spstage->SetTexture(g_spAttenuationXY);
        sppass->SetStage(5, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 6, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->SetStage(6, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 7, D3DTADDRESS_CLAMP, D3DTEXF_NONE);
        sppass->SetStage(7, spstage);
    }
    sppass->SetVertexShader(apkVertexShaders[4]);
    sppass->SetPixelShader(apkPixelShaders[4]);
    sppass->SetRenderState(D3DRS_ALPHABLENDENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ALPHATESTENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ZENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZFUNC, BS_ZFUNC_LESSEQUAL, false);
    sppass->SetRenderState(D3DRS_ZWRITEENABLE, 1, false);
    sppass->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    g_auiPassKey[BSSM_ADT2_Px] = 0x39082;
    g_auiPassValue[BSSM_ADT2_Px] = 0x11c;
    sppass = g_aspParallaxPasses[25];
    if (sppass->GetStageCount() < 8)
    {
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 0, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->SetStage(0, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 1, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->SetStage(1, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 2, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->SetStage(2, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 3, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->SetStage(3, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 4, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->SetStage(4, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 5, D3DTADDRESS_CLAMP, D3DTEXF_NONE);
        spstage->SetTexture(g_spAttenuationXY);
        sppass->SetStage(5, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 6, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->SetStage(6, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 7, D3DTADDRESS_CLAMP, D3DTEXF_NONE);
        sppass->SetStage(7, spstage);
    }
    sppass->SetVertexShader(apkVertexShaders[4]);
    sppass->SetPixelShader(apkPixelShaders[5]);
    sppass->SetRenderState(D3DRS_ALPHABLENDENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ALPHATESTENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ZENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZFUNC, BS_ZFUNC_LESSEQUAL, false);
    sppass->SetRenderState(D3DRS_ZWRITEENABLE, 1, false);
    sppass->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    g_auiPassKey[BSSM_ADT2_GPx] = 0x39082;
    g_auiPassValue[BSSM_ADT2_GPx] = 0x19c;
    sppass = g_aspParallaxPasses[26];
    if (sppass->GetStageCount() < 8)
    {
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 0, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->SetStage(0, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 1, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->SetStage(1, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 2, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->SetStage(2, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 3, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->SetStage(3, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 4, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->SetStage(4, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 5, D3DTADDRESS_CLAMP, D3DTEXF_NONE);
        spstage->SetTexture(g_spAttenuationXY);
        sppass->SetStage(5, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 6, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->SetStage(6, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 7, D3DTADDRESS_CLAMP, D3DTEXF_NONE);
        sppass->SetStage(7, spstage);
    }
    sppass->SetVertexShader(apkVertexShaders[5]);
    sppass->SetPixelShader(apkPixelShaders[4]);
    sppass->SetRenderState(D3DRS_ALPHABLENDENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ALPHATESTENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ZENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZFUNC, BS_ZFUNC_LESSEQUAL, false);
    sppass->SetRenderState(D3DRS_ZWRITEENABLE, 1, false);
    sppass->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    g_auiPassKey[BSSM_ADT2_SPx] = 0x79088;
    g_auiPassValue[BSSM_ADT2_SPx] = 0x11c;
    sppass = g_aspParallaxPasses[27];
    if (sppass->GetStageCount() < 8)
    {
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 0, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->SetStage(0, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 1, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->SetStage(1, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 2, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->SetStage(2, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 3, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->SetStage(3, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 4, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->SetStage(4, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 5, D3DTADDRESS_CLAMP, D3DTEXF_NONE);
        spstage->SetTexture(g_spAttenuationXY);
        sppass->SetStage(5, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 6, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->SetStage(6, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 7, D3DTADDRESS_CLAMP, D3DTEXF_NONE);
        sppass->SetStage(7, spstage);
    }
    sppass->SetVertexShader(apkVertexShaders[5]);
    sppass->SetPixelShader(apkPixelShaders[5]);
    sppass->SetRenderState(D3DRS_ALPHABLENDENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ALPHATESTENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ZENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZFUNC, BS_ZFUNC_LESSEQUAL, false);
    sppass->SetRenderState(D3DRS_ZWRITEENABLE, 1, false);
    sppass->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    g_auiPassKey[BSSM_ADT2_SGPx] = 0x79088;
    g_auiPassValue[BSSM_ADT2_SGPx] = 0x19c;
    sppass = g_aspParallaxPasses[28];
    if (sppass->GetStageCount() < 8)
    {
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 0, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->SetStage(0, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 1, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->SetStage(1, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 2, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->SetStage(2, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 3, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->SetStage(3, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 4, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->SetStage(4, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 5, D3DTADDRESS_CLAMP, D3DTEXF_NONE);
        spstage->SetTexture(g_spAttenuationXY);
        sppass->SetStage(5, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 6, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->SetStage(6, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 7, D3DTADDRESS_CLAMP, D3DTEXF_NONE);
        sppass->SetStage(7, spstage);
    }
    sppass->SetVertexShader(apkVertexShaders[6]);
    sppass->SetPixelShader(apkPixelShaders[6]);
    sppass->SetRenderState(D3DRS_ALPHABLENDENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ALPHATESTENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ZENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZFUNC, BS_ZFUNC_LESSEQUAL, false);
    sppass->SetRenderState(D3DRS_ZWRITEENABLE, 1, false);
    sppass->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    g_auiPassKey[BSSM_ADT2_PxShp] = 0x390f2;
    g_auiPassValue[BSSM_ADT2_PxShp] = 0x11c;
    sppass = g_aspParallaxPasses[29];
    if (sppass->GetStageCount() < 8)
    {
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 0, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->SetStage(0, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 1, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->SetStage(1, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 2, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->SetStage(2, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 3, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->SetStage(3, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 4, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->SetStage(4, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 5, D3DTADDRESS_CLAMP, D3DTEXF_NONE);
        spstage->SetTexture(g_spAttenuationXY);
        sppass->SetStage(5, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 6, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->SetStage(6, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 7, D3DTADDRESS_CLAMP, D3DTEXF_NONE);
        sppass->SetStage(7, spstage);
    }
    sppass->SetVertexShader(apkVertexShaders[6]);
    sppass->SetPixelShader(apkPixelShaders[7]);
    sppass->SetRenderState(D3DRS_ALPHABLENDENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ALPHATESTENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ZENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZFUNC, BS_ZFUNC_LESSEQUAL, false);
    sppass->SetRenderState(D3DRS_ZWRITEENABLE, 1, false);
    sppass->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    g_auiPassKey[BSSM_ADT2_GPxShp] = 0x390f2;
    g_auiPassValue[BSSM_ADT2_GPxShp] = 0x19c;
    sppass = g_aspParallaxPasses[30];
    if (sppass->GetStageCount() < 8)
    {
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 0, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->SetStage(0, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 1, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->SetStage(1, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 2, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->SetStage(2, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 3, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->SetStage(3, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 4, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->SetStage(4, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 5, D3DTADDRESS_CLAMP, D3DTEXF_NONE);
        spstage->SetTexture(g_spAttenuationXY);
        sppass->SetStage(5, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 6, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->SetStage(6, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 7, D3DTADDRESS_CLAMP, D3DTEXF_NONE);
        sppass->SetStage(7, spstage);
    }
    sppass->SetVertexShader(apkVertexShaders[7]);
    sppass->SetPixelShader(apkPixelShaders[6]);
    sppass->SetRenderState(D3DRS_ALPHABLENDENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ALPHATESTENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ZENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZFUNC, BS_ZFUNC_LESSEQUAL, false);
    sppass->SetRenderState(D3DRS_ZWRITEENABLE, 1, false);
    sppass->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    g_auiPassKey[BSSM_ADT2_SPxShp] = 0x790f8;
    g_auiPassValue[BSSM_ADT2_SPxShp] = 0x11c;
    sppass = g_aspParallaxPasses[31];
    if (sppass->GetStageCount() < 8)
    {
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 0, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->SetStage(0, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 1, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->SetStage(1, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 2, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->SetStage(2, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 3, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->SetStage(3, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 4, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->SetStage(4, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 5, D3DTADDRESS_CLAMP, D3DTEXF_NONE);
        spstage->SetTexture(g_spAttenuationXY);
        sppass->SetStage(5, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 6, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->SetStage(6, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 7, D3DTADDRESS_CLAMP, D3DTEXF_NONE);
        sppass->SetStage(7, spstage);
    }
    sppass->SetVertexShader(apkVertexShaders[7]);
    sppass->SetPixelShader(apkPixelShaders[7]);
    sppass->SetRenderState(D3DRS_ALPHABLENDENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ALPHATESTENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ZENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZFUNC, BS_ZFUNC_LESSEQUAL, false);
    sppass->SetRenderState(D3DRS_ZWRITEENABLE, 1, false);
    sppass->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    g_auiPassKey[BSSM_ADT2_SGPxShp] = 0x790f8;
    g_auiPassValue[BSSM_ADT2_SGPxShp] = 0x19c;
}

// Builds the parallax passes with the extra stage set.
// Name & locals src: FNV PDB.
// FUNCTION PC1.2.1 0x0086CC90 XB1.2.1 0x82777858 PC1.2 0x0087C0F0 PC1.1 0x00914550 PC1.0 0x00914080 XB1.0 ?.
void ParallaxShader::PresetADTSPasses_2x()
{
    NiPointer<NiD3DPass> sppass;
    NiPointer<NiD3DTextureStage> spstage = 0;
    sppass = g_aspParallaxPasses[32];
    if (sppass->GetStageCount() < 8)
    {
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 0, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->SetStage(0, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 1, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->SetStage(1, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 2, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->SetStage(2, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 3, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->SetStage(3, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 4, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->SetStage(4, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 5, D3DTADDRESS_CLAMP, D3DTEXF_NONE);
        spstage->SetTexture(g_spAttenuationXY);
        sppass->SetStage(5, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 6, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->SetStage(6, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 7, D3DTADDRESS_CLAMP, D3DTEXF_NONE);
        sppass->SetStage(7, spstage);
    }
    sppass->SetVertexShader(apkVertexShaders[8]);
    sppass->SetPixelShader(apkPixelShaders[8]);
    sppass->SetRenderState(D3DRS_ALPHABLENDENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ALPHATESTENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ZENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZFUNC, BS_ZFUNC_LESSEQUAL, false);
    sppass->SetRenderState(D3DRS_ZWRITEENABLE, 1, false);
    sppass->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    g_auiPassKey[BSSM_ADTS_Px] = 0x38082;
    g_auiPassValue[BSSM_ADTS_Px] = 0x10c;
    sppass = g_aspParallaxPasses[33];
    if (sppass->GetStageCount() < 8)
    {
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 0, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->SetStage(0, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 1, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->SetStage(1, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 2, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->SetStage(2, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 3, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->SetStage(3, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 4, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->SetStage(4, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 5, D3DTADDRESS_CLAMP, D3DTEXF_NONE);
        spstage->SetTexture(g_spAttenuationXY);
        sppass->SetStage(5, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 6, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->SetStage(6, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 7, D3DTADDRESS_CLAMP, D3DTEXF_NONE);
        sppass->SetStage(7, spstage);
    }
    sppass->SetVertexShader(apkVertexShaders[8]);
    sppass->SetPixelShader(apkPixelShaders[9]);
    sppass->SetRenderState(D3DRS_ALPHABLENDENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ALPHATESTENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ZENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZFUNC, BS_ZFUNC_LESSEQUAL, false);
    sppass->SetRenderState(D3DRS_ZWRITEENABLE, 1, false);
    sppass->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    g_auiPassKey[BSSM_ADTS_GPx] = 0x38082;
    g_auiPassValue[BSSM_ADTS_GPx] = 0x18c;
    sppass = g_aspParallaxPasses[34];
    if (sppass->GetStageCount() < 8)
    {
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 0, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->SetStage(0, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 1, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->SetStage(1, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 2, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->SetStage(2, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 3, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->SetStage(3, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 4, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->SetStage(4, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 5, D3DTADDRESS_CLAMP, D3DTEXF_NONE);
        spstage->SetTexture(g_spAttenuationXY);
        sppass->SetStage(5, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 6, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->SetStage(6, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 7, D3DTADDRESS_CLAMP, D3DTEXF_NONE);
        sppass->SetStage(7, spstage);
    }
    sppass->SetVertexShader(apkVertexShaders[9]);
    sppass->SetPixelShader(apkPixelShaders[8]);
    sppass->SetRenderState(D3DRS_ALPHABLENDENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ALPHATESTENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ZENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZFUNC, BS_ZFUNC_LESSEQUAL, false);
    sppass->SetRenderState(D3DRS_ZWRITEENABLE, 1, false);
    sppass->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    g_auiPassKey[BSSM_ADTS_SPx] = 0x78088;
    g_auiPassValue[BSSM_ADTS_SPx] = 0x10c;
    sppass = g_aspParallaxPasses[35];
    if (sppass->GetStageCount() < 8)
    {
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 0, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->SetStage(0, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 1, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->SetStage(1, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 2, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->SetStage(2, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 3, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->SetStage(3, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 4, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->SetStage(4, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 5, D3DTADDRESS_CLAMP, D3DTEXF_NONE);
        spstage->SetTexture(g_spAttenuationXY);
        sppass->SetStage(5, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 6, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->SetStage(6, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 7, D3DTADDRESS_CLAMP, D3DTEXF_NONE);
        sppass->SetStage(7, spstage);
    }
    sppass->SetVertexShader(apkVertexShaders[9]);
    sppass->SetPixelShader(apkPixelShaders[9]);
    sppass->SetRenderState(D3DRS_ALPHABLENDENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ALPHATESTENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ZENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZFUNC, BS_ZFUNC_LESSEQUAL, false);
    sppass->SetRenderState(D3DRS_ZWRITEENABLE, 1, false);
    sppass->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    g_auiPassKey[BSSM_ADTS_SGPx] = 0x78088;
    g_auiPassValue[BSSM_ADTS_SGPx] = 0x18c;
    sppass = g_aspParallaxPasses[36];
    if (sppass->GetStageCount() < 8)
    {
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 0, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->SetStage(0, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 1, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->SetStage(1, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 2, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->SetStage(2, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 3, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->SetStage(3, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 4, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->SetStage(4, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 5, D3DTADDRESS_CLAMP, D3DTEXF_NONE);
        spstage->SetTexture(g_spAttenuationXY);
        sppass->SetStage(5, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 6, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->SetStage(6, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 7, D3DTADDRESS_CLAMP, D3DTEXF_NONE);
        sppass->SetStage(7, spstage);
    }
    sppass->SetVertexShader(apkVertexShaders[10]);
    sppass->SetPixelShader(apkPixelShaders[10]);
    sppass->SetRenderState(D3DRS_ALPHABLENDENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ALPHATESTENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ZENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZFUNC, BS_ZFUNC_LESSEQUAL, false);
    sppass->SetRenderState(D3DRS_ZWRITEENABLE, 1, false);
    sppass->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    g_auiPassKey[BSSM_ADTS_PxShp] = 0x380f2;
    g_auiPassValue[BSSM_ADTS_PxShp] = 0x10c;
    sppass = g_aspParallaxPasses[37];
    if (sppass->GetStageCount() < 8)
    {
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 0, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->SetStage(0, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 1, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->SetStage(1, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 2, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->SetStage(2, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 3, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->SetStage(3, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 4, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->SetStage(4, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 5, D3DTADDRESS_CLAMP, D3DTEXF_NONE);
        spstage->SetTexture(g_spAttenuationXY);
        sppass->SetStage(5, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 6, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->SetStage(6, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 7, D3DTADDRESS_CLAMP, D3DTEXF_NONE);
        sppass->SetStage(7, spstage);
    }
    sppass->SetVertexShader(apkVertexShaders[10]);
    sppass->SetPixelShader(apkPixelShaders[11]);
    sppass->SetRenderState(D3DRS_ALPHABLENDENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ALPHATESTENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ZENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZFUNC, BS_ZFUNC_LESSEQUAL, false);
    sppass->SetRenderState(D3DRS_ZWRITEENABLE, 1, false);
    sppass->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    g_auiPassKey[BSSM_ADTS_GPxShp] = 0x380f2;
    g_auiPassValue[BSSM_ADTS_GPxShp] = 0x18c;
    sppass = g_aspParallaxPasses[38];
    if (sppass->GetStageCount() < 8)
    {
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 0, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->SetStage(0, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 1, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->SetStage(1, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 2, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->SetStage(2, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 3, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->SetStage(3, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 4, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->SetStage(4, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 5, D3DTADDRESS_CLAMP, D3DTEXF_NONE);
        spstage->SetTexture(g_spAttenuationXY);
        sppass->SetStage(5, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 6, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->SetStage(6, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 7, D3DTADDRESS_CLAMP, D3DTEXF_NONE);
        sppass->SetStage(7, spstage);
    }
    sppass->SetVertexShader(apkVertexShaders[11]);
    sppass->SetPixelShader(apkPixelShaders[10]);
    sppass->SetRenderState(D3DRS_ALPHABLENDENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ALPHATESTENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ZENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZFUNC, BS_ZFUNC_LESSEQUAL, false);
    sppass->SetRenderState(D3DRS_ZWRITEENABLE, 1, false);
    sppass->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    g_auiPassKey[BSSM_ADTS_SPxShp] = 0x780f8;
    g_auiPassValue[BSSM_ADTS_SPxShp] = 0x10c;
    sppass = g_aspParallaxPasses[39];
    if (sppass->GetStageCount() < 8)
    {
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 0, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->SetStage(0, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 1, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->SetStage(1, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 2, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->SetStage(2, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 3, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->SetStage(3, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 4, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->SetStage(4, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 5, D3DTADDRESS_CLAMP, D3DTEXF_NONE);
        spstage->SetTexture(g_spAttenuationXY);
        sppass->SetStage(5, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 6, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->SetStage(6, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 7, D3DTADDRESS_CLAMP, D3DTEXF_NONE);
        sppass->SetStage(7, spstage);
    }
    sppass->SetVertexShader(apkVertexShaders[11]);
    sppass->SetPixelShader(apkPixelShaders[11]);
    sppass->SetRenderState(D3DRS_ALPHABLENDENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ALPHATESTENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ZENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZFUNC, BS_ZFUNC_LESSEQUAL, false);
    sppass->SetRenderState(D3DRS_ZWRITEENABLE, 1, false);
    sppass->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    g_auiPassKey[BSSM_ADTS_SGPxShp] = 0x780f8;
    g_auiPassValue[BSSM_ADTS_SGPxShp] = 0x18c;
    sppass = g_aspParallaxPasses[40];
    if (sppass->GetStageCount() < 8)
    {
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 0, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->SetStage(0, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 1, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->SetStage(1, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 2, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->SetStage(2, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 3, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->SetStage(3, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 4, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->SetStage(4, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 5, D3DTADDRESS_CLAMP, D3DTEXF_NONE);
        spstage->SetTexture(g_spAttenuationXY);
        sppass->SetStage(5, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 6, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->SetStage(6, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 7, D3DTADDRESS_CLAMP, D3DTEXF_NONE);
        sppass->SetStage(7, spstage);
    }
    sppass->SetVertexShader(apkVertexShaders[12]);
    sppass->SetPixelShader(apkPixelShaders[26]);
    sppass->SetRenderState(D3DRS_ALPHABLENDENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ALPHATESTENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ZENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZFUNC, BS_ZFUNC_LESSEQUAL, false);
    sppass->SetRenderState(D3DRS_ZWRITEENABLE, 1, false);
    sppass->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    g_auiPassKey[BSSM_ADTS2_Px] = 0x39082;
    g_auiPassValue[BSSM_ADTS2_Px] = 0x11c;
    sppass = g_aspParallaxPasses[41];
    if (sppass->GetStageCount() < 8)
    {
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 0, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->SetStage(0, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 1, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->SetStage(1, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 2, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->SetStage(2, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 3, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->SetStage(3, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 4, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->SetStage(4, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 5, D3DTADDRESS_CLAMP, D3DTEXF_NONE);
        spstage->SetTexture(g_spAttenuationXY);
        sppass->SetStage(5, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 6, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->SetStage(6, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 7, D3DTADDRESS_CLAMP, D3DTEXF_NONE);
        sppass->SetStage(7, spstage);
    }
    sppass->SetVertexShader(apkVertexShaders[12]);
    sppass->SetPixelShader(apkPixelShaders[27]);
    sppass->SetRenderState(D3DRS_ALPHABLENDENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ALPHATESTENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ZENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZFUNC, BS_ZFUNC_LESSEQUAL, false);
    sppass->SetRenderState(D3DRS_ZWRITEENABLE, 1, false);
    sppass->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    g_auiPassKey[BSSM_ADTS2_GPx] = 0x39082;
    g_auiPassValue[BSSM_ADTS2_GPx] = 0x19c;
    sppass = g_aspParallaxPasses[46];
    if (sppass->GetStageCount() < 8)
    {
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 0, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->SetStage(0, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 1, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->SetStage(1, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 2, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->SetStage(2, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 3, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->SetStage(3, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 4, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->SetStage(4, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 5, D3DTADDRESS_CLAMP, D3DTEXF_NONE);
        spstage->SetTexture(g_spAttenuationXY);
        sppass->SetStage(5, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 6, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->SetStage(6, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 7, D3DTADDRESS_CLAMP, D3DTEXF_NONE);
        sppass->SetStage(7, spstage);
    }
    sppass->SetVertexShader(apkVertexShaders[15]);
    sppass->SetPixelShader(apkPixelShaders[28]);
    sppass->SetRenderState(D3DRS_ALPHABLENDENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ALPHATESTENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ZENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZFUNC, BS_ZFUNC_LESSEQUAL, false);
    sppass->SetRenderState(D3DRS_ZWRITEENABLE, 1, false);
    sppass->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    g_auiPassKey[BSSM_ADTS2_SPxShp] = 0x790f8;
    g_auiPassValue[BSSM_ADTS2_SPxShp] = 0x11c;
    sppass = g_aspParallaxPasses[47];
    if (sppass->GetStageCount() < 8)
    {
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 0, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->SetStage(0, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 1, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->SetStage(1, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 2, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->SetStage(2, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 3, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->SetStage(3, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 4, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->SetStage(4, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 5, D3DTADDRESS_CLAMP, D3DTEXF_NONE);
        spstage->SetTexture(g_spAttenuationXY);
        sppass->SetStage(5, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 6, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->SetStage(6, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 7, D3DTADDRESS_CLAMP, D3DTEXF_NONE);
        sppass->SetStage(7, spstage);
    }
    sppass->SetVertexShader(apkVertexShaders[15]);
    sppass->SetPixelShader(apkPixelShaders[29]);
    sppass->SetRenderState(D3DRS_ALPHABLENDENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ALPHATESTENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ZENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZFUNC, BS_ZFUNC_LESSEQUAL, false);
    sppass->SetRenderState(D3DRS_ZWRITEENABLE, 1, false);
    sppass->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    g_auiPassKey[BSSM_ADTS2_SGPxShp] = 0x790f8;
    g_auiPassValue[BSSM_ADTS2_SGPxShp] = 0x19c;
    sppass = g_aspParallaxPasses[44];
    if (sppass->GetStageCount() < 8)
    {
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 0, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->SetStage(0, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 1, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->SetStage(1, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 2, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->SetStage(2, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 3, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->SetStage(3, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 4, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->SetStage(4, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 5, D3DTADDRESS_CLAMP, D3DTEXF_NONE);
        spstage->SetTexture(g_spAttenuationXY);
        sppass->SetStage(5, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 6, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->SetStage(6, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 7, D3DTADDRESS_CLAMP, D3DTEXF_NONE);
        sppass->SetStage(7, spstage);
    }
    sppass->SetVertexShader(apkVertexShaders[14]);
    sppass->SetPixelShader(apkPixelShaders[28]);
    sppass->SetRenderState(D3DRS_ALPHABLENDENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ALPHATESTENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ZENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZFUNC, BS_ZFUNC_LESSEQUAL, false);
    sppass->SetRenderState(D3DRS_ZWRITEENABLE, 1, false);
    sppass->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    g_auiPassKey[BSSM_ADTS2_PxShp] = 0x390f2;
    g_auiPassValue[BSSM_ADTS2_PxShp] = 0x11c;
    sppass = g_aspParallaxPasses[45];
    if (sppass->GetStageCount() < 8)
    {
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 0, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->SetStage(0, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 1, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->SetStage(1, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 2, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->SetStage(2, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 3, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->SetStage(3, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 4, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->SetStage(4, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 5, D3DTADDRESS_CLAMP, D3DTEXF_NONE);
        spstage->SetTexture(g_spAttenuationXY);
        sppass->SetStage(5, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 6, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->SetStage(6, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 7, D3DTADDRESS_CLAMP, D3DTEXF_NONE);
        sppass->SetStage(7, spstage);
    }
    sppass->SetVertexShader(apkVertexShaders[14]);
    sppass->SetPixelShader(apkPixelShaders[29]);
    sppass->SetRenderState(D3DRS_ALPHABLENDENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ALPHATESTENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ZENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZFUNC, BS_ZFUNC_LESSEQUAL, false);
    sppass->SetRenderState(D3DRS_ZWRITEENABLE, 1, false);
    sppass->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    g_auiPassKey[BSSM_ADTS2_GPxShp] = 0x390f2;
    g_auiPassValue[BSSM_ADTS2_GPxShp] = 0x19c;
}

// Builds the four stage parallax passes.
// Name & locals src: FNV PDB.
// FUNCTION PC1.2.1 0x00870970 XB1.2.1 0x8277B9C8 PC1.2 0x0087FDD0 PC1.1 0x009183A0 PC1.0 0x00917ED0 XB1.0 ?.
void ParallaxShader::PresetDiffusePtPasses_2x()
{
    NiPointer<NiD3DPass> sppass;
    NiPointer<NiD3DTextureStage> spstage = 0;
    sppass = g_aspParallaxPasses[48];
    if (sppass->GetStageCount() < 4)
    {
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 0, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->SetStage(0, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 1, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->SetStage(1, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 2, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->SetStage(2, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        spstage->SetTexture(g_spAttenuationXY);
        BSShader::SetupDefaultStage(spstage, 3, D3DTADDRESS_CLAMP, D3DTEXF_NONE);
        sppass->SetStage(3, spstage);
    }
    sppass->SetVertexShader(apkVertexShaders[24]);
    sppass->SetPixelShader(apkPixelShaders[20]);
    sppass->SetRenderState(D3DRS_ALPHABLENDENABLE, 1, false);
    sppass->SetRenderState(D3DRS_SRCBLEND, D3DBLEND_ONE, false);
    sppass->SetRenderState(D3DRS_DESTBLEND, D3DBLEND_ONE, false);
    sppass->SetRenderState(D3DRS_ALPHATESTENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ZENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZFUNC, D3DCMP_EQUAL, false);
    sppass->SetRenderState(D3DRS_ZWRITEENABLE, 0, false);
    sppass->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    g_auiPassKey[BSSM_DIFFUSEPT2_Px] = 0x21802;
    g_auiPassValue[BSSM_DIFFUSEPT2_Px] = 0x18;
    sppass = g_aspParallaxPasses[49];
    if (sppass->GetStageCount() < 4)
    {
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 0, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->SetStage(0, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 1, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->SetStage(1, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 2, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->SetStage(2, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        spstage->SetTexture(g_spAttenuationXY);
        BSShader::SetupDefaultStage(spstage, 3, D3DTADDRESS_CLAMP, D3DTEXF_NONE);
        sppass->SetStage(3, spstage);
    }
    sppass->SetVertexShader(apkVertexShaders[25]);
    sppass->SetPixelShader(apkPixelShaders[20]);
    sppass->SetRenderState(D3DRS_ALPHABLENDENABLE, 1, false);
    sppass->SetRenderState(D3DRS_SRCBLEND, D3DBLEND_ONE, false);
    sppass->SetRenderState(D3DRS_DESTBLEND, D3DBLEND_ONE, false);
    sppass->SetRenderState(D3DRS_ALPHATESTENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ZENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZFUNC, D3DCMP_EQUAL, false);
    sppass->SetRenderState(D3DRS_ZWRITEENABLE, 0, false);
    sppass->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    g_auiPassKey[BSSM_DIFFUSEPT2_SPx] = 0x61808;
    g_auiPassValue[BSSM_DIFFUSEPT2_SPx] = 0x18;
    sppass = g_aspParallaxPasses[50];
    if (sppass->GetStageCount() < 4)
    {
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 0, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->SetStage(0, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 1, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->SetStage(1, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 2, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->SetStage(2, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        spstage->SetTexture(g_spAttenuationXY);
        BSShader::SetupDefaultStage(spstage, 3, D3DTADDRESS_CLAMP, D3DTEXF_NONE);
        sppass->SetStage(3, spstage);
    }
    sppass->SetVertexShader(apkVertexShaders[26]);
    sppass->SetPixelShader(apkPixelShaders[21]);
    sppass->SetRenderState(D3DRS_ALPHABLENDENABLE, 1, false);
    sppass->SetRenderState(D3DRS_SRCBLEND, D3DBLEND_ONE, false);
    sppass->SetRenderState(D3DRS_DESTBLEND, D3DBLEND_ONE, false);
    sppass->SetRenderState(D3DRS_ALPHATESTENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ZENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZFUNC, D3DCMP_EQUAL, false);
    sppass->SetRenderState(D3DRS_ZWRITEENABLE, 0, false);
    sppass->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    g_auiPassKey[BSSM_DIFFUSEPT3_Px] = 0x23802;
    g_auiPassValue[BSSM_DIFFUSEPT3_Px] = 0x38;
    sppass = g_aspParallaxPasses[51];
    if (sppass->GetStageCount() < 4)
    {
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 0, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->SetStage(0, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 1, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->SetStage(1, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 2, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->SetStage(2, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        spstage->SetTexture(g_spAttenuationXY);
        BSShader::SetupDefaultStage(spstage, 3, D3DTADDRESS_CLAMP, D3DTEXF_NONE);
        sppass->SetStage(3, spstage);
    }
    sppass->SetVertexShader(apkVertexShaders[27]);
    sppass->SetPixelShader(apkPixelShaders[21]);
    sppass->SetRenderState(D3DRS_ALPHABLENDENABLE, 1, false);
    sppass->SetRenderState(D3DRS_SRCBLEND, D3DBLEND_ONE, false);
    sppass->SetRenderState(D3DRS_DESTBLEND, D3DBLEND_ONE, false);
    sppass->SetRenderState(D3DRS_ALPHATESTENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ZENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZFUNC, D3DCMP_EQUAL, false);
    sppass->SetRenderState(D3DRS_ZWRITEENABLE, 0, false);
    sppass->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    g_auiPassKey[BSSM_DIFFUSEPT3_SPx] = 0x63808;
    g_auiPassValue[BSSM_DIFFUSEPT3_SPx] = 0x38;
}

// Builds the last parallax passes.
// Name & locals src: FNV PDB.
// FUNCTION PC1.2.1 0x00871C30 XB1.2.1 0x8277CBB0 PC1.2 0x00881090 PC1.1 0x00919750 PC1.0 0x00919280 XB1.0 ?.
void ParallaxShader::PresetSpecularPasses_2x()
{
    NiPointer<NiD3DPass> sppass;
    NiPointer<NiD3DTextureStage> spstage;
    spstage = 0;
    sppass = g_aspParallaxPasses[54];
    if (sppass->GetStageCount() < 6)
    {
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 0, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->AppendStage(spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 1, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->AppendStage(spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 2, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->AppendStage(spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        spstage->SetTexture(g_spAttenuationXY);
        BSShader::SetupDefaultStage(spstage, 3, D3DTADDRESS_CLAMP, D3DTEXF_NONE);
        sppass->AppendStage(spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 4, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->AppendStage(spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 5, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->AppendStage(spstage);
    }
    sppass->SetVertexShader(apkVertexShaders[30]);
    sppass->SetPixelShader(apkPixelShaders[23]);
    sppass->SetRenderState(D3DRS_ALPHABLENDENABLE, 1, false);
    sppass->SetRenderState(D3DRS_SRCBLEND, D3DBLEND_ONE, false);
    sppass->SetRenderState(D3DRS_DESTBLEND, D3DBLEND_ONE, false);
    sppass->SetRenderState(D3DRS_ALPHATESTENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ZENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZFUNC, D3DCMP_EQUAL, false);
    sppass->SetRenderState(D3DRS_ZWRITEENABLE, 0, false);
    sppass->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    g_auiPassKey[BSSM_2x_SPECULARDIR_Px] = 0x20082;
    g_auiPassValue[BSSM_2x_SPECULARDIR_Px] = 0x108;
    sppass = g_aspParallaxPasses[55];
    if (sppass->GetStageCount() < 6)
    {
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 0, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->AppendStage(spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 1, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->AppendStage(spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 2, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->AppendStage(spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        spstage->SetTexture(g_spAttenuationXY);
        BSShader::SetupDefaultStage(spstage, 3, D3DTADDRESS_CLAMP, D3DTEXF_NONE);
        sppass->AppendStage(spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 4, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->AppendStage(spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 5, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->AppendStage(spstage);
    }
    sppass->SetVertexShader(apkVertexShaders[31]);
    sppass->SetPixelShader(apkPixelShaders[23]);
    sppass->SetRenderState(D3DRS_ALPHABLENDENABLE, 1, false);
    sppass->SetRenderState(D3DRS_SRCBLEND, D3DBLEND_ONE, false);
    sppass->SetRenderState(D3DRS_DESTBLEND, D3DBLEND_ONE, false);
    sppass->SetRenderState(D3DRS_ALPHATESTENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ZENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZFUNC, D3DCMP_EQUAL, false);
    sppass->SetRenderState(D3DRS_ZWRITEENABLE, 0, false);
    sppass->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    g_auiPassKey[BSSM_2x_SPECULARDIR_SPx] = 0x60088;
    g_auiPassValue[BSSM_2x_SPECULARDIR_SPx] = 0x108;
    sppass = g_aspParallaxPasses[56];
    if (sppass->GetStageCount() < 6)
    {
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 0, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->AppendStage(spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 1, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->AppendStage(spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 2, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->AppendStage(spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        spstage->SetTexture(g_spAttenuationXY);
        BSShader::SetupDefaultStage(spstage, 3, D3DTADDRESS_CLAMP, D3DTEXF_NONE);
        sppass->AppendStage(spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 4, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->AppendStage(spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 5, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->AppendStage(spstage);
    }
    sppass->SetVertexShader(apkVertexShaders[32]);
    sppass->SetPixelShader(apkPixelShaders[24]);
    sppass->SetRenderState(D3DRS_ALPHABLENDENABLE, 1, false);
    sppass->SetRenderState(D3DRS_SRCBLEND, D3DBLEND_ONE, false);
    sppass->SetRenderState(D3DRS_DESTBLEND, D3DBLEND_ONE, false);
    sppass->SetRenderState(D3DRS_ALPHATESTENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ZENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZFUNC, D3DCMP_EQUAL, false);
    sppass->SetRenderState(D3DRS_ZWRITEENABLE, 0, false);
    sppass->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    g_auiPassKey[BSSM_2x_SPECULARDIR_PxShp] = 0x200f2;
    g_auiPassValue[BSSM_2x_SPECULARDIR_PxShp] = 0x108;
    sppass = g_aspParallaxPasses[57];
    if (sppass->GetStageCount() < 6)
    {
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 0, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->AppendStage(spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 1, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->AppendStage(spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 2, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->AppendStage(spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        spstage->SetTexture(g_spAttenuationXY);
        BSShader::SetupDefaultStage(spstage, 3, D3DTADDRESS_CLAMP, D3DTEXF_NONE);
        sppass->AppendStage(spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 4, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->AppendStage(spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 5, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->AppendStage(spstage);
    }
    sppass->SetVertexShader(apkVertexShaders[33]);
    sppass->SetPixelShader(apkPixelShaders[24]);
    sppass->SetRenderState(D3DRS_ALPHABLENDENABLE, 1, false);
    sppass->SetRenderState(D3DRS_SRCBLEND, D3DBLEND_ONE, false);
    sppass->SetRenderState(D3DRS_DESTBLEND, D3DBLEND_ONE, false);
    sppass->SetRenderState(D3DRS_ALPHATESTENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ZENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZFUNC, D3DCMP_EQUAL, false);
    sppass->SetRenderState(D3DRS_ZWRITEENABLE, 0, false);
    sppass->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    g_auiPassKey[BSSM_2x_SPECULARDIR_SPxShp] = 0x600f8;
    g_auiPassValue[BSSM_2x_SPECULARDIR_SPxShp] = 0x108;
    sppass = g_aspParallaxPasses[58];
    if (sppass->GetStageCount() < 6)
    {
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 0, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->AppendStage(spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 1, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->AppendStage(spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 2, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->AppendStage(spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        spstage->SetTexture(g_spAttenuationXY);
        BSShader::SetupDefaultStage(spstage, 3, D3DTADDRESS_CLAMP, D3DTEXF_NONE);
        sppass->AppendStage(spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 4, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->AppendStage(spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 5, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->AppendStage(spstage);
    }
    sppass->SetVertexShader(apkVertexShaders[34]);
    sppass->SetPixelShader(apkPixelShaders[25]);
    sppass->SetRenderState(D3DRS_ALPHABLENDENABLE, 1, false);
    sppass->SetRenderState(D3DRS_SRCBLEND, D3DBLEND_ONE, false);
    sppass->SetRenderState(D3DRS_DESTBLEND, D3DBLEND_ONE, false);
    sppass->SetRenderState(D3DRS_ALPHATESTENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ZENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZFUNC, D3DCMP_EQUAL, false);
    sppass->SetRenderState(D3DRS_ZWRITEENABLE, 0, false);
    sppass->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    g_auiPassKey[BSSM_2x_SPECULARPT_Px] = 0x20802;
    g_auiPassValue[BSSM_2x_SPECULARPT_Px] = 0x108;
    sppass = g_aspParallaxPasses[59];
    if (sppass->GetStageCount() < 6)
    {
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 0, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->AppendStage(spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 1, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->AppendStage(spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 2, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->AppendStage(spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        spstage->SetTexture(g_spAttenuationXY);
        BSShader::SetupDefaultStage(spstage, 3, D3DTADDRESS_CLAMP, D3DTEXF_NONE);
        sppass->AppendStage(spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 4, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->AppendStage(spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 5, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->AppendStage(spstage);
    }
    sppass->SetVertexShader(apkVertexShaders[35]);
    sppass->SetPixelShader(apkPixelShaders[25]);
    sppass->SetRenderState(D3DRS_ALPHABLENDENABLE, 1, false);
    sppass->SetRenderState(D3DRS_SRCBLEND, D3DBLEND_ONE, false);
    sppass->SetRenderState(D3DRS_DESTBLEND, D3DBLEND_ONE, false);
    sppass->SetRenderState(D3DRS_ALPHATESTENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ZENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZFUNC, D3DCMP_EQUAL, false);
    sppass->SetRenderState(D3DRS_ZWRITEENABLE, 0, false);
    sppass->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    g_auiPassKey[BSSM_2x_SPECULARPT_SPx] = 0x60808;
    g_auiPassValue[BSSM_2x_SPECULARPT_SPx] = 0x108;
}
