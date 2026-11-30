// File src: FNV PDB (d:/_fallout3/platforms/common/code/bsshader/shadowlightshader_preset_1x.cpp).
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
#include "BSShader/HairShaderProperty.h"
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
#include "BSShared/BSArchive.h"
#include "BSShared/BSBound.h"
#include "BSShared/BSCullingProcess.h"
#include "BSShared/BSStream.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DDefines.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DPass.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DShader.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DShaderConstantMap.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DTextureStage.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DUtility.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiDX9PixelFormat.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAdditionalGeometryData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAlphaProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAmbientLight.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAVObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiBillboardNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCamera.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiColor.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiDepthStencilBuffer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiDirectionalLight.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiDynamicEffectState.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiFrustumPlanes.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiGeometry.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiLight.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMaterialProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPixelData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPixelFormat.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint3.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPropertyState.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRenderer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRenderTargetGroup.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSmartPointer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSourceCubeMap.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSourceTexture.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTexture.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTexturingProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTList.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTPointerAllocator.h"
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
#include "TESShared/MessageHandler.h"
#include "SDK/BSMemory/MemoryHeap.h"
#include <stdio.h>
#include <stdlib.h>
#include "TESShared/FileIO/BSFile.h"
#include "TESShared/IOManager.h"
#include "TESShared/TESObjectREFR.h"
#include "TESShared/TESObjectTREE.h"
#include "Types.h"
#include <windows.h>

// Xbox 360 only: four fewer pixel shaders.

// Builds a group of shadow light passes.
// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x00815DB0 XB1.2.1 ? PC1.2 0x008251E0 PC1.1 0x008C01B0 PC1.0 0x008BFF90 XB1.0 ?.
void ShadowLightShader::PresetAmbDiffTexPasses_1x()
{
    NiPointer<NiD3DPass> sppass;
    sppass = 0;
    NiPointer<NiD3DTextureStage> spstage;
    spstage = 0;
    sppass = ShadowLightShader::spPass[BSSM_AMBDIFFTEX];
    if (sppass->GetStageCount() < 2)
    {
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 0, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->AppendStage(spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 1, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->AppendStage(spstage);
    }
    sppass->SetVertexShader(ShadowLightShader::pVertexShader[10]);
    sppass->SetPixelShader(ShadowLightShader::pPixelShader[9]);
    sppass->SetRenderState(D3DRS_ALPHABLENDENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ALPHATESTENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ZENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZFUNC, BS_ZFUNC_LESSEQUAL, false);
    sppass->SetRenderState(D3DRS_ZWRITEENABLE, 1, false);
    sppass->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    g_auiPassKey[BSSM_AMBDIFFTEX] = 0x82;
    g_auiPassValue[BSSM_AMBDIFFTEX] = 0xc;
    sppass = ShadowLightShader::spPass[BSSM_AMBDIFFTEX_Vc];
    if (sppass->GetStageCount() < 2)
    {
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 0, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->AppendStage(spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 1, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->AppendStage(spstage);
    }
    sppass->SetVertexShader(ShadowLightShader::pVertexShader[12]);
    sppass->SetPixelShader(ShadowLightShader::pPixelShader[13]);
    sppass->SetRenderState(D3DRS_ALPHABLENDENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ALPHATESTENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ZENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZFUNC, BS_ZFUNC_LESSEQUAL, false);
    sppass->SetRenderState(D3DRS_ZWRITEENABLE, 1, false);
    sppass->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    g_auiPassKey[BSSM_AMBDIFFTEX_Vc] = 0x82;
    g_auiPassValue[BSSM_AMBDIFFTEX_Vc] = 0xc;
    sppass = ShadowLightShader::spPass[BSSM_AMBDIFFTEX_F];
    if (sppass->GetStageCount() < 2)
    {
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 0, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->AppendStage(spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 1, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->AppendStage(spstage);
    }
    sppass->SetVertexShader(ShadowLightShader::pVertexShader[11]);
    sppass->SetPixelShader(ShadowLightShader::pPixelShader[10]);
    sppass->SetRenderState(D3DRS_ALPHABLENDENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ALPHATESTENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ZENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZFUNC, BS_ZFUNC_LESSEQUAL, false);
    sppass->SetRenderState(D3DRS_ZWRITEENABLE, 1, false);
    sppass->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    g_auiPassKey[BSSM_AMBDIFFTEX_F] = 0x18082;
    g_auiPassValue[BSSM_AMBDIFFTEX_F] = 0xc;
    g_auiPassTable0[BSSM_AMBDIFFTEX_F] = 0x18000;
    sppass = ShadowLightShader::spPass[BSSM_AMBDIFFTEX_FVc];
    if (sppass->GetStageCount() < 2)
    {
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 0, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->AppendStage(spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 1, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->AppendStage(spstage);
    }
    sppass->SetVertexShader(ShadowLightShader::pVertexShader[13]);
    sppass->SetPixelShader(ShadowLightShader::pPixelShader[14]);
    sppass->SetRenderState(D3DRS_ALPHABLENDENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ALPHATESTENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ZENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZFUNC, BS_ZFUNC_LESSEQUAL, false);
    sppass->SetRenderState(D3DRS_ZWRITEENABLE, 1, false);
    sppass->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    g_auiPassKey[BSSM_AMBDIFFTEX_FVc] = 0x18082;
    g_auiPassValue[BSSM_AMBDIFFTEX_FVc] = 0xc;
    g_auiPassTable0[BSSM_AMBDIFFTEX_FVc] = 0x18000;
    sppass = ShadowLightShader::spPass[BSSM_AMBDIFFTEX_G];
    if (sppass->GetStageCount() < 3)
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
    }
    sppass->SetVertexShader(ShadowLightShader::pVertexShader[10]);
    sppass->SetPixelShader(ShadowLightShader::pPixelShader[21]);
    sppass->SetRenderState(D3DRS_ALPHABLENDENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ALPHATESTENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ZENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZFUNC, BS_ZFUNC_LESSEQUAL, false);
    sppass->SetRenderState(D3DRS_ZWRITEENABLE, 1, false);
    sppass->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    g_auiPassKey[BSSM_AMBDIFFTEX_G] = 0x82;
    g_auiPassValue[BSSM_AMBDIFFTEX_G] = 0x8c;
    g_auiPassTable3[BSSM_AMBDIFFTEX_G] = 0x4;
    sppass = ShadowLightShader::spPass[BSSM_AMBDIFFTEX_GVc];
    if (sppass->GetStageCount() < 3)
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
    }
    sppass->SetVertexShader(ShadowLightShader::pVertexShader[12]);
    sppass->SetPixelShader(ShadowLightShader::pPixelShader[25]);
    sppass->SetRenderState(D3DRS_ALPHABLENDENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ALPHATESTENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ZENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZFUNC, BS_ZFUNC_LESSEQUAL, false);
    sppass->SetRenderState(D3DRS_ZWRITEENABLE, 1, false);
    sppass->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    g_auiPassKey[BSSM_AMBDIFFTEX_GVc] = 0x82;
    g_auiPassValue[BSSM_AMBDIFFTEX_GVc] = 0x8c;
    g_auiPassTable3[BSSM_AMBDIFFTEX_GVc] = 0x4;
    sppass = ShadowLightShader::spPass[BSSM_AMBDIFFTEX_FG];
    if (sppass->GetStageCount() < 3)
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
    }
    sppass->SetVertexShader(ShadowLightShader::pVertexShader[11]);
    sppass->SetPixelShader(ShadowLightShader::pPixelShader[22]);
    sppass->SetRenderState(D3DRS_ALPHABLENDENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ALPHATESTENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ZENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZFUNC, BS_ZFUNC_LESSEQUAL, false);
    sppass->SetRenderState(D3DRS_ZWRITEENABLE, 1, false);
    sppass->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    g_auiPassKey[BSSM_AMBDIFFTEX_FG] = 0x18082;
    g_auiPassValue[BSSM_AMBDIFFTEX_FG] = 0xc;
    g_auiPassTable0[BSSM_AMBDIFFTEX_FG] = 0x18000;
    sppass = ShadowLightShader::spPass[BSSM_AMBDIFFTEX_FGVc];
    if (sppass->GetStageCount() < 3)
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
    }
    sppass->SetVertexShader(ShadowLightShader::pVertexShader[13]);
    sppass->SetPixelShader(ShadowLightShader::pPixelShader[26]);
    sppass->SetRenderState(D3DRS_ALPHABLENDENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ALPHATESTENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ZENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZFUNC, BS_ZFUNC_LESSEQUAL, false);
    sppass->SetRenderState(D3DRS_ZWRITEENABLE, 1, false);
    sppass->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    g_auiPassKey[BSSM_AMBDIFFTEX_FGVc] = 0x18082;
    g_auiPassValue[BSSM_AMBDIFFTEX_FGVc] = 0xc;
    g_auiPassTable0[BSSM_AMBDIFFTEX_FGVc] = 0x18000;
    sppass = ShadowLightShader::spPass[BSSM_AMBDIFFTEX_Fg];
    if (sppass->GetStageCount() < 4)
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
        BSShader::SetupDefaultStage(spstage, 3, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->AppendStage(spstage);
    }
    sppass->SetVertexShader(ShadowLightShader::pVertexShader[14]);
    sppass->SetPixelShader(ShadowLightShader::pPixelShader[17]);
    sppass->SetRenderState(D3DRS_ALPHABLENDENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ALPHATESTENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ZENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZFUNC, BS_ZFUNC_LESSEQUAL, false);
    sppass->SetRenderState(D3DRS_ZWRITEENABLE, 1, false);
    sppass->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    g_auiPassKey[BSSM_AMBDIFFTEX_Fg] = 0x82;
    g_auiPassValue[BSSM_AMBDIFFTEX_Fg] = 0xc;
    sppass = ShadowLightShader::spPass[BSSM_AMBDIFFTEX_A];
    if (sppass->GetStageCount() < 2)
    {
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 0, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->AppendStage(spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 1, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->AppendStage(spstage);
    }
    sppass->SetVertexShader(ShadowLightShader::pVertexShader[10]);
    sppass->SetPixelShader(ShadowLightShader::pPixelShader[11]);
    sppass->SetRenderState(D3DRS_ALPHABLENDENABLE, 1, false);
    sppass->SetRenderState(D3DRS_SRCBLEND, D3DBLEND_SRCALPHA, false);
    sppass->SetRenderState(D3DRS_DESTBLEND, D3DBLEND_INVSRCALPHA, false);
    sppass->SetRenderState(D3DRS_ALPHATESTENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZFUNC, BS_ZFUNC_LESSEQUAL, false);
    sppass->SetRenderState(D3DRS_ZWRITEENABLE, 1, false);
    sppass->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    g_auiPassKey[BSSM_AMBDIFFTEX_A] = 0x82;
    g_auiPassValue[BSSM_AMBDIFFTEX_A] = 0xc;
    sppass = ShadowLightShader::spPass[BSSM_AMBDIFFTEX_AVc];
    if (sppass->GetStageCount() < 2)
    {
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 0, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->AppendStage(spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 1, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->AppendStage(spstage);
    }
    sppass->SetVertexShader(ShadowLightShader::pVertexShader[12]);
    sppass->SetPixelShader(ShadowLightShader::pPixelShader[15]);
    sppass->SetRenderState(D3DRS_ALPHABLENDENABLE, 1, false);
    sppass->SetRenderState(D3DRS_SRCBLEND, D3DBLEND_SRCALPHA, false);
    sppass->SetRenderState(D3DRS_DESTBLEND, D3DBLEND_INVSRCALPHA, false);
    sppass->SetRenderState(D3DRS_ALPHATESTENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZFUNC, BS_ZFUNC_LESSEQUAL, false);
    sppass->SetRenderState(D3DRS_ZWRITEENABLE, 1, false);
    sppass->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    g_auiPassKey[BSSM_AMBDIFFTEX_AVc] = 0x82;
    g_auiPassValue[BSSM_AMBDIFFTEX_AVc] = 0xc;
    sppass = ShadowLightShader::spPass[BSSM_AMBDIFFTEX_FA];
    if (sppass->GetStageCount() < 2)
    {
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 0, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->AppendStage(spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 1, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->AppendStage(spstage);
    }
    sppass->SetVertexShader(ShadowLightShader::pVertexShader[11]);
    sppass->SetPixelShader(ShadowLightShader::pPixelShader[12]);
    sppass->SetRenderState(D3DRS_ALPHABLENDENABLE, 0, false);
    sppass->SetRenderState(D3DRS_SRCBLEND, D3DBLEND_SRCALPHA, false);
    sppass->SetRenderState(D3DRS_DESTBLEND, D3DBLEND_INVSRCALPHA, false);
    sppass->SetRenderState(D3DRS_ALPHATESTENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZFUNC, BS_ZFUNC_LESSEQUAL, false);
    sppass->SetRenderState(D3DRS_ZWRITEENABLE, 1, false);
    sppass->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    g_auiPassKey[BSSM_AMBDIFFTEX_FA] = 0x18082;
    g_auiPassValue[BSSM_AMBDIFFTEX_FA] = 0xc;
    g_auiPassTable0[BSSM_AMBDIFFTEX_FA] = 0x18000;
    sppass = ShadowLightShader::spPass[BSSM_AMBDIFFTEX_FAVc];
    if (sppass->GetStageCount() < 2)
    {
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 0, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->AppendStage(spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 1, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->AppendStage(spstage);
    }
    sppass->SetVertexShader(ShadowLightShader::pVertexShader[13]);
    sppass->SetPixelShader(ShadowLightShader::pPixelShader[16]);
    sppass->SetRenderState(D3DRS_ALPHABLENDENABLE, 0, false);
    sppass->SetRenderState(D3DRS_SRCBLEND, D3DBLEND_SRCALPHA, false);
    sppass->SetRenderState(D3DRS_DESTBLEND, D3DBLEND_INVSRCALPHA, false);
    sppass->SetRenderState(D3DRS_ALPHATESTENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZFUNC, BS_ZFUNC_LESSEQUAL, false);
    sppass->SetRenderState(D3DRS_ZWRITEENABLE, 1, false);
    sppass->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    g_auiPassKey[BSSM_AMBDIFFTEX_FAVc] = 0x18082;
    g_auiPassValue[BSSM_AMBDIFFTEX_FAVc] = 0xc;
    g_auiPassTable0[BSSM_AMBDIFFTEX_FAVc] = 0x18000;
    sppass = ShadowLightShader::spPass[BSSM_AMBDIFFTEX_GA];
    if (sppass->GetStageCount() < 3)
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
    }
    sppass->SetVertexShader(ShadowLightShader::pVertexShader[10]);
    sppass->SetPixelShader(ShadowLightShader::pPixelShader[23]);
    sppass->SetRenderState(D3DRS_ALPHABLENDENABLE, 1, false);
    sppass->SetRenderState(D3DRS_SRCBLEND, D3DBLEND_SRCALPHA, false);
    sppass->SetRenderState(D3DRS_DESTBLEND, D3DBLEND_INVSRCALPHA, false);
    sppass->SetRenderState(D3DRS_ALPHATESTENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZFUNC, BS_ZFUNC_LESSEQUAL, false);
    sppass->SetRenderState(D3DRS_ZWRITEENABLE, 1, false);
    sppass->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    g_auiPassKey[BSSM_AMBDIFFTEX_GA] = 0x82;
    g_auiPassValue[BSSM_AMBDIFFTEX_GA] = 0x8c;
    g_auiPassTable3[BSSM_AMBDIFFTEX_GA] = 0x4;
    sppass = ShadowLightShader::spPass[BSSM_AMBDIFFTEX_GAVc];
    if (sppass->GetStageCount() < 3)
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
    }
    sppass->SetVertexShader(ShadowLightShader::pVertexShader[12]);
    sppass->SetPixelShader(ShadowLightShader::pPixelShader[27]);
    sppass->SetRenderState(D3DRS_ALPHABLENDENABLE, 1, false);
    sppass->SetRenderState(D3DRS_SRCBLEND, D3DBLEND_SRCALPHA, false);
    sppass->SetRenderState(D3DRS_DESTBLEND, D3DBLEND_INVSRCALPHA, false);
    sppass->SetRenderState(D3DRS_ALPHATESTENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZFUNC, BS_ZFUNC_LESSEQUAL, false);
    sppass->SetRenderState(D3DRS_ZWRITEENABLE, 1, false);
    sppass->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    g_auiPassKey[BSSM_AMBDIFFTEX_GAVc] = 0x82;
    g_auiPassValue[BSSM_AMBDIFFTEX_GAVc] = 0x8c;
    g_auiPassTable3[BSSM_AMBDIFFTEX_GAVc] = 0x4;
    sppass = ShadowLightShader::spPass[BSSM_AMBDIFFTEX_FFg];
    if (sppass->GetStageCount() < 4)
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
        BSShader::SetupDefaultStage(spstage, 3, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->AppendStage(spstage);
    }
    sppass->SetVertexShader(ShadowLightShader::pVertexShader[15]);
    sppass->SetPixelShader(ShadowLightShader::pPixelShader[18]);
    sppass->SetRenderState(D3DRS_ALPHABLENDENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ALPHATESTENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ZENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZFUNC, BS_ZFUNC_LESSEQUAL, false);
    sppass->SetRenderState(D3DRS_ZWRITEENABLE, 1, false);
    sppass->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    g_auiPassKey[BSSM_AMBDIFFTEX_FFg] = 0x18082;
    g_auiPassValue[BSSM_AMBDIFFTEX_FFg] = 0xc;
    g_auiPassTable0[BSSM_AMBDIFFTEX_FFg] = 0x18000;
    sppass = ShadowLightShader::spPass[BSSM_AMBDIFFTEX_FgA];
    if (sppass->GetStageCount() < 4)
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
        BSShader::SetupDefaultStage(spstage, 3, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->AppendStage(spstage);
    }
    sppass->SetVertexShader(ShadowLightShader::pVertexShader[14]);
    sppass->SetPixelShader(ShadowLightShader::pPixelShader[19]);
    sppass->SetRenderState(D3DRS_ALPHABLENDENABLE, 1, false);
    sppass->SetRenderState(D3DRS_SRCBLEND, D3DBLEND_SRCALPHA, false);
    sppass->SetRenderState(D3DRS_DESTBLEND, D3DBLEND_INVSRCALPHA, false);
    sppass->SetRenderState(D3DRS_ALPHATESTENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ZENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZFUNC, BS_ZFUNC_LESSEQUAL, false);
    sppass->SetRenderState(D3DRS_ZWRITEENABLE, 1, false);
    sppass->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    g_auiPassKey[BSSM_AMBDIFFTEX_FgA] = 0x82;
    g_auiPassValue[BSSM_AMBDIFFTEX_FgA] = 0xc;
    ShadowLightShader::spPass[BSSM_AMBDIFFTEX_GFgA] = 0;
    ShadowLightShader::spPass[BSSM_AMBDIFFTEX_FGFgA] = 0;
    sppass = ShadowLightShader::spPass[BSSM_AMBDIFFTEX_S];
    if (sppass->GetStageCount() < 2)
    {
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 0, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->AppendStage(spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 1, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->AppendStage(spstage);
    }
    sppass->SetVertexShader(ShadowLightShader::pVertexShader[41]);
    sppass->SetPixelShader(ShadowLightShader::pPixelShader[9]);
    sppass->SetRenderState(D3DRS_ALPHABLENDENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ALPHATESTENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ZENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZFUNC, BS_ZFUNC_LESSEQUAL, false);
    sppass->SetRenderState(D3DRS_ZWRITEENABLE, 1, false);
    sppass->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    g_auiPassKey[BSSM_AMBDIFFTEX_S] = 0x40088;
    g_auiPassValue[BSSM_AMBDIFFTEX_S] = 0xc;
    sppass = ShadowLightShader::spPass[BSSM_AMBDIFFTEX_SVc];
    if (sppass->GetStageCount() < 2)
    {
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 0, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->AppendStage(spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 1, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->AppendStage(spstage);
    }
    sppass->SetVertexShader(ShadowLightShader::pVertexShader[42]);
    sppass->SetPixelShader(ShadowLightShader::pPixelShader[13]);
    sppass->SetRenderState(D3DRS_ALPHABLENDENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ALPHATESTENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ZENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZFUNC, BS_ZFUNC_LESSEQUAL, false);
    sppass->SetRenderState(D3DRS_ZWRITEENABLE, 1, false);
    sppass->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    g_auiPassKey[BSSM_AMBDIFFTEX_SVc] = 0x40088;
    g_auiPassValue[BSSM_AMBDIFFTEX_SVc] = 0xc;
    sppass = ShadowLightShader::spPass[BSSM_AMBDIFFTEX_SF];
    if (sppass->GetStageCount() < 2)
    {
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 0, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->AppendStage(spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 1, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->AppendStage(spstage);
    }
    sppass->SetVertexShader(ShadowLightShader::pVertexShader[43]);
    sppass->SetPixelShader(ShadowLightShader::pPixelShader[10]);
    sppass->SetRenderState(D3DRS_ALPHABLENDENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ALPHATESTENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ZENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZFUNC, BS_ZFUNC_LESSEQUAL, false);
    sppass->SetRenderState(D3DRS_ZWRITEENABLE, 1, false);
    sppass->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    g_auiPassKey[BSSM_AMBDIFFTEX_SF] = 0x58088;
    g_auiPassValue[BSSM_AMBDIFFTEX_SF] = 0xc;
    g_auiPassTable0[BSSM_AMBDIFFTEX_SF] = 0x18000;
    sppass = ShadowLightShader::spPass[BSSM_AMBDIFFTEX_SFVc];
    if (sppass->GetStageCount() < 2)
    {
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 0, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->AppendStage(spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 1, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->AppendStage(spstage);
    }
    sppass->SetVertexShader(ShadowLightShader::pVertexShader[44]);
    sppass->SetPixelShader(ShadowLightShader::pPixelShader[14]);
    sppass->SetRenderState(D3DRS_ALPHABLENDENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ALPHATESTENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ZENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZFUNC, BS_ZFUNC_LESSEQUAL, false);
    sppass->SetRenderState(D3DRS_ZWRITEENABLE, 1, false);
    sppass->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    g_auiPassKey[BSSM_AMBDIFFTEX_SFVc] = 0x58088;
    g_auiPassValue[BSSM_AMBDIFFTEX_SFVc] = 0xc;
    g_auiPassTable0[BSSM_AMBDIFFTEX_SFVc] = 0x18000;
    sppass = ShadowLightShader::spPass[BSSM_AMBDIFFTEX_SG];
    if (sppass->GetStageCount() < 3)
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
    }
    sppass->SetVertexShader(ShadowLightShader::pVertexShader[41]);
    sppass->SetPixelShader(ShadowLightShader::pPixelShader[21]);
    sppass->SetRenderState(D3DRS_ALPHABLENDENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ALPHATESTENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ZENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZFUNC, BS_ZFUNC_LESSEQUAL, false);
    sppass->SetRenderState(D3DRS_ZWRITEENABLE, 1, false);
    sppass->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    g_auiPassKey[BSSM_AMBDIFFTEX_SG] = 0x40088;
    g_auiPassValue[BSSM_AMBDIFFTEX_SG] = 0x8c;
    g_auiPassTable3[BSSM_AMBDIFFTEX_SG] = 0x4;
    sppass = ShadowLightShader::spPass[BSSM_AMBDIFFTEX_SFG];
    if (sppass->GetStageCount() < 3)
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
    }
    sppass->SetVertexShader(ShadowLightShader::pVertexShader[43]);
    sppass->SetPixelShader(ShadowLightShader::pPixelShader[22]);
    sppass->SetRenderState(D3DRS_ALPHABLENDENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ALPHATESTENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ZENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZFUNC, BS_ZFUNC_LESSEQUAL, false);
    sppass->SetRenderState(D3DRS_ZWRITEENABLE, 1, false);
    sppass->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    g_auiPassKey[BSSM_AMBDIFFTEX_SFG] = 0x58088;
    g_auiPassValue[BSSM_AMBDIFFTEX_SFG] = 0x8c;
    g_auiPassTable0[BSSM_AMBDIFFTEX_SFG] = 0x18000;
    g_auiPassTable3[BSSM_AMBDIFFTEX_SFG] = 0x4;
    sppass = ShadowLightShader::spPass[BSSM_AMBDIFFTEX_SFGVc];
    if (sppass->GetStageCount() < 3)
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
    }
    sppass->SetVertexShader(ShadowLightShader::pVertexShader[44]);
    sppass->SetPixelShader(ShadowLightShader::pPixelShader[26]);
    sppass->SetRenderState(D3DRS_ALPHABLENDENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ALPHATESTENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ZENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZFUNC, BS_ZFUNC_LESSEQUAL, false);
    sppass->SetRenderState(D3DRS_ZWRITEENABLE, 1, false);
    sppass->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    g_auiPassKey[BSSM_AMBDIFFTEX_SFG] = 0x58088;
    g_auiPassValue[BSSM_AMBDIFFTEX_SFG] = 0x8c;
    g_auiPassTable0[BSSM_AMBDIFFTEX_SFG] = 0x18000;
    g_auiPassTable3[BSSM_AMBDIFFTEX_SFG] = 0x4;
    sppass = ShadowLightShader::spPass[BSSM_AMBDIFFTEX_SFg];
    if (sppass->GetStageCount() < 4)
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
        BSShader::SetupDefaultStage(spstage, 3, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->AppendStage(spstage);
    }
    sppass->SetVertexShader(ShadowLightShader::pVertexShader[45]);
    sppass->SetPixelShader(ShadowLightShader::pPixelShader[17]);
    sppass->SetRenderState(D3DRS_ALPHABLENDENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ALPHATESTENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ZENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZFUNC, BS_ZFUNC_LESSEQUAL, false);
    sppass->SetRenderState(D3DRS_ZWRITEENABLE, 1, false);
    sppass->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    g_auiPassKey[BSSM_AMBDIFFTEX_SFg] = 0x40088;
    g_auiPassValue[BSSM_AMBDIFFTEX_SFg] = 0xc;
    sppass = ShadowLightShader::spPass[BSSM_AMBDIFFTEX_SFFg];
    if (sppass->GetStageCount() < 4)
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
        BSShader::SetupDefaultStage(spstage, 3, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->AppendStage(spstage);
    }
    sppass->SetVertexShader(ShadowLightShader::pVertexShader[46]);
    sppass->SetPixelShader(ShadowLightShader::pPixelShader[18]);
    sppass->SetRenderState(D3DRS_ALPHABLENDENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ALPHATESTENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ZENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZFUNC, BS_ZFUNC_LESSEQUAL, false);
    sppass->SetRenderState(D3DRS_ZWRITEENABLE, 1, false);
    sppass->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    g_auiPassKey[BSSM_AMBDIFFTEX_SFFg] = 0x58088;
    g_auiPassValue[BSSM_AMBDIFFTEX_SFFg] = 0xc;
    g_auiPassTable0[BSSM_AMBDIFFTEX_SFFg] = 0x18000;
    sppass = ShadowLightShader::spPass[BSSM_AMBDIFFTEX_SA];
    if (sppass->GetStageCount() < 2)
    {
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 0, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->AppendStage(spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 1, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->AppendStage(spstage);
    }
    sppass->SetVertexShader(ShadowLightShader::pVertexShader[41]);
    sppass->SetPixelShader(ShadowLightShader::pPixelShader[11]);
    sppass->SetRenderState(D3DRS_ALPHABLENDENABLE, 1, false);
    sppass->SetRenderState(D3DRS_SRCBLEND, D3DBLEND_SRCALPHA, false);
    sppass->SetRenderState(D3DRS_DESTBLEND, D3DBLEND_INVSRCALPHA, false);
    sppass->SetRenderState(D3DRS_ALPHATESTENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZFUNC, BS_ZFUNC_LESSEQUAL, false);
    sppass->SetRenderState(D3DRS_ZWRITEENABLE, 1, false);
    sppass->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    g_auiPassKey[BSSM_AMBDIFFTEX_SA] = 0x40088;
    g_auiPassValue[BSSM_AMBDIFFTEX_SA] = 0xc;
    sppass = ShadowLightShader::spPass[BSSM_AMBDIFFTEX_SAVc];
    if (sppass->GetStageCount() < 2)
    {
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 0, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->AppendStage(spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 1, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->AppendStage(spstage);
    }
    sppass->SetVertexShader(ShadowLightShader::pVertexShader[42]);
    sppass->SetPixelShader(ShadowLightShader::pPixelShader[15]);
    sppass->SetRenderState(D3DRS_ALPHABLENDENABLE, 1, false);
    sppass->SetRenderState(D3DRS_SRCBLEND, D3DBLEND_SRCALPHA, false);
    sppass->SetRenderState(D3DRS_DESTBLEND, D3DBLEND_INVSRCALPHA, false);
    sppass->SetRenderState(D3DRS_ALPHATESTENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZFUNC, BS_ZFUNC_LESSEQUAL, false);
    sppass->SetRenderState(D3DRS_ZWRITEENABLE, 1, false);
    sppass->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    g_auiPassKey[BSSM_AMBDIFFTEX_SAVc] = 0x40088;
    g_auiPassValue[BSSM_AMBDIFFTEX_SAVc] = 0xc;
    sppass = ShadowLightShader::spPass[BSSM_AMBDIFFTEX_SFA];
    if (sppass->GetStageCount() < 2)
    {
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 0, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->AppendStage(spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 1, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->AppendStage(spstage);
    }
    sppass->SetVertexShader(ShadowLightShader::pVertexShader[43]);
    sppass->SetPixelShader(ShadowLightShader::pPixelShader[12]);
    sppass->SetRenderState(D3DRS_ALPHABLENDENABLE, 0, false);
    sppass->SetRenderState(D3DRS_SRCBLEND, D3DBLEND_SRCALPHA, false);
    sppass->SetRenderState(D3DRS_DESTBLEND, D3DBLEND_INVSRCALPHA, false);
    sppass->SetRenderState(D3DRS_ALPHATESTENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZFUNC, BS_ZFUNC_LESSEQUAL, false);
    sppass->SetRenderState(D3DRS_ZWRITEENABLE, 1, false);
    sppass->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    g_auiPassKey[BSSM_AMBDIFFTEX_SFA] = 0x58088;
    g_auiPassValue[BSSM_AMBDIFFTEX_SFA] = 0xc;
    g_auiPassTable0[BSSM_AMBDIFFTEX_SFA] = 0x18000;
    sppass = ShadowLightShader::spPass[BSSM_AMBDIFFTEX_SFAVc];
    if (sppass->GetStageCount() < 2)
    {
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 0, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->AppendStage(spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 1, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->AppendStage(spstage);
    }
    sppass->SetVertexShader(ShadowLightShader::pVertexShader[44]);
    sppass->SetPixelShader(ShadowLightShader::pPixelShader[16]);
    sppass->SetRenderState(D3DRS_ALPHABLENDENABLE, 0, false);
    sppass->SetRenderState(D3DRS_SRCBLEND, D3DBLEND_SRCALPHA, false);
    sppass->SetRenderState(D3DRS_DESTBLEND, D3DBLEND_INVSRCALPHA, false);
    sppass->SetRenderState(D3DRS_ALPHATESTENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZFUNC, BS_ZFUNC_LESSEQUAL, false);
    sppass->SetRenderState(D3DRS_ZWRITEENABLE, 1, false);
    sppass->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    g_auiPassKey[BSSM_AMBDIFFTEX_SFAVc] = 0x58088;
    g_auiPassValue[BSSM_AMBDIFFTEX_SFAVc] = 0xc;
    g_auiPassTable0[BSSM_AMBDIFFTEX_SFAVc] = 0x18000;
    sppass = ShadowLightShader::spPass[BSSM_AMBDIFFTEX_SGA];
    if (sppass->GetStageCount() < 3)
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
    }
    sppass->SetVertexShader(ShadowLightShader::pVertexShader[41]);
    sppass->SetPixelShader(ShadowLightShader::pPixelShader[23]);
    sppass->SetRenderState(D3DRS_ALPHABLENDENABLE, 1, false);
    sppass->SetRenderState(D3DRS_SRCBLEND, D3DBLEND_SRCALPHA, false);
    sppass->SetRenderState(D3DRS_DESTBLEND, D3DBLEND_INVSRCALPHA, false);
    sppass->SetRenderState(D3DRS_ALPHATESTENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZFUNC, BS_ZFUNC_LESSEQUAL, false);
    sppass->SetRenderState(D3DRS_ZWRITEENABLE, 1, false);
    sppass->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    g_auiPassKey[BSSM_AMBDIFFTEX_SGA] = 0x40088;
    g_auiPassValue[BSSM_AMBDIFFTEX_SGA] = 0x8c;
    g_auiPassTable3[BSSM_AMBDIFFTEX_SGA] = 0x4;
    sppass = ShadowLightShader::spPass[BSSM_AMBDIFFTEX_SGAVc];
    if (sppass->GetStageCount() < 3)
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
    }
    sppass->SetVertexShader(ShadowLightShader::pVertexShader[42]);
    sppass->SetPixelShader(ShadowLightShader::pPixelShader[27]);
    sppass->SetRenderState(D3DRS_ALPHABLENDENABLE, 1, false);
    sppass->SetRenderState(D3DRS_SRCBLEND, D3DBLEND_SRCALPHA, false);
    sppass->SetRenderState(D3DRS_DESTBLEND, D3DBLEND_INVSRCALPHA, false);
    sppass->SetRenderState(D3DRS_ALPHATESTENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZFUNC, BS_ZFUNC_LESSEQUAL, false);
    sppass->SetRenderState(D3DRS_ZWRITEENABLE, 1, false);
    sppass->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    g_auiPassKey[BSSM_AMBDIFFTEX_SGAVc] = 0x40088;
    g_auiPassValue[BSSM_AMBDIFFTEX_SGAVc] = 0x8c;
    g_auiPassTable3[BSSM_AMBDIFFTEX_SGAVc] = 0x4;
    sppass = ShadowLightShader::spPass[BSSM_AMBDIFFTEX_SFgA];
    if (sppass->GetStageCount() < 3)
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
        BSShader::SetupDefaultStage(spstage, 3, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->AppendStage(spstage);
    }
    sppass->SetVertexShader(ShadowLightShader::pVertexShader[45]);
    sppass->SetPixelShader(ShadowLightShader::pPixelShader[19]);
    sppass->SetRenderState(D3DRS_ALPHABLENDENABLE, 1, false);
    sppass->SetRenderState(D3DRS_SRCBLEND, D3DBLEND_SRCALPHA, false);
    sppass->SetRenderState(D3DRS_DESTBLEND, D3DBLEND_INVSRCALPHA, false);
    sppass->SetRenderState(D3DRS_ALPHATESTENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZFUNC, BS_ZFUNC_LESSEQUAL, false);
    sppass->SetRenderState(D3DRS_ZWRITEENABLE, 1, false);
    sppass->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    g_auiPassKey[BSSM_AMBDIFFTEX_SFgA] = 0x40088;
    g_auiPassValue[BSSM_AMBDIFFTEX_SFgA] = 0xc;
    g_auiPassTable3[BSSM_AMBDIFFTEX_SFgA] = 0x4;
    sppass = ShadowLightShader::spPass[BSSM_AMBDIFFTEX_SFGA];
    if (sppass->GetStageCount() < 3)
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
    }
    sppass->SetVertexShader(ShadowLightShader::pVertexShader[43]);
    sppass->SetPixelShader(ShadowLightShader::pPixelShader[24]);
    sppass->SetRenderState(D3DRS_ALPHABLENDENABLE, 1, false);
    sppass->SetRenderState(D3DRS_SRCBLEND, D3DBLEND_SRCALPHA, false);
    sppass->SetRenderState(D3DRS_DESTBLEND, D3DBLEND_INVSRCALPHA, false);
    sppass->SetRenderState(D3DRS_ALPHATESTENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZFUNC, BS_ZFUNC_LESSEQUAL, false);
    sppass->SetRenderState(D3DRS_ZWRITEENABLE, 1, false);
    sppass->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    g_auiPassKey[BSSM_AMBDIFFTEX_SFGA] = 0x58088;
    g_auiPassValue[BSSM_AMBDIFFTEX_SFGA] = 0x8c;
    g_auiPassTable0[BSSM_AMBDIFFTEX_SFGA] = 0x18000;
    g_auiPassTable3[BSSM_AMBDIFFTEX_SFGA] = 0x4;
    sppass = ShadowLightShader::spPass[BSSM_AMBDIFFTEX_SFGAVc];
    if (sppass->GetStageCount() < 3)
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
    }
    sppass->SetVertexShader(ShadowLightShader::pVertexShader[44]);
    sppass->SetPixelShader(ShadowLightShader::pPixelShader[28]);
    sppass->SetRenderState(D3DRS_ALPHABLENDENABLE, 1, false);
    sppass->SetRenderState(D3DRS_SRCBLEND, D3DBLEND_SRCALPHA, false);
    sppass->SetRenderState(D3DRS_DESTBLEND, D3DBLEND_INVSRCALPHA, false);
    sppass->SetRenderState(D3DRS_ALPHATESTENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZFUNC, BS_ZFUNC_LESSEQUAL, false);
    sppass->SetRenderState(D3DRS_ZWRITEENABLE, 1, false);
    sppass->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    g_auiPassKey[BSSM_AMBDIFFTEX_SFGAVc] = 0x58088;
    g_auiPassValue[BSSM_AMBDIFFTEX_SFGAVc] = 0x8c;
    g_auiPassTable0[BSSM_AMBDIFFTEX_SFGAVc] = 0x18000;
    g_auiPassTable3[BSSM_AMBDIFFTEX_SFGAVc] = 0x4;
    ShadowLightShader::spPass[BSSM_AMBDIFFTEX_SGFgA] = 0;
    ShadowLightShader::spPass[BSSM_AMBDIFFTEX_SFGFgA] = 0;
}

// Builds a group of shadow light passes.
// Name & locals src: FNV PDB.
// FUNCTION PC1.2.1 0x00814430 XB1.2.1 ? PC1.2 0x00823860 PC1.1 0x008BE810 PC1.0 0x008BE5F0 XB1.0 ?.
void ShadowLightShader::PresetAmbientPasses_1x()
{
    NiPointer<NiD3DPass> sppass;
    NiPointer<NiD3DTextureStage> spstage = 0;
    sppass = ShadowLightShader::spPass[BSSM_AMBIENT_OCCLUSION];
    if (sppass->GetStageCount() < 1)
    {
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 0, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->AppendStage(spstage);
    }
    sppass->SetVertexShader(ShadowLightShader::pVertexShader[0]);
    sppass->SetPixelShader(ShadowLightShader::pPixelShader[0]);
    sppass->SetRenderState(D3DRS_ALPHABLENDENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ZENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZFUNC, BS_ZFUNC_LESS, false);
    sppass->SetRenderState(D3DRS_ZWRITEENABLE, 0, false);
    sppass->SetRenderState(D3DRS_CULLMODE, D3DCULL_NONE, false);
    sppass->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    g_auiPassKey[BSSM_AMBIENT_OCCLUSION] = 0x4000a;
    g_auiPassValue[BSSM_AMBIENT_OCCLUSION] = 0x4;
    sppass = ShadowLightShader::spPass[BSSM_AMBIENT];
    if (sppass->GetStageCount() < 1)
    {
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 0, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->AppendStage(spstage);
    }
    sppass->SetVertexShader(ShadowLightShader::pVertexShader[0]);
    sppass->SetPixelShader(ShadowLightShader::pPixelShader[0]);
    sppass->SetRenderState(D3DRS_ALPHABLENDENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ALPHATESTENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ZENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZFUNC, BS_ZFUNC_LESSEQUAL, false);
    sppass->SetRenderState(D3DRS_ZWRITEENABLE, 1, false);
    sppass->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    g_auiPassKey[BSSM_AMBIENT] = 0x2;
    g_auiPassValue[BSSM_AMBIENT] = 0x4;
    sppass = ShadowLightShader::spPass[BSSM_AMBIENT_G];
    if (sppass->GetStageCount() < 1)
    {
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 0, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->AppendStage(spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 1, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->AppendStage(spstage);
    }
    sppass->SetVertexShader(ShadowLightShader::pVertexShader[24]);
    sppass->SetPixelShader(ShadowLightShader::pPixelShader[36]);
    sppass->SetRenderState(D3DRS_ALPHABLENDENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ALPHATESTENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ZENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZFUNC, BS_ZFUNC_LESSEQUAL, false);
    sppass->SetRenderState(D3DRS_ZWRITEENABLE, 1, false);
    sppass->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    g_auiPassKey[BSSM_AMBIENT_G] = 0x2;
    g_auiPassValue[BSSM_AMBIENT_G] = 0x84;
    g_auiPassTable3[BSSM_AMBIENT_G] = 0x4;
    sppass = ShadowLightShader::spPass[BSSM_AMBIENT_At];
    if (sppass->GetStageCount() < 1)
    {
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 0, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->AppendStage(spstage);
    }
    sppass->SetVertexShader(ShadowLightShader::pVertexShader[0]);
    sppass->SetPixelShader(ShadowLightShader::pPixelShader[0]);
    sppass->SetRenderState(D3DRS_ALPHABLENDENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ALPHATESTENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZFUNC, BS_ZFUNC_LESSEQUAL, false);
    sppass->SetRenderState(D3DRS_ZWRITEENABLE, 1, false);
    sppass->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    g_auiPassKey[BSSM_AMBIENT_At] = 0x2;
    g_auiPassValue[BSSM_AMBIENT_At] = 0x4;
    sppass = ShadowLightShader::spPass[BSSM_AMBIENT_GAt];
    if (sppass->GetStageCount() < 2)
    {
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 0, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->AppendStage(spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 1, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->AppendStage(spstage);
    }
    sppass->SetVertexShader(ShadowLightShader::pVertexShader[24]);
    sppass->SetPixelShader(ShadowLightShader::pPixelShader[36]);
    sppass->SetRenderState(D3DRS_ALPHABLENDENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ALPHATESTENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZFUNC, BS_ZFUNC_LESSEQUAL, false);
    sppass->SetRenderState(D3DRS_ZWRITEENABLE, 1, false);
    sppass->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    g_auiPassKey[BSSM_AMBIENT_GAt] = 0x2;
    g_auiPassValue[BSSM_AMBIENT_GAt] = 0x84;
    g_auiPassTable3[BSSM_AMBIENT_GAt] = 0x4;
    sppass = ShadowLightShader::spPass[BSSM_AMBIENT_S];
    if (sppass->GetStageCount() < 1)
    {
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 0, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->AppendStage(spstage);
    }
    sppass->SetVertexShader(ShadowLightShader::pVertexShader[31]);
    sppass->SetPixelShader(ShadowLightShader::pPixelShader[0]);
    sppass->SetRenderState(D3DRS_ALPHABLENDENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ALPHATESTENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ZENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZFUNC, BS_ZFUNC_LESSEQUAL, false);
    sppass->SetRenderState(D3DRS_ZWRITEENABLE, 1, false);
    sppass->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    g_auiPassKey[BSSM_AMBIENT_S] = 0x40008;
    g_auiPassValue[BSSM_AMBIENT_S] = 0x4;
    sppass = ShadowLightShader::spPass[BSSM_AMBIENT_SG];
    if (sppass->GetStageCount() < 1)
    {
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 0, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->AppendStage(spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 1, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->AppendStage(spstage);
    }
    sppass->SetVertexShader(ShadowLightShader::pVertexShader[51]);
    sppass->SetPixelShader(ShadowLightShader::pPixelShader[36]);
    sppass->SetRenderState(D3DRS_ALPHABLENDENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ALPHATESTENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ZENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZFUNC, BS_ZFUNC_LESSEQUAL, false);
    sppass->SetRenderState(D3DRS_ZWRITEENABLE, 1, false);
    sppass->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    g_auiPassKey[BSSM_AMBIENT_SG] = 0x40008;
    g_auiPassValue[BSSM_AMBIENT_SG] = 0x84;
    g_auiPassTable3[BSSM_AMBIENT_SG] = 0x4;
    sppass = ShadowLightShader::spPass[BSSM_AMBIENT_SAt];
    if (sppass->GetStageCount() < 1)
    {
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 0, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->AppendStage(spstage);
    }
    sppass->SetVertexShader(ShadowLightShader::pVertexShader[31]);
    sppass->SetPixelShader(ShadowLightShader::pPixelShader[0]);
    sppass->SetRenderState(D3DRS_ALPHABLENDENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ALPHATESTENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZFUNC, BS_ZFUNC_LESSEQUAL, false);
    sppass->SetRenderState(D3DRS_ZWRITEENABLE, 1, false);
    sppass->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    g_auiPassKey[BSSM_AMBIENT_SAt] = 0x40008;
    g_auiPassValue[BSSM_AMBIENT_SAt] = 0x4;
    sppass = ShadowLightShader::spPass[BSSM_AMBIENT_SGAt];
    if (sppass->GetStageCount() < 2)
    {
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 0, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->AppendStage(spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 1, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->AppendStage(spstage);
    }
    sppass->SetVertexShader(ShadowLightShader::pVertexShader[51]);
    sppass->SetPixelShader(ShadowLightShader::pPixelShader[36]);
    sppass->SetRenderState(D3DRS_ALPHABLENDENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ALPHATESTENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZFUNC, BS_ZFUNC_LESSEQUAL, false);
    sppass->SetRenderState(D3DRS_ZWRITEENABLE, 1, false);
    sppass->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    g_auiPassKey[BSSM_AMBIENT_SGAt] = 0x40008;
    g_auiPassValue[BSSM_AMBIENT_SGAt] = 0x84;
    g_auiPassTable3[BSSM_AMBIENT_SGAt] = 0x4;
    sppass = ShadowLightShader::spPass[BSSM_SELFILLUMALPHA];
    if (sppass->GetStageCount() < 1)
    {
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 0, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->AppendStage(spstage);
    }
    sppass->SetVertexShader(ShadowLightShader::pVertexShader[24]);
    sppass->SetPixelShader(ShadowLightShader::pPixelShader[37]);
    sppass->SetRenderState(D3DRS_ALPHABLENDENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ALPHATESTENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZFUNC, BS_ZFUNC_LESSEQUAL, false);
    sppass->SetRenderState(D3DRS_ZWRITEENABLE, 0, false);
    sppass->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    g_auiPassKey[BSSM_SELFILLUMALPHA] = 0x2;
    g_auiPassValue[BSSM_SELFILLUMALPHA] = 0x84;
    g_auiPassTable3[BSSM_SELFILLUMALPHA] = 0x4;
    sppass = ShadowLightShader::spPass[BSSM_SELFILLUMALPHA_S];
    if (sppass->GetStageCount() < 1)
    {
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 0, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->AppendStage(spstage);
    }
    sppass->SetVertexShader(ShadowLightShader::pVertexShader[51]);
    sppass->SetPixelShader(ShadowLightShader::pPixelShader[37]);
    sppass->SetRenderState(D3DRS_ALPHABLENDENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ALPHATESTENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZFUNC, BS_ZFUNC_LESSEQUAL, false);
    sppass->SetRenderState(D3DRS_ZWRITEENABLE, 0, false);
    sppass->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    g_auiPassKey[BSSM_SELFILLUMALPHA_S] = 0x40008;
    g_auiPassValue[BSSM_SELFILLUMALPHA_S] = 0x84;
    g_auiPassTable3[BSSM_SELFILLUMALPHA_S] = 0x4;
    sppass = ShadowLightShader::spPass[BSSM_SELFILLUMALPHABLOCK];
    sppass->SetVertexShader(ShadowLightShader::pVertexShader[24]);
    sppass->SetPixelShader(ShadowLightShader::pPixelShader[38]);
    sppass->SetRenderState(D3DRS_ALPHABLENDENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ALPHATESTENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZFUNC, BS_ZFUNC_LESSEQUAL, false);
    sppass->SetRenderState(D3DRS_ZWRITEENABLE, 0, false);
    sppass->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    g_auiPassKey[BSSM_SELFILLUMALPHABLOCK] = 0x2;
    g_auiPassValue[BSSM_SELFILLUMALPHABLOCK] = 0x84;
    g_auiPassTable3[BSSM_SELFILLUMALPHABLOCK] = 0x4;
    sppass = ShadowLightShader::spPass[BSSM_SELFILLUMALPHABLOCK_S];
    sppass->SetVertexShader(ShadowLightShader::pVertexShader[51]);
    sppass->SetPixelShader(ShadowLightShader::pPixelShader[38]);
    sppass->SetRenderState(D3DRS_ALPHABLENDENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ALPHATESTENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZFUNC, BS_ZFUNC_LESSEQUAL, false);
    sppass->SetRenderState(D3DRS_ZWRITEENABLE, 0, false);
    sppass->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    g_auiPassKey[BSSM_SELFILLUMALPHABLOCK_S] = 0x40008;
    g_auiPassValue[BSSM_SELFILLUMALPHABLOCK_S] = 0x84;
    g_auiPassTable3[BSSM_SELFILLUMALPHABLOCK_S] = 0x4;
}

// Builds a group of shadow light passes.
// Name & locals src: FNV PDB.
// FUNCTION PC1.2.1 0x0081BCE0 XB1.2.1 0x82730280 PC1.2 0x0082B110 PC1.1 0x008C6270 PC1.0 0x008C6050 XB1.0 ?.
void ShadowLightShader::PresetTexturePasses_1x()
{
    NiPointer<NiD3DPass> sppass;
    NiPointer<NiD3DTextureStage> spstage = 0;
    sppass = ShadowLightShader::spPass[BSSM_TEXTURE];
    if (sppass->GetStageCount() < 1)
    {
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 0, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->AppendStage(spstage);
    }
    sppass->SetVertexShader(ShadowLightShader::pVertexShader[5]);
    sppass->SetPixelShader(ShadowLightShader::pPixelShader[3]);
    sppass->SetRenderState(D3DRS_ALPHABLENDENABLE, 1, false);
    sppass->SetRenderState(D3DRS_SRCBLEND, D3DBLEND_DESTCOLOR, false);
    sppass->SetRenderState(D3DRS_DESTBLEND, D3DBLEND_ZERO, false);
    sppass->SetRenderState(D3DRS_ALPHATESTENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ZENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZFUNC, D3DCMP_EQUAL, false);
    sppass->SetRenderState(D3DRS_ZWRITEENABLE, 0, false);
    sppass->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    g_auiPassKey[BSSM_TEXTURE] = 0x2;
    g_auiPassValue[BSSM_TEXTURE] = 0x0;
    sppass = ShadowLightShader::spPass[BSSM_TEXTURE_Fg];
    if (sppass->GetStageCount() < 3)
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
    }
    sppass->SetVertexShader(ShadowLightShader::pVertexShader[7]);
    sppass->SetPixelShader(ShadowLightShader::pPixelShader[5]);
    sppass->SetRenderState(D3DRS_ALPHABLENDENABLE, 1, false);
    sppass->SetRenderState(D3DRS_SRCBLEND, D3DBLEND_DESTCOLOR, false);
    sppass->SetRenderState(D3DRS_DESTBLEND, D3DBLEND_ZERO, false);
    sppass->SetRenderState(D3DRS_ALPHATESTENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ZENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZFUNC, D3DCMP_EQUAL, false);
    sppass->SetRenderState(D3DRS_ZWRITEENABLE, 0, false);
    sppass->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    g_auiPassKey[BSSM_TEXTURE_Fg] = 0x2;
    g_auiPassValue[BSSM_TEXTURE_Fg] = 0x0;
    sppass = ShadowLightShader::spPass[BSSM_TEXTURE_H];
    if (sppass->GetStageCount() < 2)
    {
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 0, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->AppendStage(spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 1, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->AppendStage(spstage);
    }
    sppass->SetVertexShader(ShadowLightShader::pVertexShader[6]);
    sppass->SetPixelShader(ShadowLightShader::pPixelShader[6]);
    sppass->SetRenderState(D3DRS_ALPHABLENDENABLE, 1, false);
    sppass->SetRenderState(D3DRS_SRCBLEND, D3DBLEND_DESTCOLOR, false);
    sppass->SetRenderState(D3DRS_DESTBLEND, D3DBLEND_ZERO, false);
    sppass->SetRenderState(D3DRS_ALPHATESTENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZFUNC, D3DCMP_EQUAL, false);
    sppass->SetRenderState(D3DRS_ZWRITEENABLE, 0, false);
    sppass->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    g_auiPassKey[BSSM_TEXTURE_H] = 0x2;
    g_auiPassValue[BSSM_TEXTURE_H] = 0x80;
    sppass = ShadowLightShader::spPass[BSSM_TEXTURE_S];
    if (sppass->GetStageCount() < 1)
    {
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 0, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->AppendStage(spstage);
    }
    sppass->SetVertexShader(ShadowLightShader::pVertexShader[36]);
    sppass->SetPixelShader(ShadowLightShader::pPixelShader[3]);
    sppass->SetRenderState(D3DRS_ALPHABLENDENABLE, 1, false);
    sppass->SetRenderState(D3DRS_SRCBLEND, D3DBLEND_DESTCOLOR, false);
    sppass->SetRenderState(D3DRS_DESTBLEND, D3DBLEND_ZERO, false);
    sppass->SetRenderState(D3DRS_ALPHATESTENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ZENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZFUNC, D3DCMP_EQUAL, false);
    sppass->SetRenderState(D3DRS_ZWRITEENABLE, 0, false);
    sppass->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    g_auiPassKey[BSSM_TEXTURE_S] = 0x40008;
    g_auiPassValue[BSSM_TEXTURE_S] = 0x0;
    sppass = ShadowLightShader::spPass[BSSM_TEXTURE_Vc];
    if (sppass->GetStageCount() < 1)
    {
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 0, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->AppendStage(spstage);
    }
    sppass->SetVertexShader(ShadowLightShader::pVertexShader[6]);
    sppass->SetPixelShader(ShadowLightShader::pPixelShader[4]);
    sppass->SetRenderState(D3DRS_ALPHABLENDENABLE, 1, false);
    sppass->SetRenderState(D3DRS_SRCBLEND, D3DBLEND_DESTCOLOR, false);
    sppass->SetRenderState(D3DRS_DESTBLEND, D3DBLEND_ZERO, false);
    sppass->SetRenderState(D3DRS_ALPHATESTENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ZENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZFUNC, D3DCMP_EQUAL, false);
    sppass->SetRenderState(D3DRS_ZWRITEENABLE, 0, false);
    sppass->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    g_auiPassKey[BSSM_TEXTURE_Vc] = 0x2;
    g_auiPassValue[BSSM_TEXTURE_Vc] = 0x0;
    sppass = ShadowLightShader::spPass[BSSM_TEXTURE_SVc];
    if (sppass->GetStageCount() < 1)
    {
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 0, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->AppendStage(spstage);
    }
    sppass->SetVertexShader(ShadowLightShader::pVertexShader[37]);
    sppass->SetPixelShader(ShadowLightShader::pPixelShader[4]);
    sppass->SetRenderState(D3DRS_ALPHABLENDENABLE, 1, false);
    sppass->SetRenderState(D3DRS_SRCBLEND, D3DBLEND_DESTCOLOR, false);
    sppass->SetRenderState(D3DRS_DESTBLEND, D3DBLEND_ZERO, false);
    sppass->SetRenderState(D3DRS_ALPHATESTENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ZENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZFUNC, D3DCMP_EQUAL, false);
    sppass->SetRenderState(D3DRS_ZWRITEENABLE, 0, false);
    sppass->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    g_auiPassKey[BSSM_TEXTURE_SVc] = 0x40008;
    g_auiPassValue[BSSM_TEXTURE_SVc] = 0x0;
    sppass = ShadowLightShader::spPass[BSSM_TEXTURE_SFg];
    if (sppass->GetStageCount() < 3)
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
    }
    sppass->SetVertexShader(ShadowLightShader::pVertexShader[38]);
    sppass->SetPixelShader(ShadowLightShader::pPixelShader[5]);
    sppass->SetRenderState(D3DRS_ALPHABLENDENABLE, 1, false);
    sppass->SetRenderState(D3DRS_SRCBLEND, D3DBLEND_DESTCOLOR, false);
    sppass->SetRenderState(D3DRS_DESTBLEND, D3DBLEND_ZERO, false);
    sppass->SetRenderState(D3DRS_ALPHATESTENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ZENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZFUNC, BS_ZFUNC_LESSEQUAL, false);
    sppass->SetRenderState(D3DRS_ZWRITEENABLE, 1, false);
    sppass->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    g_auiPassKey[BSSM_TEXTURE_SFg] = 0x40008;
    g_auiPassValue[BSSM_TEXTURE_SFg] = 0x0;
    sppass = ShadowLightShader::spPass[BSSM_TEXTURE_SH];
    if (sppass->GetStageCount() < 2)
    {
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 0, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->AppendStage(spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 1, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->AppendStage(spstage);
    }
    sppass->SetVertexShader(ShadowLightShader::pVertexShader[37]);
    sppass->SetPixelShader(ShadowLightShader::pPixelShader[6]);
    sppass->SetRenderState(D3DRS_ALPHABLENDENABLE, 1, false);
    sppass->SetRenderState(D3DRS_SRCBLEND, D3DBLEND_DESTCOLOR, false);
    sppass->SetRenderState(D3DRS_DESTBLEND, D3DBLEND_ZERO, false);
    sppass->SetRenderState(D3DRS_ALPHATESTENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZFUNC, BS_ZFUNC_LESSEQUAL, false);
    sppass->SetRenderState(D3DRS_ZWRITEENABLE, 1, false);
    sppass->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    g_auiPassKey[BSSM_TEXTURE_SH] = 0x40008;
    g_auiPassValue[BSSM_TEXTURE_SH] = 0x80;
}

// Builds a group of shadow light passes.
// Name & locals src: FNV PDB.
// FUNCTION PC1.2.1 0x0081F330 XB1.2.1 0x82731DA0 PC1.2 0x0082E760 PC1.1 0x008C9A30 PC1.0 0x008C9810 XB1.0 ?.
void ShadowLightShader::PresetLandscape_1x()
{
    NiPointer<NiD3DPass> sppass;
    NiPointer<NiD3DTextureStage> spstage = 0;
    sppass = ShadowLightShader::spPass[BSSM_LANDAD];
    if (sppass->GetStageCount() < 2)
    {
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 0, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->AppendStage(spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 1, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->AppendStage(spstage);
    }
    sppass->SetVertexShader(ShadowLightShader::pVertexShader[25]);
    sppass->SetPixelShader(ShadowLightShader::pPixelShader[40]);
    sppass->SetRenderState(D3DRS_ALPHABLENDENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ALPHATESTENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ZENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZFUNC, BS_ZFUNC_LESSEQUAL, false);
    sppass->SetRenderState(D3DRS_ZWRITEENABLE, 1, false);
    sppass->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    g_auiPassKey[BSSM_LANDAD] = 0x82;
    g_auiPassValue[BSSM_LANDAD] = 0x3c;
    g_auiPassTable0[BSSM_LANDAD] = 0x80;
    g_auiPassTable3[BSSM_LANDAD] = 0xc;
    sppass = ShadowLightShader::spPass[BSSM_LANDAD_A];
    if (sppass->GetStageCount() < 2)
    {
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 0, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->AppendStage(spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 1, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->AppendStage(spstage);
    }
    sppass->SetVertexShader(ShadowLightShader::pVertexShader[26]);
    sppass->SetPixelShader(ShadowLightShader::pPixelShader[41]);
    sppass->SetRenderState(D3DRS_ALPHABLENDENABLE, 1, false);
    sppass->SetRenderState(D3DRS_SRCBLEND, D3DBLEND_SRCALPHA, false);
    sppass->SetRenderState(D3DRS_DESTBLEND, D3DBLEND_INVSRCALPHA, false);
    sppass->SetRenderState(D3DRS_ALPHATESTENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ALPHAFUNC, D3DCMP_GREATER, false);
    sppass->SetRenderState(D3DRS_ALPHAREF, 0, false);
    sppass->SetRenderState(D3DRS_ZENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZFUNC, BS_ZFUNC_LESSEQUAL, false);
    sppass->SetRenderState(D3DRS_ZWRITEENABLE, 0, false);
    sppass->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    g_auiPassKey[BSSM_LANDAD_A] = 0x82;
    g_auiPassValue[BSSM_LANDAD_A] = 0x3c;
    g_auiPassTable0[BSSM_LANDAD_A] = 0x80;
    g_auiPassTable3[BSSM_LANDAD_A] = 0xc;
    sppass = ShadowLightShader::spPass[BSSM_LAND_G];
    if (sppass->GetStageCount() < 2)
    {
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 0, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->AppendStage(spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 1, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->AppendStage(spstage);
    }
    sppass->SetVertexShader(ShadowLightShader::pVertexShader[27]);
    sppass->SetPixelShader(ShadowLightShader::pPixelShader[42]);
    sppass->SetRenderState(D3DRS_ALPHABLENDENABLE, 1, false);
    sppass->SetRenderState(D3DRS_SRCBLEND, D3DBLEND_SRCALPHA, false);
    sppass->SetRenderState(D3DRS_DESTBLEND, D3DBLEND_ONE, false);
    sppass->SetRenderState(D3DRS_ALPHATESTENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ALPHAFUNC, D3DCMP_GREATER, false);
    sppass->SetRenderState(D3DRS_ALPHAREF, 0, false);
    sppass->SetRenderState(D3DRS_ZENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZFUNC, BS_ZFUNC_LESSEQUAL, false);
    sppass->SetRenderState(D3DRS_ZWRITEENABLE, 0, false);
    sppass->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    g_auiPassKey[BSSM_LAND_G] = 0x2;
    g_auiPassValue[BSSM_LAND_G] = 0x30;
    sppass = ShadowLightShader::spPass[BSSM_LAND_GA];
    if (sppass->GetStageCount() < 2)
    {
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 0, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->AppendStage(spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 1, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->AppendStage(spstage);
    }
    sppass->SetVertexShader(ShadowLightShader::pVertexShader[27]);
    sppass->SetPixelShader(ShadowLightShader::pPixelShader[43]);
    sppass->SetRenderState(D3DRS_ALPHABLENDENABLE, 1, false);
    sppass->SetRenderState(D3DRS_SRCBLEND, D3DBLEND_SRCALPHA, false);
    sppass->SetRenderState(D3DRS_DESTBLEND, D3DBLEND_ONE, false);
    sppass->SetRenderState(D3DRS_ALPHATESTENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ALPHAFUNC, D3DCMP_GREATER, false);
    sppass->SetRenderState(D3DRS_ALPHAREF, 0, false);
    sppass->SetRenderState(D3DRS_ZENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZFUNC, BS_ZFUNC_LESSEQUAL, false);
    sppass->SetRenderState(D3DRS_ZWRITEENABLE, 0, false);
    sppass->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    g_auiPassKey[BSSM_LAND_GA] = 0x2;
    g_auiPassValue[BSSM_LAND_GA] = 0x30;
    sppass = ShadowLightShader::spPass[BSSM_LANDDIFF];
    if (sppass->GetStageCount() < 2)
    {
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 0, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->AppendStage(spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 1, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->AppendStage(spstage);
    }
    sppass->SetVertexShader(ShadowLightShader::pVertexShader[28]);
    sppass->SetPixelShader(ShadowLightShader::pPixelShader[44]);
    sppass->SetRenderState(D3DRS_ALPHABLENDENABLE, 1, false);
    sppass->SetRenderState(D3DRS_SRCBLEND, D3DBLEND_SRCALPHA, false);
    sppass->SetRenderState(D3DRS_DESTBLEND, D3DBLEND_ONE, false);
    sppass->SetRenderState(D3DRS_ALPHATESTENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ALPHAFUNC, D3DCMP_GREATER, false);
    sppass->SetRenderState(D3DRS_ALPHAREF, 0, false);
    sppass->SetRenderState(D3DRS_ZENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZFUNC, BS_ZFUNC_LESSEQUAL, false);
    sppass->SetRenderState(D3DRS_ZWRITEENABLE, 0, false);
    sppass->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    g_auiPassKey[BSSM_LANDDIFF] = 0x802;
    g_auiPassValue[BSSM_LANDDIFF] = 0x8;
    sppass = ShadowLightShader::spPass[BSSM_LANDDIFF_A];
    if (sppass->GetStageCount() < 2)
    {
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 0, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->AppendStage(spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 1, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->AppendStage(spstage);
    }
    sppass->SetVertexShader(ShadowLightShader::pVertexShader[29]);
    sppass->SetPixelShader(ShadowLightShader::pPixelShader[45]);
    sppass->SetRenderState(D3DRS_ALPHABLENDENABLE, 1, false);
    sppass->SetRenderState(D3DRS_SRCBLEND, D3DBLEND_SRCALPHA, false);
    sppass->SetRenderState(D3DRS_DESTBLEND, D3DBLEND_ONE, false);
    sppass->SetRenderState(D3DRS_ALPHATESTENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ALPHAFUNC, D3DCMP_GREATER, false);
    sppass->SetRenderState(D3DRS_ALPHAREF, 0, false);
    sppass->SetRenderState(D3DRS_ZENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZFUNC, BS_ZFUNC_LESSEQUAL, false);
    sppass->SetRenderState(D3DRS_ZWRITEENABLE, 0, false);
    sppass->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    g_auiPassKey[BSSM_LANDDIFF_A] = 0x802;
    g_auiPassValue[BSSM_LANDDIFF_A] = 0x38;
}

// Builds a group of shadow light passes.
// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x0081DC40 XB1.2.1 ? PC1.2 0x0082D070 PC1.1 0x008C8310 PC1.0 0x008C80F0 XB1.0 ?.
void ShadowLightShader::PresetEnvMapPasses_1x()
{
    NiPointer<NiD3DPass> sppass;
    NiPointer<NiD3DTextureStage> spstage = 0;
    sppass = ShadowLightShader::spPass[BSSM_ENVMAP];
    if (sppass->GetStageCount() < 4)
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
        BSShader::SetupDefaultStage(spstage, 3, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->AppendStage(spstage);
    }
    sppass->SetVertexShader(ShadowLightShader::pVertexShader[19]);
    sppass->SetPixelShader(ShadowLightShader::pPixelShader[32]);
    sppass->SetRenderState(D3DRS_ALPHABLENDENABLE, 1, false);
    sppass->SetRenderState(D3DRS_SRCBLEND, D3DBLEND_ONE, false);
    sppass->SetRenderState(D3DRS_DESTBLEND, D3DBLEND_ONE, false);
    sppass->SetRenderState(D3DRS_ALPHATESTENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ZENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZFUNC, D3DCMP_EQUAL, false);
    sppass->SetRenderState(D3DRS_ZWRITEENABLE, 0, false);
    sppass->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    g_auiPassKey[BSSM_ENVMAP] = 0x20006;
    g_auiPassValue[BSSM_ENVMAP] = 0x4;
    g_auiPassTable3[BSSM_ENVMAP] = 0x4;
    sppass = ShadowLightShader::spPass[BSSM_ENVMAP_Vc];
    if (sppass->GetStageCount() < 4)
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
        BSShader::SetupDefaultStage(spstage, 3, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->AppendStage(spstage);
    }
    sppass->SetVertexShader(ShadowLightShader::pVertexShader[19]);
    sppass->SetPixelShader(ShadowLightShader::pPixelShader[33]);
    sppass->SetRenderState(D3DRS_ALPHABLENDENABLE, 1, false);
    sppass->SetRenderState(D3DRS_SRCBLEND, D3DBLEND_ONE, false);
    sppass->SetRenderState(D3DRS_DESTBLEND, D3DBLEND_ONE, false);
    sppass->SetRenderState(D3DRS_ALPHATESTENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ZENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZFUNC, D3DCMP_EQUAL, false);
    sppass->SetRenderState(D3DRS_ZWRITEENABLE, 0, false);
    sppass->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    g_auiPassKey[BSSM_ENVMAP_Vc] = 0x20006;
    g_auiPassValue[BSSM_ENVMAP_Vc] = 0x4;
    g_auiPassTable3[BSSM_ENVMAP_Vc] = 0x4;
    sppass = ShadowLightShader::spPass[BSSM_ENVMAP_S];
    if (sppass->GetStageCount() < 4)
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
        BSShader::SetupDefaultStage(spstage, 3, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->AppendStage(spstage);
    }
    sppass->SetVertexShader(ShadowLightShader::pVertexShader[48]);
    sppass->SetPixelShader(ShadowLightShader::pPixelShader[32]);
    sppass->SetRenderState(D3DRS_ALPHABLENDENABLE, 1, false);
    sppass->SetRenderState(D3DRS_SRCBLEND, D3DBLEND_ONE, false);
    sppass->SetRenderState(D3DRS_DESTBLEND, D3DBLEND_ONE, false);
    sppass->SetRenderState(D3DRS_ALPHATESTENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ZENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZFUNC, D3DCMP_EQUAL, false);
    sppass->SetRenderState(D3DRS_ZWRITEENABLE, 0, false);
    sppass->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    g_auiPassKey[BSSM_ENVMAP_S] = 0x6000c;
    g_auiPassValue[BSSM_ENVMAP_S] = 0x4;
    g_auiPassTable3[BSSM_ENVMAP_S] = 0x4;
    sppass = ShadowLightShader::spPass[BSSM_ENVMAP_SVc];
    if (sppass->GetStageCount() < 4)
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
        BSShader::SetupDefaultStage(spstage, 3, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->AppendStage(spstage);
    }
    sppass->SetVertexShader(ShadowLightShader::pVertexShader[48]);
    sppass->SetPixelShader(ShadowLightShader::pPixelShader[33]);
    sppass->SetRenderState(D3DRS_ALPHABLENDENABLE, 1, false);
    sppass->SetRenderState(D3DRS_SRCBLEND, D3DBLEND_ONE, false);
    sppass->SetRenderState(D3DRS_DESTBLEND, D3DBLEND_ONE, false);
    sppass->SetRenderState(D3DRS_ALPHATESTENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ZENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZFUNC, D3DCMP_EQUAL, false);
    sppass->SetRenderState(D3DRS_ZWRITEENABLE, 0, false);
    sppass->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    g_auiPassKey[BSSM_ENVMAP_SVc] = 0x6000c;
    g_auiPassValue[BSSM_ENVMAP_SVc] = 0x4;
    g_auiPassTable3[BSSM_ENVMAP_SVc] = 0x4;
}

// Builds a group of shadow light passes.
// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x0081B120 XB1.2.1 ? PC1.2 0x0082A550 PC1.1 0x008C5790 PC1.0 0x008C5570 XB1.0 ?.
void ShadowLightShader::PresetDiffuseLightPasses_1x()
{
    NiPointer<NiD3DPass> sppass;
    NiPointer<NiD3DTextureStage> spstage = 0;
    sppass = ShadowLightShader::spPass[BSSM_DIFFUSEDIR];
    if (sppass->GetStageCount() < 1)
    {
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 0, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->AppendStage(spstage);
    }
    sppass->SetVertexShader(ShadowLightShader::pVertexShader[4]);
    sppass->SetPixelShader(ShadowLightShader::pPixelShader[2]);
    sppass->SetRenderState(D3DRS_ALPHABLENDENABLE, 1, false);
    sppass->SetRenderState(D3DRS_SRCBLEND, D3DBLEND_ONE, false);
    sppass->SetRenderState(D3DRS_DESTBLEND, D3DBLEND_ONE, false);
    sppass->SetRenderState(D3DRS_ALPHATESTENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ZENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZFUNC, D3DCMP_EQUAL, false);
    sppass->SetRenderState(D3DRS_ZWRITEENABLE, 0, false);
    sppass->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    g_auiPassKey[BSSM_DIFFUSEDIR] = 0x82;
    g_auiPassValue[BSSM_DIFFUSEDIR] = 0x8;
    g_auiPassTable3[BSSM_DIFFUSEDIR] = 0x8;
#if OBLIVION_VERSION >= OBLIVION_1_2_0214 // 1.2 addition
    sppass = ShadowLightShader::spPass[BSSM_DIFFUSEDIR_S];
    if (sppass->GetStageCount() < 1)
    {
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 0, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->AppendStage(spstage);
    }
    sppass->SetVertexShader(ShadowLightShader::pVertexShader[35]);
    sppass->SetPixelShader(ShadowLightShader::pPixelShader[2]);
    sppass->SetRenderState(D3DRS_ALPHABLENDENABLE, 1, false);
    sppass->SetRenderState(D3DRS_SRCBLEND, D3DBLEND_ONE, false);
    sppass->SetRenderState(D3DRS_DESTBLEND, D3DBLEND_ONE, false);
    sppass->SetRenderState(D3DRS_ALPHATESTENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ZENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZFUNC, D3DCMP_EQUAL, false);
    sppass->SetRenderState(D3DRS_ZWRITEENABLE, 0, false);
    sppass->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    g_auiPassKey[BSSM_DIFFUSEDIR_S] = 0x40808;
    g_auiPassValue[BSSM_DIFFUSEDIR_S] = 0x8;
    g_auiPassTable3[BSSM_DIFFUSEDIR_S] = 0x8;
#endif
    sppass = ShadowLightShader::spPass[BSSM_DIFFUSEPT];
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
    sppass->SetVertexShader(ShadowLightShader::pVertexShader[3]);
    sppass->SetPixelShader(ShadowLightShader::pPixelShader[1]);
    sppass->SetRenderState(D3DRS_ALPHABLENDENABLE, 1, false);
    sppass->SetRenderState(D3DRS_SRCBLEND, D3DBLEND_ONE, false);
    sppass->SetRenderState(D3DRS_DESTBLEND, D3DBLEND_ONE, false);
    sppass->SetRenderState(D3DRS_ALPHATESTENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ZENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZFUNC, D3DCMP_EQUAL, false);
    sppass->SetRenderState(D3DRS_ZWRITEENABLE, 0, false);
    sppass->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    g_auiPassKey[BSSM_DIFFUSEPT] = 0x802;
    g_auiPassValue[BSSM_DIFFUSEPT] = 0x8;
    g_auiPassTable3[BSSM_DIFFUSEPT] = 0x8;
    sppass = ShadowLightShader::spPass[BSSM_DIFFUSEPT_S];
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
    sppass->SetVertexShader(ShadowLightShader::pVertexShader[34]);
    sppass->SetPixelShader(ShadowLightShader::pPixelShader[1]);
    sppass->SetRenderState(D3DRS_ALPHABLENDENABLE, 1, false);
    sppass->SetRenderState(D3DRS_SRCBLEND, D3DBLEND_ONE, false);
    sppass->SetRenderState(D3DRS_DESTBLEND, D3DBLEND_ONE, false);
    sppass->SetRenderState(D3DRS_ALPHATESTENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ZENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZFUNC, D3DCMP_EQUAL, false);
    sppass->SetRenderState(D3DRS_ZWRITEENABLE, 0, false);
    sppass->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    g_auiPassKey[BSSM_DIFFUSEPT_S] = 0x40808;
    g_auiPassValue[BSSM_DIFFUSEPT_S] = 0x8;
    g_auiPassTable3[BSSM_DIFFUSEPT_S] = 0x8;
}

// Builds a group of shadow light passes.
// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x0081D090 XB1.2.1 ? PC1.2 0x0082C4C0 PC1.1 0x008C7630 PC1.0 0x008C7410 XB1.0 ?.
void ShadowLightShader::PresetSpecularPasses_1x()
{
    NiPointer<NiD3DPass> sppass;
    NiPointer<NiD3DTextureStage> spstage = 0;
    sppass = ShadowLightShader::spPass[BSSM_SPECULARDIR];
    if (sppass->GetStageCount() < 1)
    {
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 0, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->AppendStage(spstage);
    }
    sppass->SetVertexShader(ShadowLightShader::pVertexShader[9]);
    sppass->SetPixelShader(ShadowLightShader::pPixelShader[8]);
    sppass->SetRenderState(D3DRS_ALPHABLENDENABLE, 1, false);
    sppass->SetRenderState(D3DRS_SRCBLEND, D3DBLEND_ONE, false);
    sppass->SetRenderState(D3DRS_DESTBLEND, D3DBLEND_ONE, false);
    sppass->SetRenderState(D3DRS_ALPHATESTENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ZENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZFUNC, D3DCMP_EQUAL, false);
    sppass->SetRenderState(D3DRS_ZWRITEENABLE, 0, false);
    sppass->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    g_auiPassKey[BSSM_SPECULARDIR] = 0x20082;
    g_auiPassValue[BSSM_SPECULARDIR] = 0x8;
    sppass = ShadowLightShader::spPass[BSSM_SPECULARPT];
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
    sppass->SetVertexShader(ShadowLightShader::pVertexShader[8]);
    sppass->SetPixelShader(ShadowLightShader::pPixelShader[7]);
    sppass->SetRenderState(D3DRS_ALPHABLENDENABLE, 1, false);
    sppass->SetRenderState(D3DRS_SRCBLEND, D3DBLEND_ONE, false);
    sppass->SetRenderState(D3DRS_DESTBLEND, D3DBLEND_ONE, false);
    sppass->SetRenderState(D3DRS_ALPHATESTENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ZENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZFUNC, D3DCMP_EQUAL, false);
    sppass->SetRenderState(D3DRS_ZWRITEENABLE, 0, false);
    sppass->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    g_auiPassKey[BSSM_SPECULARPT] = 0x20802;
    g_auiPassValue[BSSM_SPECULARPT] = 0x8;
    sppass = ShadowLightShader::spPass[BSSM_SPECULARDIR_S];
    if (sppass->GetStageCount() < 1)
    {
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 0, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->AppendStage(spstage);
    }
    sppass->SetVertexShader(ShadowLightShader::pVertexShader[40]);
    sppass->SetPixelShader(ShadowLightShader::pPixelShader[8]);
    sppass->SetRenderState(D3DRS_ALPHABLENDENABLE, 1, false);
    sppass->SetRenderState(D3DRS_SRCBLEND, D3DBLEND_ONE, false);
    sppass->SetRenderState(D3DRS_DESTBLEND, D3DBLEND_ONE, false);
    sppass->SetRenderState(D3DRS_ALPHATESTENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ZENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZFUNC, D3DCMP_EQUAL, false);
    sppass->SetRenderState(D3DRS_ZWRITEENABLE, 0, false);
    sppass->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    g_auiPassKey[BSSM_SPECULARDIR_S] = 0x60088;
    g_auiPassValue[BSSM_SPECULARDIR_S] = 0x8;
    sppass = ShadowLightShader::spPass[BSSM_SPECULARPT_S];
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
    sppass->SetVertexShader(ShadowLightShader::pVertexShader[39]);
    sppass->SetPixelShader(ShadowLightShader::pPixelShader[7]);
    sppass->SetRenderState(D3DRS_ALPHABLENDENABLE, 1, false);
    sppass->SetRenderState(D3DRS_SRCBLEND, D3DBLEND_ONE, false);
    sppass->SetRenderState(D3DRS_DESTBLEND, D3DBLEND_ONE, false);
    sppass->SetRenderState(D3DRS_ALPHATESTENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ZENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZFUNC, D3DCMP_EQUAL, false);
    sppass->SetRenderState(D3DRS_ZWRITEENABLE, 0, false);
    sppass->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    g_auiPassKey[BSSM_SPECULARPT_S] = 0x60808;
    g_auiPassValue[BSSM_SPECULARPT_S] = 0x8;
}

// Builds a group of shadow light passes.
// Name & locals src: FNV PDB.
// FUNCTION PC1.2.1 0x0081EA70 XB1.2.1 0x82731518 PC1.2 0x0082DEA0 PC1.1 0x008C9160 PC1.0 0x008C8F40 XB1.0 ?.
void ShadowLightShader::PresetFogPasses_1x()
{
    NiPointer<NiD3DPass> sppass;
    NiPointer<NiD3DTextureStage> spstage = 0;
    sppass = ShadowLightShader::spPass[BSSM_FOG];
    if (sppass->GetStageCount() < 1)
    {
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 0, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->AppendStage(spstage);
    }
    sppass->SetVertexShader(ShadowLightShader::pVertexShader[17]);
    sppass->SetPixelShader(ShadowLightShader::pPixelShader[30]);
    sppass->SetRenderState(D3DRS_ALPHABLENDENABLE, 1, false);
    sppass->SetRenderState(D3DRS_SRCBLEND, D3DBLEND_SRCALPHA, false);
    sppass->SetRenderState(D3DRS_DESTBLEND, D3DBLEND_INVSRCALPHA, false);
    sppass->SetRenderState(D3DRS_ALPHATESTENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ZENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZFUNC, D3DCMP_EQUAL, false);
    sppass->SetRenderState(D3DRS_ZWRITEENABLE, 0, false);
    sppass->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    g_auiPassKey[BSSM_FOG] = 0x18002;
    g_auiPassValue[BSSM_FOG] = 0x0;
    g_auiPassTable0[BSSM_FOG] = 0x18000;
    sppass = ShadowLightShader::spPass[BSSM_FOG_A];
    if (sppass->GetStageCount() < 1)
    {
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 0, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->AppendStage(spstage);
    }
    sppass->SetVertexShader(ShadowLightShader::pVertexShader[18]);
    sppass->SetPixelShader(ShadowLightShader::pPixelShader[31]);
    sppass->SetRenderState(D3DRS_ALPHABLENDENABLE, 1, false);
    sppass->SetRenderState(D3DRS_SRCBLEND, D3DBLEND_SRCALPHA, false);
    sppass->SetRenderState(D3DRS_DESTBLEND, D3DBLEND_INVSRCALPHA, false);
    sppass->SetRenderState(D3DRS_ALPHATESTENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ZENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZFUNC, D3DCMP_EQUAL, false);
    sppass->SetRenderState(D3DRS_ZWRITEENABLE, 0, false);
    sppass->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    g_auiPassKey[BSSM_FOG_A] = 0x18002;
    g_auiPassValue[BSSM_FOG_A] = 0x0;
    g_auiPassTable0[BSSM_FOG_A] = 0x18000;
    sppass = ShadowLightShader::spPass[BSSM_FOG_S];
    if (sppass->GetStageCount() < 1)
    {
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 0, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->AppendStage(spstage);
    }
    sppass->SetVertexShader(ShadowLightShader::pVertexShader[32]);
    sppass->SetPixelShader(ShadowLightShader::pPixelShader[30]);
    sppass->SetRenderState(D3DRS_ALPHABLENDENABLE, 1, false);
    sppass->SetRenderState(D3DRS_SRCBLEND, D3DBLEND_SRCALPHA, false);
    sppass->SetRenderState(D3DRS_DESTBLEND, D3DBLEND_INVSRCALPHA, false);
    sppass->SetRenderState(D3DRS_ALPHATESTENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ZENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZFUNC, D3DCMP_EQUAL, false);
    sppass->SetRenderState(D3DRS_ZWRITEENABLE, 0, false);
    sppass->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    g_auiPassKey[BSSM_FOG_S] = 0x58008;
    g_auiPassValue[BSSM_FOG_S] = 0x0;
    g_auiPassTable0[BSSM_FOG_S] = 0x18000;
    sppass = ShadowLightShader::spPass[BSSM_FOG_SA];
    if (sppass->GetStageCount() < 1)
    {
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 0, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->AppendStage(spstage);
    }
    sppass->SetVertexShader(ShadowLightShader::pVertexShader[33]);
    sppass->SetPixelShader(ShadowLightShader::pPixelShader[31]);
    sppass->SetRenderState(D3DRS_ALPHABLENDENABLE, 1, false);
    sppass->SetRenderState(D3DRS_SRCBLEND, D3DBLEND_SRCALPHA, false);
    sppass->SetRenderState(D3DRS_DESTBLEND, D3DBLEND_INVSRCALPHA, false);
    sppass->SetRenderState(D3DRS_ALPHATESTENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ZENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZFUNC, D3DCMP_EQUAL, false);
    sppass->SetRenderState(D3DRS_ZWRITEENABLE, 0, false);
    sppass->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    g_auiPassKey[BSSM_FOG_SA] = 0x58008;
    g_auiPassValue[BSSM_FOG_SA] = 0x0;
    g_auiPassTable0[BSSM_FOG_SA] = 0x18000;
}

// Builds a group of shadow light passes.
// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x0081AA00 XB1.2.1 ? PC1.2 0x00829E30 PC1.1 0x008C4F50 PC1.0 0x008C4D30 XB1.0 ?.
void ShadowLightShader::PresetAmbDiffDirAndPtPasses_1x()
{
    NiPointer<NiD3DPass> sppass;
    NiPointer<NiD3DTextureStage> spstage = 0;
    sppass = ShadowLightShader::spPass[BSSM_AMBDIFFDIRANDPT];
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
    sppass->SetVertexShader(ShadowLightShader::pVertexShader[16]);
    sppass->SetPixelShader(ShadowLightShader::pPixelShader[29]);
    sppass->SetRenderState(D3DRS_ALPHABLENDENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ALPHATESTENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ZENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZFUNC, BS_ZFUNC_LESSEQUAL, false);
    sppass->SetRenderState(D3DRS_ZWRITEENABLE, 1, false);
    sppass->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    g_auiPassKey[BSSM_AMBDIFFDIRANDPT] = 0x1082;
    g_auiPassValue[BSSM_AMBDIFFDIRANDPT] = 0x1c;
    sppass = ShadowLightShader::spPass[BSSM_AMBDIFFDIRANDPT_S];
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
    sppass->SetVertexShader(ShadowLightShader::pVertexShader[47]);
    sppass->SetPixelShader(ShadowLightShader::pPixelShader[29]);
    sppass->SetRenderState(D3DRS_ALPHABLENDENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ALPHATESTENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ZENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZFUNC, BS_ZFUNC_LESSEQUAL, false);
    sppass->SetRenderState(D3DRS_ZWRITEENABLE, 1, false);
    sppass->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    g_auiPassKey[BSSM_AMBDIFFDIRANDPT_S] = 0x41088;
    g_auiPassValue[BSSM_AMBDIFFDIRANDPT_S] = 0x1c;
}

// Builds a group of shadow light passes.
// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x008203D0 XB1.2.1 ? PC1.2 0x0082F800 PC1.1 0x008CAAE0 PC1.0 0x008CA8C0 XB1.0 ?.
void ShadowLightShader::PresetTextureEffectPasses_1x()
{
    NiPointer<NiD3DPass> sppass;
    NiPointer<NiD3DTextureStage> spstage = 0;
    sppass = ShadowLightShader::spPass[BSSM_TEXEFFECT];
    if (sppass->GetStageCount() < 2)
    {
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 0, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->AppendStage(spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 1, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->AppendStage(spstage);
    }
    sppass->SetVertexShader(ShadowLightShader::pVertexShader[30]);
    sppass->SetPixelShader(ShadowLightShader::pPixelShader[46]);
    sppass->SetRenderState(D3DRS_ALPHABLENDENABLE, 1, false);
    sppass->SetRenderState(D3DRS_SRCBLEND, D3DBLEND_SRCALPHA, false);
    sppass->SetRenderState(D3DRS_DESTBLEND, D3DBLEND_INVSRCALPHA, false);
    sppass->SetRenderState(D3DRS_ALPHATESTENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ZENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZFUNC, D3DCMP_EQUAL, false);
    sppass->SetRenderState(D3DRS_ZWRITEENABLE, 0, false);
    sppass->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    g_auiPassKey[BSSM_TEXEFFECT] = 0x0;
    g_auiPassValue[BSSM_TEXEFFECT] = 0x0;
    sppass = ShadowLightShader::spPass[BSSM_TEXEFFECT_S];
    if (sppass->GetStageCount() < 2)
    {
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 0, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->AppendStage(spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 1, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->AppendStage(spstage);
    }
    sppass->SetVertexShader(ShadowLightShader::pVertexShader[52]);
    sppass->SetPixelShader(ShadowLightShader::pPixelShader[46]);
    sppass->SetRenderState(D3DRS_ALPHABLENDENABLE, 1, false);
    sppass->SetRenderState(D3DRS_SRCBLEND, D3DBLEND_SRCALPHA, false);
    sppass->SetRenderState(D3DRS_DESTBLEND, D3DBLEND_INVSRCALPHA, false);
    sppass->SetRenderState(D3DRS_ALPHATESTENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ZENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZFUNC, D3DCMP_EQUAL, false);
    sppass->SetRenderState(D3DRS_ZWRITEENABLE, 0, false);
    sppass->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    g_auiPassKey[BSSM_TEXEFFECT_S] = 0x0;
    g_auiPassValue[BSSM_TEXEFFECT_S] = 0x0;
}

// Builds a group of shadow light passes.
// Name & locals src: FNV PDB.
// FUNCTION PC1.2.1 0x00820910 XB1.2.1 0x82732DB8 PC1.2 0x0082FD40 PC1.1 0x008CB010 PC1.0 0x008CADF0 XB1.0 ?.
void ShadowLightShader::PresetZOnlyPasses_1x()
{
    NiPointer<NiD3DPass> sppass;
    NiPointer<NiD3DTextureStage> spstage = 0;
    sppass = ShadowLightShader::spPass[BSSM_ZONLY];
    sppass->SetVertexShader(ShadowLightShader::pVertexShader[0]);
    sppass->SetPixelShader(ShadowLightShader::pPixelShader[0]);
    sppass->SetRenderState(D3DRS_ALPHABLENDENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ALPHATESTENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ZENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZFUNC, BS_ZFUNC_LESSEQUAL, false);
    sppass->SetRenderState(D3DRS_ZWRITEENABLE, 1, false);
    sppass->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    g_auiPassKey[BSSM_ZONLY] = 0x2;
    g_auiPassValue[BSSM_ZONLY] = 0x0;
    sppass = ShadowLightShader::spPass[BSSM_ZONLY_S];
    sppass->SetVertexShader(ShadowLightShader::pVertexShader[31]);
    sppass->SetPixelShader(ShadowLightShader::pPixelShader[0]);
    sppass->SetRenderState(D3DRS_ALPHABLENDENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ALPHATESTENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ZENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZFUNC, BS_ZFUNC_LESSEQUAL, false);
    sppass->SetRenderState(D3DRS_ZWRITEENABLE, 1, false);
    sppass->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    g_auiPassKey[BSSM_ZONLY_S] = 0x40008;
    g_auiPassValue[BSSM_ZONLY_S] = 0x0;
}
