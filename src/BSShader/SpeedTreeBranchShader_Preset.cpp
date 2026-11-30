// File src: FNV PDB (d:/_fallout3/platforms/common/code/bsshader/speedtreebranchshader_preset.cpp).
#include "BSShader/ImageSpaceManager.h"
#include "BSShader/BSRenderedTexture.h"
#include "BSShader/BSShaderAccumulator.h"
#include "BSShader/BSShaderManager.h"
#include "BSShader/BSShaderProperty.h"
#include "BSShader/TallGrassGroup.h"
#include "BSShader/DistantLODGroup.h"
#include "BSShader/BSTextureManager.h"
#include "BSShader/BSBatchRenderer.h"
#include "BSShader/BSShaderManager.h"
#include "BSShader/ShaderBuffer.h"
#include "BSShader/ShadowLightShader.h"
#include "BSShader/ShadowSceneLight.h"
#include "BSShader/SpeedTreeBranchShader.h"
#include "BSShader/TallGrassTriShape.h"
#include "BSShader/TallGrassTriStrips.h"
#include "BSShared/BSArchive.h"
#include "BSShared/BSCullingProcess.h"
#include "BSShared/BSStream.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DDefines.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DPass.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DSCM_Pixel.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DSCM_Vertex.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DShader.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DShaderConstantMap.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DTextureStage.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiDX9PixelFormat.h"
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
#include "BSShader/ParallaxShader.h"

// Returns the pointer stored at a table index, or null when the index is out of range.
// Name src: inferred.
// FUNCTION PC1.2.1 0x00883130 XB1.2.1 0x8278ABF0 PC1.2 0x00892590 PC1.1 0x0092A9B0 PC1.0 0x0092A4B0 XB1.0 ?.
NiRefObject* GetShadowLightPixelShader(UInt32 auiIndex)
{
#if OBLIVION_VERSION < OBLIVION_1_2_0214
    // 1.0/1.1: signed index into the 0x80-entry table.
    return (SInt32)auiIndex >= 0 && (SInt32)auiIndex < 0x80 ? ShadowLightShader::pPixelShader[auiIndex] : NiPointer<NiD3DPixelShader>(0);
#else
    return auiIndex <= SHADOWLIGHT_PIXEL_SHADER_COUNT - 1 ? ShadowLightShader::pPixelShader[auiIndex] : NiPointer<NiD3DPixelShader>(0);
#endif
}

// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x00883190 XB1.2.1 0x8278ACA8 PC1.2 0x008925F0 PC1.1 0x0092AA10 PC1.0 0x0092A510 XB1.0 ?.
bool SpeedTreeBranchShader::LoadStagesAndPasses()
{
    for (UInt32 i = 0; i < 28; ++i)
        g_aspSpeedTreeBranchPasses[i] = NiD3DPass::CreateNewPass();
    PresetPasses_1x();
    if (BSShaderManager::eShaderLevel >= 2)
        PresetPasses_2x();
    return true;
}

// Name & locals src: FNV PDB.
// FUNCTION PC1.2.1 0x00883260 XB1.2.1 0x8278ADA0 PC1.2 0x008926C0 PC1.1 0x0092AAD0 PC1.0 0x0092A5D0 XB1.0 ?.
void SpeedTreeBranchShader::PresetPasses_1x()
{
    NiPointer<NiD3DPass> sppass;
    NiPointer<NiD3DTextureStage> spstage;
    sppass = g_aspSpeedTreeBranchPasses[0];
    if (sppass->GetStageCount() < 1)
    {
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 0, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->AppendStage(spstage);
    }
    sppass->m_spVertexShader = (NiD3DVertexShader*)apkVertexShaders[0];
    sppass->m_spPixelShader = (NiD3DPixelShader*)apkPixelShaders[0];
    sppass->SetRenderState(D3DRS_ALPHABLENDENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ALPHATESTENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ZENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZFUNC, BS_ZFUNC_LESSEQUAL, false);
    sppass->SetRenderState(D3DRS_ZWRITEENABLE, 1, false);
    sppass->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    g_auiPassKey[BSSM_AMBIENT_Sb] = g_auiPassKey[BSSM_AMBIENT];
    g_auiPassValue[BSSM_AMBIENT_Sb] = g_auiPassValue[BSSM_AMBIENT];
    g_auiPassTable0[BSSM_AMBIENT_Sb] = g_auiPassTable0[BSSM_AMBIENT];
    g_auiPassTable3[BSSM_AMBIENT_Sb] = g_auiPassTable3[BSSM_AMBIENT];
    sppass = g_aspSpeedTreeBranchPasses[1];
    if (sppass->GetStageCount() < 2)
    {
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 0, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->AppendStage(spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 0, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->AppendStage(spstage);
    }
    sppass->m_spVertexShader = (NiD3DVertexShader*)apkVertexShaders[1];
    sppass->m_spPixelShader = (NiD3DPixelShader*)apkPixelShaders[1];
    sppass->SetRenderState(D3DRS_ALPHABLENDENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ALPHATESTENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ZENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZFUNC, BS_ZFUNC_LESSEQUAL, false);
    sppass->SetRenderState(D3DRS_ZWRITEENABLE, 1, false);
    sppass->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    g_auiPassKey[BSSM_AMBDIFFTEX_Sb] = g_auiPassKey[BSSM_AMBDIFFTEX];
    g_auiPassValue[BSSM_AMBDIFFTEX_Sb] = g_auiPassValue[BSSM_AMBDIFFTEX];
    g_auiPassTable0[BSSM_AMBDIFFTEX_Sb] = g_auiPassTable0[BSSM_AMBDIFFTEX];
    g_auiPassTable3[BSSM_AMBDIFFTEX_Sb] = g_auiPassTable3[BSSM_AMBDIFFTEX];
    sppass = g_aspSpeedTreeBranchPasses[2];
    if (sppass->GetStageCount() < 2)
    {
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 0, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->AppendStage(spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 0, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->AppendStage(spstage);
    }
    sppass->m_spVertexShader = (NiD3DVertexShader*)apkVertexShaders[2];
    sppass->m_spPixelShader = (NiD3DPixelShader*)apkPixelShaders[2];
    sppass->SetRenderState(D3DRS_ALPHABLENDENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ALPHATESTENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ZENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZFUNC, BS_ZFUNC_LESSEQUAL, false);
    sppass->SetRenderState(D3DRS_ZWRITEENABLE, 1, false);
    sppass->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    g_auiPassKey[BSSM_AMBDIFFTEX_SbF] = g_auiPassKey[BSSM_AMBDIFFTEX_F];
    g_auiPassValue[BSSM_AMBDIFFTEX_SbF] = g_auiPassValue[BSSM_AMBDIFFTEX_F];
    g_auiPassTable0[BSSM_AMBDIFFTEX_SbF] = g_auiPassTable0[BSSM_AMBDIFFTEX_F];
    g_auiPassTable3[BSSM_AMBDIFFTEX_SbF] = g_auiPassTable3[BSSM_AMBDIFFTEX_F];
    sppass = g_aspSpeedTreeBranchPasses[3];
    if (sppass->GetStageCount() < 4)
    {
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 0, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->AppendStage(spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 1, D3DTADDRESS_CLAMP, D3DTEXF_LINEAR);
        spstage->SetTexture(g_spAttenuationXY);
        sppass->AppendStage(spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 2, D3DTADDRESS_CLAMP, D3DTEXF_LINEAR);
        spstage->SetTexture(g_spAttenuationZ);
        sppass->AppendStage(spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 3, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        spstage->SetTexture(g_spShaderNormalizationCubeMap);
        sppass->AppendStage(spstage);
    }
    sppass->m_spVertexShader = (NiD3DVertexShader*)apkVertexShaders[3];
    sppass->m_spPixelShader = (NiD3DPixelShader*)apkPixelShaders[3];
    sppass->SetRenderState(D3DRS_ALPHABLENDENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ALPHATESTENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ZENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZFUNC, BS_ZFUNC_LESSEQUAL, false);
    sppass->SetRenderState(D3DRS_ZWRITEENABLE, 1, false);
    sppass->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    g_auiPassKey[BSSM_AMBDIFFDIRANDPT_Sb] = g_auiPassKey[BSSM_AMBDIFFDIRANDPT];
    g_auiPassValue[BSSM_AMBDIFFDIRANDPT_Sb] = g_auiPassValue[BSSM_AMBDIFFDIRANDPT];
    g_auiPassTable0[BSSM_AMBDIFFDIRANDPT_Sb] = g_auiPassTable0[BSSM_AMBDIFFDIRANDPT];
    g_auiPassTable3[BSSM_AMBDIFFDIRANDPT_Sb] = g_auiPassTable3[BSSM_AMBDIFFDIRANDPT];
    sppass = g_aspSpeedTreeBranchPasses[4];
    if (sppass->GetStageCount() < 1)
    {
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 0, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->AppendStage(spstage);
    }
    sppass->m_spVertexShader = (NiD3DVertexShader*)apkVertexShaders[4];
    sppass->m_spPixelShader = (NiD3DPixelShader*)apkPixelShaders[4];
    sppass->SetRenderState(D3DRS_ALPHABLENDENABLE, 1, false);
    sppass->SetRenderState(D3DRS_SRCBLEND, D3DBLEND_ONE, false);
    sppass->SetRenderState(D3DRS_DESTBLEND, D3DBLEND_ONE, false);
    sppass->SetRenderState(D3DRS_ALPHATESTENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ZENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZFUNC, D3DCMP_EQUAL, false);
    sppass->SetRenderState(D3DRS_ZWRITEENABLE, 0, false);
    sppass->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    g_auiPassKey[BSSM_DIFFUSEDIR_Sb] = g_auiPassKey[BSSM_DIFFUSEDIR];
    g_auiPassValue[BSSM_DIFFUSEDIR_Sb] = g_auiPassValue[BSSM_DIFFUSEDIR];
    g_auiPassTable0[BSSM_DIFFUSEDIR_Sb] = g_auiPassTable0[BSSM_DIFFUSEDIR];
    g_auiPassTable3[BSSM_DIFFUSEDIR_Sb] = g_auiPassTable3[BSSM_DIFFUSEDIR];
    sppass = g_aspSpeedTreeBranchPasses[5];
    if (sppass->GetStageCount() < 4)
    {
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 0, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->AppendStage(spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 1, D3DTADDRESS_CLAMP, D3DTEXF_LINEAR);
        spstage->SetTexture(g_spAttenuationXY);
        sppass->AppendStage(spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 2, D3DTADDRESS_CLAMP, D3DTEXF_LINEAR);
        spstage->SetTexture(g_spAttenuationZ);
        sppass->AppendStage(spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 3, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        spstage->SetTexture(g_spShaderNormalizationCubeMap);
        sppass->AppendStage(spstage);
    }
    sppass->m_spVertexShader = (NiD3DVertexShader*)apkVertexShaders[5];
    sppass->m_spPixelShader = (NiD3DPixelShader*)apkPixelShaders[5];
    sppass->SetRenderState(D3DRS_ALPHABLENDENABLE, 1, false);
    sppass->SetRenderState(D3DRS_SRCBLEND, D3DBLEND_ONE, false);
    sppass->SetRenderState(D3DRS_DESTBLEND, D3DBLEND_ONE, false);
    sppass->SetRenderState(D3DRS_ALPHATESTENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ZENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZFUNC, D3DCMP_EQUAL, false);
    sppass->SetRenderState(D3DRS_ZWRITEENABLE, 0, false);
    sppass->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    g_auiPassKey[BSSM_DIFFUSEPT_Sb] = g_auiPassKey[BSSM_DIFFUSEPT];
    g_auiPassValue[BSSM_DIFFUSEPT_Sb] = g_auiPassValue[BSSM_DIFFUSEPT];
    g_auiPassTable0[BSSM_DIFFUSEPT_Sb] = g_auiPassTable0[BSSM_DIFFUSEPT];
    g_auiPassTable3[BSSM_DIFFUSEPT_Sb] = g_auiPassTable3[BSSM_DIFFUSEPT];
    sppass = g_aspSpeedTreeBranchPasses[7];
    if (sppass->GetStageCount() < 1)
    {
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 0, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->AppendStage(spstage);
    }
    sppass->m_spVertexShader = (NiD3DVertexShader*)apkVertexShaders[7];
    sppass->m_spPixelShader = (NiD3DPixelShader*)apkPixelShaders[7];
    sppass->SetRenderState(D3DRS_ALPHABLENDENABLE, 1, false);
    sppass->SetRenderState(D3DRS_SRCBLEND, D3DBLEND_ONE, false);
    sppass->SetRenderState(D3DRS_DESTBLEND, D3DBLEND_ONE, false);
    sppass->SetRenderState(D3DRS_ALPHATESTENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ZENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZFUNC, D3DCMP_EQUAL, false);
    sppass->SetRenderState(D3DRS_ZWRITEENABLE, 0, false);
    sppass->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    g_auiPassKey[275] = g_auiPassKey[BSSM_SPECULARDIR];
    g_auiPassValue[275] = g_auiPassValue[BSSM_SPECULARDIR];
    g_auiPassTable0[275] = g_auiPassTable0[BSSM_SPECULARDIR];
    g_auiPassTable3[275] = g_auiPassTable3[BSSM_SPECULARDIR];
    sppass = g_aspSpeedTreeBranchPasses[8];
    if (sppass->GetStageCount() < 4)
    {
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 0, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->AppendStage(spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 1, D3DTADDRESS_CLAMP, D3DTEXF_LINEAR);
        spstage->SetTexture(g_spAttenuationXY);
        sppass->AppendStage(spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 2, D3DTADDRESS_CLAMP, D3DTEXF_LINEAR);
        spstage->SetTexture(g_spAttenuationZ);
        sppass->AppendStage(spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 3, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        spstage->SetTexture(g_spShaderNormalizationCubeMap);
        sppass->AppendStage(spstage);
    }
    sppass->m_spVertexShader = (NiD3DVertexShader*)apkVertexShaders[8];
    sppass->m_spPixelShader = (NiD3DPixelShader*)apkPixelShaders[8];
    sppass->SetRenderState(D3DRS_ALPHABLENDENABLE, 1, false);
    sppass->SetRenderState(D3DRS_SRCBLEND, D3DBLEND_ONE, false);
    sppass->SetRenderState(D3DRS_DESTBLEND, D3DBLEND_ONE, false);
    sppass->SetRenderState(D3DRS_ALPHATESTENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ZENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZFUNC, D3DCMP_EQUAL, false);
    sppass->SetRenderState(D3DRS_ZWRITEENABLE, 0, false);
    sppass->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    g_auiPassKey[276] = g_auiPassKey[BSSM_SPECULARPT];
    g_auiPassValue[276] = g_auiPassValue[BSSM_SPECULARPT];
    g_auiPassTable0[276] = g_auiPassTable0[BSSM_SPECULARPT];
    g_auiPassTable3[276] = g_auiPassTable3[BSSM_SPECULARPT];
    sppass = g_aspSpeedTreeBranchPasses[6];
    if (sppass->GetStageCount() < 1)
    {
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 0, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->AppendStage(spstage);
    }
    sppass->m_spVertexShader = (NiD3DVertexShader*)apkVertexShaders[6];
    sppass->m_spPixelShader = (NiD3DPixelShader*)apkPixelShaders[6];
    sppass->SetRenderState(D3DRS_ALPHABLENDENABLE, 1, false);
    sppass->SetRenderState(D3DRS_SRCBLEND, D3DBLEND_DESTCOLOR, false);
    sppass->SetRenderState(D3DRS_DESTBLEND, D3DBLEND_ZERO, false);
    sppass->SetRenderState(D3DRS_ALPHATESTENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ZENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZFUNC, D3DCMP_EQUAL, false);
    sppass->SetRenderState(D3DRS_ZWRITEENABLE, 0, false);
    sppass->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    g_auiPassKey[BSSM_TEXTURE_Sb] = g_auiPassKey[BSSM_TEXTURE];
    g_auiPassValue[BSSM_TEXTURE_Sb] = g_auiPassValue[BSSM_TEXTURE];
    g_auiPassTable0[BSSM_TEXTURE_Sb] = g_auiPassTable0[BSSM_TEXTURE];
    g_auiPassTable3[BSSM_TEXTURE_Sb] = g_auiPassTable3[BSSM_TEXTURE];
    sppass = g_aspSpeedTreeBranchPasses[9];
    if (sppass->GetStageCount() < 1)
    {
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 0, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->AppendStage(spstage);
    }
    sppass->m_spVertexShader = (NiD3DVertexShader*)apkVertexShaders[9];
    sppass->m_spPixelShader = (NiD3DPixelShader*)apkPixelShaders[9];
    sppass->SetRenderState(D3DRS_ALPHABLENDENABLE, 1, false);
    sppass->SetRenderState(D3DRS_SRCBLEND, D3DBLEND_SRCALPHA, false);
    sppass->SetRenderState(D3DRS_DESTBLEND, D3DBLEND_INVSRCALPHA, false);
    sppass->SetRenderState(D3DRS_ALPHATESTENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ZENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZFUNC, D3DCMP_EQUAL, false);
    sppass->SetRenderState(D3DRS_ZWRITEENABLE, 0, false);
    sppass->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    g_auiPassKey[BSSM_FOG_Sb] = g_auiPassKey[BSSM_FOG];
    g_auiPassValue[BSSM_FOG_Sb] = g_auiPassValue[BSSM_FOG];
    g_auiPassTable0[BSSM_FOG_Sb] = g_auiPassTable0[BSSM_FOG];
    g_auiPassTable3[BSSM_FOG_Sb] = g_auiPassTable3[BSSM_FOG];
}

// Name & locals src: FNV PDB.
// FUNCTION PC1.2.1 0x00884D50 XB1.2.1 0x8278B228 PC1.2 0x008941B0 PC1.1 0x0092C790 PC1.0 0x0092C290 XB1.0 ?.
void SpeedTreeBranchShader::PresetPasses_2x()
{
    NiPointer<NiD3DPass> sppass;
    NiPointer<NiD3DTextureStage> spstage = 0;
    sppass = g_aspSpeedTreeBranchPasses[10];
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
        BSShader::SetupDefaultStage(spstage, 4, D3DTADDRESS_CLAMP, D3DTEXF_LINEAR);
        spstage->SetTexture(g_spAttenuationXY);
        sppass->SetStage(4, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 5, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->SetStage(5, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 6, D3DTADDRESS_CLAMP, D3DTEXF_LINEAR);
        sppass->SetStage(6, spstage);
    }
    sppass->SetVertexShader(apkVertexShaders[10]);
    sppass->SetPixelShader((NiD3DPixelShader*)GetShadowLightPixelShader(0x4a));
    sppass->SetRenderState(D3DRS_ALPHABLENDENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ALPHATESTENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ZENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZFUNC, BS_ZFUNC_LESSEQUAL, false);
    sppass->SetRenderState(D3DRS_ZWRITEENABLE, 1, false);
    sppass->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    g_auiPassKey[BSSM_AD2_Sb] = g_auiPassKey[BSSM_AD2];
    g_auiPassValue[BSSM_AD2_Sb] = g_auiPassValue[BSSM_AD2];
    g_auiPassTable0[BSSM_AD2_Sb] = g_auiPassTable0[BSSM_AD2];
    g_auiPassTable3[BSSM_AD2_Sb] = g_auiPassTable3[BSSM_AD2];
    sppass = g_aspSpeedTreeBranchPasses[11];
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
        BSShader::SetupDefaultStage(spstage, 4, D3DTADDRESS_CLAMP, D3DTEXF_LINEAR);
        spstage->SetTexture(g_spAttenuationXY);
        sppass->SetStage(4, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 5, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->SetStage(5, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 6, D3DTADDRESS_CLAMP, D3DTEXF_LINEAR);
        sppass->SetStage(6, spstage);
    }
    sppass->SetVertexShader(apkVertexShaders[11]);
    sppass->SetPixelShader((NiD3DPixelShader*)GetShadowLightPixelShader(0x4c));
    sppass->SetRenderState(D3DRS_ALPHABLENDENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ALPHATESTENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ZENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZFUNC, BS_ZFUNC_LESSEQUAL, false);
    sppass->SetRenderState(D3DRS_ZWRITEENABLE, 1, false);
    sppass->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    g_auiPassKey[BSSM_AD2_SbShp] = g_auiPassKey[BSSM_AD2_Shp];
    g_auiPassValue[BSSM_AD2_SbShp] = g_auiPassValue[BSSM_AD2_Shp];
    g_auiPassTable0[BSSM_AD2_SbShp] = g_auiPassTable0[BSSM_AD2_Shp];
    g_auiPassTable3[BSSM_AD2_SbShp] = g_auiPassTable3[BSSM_AD2_Shp];
    sppass = g_aspSpeedTreeBranchPasses[12];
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
        BSShader::SetupDefaultStage(spstage, 4, D3DTADDRESS_CLAMP, D3DTEXF_LINEAR);
        spstage->SetTexture(g_spAttenuationXY);
        sppass->SetStage(4, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 5, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->SetStage(5, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 6, D3DTADDRESS_CLAMP, D3DTEXF_LINEAR);
        sppass->SetStage(6, spstage);
    }
    sppass->SetVertexShader(apkVertexShaders[12]);
    sppass->SetPixelShader((NiD3DPixelShader*)GetShadowLightPixelShader(0x4e));
    sppass->SetRenderState(D3DRS_ALPHABLENDENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ALPHATESTENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ZENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZFUNC, BS_ZFUNC_LESSEQUAL, false);
    sppass->SetRenderState(D3DRS_ZWRITEENABLE, 1, false);
    sppass->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    g_auiPassKey[BSSM_AD3_Sb] = g_auiPassKey[BSSM_AD3];
    g_auiPassValue[BSSM_AD3_Sb] = g_auiPassValue[BSSM_AD3];
    g_auiPassTable0[BSSM_AD3_Sb] = g_auiPassTable0[BSSM_AD3];
    g_auiPassTable3[BSSM_AD3_Sb] = g_auiPassTable3[BSSM_AD3];
    sppass = g_aspSpeedTreeBranchPasses[13];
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
        BSShader::SetupDefaultStage(spstage, 4, D3DTADDRESS_CLAMP, D3DTEXF_LINEAR);
        spstage->SetTexture(g_spAttenuationXY);
        sppass->SetStage(4, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 5, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->SetStage(5, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 6, D3DTADDRESS_CLAMP, D3DTEXF_LINEAR);
        sppass->SetStage(6, spstage);
    }
    sppass->SetVertexShader(apkVertexShaders[13]);
    sppass->SetPixelShader((NiD3DPixelShader*)GetShadowLightPixelShader(0x50));
    sppass->SetRenderState(D3DRS_ALPHABLENDENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ALPHATESTENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ZENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZFUNC, BS_ZFUNC_LESSEQUAL, false);
    sppass->SetRenderState(D3DRS_ZWRITEENABLE, 1, false);
    sppass->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    g_auiPassKey[BSSM_AD3_SbShp] = g_auiPassKey[BSSM_AD3_Shp];
    g_auiPassValue[BSSM_AD3_SbShp] = g_auiPassValue[BSSM_AD3_Shp];
    g_auiPassTable0[BSSM_AD3_SbShp] = g_auiPassTable0[BSSM_AD3_Shp];
    g_auiPassTable3[BSSM_AD3_SbShp] = g_auiPassTable3[BSSM_AD3_Shp];
    sppass = g_aspSpeedTreeBranchPasses[14];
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
        BSShader::SetupDefaultStage(spstage, 5, D3DTADDRESS_CLAMP, D3DTEXF_LINEAR);
        spstage->SetTexture(g_spAttenuationXY);
        sppass->SetStage(5, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 6, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->SetStage(6, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 7, D3DTADDRESS_CLAMP, D3DTEXF_LINEAR);
        sppass->SetStage(7, spstage);
    }
    sppass->SetVertexShader(apkVertexShaders[14]);
    sppass->SetPixelShader((NiD3DPixelShader*)GetShadowLightPixelShader(0x2f));
    sppass->SetRenderState(D3DRS_ALPHABLENDENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ALPHATESTENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ZENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZFUNC, BS_ZFUNC_LESSEQUAL, false);
    sppass->SetRenderState(D3DRS_ZWRITEENABLE, 1, false);
    sppass->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    g_auiPassKey[BSSM_ADT_Sb] = g_auiPassKey[BSSM_ADT];
    g_auiPassValue[BSSM_ADT_Sb] = g_auiPassValue[BSSM_ADT];
    g_auiPassTable0[BSSM_ADT_Sb] = g_auiPassTable0[BSSM_ADT];
    g_auiPassTable3[BSSM_ADT_Sb] = g_auiPassTable3[BSSM_ADT];
    sppass = g_aspSpeedTreeBranchPasses[15];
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
        BSShader::SetupDefaultStage(spstage, 5, D3DTADDRESS_CLAMP, D3DTEXF_LINEAR);
        spstage->SetTexture(g_spAttenuationXY);
        sppass->SetStage(5, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 6, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->SetStage(6, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 7, D3DTADDRESS_CLAMP, D3DTEXF_LINEAR);
        sppass->SetStage(7, spstage);
    }
    sppass->SetVertexShader(apkVertexShaders[15]);
    sppass->SetPixelShader((NiD3DPixelShader*)GetShadowLightPixelShader(0x32));
    sppass->SetRenderState(D3DRS_ALPHABLENDENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ALPHATESTENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ZENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZFUNC, BS_ZFUNC_LESSEQUAL, false);
    sppass->SetRenderState(D3DRS_ZWRITEENABLE, 1, false);
    sppass->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    g_auiPassKey[BSSM_ADT_SbShp] = g_auiPassKey[BSSM_ADT_Shp];
    g_auiPassValue[BSSM_ADT_SbShp] = g_auiPassValue[BSSM_ADT_Shp];
    g_auiPassTable0[BSSM_ADT_SbShp] = g_auiPassTable0[BSSM_ADT_Shp];
    g_auiPassTable3[BSSM_ADT_SbShp] = g_auiPassTable3[BSSM_ADT_Shp];
    sppass = g_aspSpeedTreeBranchPasses[16];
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
        BSShader::SetupDefaultStage(spstage, 5, D3DTADDRESS_CLAMP, D3DTEXF_LINEAR);
        spstage->SetTexture(g_spAttenuationXY);
        sppass->SetStage(5, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 6, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->SetStage(6, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 7, D3DTADDRESS_CLAMP, D3DTEXF_LINEAR);
        sppass->SetStage(7, spstage);
    }
    sppass->SetVertexShader(apkVertexShaders[16]);
    sppass->SetPixelShader((NiD3DPixelShader*)GetShadowLightPixelShader(0x38));
    sppass->SetRenderState(D3DRS_ALPHABLENDENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ALPHATESTENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ZENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZFUNC, BS_ZFUNC_LESSEQUAL, false);
    sppass->SetRenderState(D3DRS_ZWRITEENABLE, 1, false);
    sppass->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    g_auiPassKey[BSSM_ADT2_Sb] = g_auiPassKey[BSSM_ADT2];
    g_auiPassValue[BSSM_ADT2_Sb] = g_auiPassValue[BSSM_ADT2];
    g_auiPassTable0[BSSM_ADT2_Sb] = g_auiPassTable0[BSSM_ADT2];
    g_auiPassTable3[BSSM_ADT2_Sb] = g_auiPassTable3[BSSM_ADT2];
    sppass = g_aspSpeedTreeBranchPasses[17];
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
        BSShader::SetupDefaultStage(spstage, 5, D3DTADDRESS_CLAMP, D3DTEXF_LINEAR);
        spstage->SetTexture(g_spAttenuationXY);
        sppass->SetStage(5, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 6, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->SetStage(6, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 7, D3DTADDRESS_CLAMP, D3DTEXF_LINEAR);
        sppass->SetStage(7, spstage);
    }
    sppass->SetVertexShader(apkVertexShaders[17]);
    sppass->SetPixelShader((NiD3DPixelShader*)GetShadowLightPixelShader(0x3b));
    sppass->SetRenderState(D3DRS_ALPHABLENDENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ALPHATESTENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ZENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZFUNC, BS_ZFUNC_LESSEQUAL, false);
    sppass->SetRenderState(D3DRS_ZWRITEENABLE, 1, false);
    sppass->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    g_auiPassKey[BSSM_ADT2_SbShp] = g_auiPassKey[BSSM_ADT2_Shp];
    g_auiPassValue[BSSM_ADT2_SbShp] = g_auiPassValue[BSSM_ADT2_Shp];
    g_auiPassTable0[BSSM_ADT2_SbShp] = g_auiPassTable0[BSSM_ADT2_Shp];
    g_auiPassTable3[BSSM_ADT2_SbShp] = g_auiPassTable3[BSSM_ADT2_Shp];
    sppass = g_aspSpeedTreeBranchPasses[18];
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
        BSShader::SetupDefaultStage(spstage, 5, D3DTADDRESS_CLAMP, D3DTEXF_LINEAR);
        spstage->SetTexture(g_spAttenuationXY);
        sppass->SetStage(5, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 6, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->SetStage(6, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 7, D3DTADDRESS_CLAMP, D3DTEXF_LINEAR);
        sppass->SetStage(7, spstage);
    }
    sppass->SetVertexShader(apkVertexShaders[18]);
    sppass->SetPixelShader((NiD3DPixelShader*)GetShadowLightPixelShader(0x3e));
    sppass->SetRenderState(D3DRS_ALPHABLENDENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ALPHATESTENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ZENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZFUNC, BS_ZFUNC_LESSEQUAL, false);
    sppass->SetRenderState(D3DRS_ZWRITEENABLE, 1, false);
    sppass->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    g_auiPassKey[BSSM_ADTS_Sb] = g_auiPassKey[BSSM_ADTS];
    g_auiPassValue[BSSM_ADTS_Sb] = g_auiPassValue[BSSM_ADTS];
    g_auiPassTable0[BSSM_ADTS_Sb] = g_auiPassTable0[BSSM_ADTS];
    g_auiPassTable3[BSSM_ADTS_Sb] = g_auiPassTable3[BSSM_ADTS];
    sppass = g_aspSpeedTreeBranchPasses[19];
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
        BSShader::SetupDefaultStage(spstage, 5, D3DTADDRESS_CLAMP, D3DTEXF_LINEAR);
        spstage->SetTexture(g_spAttenuationXY);
        sppass->SetStage(5, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 6, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->SetStage(6, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 7, D3DTADDRESS_CLAMP, D3DTEXF_LINEAR);
        sppass->SetStage(7, spstage);
    }
    sppass->SetVertexShader(apkVertexShaders[19]);
    sppass->SetPixelShader((NiD3DPixelShader*)GetShadowLightPixelShader(0x41));
    sppass->SetRenderState(D3DRS_ALPHABLENDENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ALPHATESTENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ZENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZFUNC, BS_ZFUNC_LESSEQUAL, false);
    sppass->SetRenderState(D3DRS_ZWRITEENABLE, 1, false);
    sppass->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    g_auiPassKey[BSSM_ADTS_SbShp] = g_auiPassKey[BSSM_ADTS_Shp];
    g_auiPassValue[BSSM_ADTS_SbShp] = g_auiPassValue[BSSM_ADTS_Shp];
    g_auiPassTable0[BSSM_ADTS_SbShp] = g_auiPassTable0[BSSM_ADTS_Shp];
    g_auiPassTable3[BSSM_ADTS_SbShp] = g_auiPassTable3[BSSM_ADTS_Shp];
    sppass = g_aspSpeedTreeBranchPasses[20];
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
        BSShader::SetupDefaultStage(spstage, 5, D3DTADDRESS_CLAMP, D3DTEXF_LINEAR);
        spstage->SetTexture(g_spAttenuationXY);
        sppass->SetStage(5, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 6, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->SetStage(6, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 7, D3DTADDRESS_CLAMP, D3DTEXF_LINEAR);
        sppass->SetStage(7, spstage);
    }
    sppass->SetVertexShader(apkVertexShaders[20]);
    sppass->SetPixelShader((NiD3DPixelShader*)GetShadowLightPixelShader(0x44));
    sppass->SetRenderState(D3DRS_ALPHABLENDENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ALPHATESTENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ZENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZFUNC, BS_ZFUNC_LESSEQUAL, false);
    sppass->SetRenderState(D3DRS_ZWRITEENABLE, 1, false);
    sppass->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    g_auiPassKey[BSSM_ADTS2_Sb] = g_auiPassKey[BSSM_ADTS2];
    g_auiPassValue[BSSM_ADTS2_Sb] = g_auiPassValue[BSSM_ADTS2];
    g_auiPassTable0[BSSM_ADTS2_Sb] = g_auiPassTable0[BSSM_ADTS2];
    g_auiPassTable3[BSSM_ADTS2_Sb] = g_auiPassTable3[BSSM_ADTS2];
    sppass = g_aspSpeedTreeBranchPasses[21];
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
        BSShader::SetupDefaultStage(spstage, 5, D3DTADDRESS_CLAMP, D3DTEXF_LINEAR);
        spstage->SetTexture(g_spAttenuationXY);
        sppass->SetStage(5, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 6, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->SetStage(6, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 7, D3DTADDRESS_CLAMP, D3DTEXF_LINEAR);
        sppass->SetStage(7, spstage);
    }
    sppass->SetVertexShader(apkVertexShaders[21]);
    sppass->SetPixelShader((NiD3DPixelShader*)GetShadowLightPixelShader(0x47));
    sppass->SetRenderState(D3DRS_ALPHABLENDENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ALPHATESTENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ZENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZFUNC, BS_ZFUNC_LESSEQUAL, false);
    sppass->SetRenderState(D3DRS_ZWRITEENABLE, 1, false);
    sppass->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    g_auiPassKey[BSSM_ADTS2_SbShp] = g_auiPassKey[BSSM_ADTS2_Shp];
    g_auiPassValue[BSSM_ADTS2_SbShp] = g_auiPassValue[BSSM_ADTS2_Shp];
    g_auiPassTable0[BSSM_ADTS2_SbShp] = g_auiPassTable0[BSSM_ADTS2_Shp];
    g_auiPassTable3[BSSM_ADTS2_SbShp] = g_auiPassTable3[BSSM_ADTS2_Shp];
    sppass = g_aspSpeedTreeBranchPasses[22];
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
        BSShader::SetupDefaultStage(spstage, 3, D3DTADDRESS_CLAMP, D3DTEXF_LINEAR);
        sppass->SetStage(3, spstage);
    }
    sppass->SetVertexShader(apkVertexShaders[22]);
    sppass->SetPixelShader((NiD3DPixelShader*)GetShadowLightPixelShader(0x52));
    sppass->SetRenderState(D3DRS_ALPHABLENDENABLE, 1, false);
    sppass->SetRenderState(D3DRS_SRCBLEND, D3DBLEND_ONE, false);
    sppass->SetRenderState(D3DRS_DESTBLEND, D3DBLEND_ONE, false);
    sppass->SetRenderState(D3DRS_ALPHATESTENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ZENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZFUNC, D3DCMP_EQUAL, false);
    sppass->SetRenderState(D3DRS_ZWRITEENABLE, 0, false);
    sppass->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    g_auiPassKey[BSSM_DIFFUSEPT2_Sb] = g_auiPassKey[BSSM_DIFFUSEPT2];
    g_auiPassValue[BSSM_DIFFUSEPT2_Sb] = g_auiPassValue[BSSM_DIFFUSEPT2];
    g_auiPassTable0[BSSM_DIFFUSEPT2_Sb] = g_auiPassTable0[BSSM_DIFFUSEPT2];
    g_auiPassTable3[BSSM_DIFFUSEPT2_Sb] = g_auiPassTable3[BSSM_DIFFUSEPT2];
    sppass = g_aspSpeedTreeBranchPasses[23];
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
        BSShader::SetupDefaultStage(spstage, 3, D3DTADDRESS_CLAMP, D3DTEXF_LINEAR);
        sppass->SetStage(3, spstage);
    }
    sppass->SetVertexShader(apkVertexShaders[23]);
    sppass->SetPixelShader((NiD3DPixelShader*)GetShadowLightPixelShader(0x53));
    sppass->SetRenderState(D3DRS_ALPHABLENDENABLE, 1, false);
    sppass->SetRenderState(D3DRS_SRCBLEND, D3DBLEND_ONE, false);
    sppass->SetRenderState(D3DRS_DESTBLEND, D3DBLEND_ONE, false);
    sppass->SetRenderState(D3DRS_ALPHATESTENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ZENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZFUNC, D3DCMP_EQUAL, false);
    sppass->SetRenderState(D3DRS_ZWRITEENABLE, 0, false);
    sppass->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    g_auiPassKey[BSSM_DIFFUSEPT3_Sb] = g_auiPassKey[BSSM_DIFFUSEPT3];
    g_auiPassValue[BSSM_DIFFUSEPT3_Sb] = g_auiPassValue[BSSM_DIFFUSEPT3];
    g_auiPassTable0[BSSM_DIFFUSEPT3_Sb] = g_auiPassTable0[BSSM_DIFFUSEPT3];
    g_auiPassTable3[BSSM_DIFFUSEPT3_Sb] = g_auiPassTable3[BSSM_DIFFUSEPT3];
    sppass = g_aspSpeedTreeBranchPasses[24];
    if (sppass->GetStageCount() < 6)
    {
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 0, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->SetStage(sppass->m_uiCurrentStage, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 1, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->SetStage(1, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 2, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->SetStage(2, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        spstage->SetTexture(g_spAttenuationXY);
        BSShader::SetupDefaultStage(spstage, 3, D3DTADDRESS_CLAMP, D3DTEXF_LINEAR);
        sppass->SetStage(3, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 4, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->SetStage(4, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 5, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->SetStage(5, spstage);
    }
    sppass->SetVertexShader(apkVertexShaders[24]);
    sppass->SetPixelShader((NiD3DPixelShader*)GetShadowLightPixelShader(0x54));
    sppass->SetRenderState(D3DRS_ALPHABLENDENABLE, 1, false);
    sppass->SetRenderState(D3DRS_SRCBLEND, D3DBLEND_ONE, false);
    sppass->SetRenderState(D3DRS_DESTBLEND, D3DBLEND_ONE, false);
    sppass->SetRenderState(D3DRS_ALPHATESTENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ZENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZFUNC, D3DCMP_EQUAL, false);
    sppass->SetRenderState(D3DRS_ZWRITEENABLE, 0, false);
    sppass->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    g_auiPassKey[BSSM_2x_SPECULARDIR_Sb] = g_auiPassKey[BSSM_2x_SPECULARDIR];
    g_auiPassValue[BSSM_2x_SPECULARDIR_Sb] = g_auiPassValue[BSSM_2x_SPECULARDIR];
    g_auiPassTable0[BSSM_2x_SPECULARDIR_Sb] = g_auiPassTable0[BSSM_2x_SPECULARDIR];
    g_auiPassTable3[BSSM_2x_SPECULARDIR_Sb] = g_auiPassTable3[BSSM_2x_SPECULARDIR];
    sppass = g_aspSpeedTreeBranchPasses[25];
    if (sppass->GetStageCount() < 6)
    {
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 0, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->SetStage(sppass->m_uiCurrentStage, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 1, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->SetStage(1, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 2, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->SetStage(2, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        spstage->SetTexture(g_spAttenuationXY);
        BSShader::SetupDefaultStage(spstage, 3, D3DTADDRESS_CLAMP, D3DTEXF_LINEAR);
        sppass->SetStage(3, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 4, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->SetStage(4, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 5, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->SetStage(5, spstage);
    }
    sppass->SetVertexShader(apkVertexShaders[25]);
    sppass->SetPixelShader((NiD3DPixelShader*)GetShadowLightPixelShader(0x56));
    sppass->SetRenderState(D3DRS_ALPHABLENDENABLE, 1, false);
    sppass->SetRenderState(D3DRS_SRCBLEND, D3DBLEND_ONE, false);
    sppass->SetRenderState(D3DRS_DESTBLEND, D3DBLEND_ONE, false);
    sppass->SetRenderState(D3DRS_ALPHATESTENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ZENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZFUNC, D3DCMP_EQUAL, false);
    sppass->SetRenderState(D3DRS_ZWRITEENABLE, 0, false);
    sppass->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    g_auiPassKey[BSSM_2x_SPECULARDIR_SbShp] = g_auiPassKey[BSSM_2x_SPECULARDIR_Shp];
    g_auiPassValue[BSSM_2x_SPECULARDIR_SbShp] = g_auiPassValue[BSSM_2x_SPECULARDIR_Shp];
    g_auiPassTable0[BSSM_2x_SPECULARDIR_SbShp] = g_auiPassTable0[BSSM_2x_SPECULARDIR_Shp];
    g_auiPassTable3[BSSM_2x_SPECULARDIR_SbShp] = g_auiPassTable3[BSSM_2x_SPECULARDIR_Shp];
    sppass = g_aspSpeedTreeBranchPasses[26];
    if (sppass->GetStageCount() < 6)
    {
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 0, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->SetStage(sppass->m_uiCurrentStage, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 1, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->SetStage(1, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 2, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->SetStage(2, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        spstage->SetTexture(g_spAttenuationXY);
        BSShader::SetupDefaultStage(spstage, 3, D3DTADDRESS_CLAMP, D3DTEXF_LINEAR);
        sppass->SetStage(3, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 4, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->SetStage(4, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 5, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->SetStage(5, spstage);
    }
    sppass->SetVertexShader(apkVertexShaders[26]);
    sppass->SetPixelShader((NiD3DPixelShader*)GetShadowLightPixelShader(0x58));
    sppass->SetRenderState(D3DRS_ALPHABLENDENABLE, 1, false);
    sppass->SetRenderState(D3DRS_SRCBLEND, D3DBLEND_ONE, false);
    sppass->SetRenderState(D3DRS_DESTBLEND, D3DBLEND_ONE, false);
    sppass->SetRenderState(D3DRS_ALPHATESTENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ZENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZFUNC, D3DCMP_EQUAL, false);
    sppass->SetRenderState(D3DRS_ZWRITEENABLE, 0, false);
    sppass->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    g_auiPassKey[BSSM_2x_SPECULARPT_Sb] = g_auiPassKey[BSSM_2x_SPECULARPT];
    g_auiPassValue[BSSM_2x_SPECULARPT_Sb] = g_auiPassValue[BSSM_2x_SPECULARPT];
    g_auiPassTable0[BSSM_2x_SPECULARPT_Sb] = g_auiPassTable0[BSSM_2x_SPECULARPT];
    g_auiPassTable3[BSSM_2x_SPECULARPT_Sb] = g_auiPassTable3[BSSM_2x_SPECULARPT];
    sppass = g_aspSpeedTreeBranchPasses[27];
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
    sppass->SetVertexShader(apkVertexShaders[27]);
    sppass->SetPixelShader((NiD3DPixelShader*)GetShadowLightPixelShader(0x7b));
    sppass->SetRenderState(D3DRS_ALPHABLENDENABLE, 1, false);
    sppass->SetRenderState(D3DRS_SRCBLEND, D3DBLEND_DESTCOLOR, false);
    sppass->SetRenderState(D3DRS_DESTBLEND, D3DBLEND_ZERO, false);
    sppass->SetRenderState(D3DRS_ALPHATESTENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ZENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZFUNC, BS_ZFUNC_LESSEQUAL, false);
    sppass->SetRenderState(D3DRS_ZWRITEENABLE, 0, false);
    sppass->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    g_auiPassKey[BSSM_2x_SIMPLESHADOW_Sb] = g_auiPassKey[BSSM_2x_SIMPLESHADOW];
    g_auiPassValue[BSSM_2x_SIMPLESHADOW_Sb] = g_auiPassValue[BSSM_2x_SIMPLESHADOW];
    g_auiPassTable0[BSSM_2x_SIMPLESHADOW_Sb] = g_auiPassTable0[BSSM_2x_SIMPLESHADOW];
    g_auiPassTable3[BSSM_2x_SIMPLESHADOW_Sb] = g_auiPassTable3[BSSM_2x_SIMPLESHADOW];
}
