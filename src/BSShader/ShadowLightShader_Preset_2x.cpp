// File src: FNV PDB (d:/_fallout3/platforms/common/code/bsshader/shadowlightshader_preset_2x.cpp).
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
// Name & locals src: FNV PDB.
// FUNCTION PC1.2.1 0x00820C00 XB1.2.1 0x82733068 PC1.2 0x00830030 PC1.1 0x008CB2F0 PC1.0 0x008CB0D0 XB1.0 ?.
void ShadowLightShader::PresetADTPasses_2x()
{
    NiPointer<NiD3DPass> sppass;
    NiPointer<NiD3DTextureStage> spstage = 0;
    sppass = ShadowLightShader::spPass[BSSM_ADT];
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
    sppass->SetVertexShader(ShadowLightShader::pVertexShader[53]);
    sppass->SetPixelShader(ShadowLightShader::pPixelShader[47]);
    sppass->SetRenderState(D3DRS_ALPHABLENDENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ALPHATESTENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ZENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZFUNC, BS_ZFUNC_LESSEQUAL, false);
    sppass->SetRenderState(D3DRS_ZWRITEENABLE, 1, false);
    sppass->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    g_auiPassKey[BSSM_ADT] = 0x18082;
    g_auiPassValue[BSSM_ADT] = 0x10c;
    g_auiPassTable0[BSSM_ADT] = 0x18000;
    g_auiPassTable3[BSSM_ADT] = 0x8;
    sppass = ShadowLightShader::spPass[BSSM_ADT_Sbb];
    if (sppass->GetStageCount() < 8)
    {
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 0, D3DTADDRESS_CLAMP, D3DTEXF_LINEAR);
        sppass->SetStage(0, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 1, D3DTADDRESS_CLAMP, D3DTEXF_LINEAR);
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
    sppass->SetVertexShader(ShadowLightShader::pVertexShader[59]);
    sppass->SetPixelShader(ShadowLightShader::pPixelShader[53]);
    sppass->SetRenderState(D3DRS_ALPHABLENDENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ALPHATESTENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ZENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZFUNC, BS_ZFUNC_LESSEQUAL, false);
    sppass->SetRenderState(D3DRS_ZWRITEENABLE, 1, false);
    sppass->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    g_auiPassKey[BSSM_ADT_Sbb] = 0x18082;
    g_auiPassValue[BSSM_ADT_Sbb] = 0x10c;
    g_auiPassTable0[BSSM_ADT_Sbb] = 0x18000;
    g_auiPassTable3[BSSM_ADT_Sbb] = 0x108;
    sppass = ShadowLightShader::spPass[BSSM_ADT_Mn];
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
    sppass->SetVertexShader(ShadowLightShader::pVertexShader[54]);
    sppass->SetPixelShader(ShadowLightShader::pPixelShader[48]);
    sppass->SetRenderState(D3DRS_ALPHABLENDENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ALPHATESTENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ZENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZFUNC, BS_ZFUNC_LESSEQUAL, false);
    sppass->SetRenderState(D3DRS_ZWRITEENABLE, 1, false);
    sppass->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    g_auiPassKey[BSSM_ADT_Mn] = 0xa018086;
    g_auiPassValue[BSSM_ADT_Mn] = 0x10c;
    g_auiPassTable0[BSSM_ADT_Mn] = 0xa018084;
    g_auiPassTable3[BSSM_ADT_Mn] = 0x10c;
    sppass = ShadowLightShader::spPass[BSSM_ADT_G];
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
    sppass->SetVertexShader(ShadowLightShader::pVertexShader[53]);
    sppass->SetPixelShader(ShadowLightShader::pPixelShader[49]);
    sppass->SetRenderState(D3DRS_ALPHABLENDENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ALPHATESTENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ZENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZFUNC, BS_ZFUNC_LESSEQUAL, false);
    sppass->SetRenderState(D3DRS_ZWRITEENABLE, 1, false);
    sppass->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    g_auiPassKey[BSSM_ADT_G] = 0x18082;
    g_auiPassValue[BSSM_ADT_G] = 0x18c;
    g_auiPassTable0[BSSM_ADT_G] = 0x18000;
    g_auiPassTable3[BSSM_ADT_G] = 0xc;
    sppass = ShadowLightShader::spPass[BSSM_ADT_H];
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
    sppass->SetVertexShader(ShadowLightShader::pVertexShader[53]);
    sppass->SetPixelShader(ShadowLightShader::pPixelShader[54]);
    sppass->SetRenderState(D3DRS_ALPHABLENDENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ALPHATESTENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ZENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZFUNC, BS_ZFUNC_LESSEQUAL, false);
    sppass->SetRenderState(D3DRS_ZWRITEENABLE, 1, false);
    sppass->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    g_auiPassKey[BSSM_ADT_H] = 0x18082;
    g_auiPassValue[BSSM_ADT_H] = 0x18c;
    g_auiPassTable0[BSSM_ADT_H] = 0x18000;
    g_auiPassTable3[BSSM_ADT_H] = 0xc;
    sppass = ShadowLightShader::spPass[BSSM_ADT_S];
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
    sppass->SetVertexShader(ShadowLightShader::pVertexShader[55]);
    sppass->SetPixelShader(ShadowLightShader::pPixelShader[47]);
    sppass->SetRenderState(D3DRS_ALPHABLENDENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ALPHATESTENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ZENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZFUNC, BS_ZFUNC_LESSEQUAL, false);
    sppass->SetRenderState(D3DRS_ZWRITEENABLE, 1, false);
    sppass->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    g_auiPassKey[BSSM_ADT_S] = 0x58088;
    g_auiPassValue[BSSM_ADT_S] = 0x10c;
    g_auiPassTable0[BSSM_ADT_S] = 0x18000;
    sppass = ShadowLightShader::spPass[BSSM_ADT_SG];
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
    sppass->SetVertexShader(ShadowLightShader::pVertexShader[55]);
    sppass->SetPixelShader(ShadowLightShader::pPixelShader[49]);
    sppass->SetRenderState(D3DRS_ALPHABLENDENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ALPHATESTENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ZENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZFUNC, BS_ZFUNC_LESSEQUAL, false);
    sppass->SetRenderState(D3DRS_ZWRITEENABLE, 1, false);
    sppass->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    g_auiPassKey[BSSM_ADT_SG] = 0x58088;
    g_auiPassValue[BSSM_ADT_SG] = 0x18c;
    g_auiPassTable0[BSSM_ADT_SG] = 0x18000;
    g_auiPassTable3[BSSM_ADT_SG] = 0xc;
    sppass = ShadowLightShader::spPass[BSSM_ADT_SH];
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
    sppass->SetVertexShader(ShadowLightShader::pVertexShader[55]);
    sppass->SetPixelShader(ShadowLightShader::pPixelShader[54]);
    sppass->SetRenderState(D3DRS_ALPHABLENDENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ALPHATESTENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ZENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZFUNC, BS_ZFUNC_LESSEQUAL, false);
    sppass->SetRenderState(D3DRS_ZWRITEENABLE, 1, false);
    sppass->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    g_auiPassKey[BSSM_ADT_SH] = 0x58088;
    g_auiPassValue[BSSM_ADT_SH] = 0x18c;
    g_auiPassTable0[BSSM_ADT_SH] = 0x18000;
    g_auiPassTable3[BSSM_ADT_SH] = 0xc;
    sppass = ShadowLightShader::spPass[BSSM_ADT_Shp];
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
    sppass->SetVertexShader(ShadowLightShader::pVertexShader[56]);
    sppass->SetPixelShader(ShadowLightShader::pPixelShader[50]);
    sppass->SetRenderState(D3DRS_ALPHABLENDENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ALPHATESTENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ZENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZFUNC, BS_ZFUNC_LESSEQUAL, false);
    sppass->SetRenderState(D3DRS_ZWRITEENABLE, 1, false);
    sppass->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    g_auiPassKey[BSSM_ADT_Shp] = 0x180f2;
    g_auiPassValue[BSSM_ADT_Shp] = 0x10c;
    g_auiPassTable0[BSSM_ADT_Shp] = 0x18060;
    g_auiPassTable3[BSSM_ADT_Shp] = 0x8;
    sppass = ShadowLightShader::spPass[BSSM_ADT_MnShp];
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
    sppass->SetVertexShader(ShadowLightShader::pVertexShader[57]);
    sppass->SetPixelShader(ShadowLightShader::pPixelShader[51]);
    sppass->SetRenderState(D3DRS_ALPHABLENDENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ALPHATESTENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ZENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZFUNC, BS_ZFUNC_LESSEQUAL, false);
    sppass->SetRenderState(D3DRS_ZWRITEENABLE, 1, false);
    sppass->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    g_auiPassKey[BSSM_ADT_MnShp] = 0xa0180f2;
    g_auiPassValue[BSSM_ADT_MnShp] = 0x10c;
    g_auiPassTable0[BSSM_ADT_MnShp] = 0xa018060;
    g_auiPassTable3[BSSM_ADT_MnShp] = 0x8;
    sppass = ShadowLightShader::spPass[BSSM_ADT_GShp];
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
    sppass->SetVertexShader(ShadowLightShader::pVertexShader[56]);
    sppass->SetPixelShader(ShadowLightShader::pPixelShader[52]);
    sppass->SetRenderState(D3DRS_ALPHABLENDENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ALPHATESTENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ZENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZFUNC, BS_ZFUNC_LESSEQUAL, false);
    sppass->SetRenderState(D3DRS_ZWRITEENABLE, 1, false);
    sppass->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    g_auiPassKey[BSSM_ADT_GShp] = 0x180f2;
    g_auiPassValue[BSSM_ADT_GShp] = 0x18c;
    g_auiPassTable0[BSSM_ADT_GShp] = 0x18060;
    g_auiPassTable3[BSSM_ADT_GShp] = 0xc;
    sppass = ShadowLightShader::spPass[BSSM_ADT_HShp];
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
    sppass->SetVertexShader(ShadowLightShader::pVertexShader[56]);
    sppass->SetPixelShader(ShadowLightShader::pPixelShader[55]);
    sppass->SetRenderState(D3DRS_ALPHABLENDENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ALPHATESTENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ZENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZFUNC, BS_ZFUNC_LESSEQUAL, false);
    sppass->SetRenderState(D3DRS_ZWRITEENABLE, 1, false);
    sppass->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    g_auiPassKey[BSSM_ADT_HShp] = 0x180f2;
    g_auiPassValue[BSSM_ADT_HShp] = 0x18c;
    g_auiPassTable0[BSSM_ADT_HShp] = 0x18060;
    g_auiPassTable3[BSSM_ADT_HShp] = 0xc;
    sppass = ShadowLightShader::spPass[BSSM_ADT_SShp];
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
    sppass->SetVertexShader(ShadowLightShader::pVertexShader[58]);
    sppass->SetPixelShader(ShadowLightShader::pPixelShader[50]);
    sppass->SetRenderState(D3DRS_ALPHABLENDENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ALPHATESTENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ZENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZFUNC, BS_ZFUNC_LESSEQUAL, false);
    sppass->SetRenderState(D3DRS_ZWRITEENABLE, 1, false);
    sppass->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    g_auiPassKey[BSSM_ADT_SShp] = 0x580f8;
    g_auiPassValue[BSSM_ADT_SShp] = 0x10c;
    g_auiPassTable0[BSSM_ADT_SShp] = 0x18060;
    g_auiPassTable3[BSSM_ADT_SShp] = 0x8;
    sppass = ShadowLightShader::spPass[BSSM_ADT_SGShp];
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
    sppass->SetVertexShader(ShadowLightShader::pVertexShader[58]);
    sppass->SetPixelShader(ShadowLightShader::pPixelShader[52]);
    sppass->SetRenderState(D3DRS_ALPHABLENDENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ALPHATESTENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ZENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZFUNC, BS_ZFUNC_LESSEQUAL, false);
    sppass->SetRenderState(D3DRS_ZWRITEENABLE, 1, false);
    sppass->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    g_auiPassKey[BSSM_ADT_SGShp] = 0x580f8;
    g_auiPassValue[BSSM_ADT_SGShp] = 0x18c;
    g_auiPassTable0[BSSM_ADT_SGShp] = 0x18060;
    g_auiPassTable3[BSSM_ADT_SGShp] = 0xc;
    sppass = ShadowLightShader::spPass[BSSM_ADT_SHShp];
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
    sppass->SetVertexShader(ShadowLightShader::pVertexShader[58]);
    sppass->SetPixelShader(ShadowLightShader::pPixelShader[55]);
    sppass->SetRenderState(D3DRS_ALPHABLENDENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ALPHATESTENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ZENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZFUNC, BS_ZFUNC_LESSEQUAL, false);
    sppass->SetRenderState(D3DRS_ZWRITEENABLE, 1, false);
    sppass->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    g_auiPassKey[BSSM_ADT_SHShp] = 0x580f8;
    g_auiPassValue[BSSM_ADT_SHShp] = 0x18c;
    g_auiPassTable0[BSSM_ADT_SHShp] = 0x18060;
    g_auiPassTable3[BSSM_ADT_SHShp] = 0xc;
    sppass = ShadowLightShader::spPass[BSSM_ADT2];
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
    sppass->SetVertexShader(ShadowLightShader::pVertexShader[60]);
    sppass->SetPixelShader(ShadowLightShader::pPixelShader[56]);
    sppass->SetRenderState(D3DRS_ALPHABLENDENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ALPHATESTENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ZENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZFUNC, BS_ZFUNC_LESSEQUAL, false);
    sppass->SetRenderState(D3DRS_ZWRITEENABLE, 1, false);
    sppass->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    g_auiPassKey[BSSM_ADT2] = 0x19082;
    g_auiPassValue[BSSM_ADT2] = 0x11c;
    g_auiPassTable0[BSSM_ADT2] = 0x18000;
    g_auiPassTable3[BSSM_ADT2] = 0x8;
    sppass = ShadowLightShader::spPass[BSSM_ADT2_G];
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
    sppass->SetVertexShader(ShadowLightShader::pVertexShader[60]);
    sppass->SetPixelShader(ShadowLightShader::pPixelShader[57]);
    sppass->SetRenderState(D3DRS_ALPHABLENDENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ALPHATESTENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ZENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZFUNC, BS_ZFUNC_LESSEQUAL, false);
    sppass->SetRenderState(D3DRS_ZWRITEENABLE, 1, false);
    sppass->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    g_auiPassKey[BSSM_ADT2_G] = 0x19082;
    g_auiPassValue[BSSM_ADT2_G] = 0x19c;
    g_auiPassTable0[BSSM_ADT2_G] = 0x18000;
    g_auiPassTable3[BSSM_ADT2_G] = 0xc;
    sppass = ShadowLightShader::spPass[BSSM_ADT2_H];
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
    sppass->SetVertexShader(ShadowLightShader::pVertexShader[60]);
    sppass->SetPixelShader(ShadowLightShader::pPixelShader[58]);
    sppass->SetRenderState(D3DRS_ALPHABLENDENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ALPHATESTENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ZENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZFUNC, BS_ZFUNC_LESSEQUAL, false);
    sppass->SetRenderState(D3DRS_ZWRITEENABLE, 1, false);
    sppass->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    g_auiPassKey[BSSM_ADT2_H] = 0x19082;
    g_auiPassValue[BSSM_ADT2_H] = 0x19c;
    g_auiPassTable0[BSSM_ADT2_H] = 0x18000;
    g_auiPassTable3[BSSM_ADT2_H] = 0xc;
    sppass = ShadowLightShader::spPass[BSSM_ADT2_S];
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
    sppass->SetVertexShader(ShadowLightShader::pVertexShader[61]);
    sppass->SetPixelShader(ShadowLightShader::pPixelShader[56]);
    sppass->SetRenderState(D3DRS_ALPHABLENDENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ALPHATESTENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ZENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZFUNC, BS_ZFUNC_LESSEQUAL, false);
    sppass->SetRenderState(D3DRS_ZWRITEENABLE, 1, false);
    sppass->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    g_auiPassKey[BSSM_ADT2_S] = 0x59088;
    g_auiPassValue[BSSM_ADT2_S] = 0x11c;
    g_auiPassTable0[BSSM_ADT2_S] = 0x18000;
    g_auiPassTable3[BSSM_ADT2_S] = 0x8;
    sppass = ShadowLightShader::spPass[BSSM_ADT2_SG];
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
    sppass->SetVertexShader(ShadowLightShader::pVertexShader[61]);
    sppass->SetPixelShader(ShadowLightShader::pPixelShader[57]);
    sppass->SetRenderState(D3DRS_ALPHABLENDENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ALPHATESTENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ZENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZFUNC, BS_ZFUNC_LESSEQUAL, false);
    sppass->SetRenderState(D3DRS_ZWRITEENABLE, 1, false);
    sppass->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    g_auiPassKey[BSSM_ADT2_SG] = 0x59088;
    g_auiPassValue[BSSM_ADT2_SG] = 0x19c;
    g_auiPassTable0[BSSM_ADT2_SG] = 0x18000;
    g_auiPassTable3[BSSM_ADT2_SG] = 0xc;
    sppass = ShadowLightShader::spPass[BSSM_ADT2_SH];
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
    sppass->SetVertexShader(ShadowLightShader::pVertexShader[61]);
    sppass->SetPixelShader(ShadowLightShader::pPixelShader[58]);
    sppass->SetRenderState(D3DRS_ALPHABLENDENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ALPHATESTENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ZENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZFUNC, BS_ZFUNC_LESSEQUAL, false);
    sppass->SetRenderState(D3DRS_ZWRITEENABLE, 1, false);
    sppass->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    g_auiPassKey[BSSM_ADT2_SH] = 0x59088;
    g_auiPassValue[BSSM_ADT2_SH] = 0x19c;
    g_auiPassTable0[BSSM_ADT2_SH] = 0x18000;
    g_auiPassTable3[BSSM_ADT2_SH] = 0xc;
    sppass = ShadowLightShader::spPass[BSSM_ADT2_Shp];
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
    sppass->SetVertexShader(ShadowLightShader::pVertexShader[62]);
    sppass->SetPixelShader(ShadowLightShader::pPixelShader[59]);
    sppass->SetRenderState(D3DRS_ALPHABLENDENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ALPHATESTENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ZENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZFUNC, BS_ZFUNC_LESSEQUAL, false);
    sppass->SetRenderState(D3DRS_ZWRITEENABLE, 1, false);
    sppass->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    g_auiPassKey[BSSM_ADT2_Shp] = 0x190f2;
    g_auiPassValue[BSSM_ADT2_Shp] = 0x11c;
    g_auiPassTable0[BSSM_ADT2_Shp] = 0x18060;
    g_auiPassTable3[BSSM_ADT2_Shp] = 0x8;
    sppass = ShadowLightShader::spPass[BSSM_ADT2_GShp];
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
    sppass->SetVertexShader(ShadowLightShader::pVertexShader[62]);
    sppass->SetPixelShader(ShadowLightShader::pPixelShader[60]);
    sppass->SetRenderState(D3DRS_ALPHABLENDENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ALPHATESTENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ZENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZFUNC, BS_ZFUNC_LESSEQUAL, false);
    sppass->SetRenderState(D3DRS_ZWRITEENABLE, 1, false);
    sppass->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    g_auiPassKey[BSSM_ADT2_GShp] = 0x190f2;
    g_auiPassValue[BSSM_ADT2_GShp] = 0x19c;
    g_auiPassTable0[BSSM_ADT2_GShp] = 0x18060;
    g_auiPassTable3[BSSM_ADT2_GShp] = 0xc;
    sppass = ShadowLightShader::spPass[BSSM_ADT2_HShp];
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
    sppass->SetVertexShader(ShadowLightShader::pVertexShader[62]);
    sppass->SetPixelShader(ShadowLightShader::pPixelShader[61]);
    sppass->SetRenderState(D3DRS_ALPHABLENDENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ALPHATESTENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ZENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZFUNC, BS_ZFUNC_LESSEQUAL, false);
    sppass->SetRenderState(D3DRS_ZWRITEENABLE, 1, false);
    sppass->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    g_auiPassKey[BSSM_ADT2_HShp] = 0x190f2;
    g_auiPassValue[BSSM_ADT2_HShp] = 0x19c;
    g_auiPassTable0[BSSM_ADT2_HShp] = 0x18060;
    g_auiPassTable3[BSSM_ADT2_HShp] = 0xc;
    sppass = ShadowLightShader::spPass[BSSM_ADT2_SShp];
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
    sppass->SetVertexShader(ShadowLightShader::pVertexShader[63]);
    sppass->SetPixelShader(ShadowLightShader::pPixelShader[59]);
    sppass->SetRenderState(D3DRS_ALPHABLENDENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ALPHATESTENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ZENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZFUNC, BS_ZFUNC_LESSEQUAL, false);
    sppass->SetRenderState(D3DRS_ZWRITEENABLE, 1, false);
    sppass->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    g_auiPassKey[BSSM_ADT2_SShp] = 0x590f8;
    g_auiPassValue[BSSM_ADT2_SShp] = 0x11c;
    g_auiPassTable0[BSSM_ADT2_SShp] = 0x18060;
    g_auiPassTable3[BSSM_ADT2_SShp] = 0x8;
    sppass = ShadowLightShader::spPass[BSSM_ADT2_SGShp];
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
    sppass->SetVertexShader(ShadowLightShader::pVertexShader[63]);
    sppass->SetPixelShader(ShadowLightShader::pPixelShader[60]);
    sppass->SetRenderState(D3DRS_ALPHABLENDENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ALPHATESTENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ZENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZFUNC, BS_ZFUNC_LESSEQUAL, false);
    sppass->SetRenderState(D3DRS_ZWRITEENABLE, 1, false);
    sppass->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    g_auiPassKey[BSSM_ADT2_SGShp] = 0x590f8;
    g_auiPassValue[BSSM_ADT2_SGShp] = 0x19c;
    g_auiPassTable0[BSSM_ADT2_SGShp] = 0x18060;
    g_auiPassTable3[BSSM_ADT2_SGShp] = 0xc;
    sppass = ShadowLightShader::spPass[BSSM_ADT2_SGShp];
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
    sppass->SetVertexShader(ShadowLightShader::pVertexShader[63]);
    sppass->SetPixelShader(ShadowLightShader::pPixelShader[60]);
    sppass->SetRenderState(D3DRS_ALPHABLENDENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ALPHATESTENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ZENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZFUNC, BS_ZFUNC_LESSEQUAL, false);
    sppass->SetRenderState(D3DRS_ZWRITEENABLE, 1, false);
    sppass->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    g_auiPassKey[BSSM_ADT2_SGShp] = 0x590f8;
    g_auiPassValue[BSSM_ADT2_SGShp] = 0x19c;
    g_auiPassTable0[BSSM_ADT2_SGShp] = 0x18060;
    g_auiPassTable3[BSSM_ADT2_SGShp] = 0xc;
    sppass = ShadowLightShader::spPass[BSSM_DEPTHMAP];
    if (sppass->GetStageCount() < 1)
    {
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 0, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->AppendStage(spstage);
    }
    sppass->SetVertexShader(ShadowLightShader::pVertexShader[105]);
    sppass->SetPixelShader(ShadowLightShader::pPixelShader[105]);
    sppass->SetRenderState(D3DRS_ALPHABLENDENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ALPHATESTENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ZENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZFUNC, BS_ZFUNC_LESSEQUAL, false);
    sppass->SetRenderState(D3DRS_ZWRITEENABLE, 1, false);
    sppass->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    g_auiPassKey[BSSM_DEPTHMAP] = 0x400802;
    g_auiPassValue[BSSM_DEPTHMAP] = 0x0;
    sppass = ShadowLightShader::spPass[BSSM_DEPTHMAP_At];
    if (sppass->GetStageCount() < 1)
    {
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 0, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->AppendStage(spstage);
    }
    sppass->SetVertexShader(ShadowLightShader::pVertexShader[106]);
    sppass->SetPixelShader(ShadowLightShader::pPixelShader[106]);
    sppass->SetRenderState(D3DRS_ALPHABLENDENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ALPHATESTENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZFUNC, BS_ZFUNC_LESSEQUAL, false);
    sppass->SetRenderState(D3DRS_ZWRITEENABLE, 1, false);
    sppass->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    g_auiPassKey[BSSM_DEPTHMAP_At] = 0x400802;
    g_auiPassValue[BSSM_DEPTHMAP_At] = 0x0;
    sppass = ShadowLightShader::spPass[BSSM_DEPTHMAP_S];
    if (sppass->GetStageCount() < 1)
    {
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 0, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->AppendStage(spstage);
    }
    sppass->SetVertexShader(ShadowLightShader::pVertexShader[107]);
    sppass->SetPixelShader(ShadowLightShader::pPixelShader[107]);
    sppass->SetRenderState(D3DRS_ALPHABLENDENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ALPHATESTENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ZENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZFUNC, BS_ZFUNC_LESSEQUAL, false);
    sppass->SetRenderState(D3DRS_ZWRITEENABLE, 1, false);
    sppass->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    g_auiPassKey[BSSM_DEPTHMAP_S] = 0x840808;
    g_auiPassValue[BSSM_DEPTHMAP_S] = 0x0;
    sppass = ShadowLightShader::spPass[BSSM_DEPTHMAP_SAt];
    if (sppass->GetStageCount() < 1)
    {
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 0, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->AppendStage(spstage);
    }
    sppass->SetVertexShader(ShadowLightShader::pVertexShader[108]);
    sppass->SetPixelShader(ShadowLightShader::pPixelShader[108]);
    sppass->SetRenderState(D3DRS_ALPHABLENDENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ALPHATESTENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZFUNC, BS_ZFUNC_LESSEQUAL, false);
    sppass->SetRenderState(D3DRS_ZWRITEENABLE, 1, false);
    sppass->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    g_auiPassKey[BSSM_DEPTHMAP_SAt] = 0x840808;
    g_auiPassValue[BSSM_DEPTHMAP_SAt] = 0x0;
}

// Builds a group of shadow light passes.
// Name & locals src: FNV PDB.
// FUNCTION PC1.2.1 0x0082D990 XB1.2.1 0x82740D10 PC1.2 0x0083CDC0 PC1.1 0x008D8500 PC1.0 0x008D82E0 XB1.0 ?.
void ShadowLightShader::PresetADPasses_2x()
{
    NiPointer<NiD3DPass> sppass;
    NiPointer<NiD3DTextureStage> spstage;
    spstage = 0;
    sppass = ShadowLightShader::spPass[BSSM_AD2];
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
    sppass->SetVertexShader(ShadowLightShader::pVertexShader[72]);
    sppass->SetPixelShader(ShadowLightShader::pPixelShader[74]);
    sppass->SetRenderState(D3DRS_ALPHABLENDENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ALPHATESTENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ZENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZFUNC, BS_ZFUNC_LESSEQUAL, false);
    sppass->SetRenderState(D3DRS_ZWRITEENABLE, 1, false);
    sppass->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    g_auiPassKey[BSSM_AD2] = 0x21082;
    g_auiPassValue[BSSM_AD2] = 0x1c;
    g_auiPassTable3[BSSM_AD2] = 0x8;
    sppass = ShadowLightShader::spPass[BSSM_AD2_G];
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
    sppass->SetVertexShader(ShadowLightShader::pVertexShader[72]);
    sppass->SetPixelShader(ShadowLightShader::pPixelShader[75]);
    sppass->SetRenderState(D3DRS_ALPHABLENDENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ALPHATESTENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ZENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZFUNC, BS_ZFUNC_LESSEQUAL, false);
    sppass->SetRenderState(D3DRS_ZWRITEENABLE, 1, false);
    sppass->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    g_auiPassKey[BSSM_AD2_G] = 0x21082;
    g_auiPassValue[BSSM_AD2_G] = 0x9c;
    g_auiPassTable3[BSSM_AD2_G] = 0xc;
    sppass = ShadowLightShader::spPass[BSSM_AD2_S];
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
    sppass->SetVertexShader(ShadowLightShader::pVertexShader[73]);
    sppass->SetPixelShader(ShadowLightShader::pPixelShader[74]);
    sppass->SetRenderState(D3DRS_ALPHABLENDENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ALPHATESTENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ZENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZFUNC, BS_ZFUNC_LESSEQUAL, false);
    sppass->SetRenderState(D3DRS_ZWRITEENABLE, 1, false);
    sppass->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    g_auiPassKey[BSSM_AD2_S] = 0x61088;
    g_auiPassValue[BSSM_AD2_S] = 0x1c;
    g_auiPassTable3[BSSM_AD2_S] = 0x8;
    sppass = ShadowLightShader::spPass[BSSM_AD2_SG];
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
    sppass->SetVertexShader(ShadowLightShader::pVertexShader[73]);
    sppass->SetPixelShader(ShadowLightShader::pPixelShader[75]);
    sppass->SetRenderState(D3DRS_ALPHABLENDENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ALPHATESTENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ZENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZFUNC, BS_ZFUNC_LESSEQUAL, false);
    sppass->SetRenderState(D3DRS_ZWRITEENABLE, 1, false);
    sppass->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    g_auiPassKey[BSSM_AD2_SG] = 0x61088;
    g_auiPassValue[BSSM_AD2_SG] = 0x9c;
    g_auiPassTable3[BSSM_AD2_SG] = 0xc;
    sppass = ShadowLightShader::spPass[BSSM_AD2_Shp];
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
    sppass->SetVertexShader(ShadowLightShader::pVertexShader[74]);
    sppass->SetPixelShader(ShadowLightShader::pPixelShader[76]);
    sppass->SetRenderState(D3DRS_ALPHABLENDENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ALPHATESTENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ZENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZFUNC, BS_ZFUNC_LESSEQUAL, false);
    sppass->SetRenderState(D3DRS_ZWRITEENABLE, 1, false);
    sppass->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    g_auiPassKey[BSSM_AD2_Shp] = 0x210f2;
    g_auiPassValue[BSSM_AD2_Shp] = 0x1c;
    g_auiPassTable0[BSSM_AD2_Shp] = 0x60;
    g_auiPassTable3[BSSM_AD2_Shp] = 0x8;
    sppass = ShadowLightShader::spPass[BSSM_AD2_GShp];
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
    sppass->SetVertexShader(ShadowLightShader::pVertexShader[74]);
    sppass->SetPixelShader(ShadowLightShader::pPixelShader[77]);
    sppass->SetRenderState(D3DRS_ALPHABLENDENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ALPHATESTENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ZENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZFUNC, BS_ZFUNC_LESSEQUAL, false);
    sppass->SetRenderState(D3DRS_ZWRITEENABLE, 1, false);
    sppass->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    g_auiPassKey[BSSM_AD2_GShp] = 0x210f2;
    g_auiPassValue[BSSM_AD2_GShp] = 0x9c;
    g_auiPassTable0[BSSM_AD2_GShp] = 0x60;
    g_auiPassTable3[BSSM_AD2_GShp] = 0xc;
    sppass = ShadowLightShader::spPass[BSSM_AD2_SShp];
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
    sppass->SetVertexShader(ShadowLightShader::pVertexShader[75]);
    sppass->SetPixelShader(ShadowLightShader::pPixelShader[76]);
    sppass->SetRenderState(D3DRS_ALPHABLENDENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ALPHATESTENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ZENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZFUNC, BS_ZFUNC_LESSEQUAL, false);
    sppass->SetRenderState(D3DRS_ZWRITEENABLE, 1, false);
    sppass->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    g_auiPassKey[BSSM_AD2_SShp] = 0x610f8;
    g_auiPassValue[BSSM_AD2_GShp] = 0x1c;
    g_auiPassTable0[BSSM_AD2_GShp] = 0x60;
    g_auiPassTable3[BSSM_AD2_GShp] = 0x8;
    sppass = ShadowLightShader::spPass[BSSM_AD2_SGShp];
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
    sppass->SetVertexShader(ShadowLightShader::pVertexShader[75]);
    sppass->SetPixelShader(ShadowLightShader::pPixelShader[77]);
    sppass->SetRenderState(D3DRS_ALPHABLENDENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ALPHATESTENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ZENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZFUNC, BS_ZFUNC_LESSEQUAL, false);
    sppass->SetRenderState(D3DRS_ZWRITEENABLE, 1, false);
    sppass->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    g_auiPassKey[BSSM_AD2_SGShp] = 0x610f8;
    g_auiPassValue[BSSM_AD2_SGShp] = 0x9c;
    g_auiPassTable0[BSSM_AD2_SGShp] = 0x60;
    g_auiPassTable3[BSSM_AD2_SGShp] = 0xc;
    sppass = ShadowLightShader::spPass[BSSM_AD3];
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
    sppass->SetVertexShader(ShadowLightShader::pVertexShader[76]);
    sppass->SetPixelShader(ShadowLightShader::pPixelShader[78]);
    sppass->SetRenderState(D3DRS_ALPHABLENDENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ALPHATESTENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ZENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZFUNC, BS_ZFUNC_LESSEQUAL, false);
    sppass->SetRenderState(D3DRS_ZWRITEENABLE, 1, false);
    sppass->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    g_auiPassKey[BSSM_AD3] = 0x23082;
    g_auiPassValue[BSSM_AD3] = 0x3c;
    g_auiPassTable3[BSSM_AD3] = 0x8;
    sppass = ShadowLightShader::spPass[BSSM_AD3_G];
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
    sppass->SetVertexShader(ShadowLightShader::pVertexShader[76]);
    sppass->SetPixelShader(ShadowLightShader::pPixelShader[79]);
    sppass->SetRenderState(D3DRS_ALPHABLENDENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ALPHATESTENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ZENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZFUNC, BS_ZFUNC_LESSEQUAL, false);
    sppass->SetRenderState(D3DRS_ZWRITEENABLE, 1, false);
    sppass->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    g_auiPassKey[BSSM_AD3_G] = 0x23082;
    g_auiPassValue[BSSM_AD3_G] = 0xbc;
    g_auiPassTable3[BSSM_AD3_G] = 0xc;
    sppass = ShadowLightShader::spPass[BSSM_AD3_S];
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
    sppass->SetVertexShader(ShadowLightShader::pVertexShader[77]);
    sppass->SetPixelShader(ShadowLightShader::pPixelShader[78]);
    sppass->SetRenderState(D3DRS_ALPHABLENDENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ALPHATESTENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ZENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZFUNC, BS_ZFUNC_LESSEQUAL, false);
    sppass->SetRenderState(D3DRS_ZWRITEENABLE, 1, false);
    sppass->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    g_auiPassKey[BSSM_AD3_S] = 0x63088;
    g_auiPassValue[BSSM_AD3_S] = 0x3c;
    g_auiPassTable3[BSSM_AD3_S] = 0x8;
    sppass = ShadowLightShader::spPass[BSSM_AD3_SG];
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
    sppass->SetVertexShader(ShadowLightShader::pVertexShader[77]);
    sppass->SetPixelShader(ShadowLightShader::pPixelShader[79]);
    sppass->SetRenderState(D3DRS_ALPHABLENDENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ALPHATESTENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ZENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZFUNC, BS_ZFUNC_LESSEQUAL, false);
    sppass->SetRenderState(D3DRS_ZWRITEENABLE, 1, false);
    sppass->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    g_auiPassKey[BSSM_AD3_SG] = 0x63088;
    g_auiPassValue[BSSM_AD3_SG] = 0xbc;
    g_auiPassTable3[BSSM_AD3_SG] = 0xc;
    sppass = ShadowLightShader::spPass[BSSM_AD3_Shp];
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
    sppass->SetVertexShader(ShadowLightShader::pVertexShader[78]);
    sppass->SetPixelShader(ShadowLightShader::pPixelShader[80]);
    sppass->SetRenderState(D3DRS_ALPHABLENDENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ALPHATESTENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ZENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZFUNC, BS_ZFUNC_LESSEQUAL, false);
    sppass->SetRenderState(D3DRS_ZWRITEENABLE, 1, false);
    sppass->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    g_auiPassKey[BSSM_AD3_Shp] = 0x230f2;
    g_auiPassValue[BSSM_AD3_Shp] = 0x3c;
    g_auiPassTable0[BSSM_AD3_Shp] = 0x60;
    g_auiPassTable3[BSSM_AD3_Shp] = 0x8;
    sppass = ShadowLightShader::spPass[BSSM_AD3_GShp];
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
    sppass->SetVertexShader(ShadowLightShader::pVertexShader[78]);
    sppass->SetPixelShader(ShadowLightShader::pPixelShader[81]);
    sppass->SetRenderState(D3DRS_ALPHABLENDENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ALPHATESTENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ZENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZFUNC, BS_ZFUNC_LESSEQUAL, false);
    sppass->SetRenderState(D3DRS_ZWRITEENABLE, 1, false);
    sppass->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    g_auiPassKey[BSSM_AD3_GShp] = 0x230f2;
    g_auiPassValue[BSSM_AD3_GShp] = 0xbc;
    g_auiPassTable0[BSSM_AD3_GShp] = 0x60;
    g_auiPassTable3[BSSM_AD3_GShp] = 0xc;
    sppass = ShadowLightShader::spPass[BSSM_AD3_SShp];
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
    sppass->SetVertexShader(ShadowLightShader::pVertexShader[79]);
    sppass->SetPixelShader(ShadowLightShader::pPixelShader[80]);
    sppass->SetRenderState(D3DRS_ALPHABLENDENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ALPHATESTENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ZENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZFUNC, BS_ZFUNC_LESSEQUAL, false);
    sppass->SetRenderState(D3DRS_ZWRITEENABLE, 1, false);
    sppass->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    g_auiPassKey[BSSM_AD3_SShp] = 0x630f8;
    g_auiPassValue[BSSM_AD3_SShp] = 0x3c;
    g_auiPassTable0[BSSM_AD3_SShp] = 0x60;
    g_auiPassTable3[BSSM_AD3_SShp] = 0x8;
    sppass = ShadowLightShader::spPass[BSSM_AD3_SGShp];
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
    sppass->SetVertexShader(ShadowLightShader::pVertexShader[79]);
    sppass->SetPixelShader(ShadowLightShader::pPixelShader[81]);
    sppass->SetRenderState(D3DRS_ALPHABLENDENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ALPHATESTENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ZENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZFUNC, BS_ZFUNC_LESSEQUAL, false);
    sppass->SetRenderState(D3DRS_ZWRITEENABLE, 1, false);
    sppass->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    g_auiPassTable0[BSSM_AD3_SGShp] = 0x60;
    g_auiPassKey[BSSM_AD3_SGShp] = 0x630f8;
    g_auiPassValue[BSSM_AD3_SGShp] = 0xbc;
    g_auiPassTable3[BSSM_AD3_SGShp] = 0xc;
}

// Builds a group of shadow light passes.
// Name & locals src: FNV PDB.
// FUNCTION PC1.2.1 0x00836810 XB1.2.1 0x8274A8D8 PC1.2 0x00845C40 PC1.1 0x008E16F0 PC1.0 0x008E14D0 XB1.0 ?.
void ShadowLightShader::PresetLandscape_2x()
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
    sppass->SetVertexShader(ShadowLightShader::pVertexShader[115]);
    sppass->SetPixelShader(ShadowLightShader::pPixelShader[113]);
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
    sppass->SetVertexShader(ShadowLightShader::pVertexShader[116]);
    sppass->SetPixelShader(ShadowLightShader::pPixelShader[114]);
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
#if OBLIVION_VERSION >= OBLIVION_1_2_0214 // 1.2 addition: 1.0/1.1 have no LANDLO_A pass
    sppass = ShadowLightShader::spPass[BSSM_LANDLO_A];
    if (sppass->GetStageCount() < 2)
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
    sppass->SetVertexShader(ShadowLightShader::pVertexShader[117]);
    sppass->SetPixelShader(ShadowLightShader::pPixelShader[115]);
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
    g_auiPassKey[BSSM_LANDLO_A] = 0x18082;
    g_auiPassValue[BSSM_LANDLO_A] = 0xc;
    g_auiPassTable0[BSSM_LANDLO_A] = 0x80;
    g_auiPassTable3[BSSM_LANDLO_A] = 0xc;
#endif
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
    sppass->SetVertexShader(ShadowLightShader::pVertexShader[118]);
    sppass->SetPixelShader(ShadowLightShader::pPixelShader[116]);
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
    sppass->SetVertexShader(ShadowLightShader::pVertexShader[118]);
    sppass->SetPixelShader(ShadowLightShader::pPixelShader[117]);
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
    sppass->SetVertexShader(ShadowLightShader::pVertexShader[119]);
    sppass->SetPixelShader(ShadowLightShader::pPixelShader[118]);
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
    g_auiPassTable3[BSSM_LANDDIFF] = 0x0;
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
    sppass->SetVertexShader(ShadowLightShader::pVertexShader[120]);
    sppass->SetPixelShader(ShadowLightShader::pPixelShader[119]);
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
    g_auiPassKey[BSSM_LANDDIFF_A] = 0x3802;
    g_auiPassValue[BSSM_LANDDIFF_A] = 0xbc;
    g_auiPassTable3[BSSM_LANDDIFF_A] = 0x0;
    sppass = ShadowLightShader::spPass[BSSM_LANDAD_Shp];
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
        BSShader::SetupDefaultStage(spstage, 3, D3DTADDRESS_CLAMP, D3DTEXF_NONE);
        sppass->AppendStage(spstage);
    }
    sppass->SetVertexShader(ShadowLightShader::pVertexShader[95]);
    sppass->SetPixelShader(ShadowLightShader::pPixelShader[95]);
    sppass->SetRenderState(D3DRS_ALPHABLENDENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ALPHATESTENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ZENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZFUNC, BS_ZFUNC_LESSEQUAL, false);
    sppass->SetRenderState(D3DRS_ZWRITEENABLE, 1, false);
    sppass->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    g_auiPassKey[BSSM_LANDAD_Shp] = 0xf2;
    g_auiPassValue[BSSM_LANDAD_Shp] = 0x3c;
    g_auiPassTable0[BSSM_LANDAD_Shp] = 0xe0;
    g_auiPassTable3[BSSM_LANDAD_Shp] = 0xc;
    sppass = ShadowLightShader::spPass[BSSM_LANDAD_AShp];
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
        BSShader::SetupDefaultStage(spstage, 3, D3DTADDRESS_CLAMP, D3DTEXF_NONE);
        sppass->AppendStage(spstage);
    }
    sppass->SetVertexShader(ShadowLightShader::pVertexShader[96]);
    sppass->SetPixelShader(ShadowLightShader::pPixelShader[96]);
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
    g_auiPassKey[BSSM_LANDAD_AShp] = 0xf2;
    g_auiPassValue[BSSM_LANDAD_AShp] = 0x3c;
    g_auiPassTable0[BSSM_LANDAD_AShp] = 0xe0;
    g_auiPassTable3[BSSM_LANDAD_AShp] = 0xc;
    sppass = ShadowLightShader::spPass[BSSM_LAND2xDIFF];
    if (sppass->GetStageCount() < 3)
    {
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 0, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->AppendStage(spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 1, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->AppendStage(spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 2, D3DTADDRESS_CLAMP, D3DTEXF_NONE);
        spstage->SetTexture(g_spAttenuationXY);
        sppass->AppendStage(spstage);
    }
    sppass->SetVertexShader(ShadowLightShader::pVertexShader[97]);
    sppass->SetPixelShader(ShadowLightShader::pPixelShader[97]);
    sppass->SetRenderState(D3DRS_ALPHABLENDENABLE, 1, false);
    sppass->SetRenderState(D3DRS_SRCBLEND, D3DBLEND_SRCALPHA, false);
    sppass->SetRenderState(D3DRS_DESTBLEND, D3DBLEND_ONE, false);
    sppass->SetRenderState(D3DRS_ALPHATESTENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ZENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZFUNC, BS_ZFUNC_LESSEQUAL, false);
    sppass->SetRenderState(D3DRS_ZWRITEENABLE, 0, false);
    sppass->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    g_auiPassKey[BSSM_LAND2xDIFF] = 0x3802;
    g_auiPassValue[BSSM_LAND2xDIFF] = 0x3c;
    g_auiPassTable3[BSSM_LAND2xDIFF] = 0x4;
    sppass = ShadowLightShader::spPass[BSSM_LAND2xSPECDIR];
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
    sppass->SetVertexShader(ShadowLightShader::pVertexShader[98]);
    sppass->SetPixelShader(ShadowLightShader::pPixelShader[98]);
    sppass->SetRenderState(D3DRS_ALPHABLENDENABLE, 1, false);
    sppass->SetRenderState(D3DRS_SRCBLEND, D3DBLEND_SRCALPHA, false);
    sppass->SetRenderState(D3DRS_DESTBLEND, D3DBLEND_ONE, false);
    sppass->SetRenderState(D3DRS_ALPHATESTENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ZENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZFUNC, BS_ZFUNC_LESSEQUAL, false);
    sppass->SetRenderState(D3DRS_ZWRITEENABLE, 0, false);
    sppass->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    g_auiPassKey[BSSM_LAND2xSPECDIR] = 0x20082;
    g_auiPassValue[BSSM_LAND2xSPECDIR] = 0x108;
    g_auiPassTable0[BSSM_LAND2xSPECDIR] = 0x80;
    g_auiPassTable3[BSSM_LAND2xSPECDIR] = 0x8;
    sppass = ShadowLightShader::spPass[BSSM_LAND2xSPEC];
    if (sppass->GetStageCount() < 4)
    {
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 0, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->AppendStage(spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 1, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->AppendStage(spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 2, D3DTADDRESS_CLAMP, D3DTEXF_NONE);
        spstage->SetTexture(g_spAttenuationXY);
        sppass->AppendStage(spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 3, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->AppendStage(spstage);
    }
    sppass->SetVertexShader(ShadowLightShader::pVertexShader[99]);
    sppass->SetPixelShader(ShadowLightShader::pPixelShader[99]);
    sppass->SetRenderState(D3DRS_ALPHABLENDENABLE, 1, false);
    sppass->SetRenderState(D3DRS_SRCBLEND, D3DBLEND_SRCALPHA, false);
    sppass->SetRenderState(D3DRS_DESTBLEND, D3DBLEND_ONE, false);
    sppass->SetRenderState(D3DRS_ALPHATESTENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZFUNC, BS_ZFUNC_LESSEQUAL, false);
    sppass->SetRenderState(D3DRS_ZWRITEENABLE, 0, false);
    sppass->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    g_auiPassKey[BSSM_LAND2xSPEC] = 0x20802;
    g_auiPassValue[BSSM_LAND2xSPEC] = 0x108;
    sppass = ShadowLightShader::spPass[BSSM_LAND2xDIFF_A];
    if (sppass->GetStageCount() < 3)
    {
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 0, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->AppendStage(spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 1, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->AppendStage(spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 2, D3DTADDRESS_CLAMP, D3DTEXF_NONE);
        spstage->SetTexture(g_spAttenuationXY);
        sppass->AppendStage(spstage);
    }
    sppass->SetVertexShader(ShadowLightShader::pVertexShader[100]);
    sppass->SetPixelShader(ShadowLightShader::pPixelShader[100]);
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
    g_auiPassKey[BSSM_LAND2xDIFF_A] = 0x3802;
    g_auiPassValue[BSSM_LAND2xDIFF_A] = 0xbc;
    g_auiPassTable3[BSSM_LAND2xDIFF_A] = 0x0;
    sppass = ShadowLightShader::spPass[BSSM_LAND2xSPECDIR_A];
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
    sppass->SetVertexShader(ShadowLightShader::pVertexShader[101]);
    sppass->SetPixelShader(ShadowLightShader::pPixelShader[101]);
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
    g_auiPassKey[BSSM_LAND2xSPECDIR_A] = 0x20082;
    g_auiPassValue[BSSM_LAND2xSPECDIR_A] = 0x138;
    g_auiPassTable0[BSSM_LAND2xSPECDIR_A] = 0x80;
    g_auiPassTable3[BSSM_LAND2xSPECDIR_A] = 0x8;
    sppass = ShadowLightShader::spPass[BSSM_LAND2xSPEC_A];
    if (sppass->GetStageCount() < 4)
    {
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 0, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->AppendStage(spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 1, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->AppendStage(spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 2, D3DTADDRESS_CLAMP, D3DTEXF_NONE);
        spstage->SetTexture(g_spAttenuationXY);
        sppass->AppendStage(spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 3, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->AppendStage(spstage);
    }
    sppass->SetVertexShader(ShadowLightShader::pVertexShader[102]);
    sppass->SetPixelShader(ShadowLightShader::pPixelShader[102]);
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
    g_auiPassKey[BSSM_LAND2xSPEC_A] = 0x20802;
    g_auiPassValue[BSSM_LAND2xSPEC_A] = 0x138;
    sppass = ShadowLightShader::spPass[BSSM_LAND2xSPECDIR_Shp];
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
        BSShader::SetupDefaultStage(spstage, 3, D3DTADDRESS_CLAMP, D3DTEXF_NONE);
        sppass->AppendStage(spstage);
    }
    sppass->SetVertexShader(ShadowLightShader::pVertexShader[103]);
    sppass->SetPixelShader(ShadowLightShader::pPixelShader[103]);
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
    g_auiPassKey[BSSM_LAND2xSPECDIR_Shp] = 0x200f2;
    g_auiPassValue[BSSM_LAND2xSPECDIR_Shp] = 0x138;
    g_auiPassTable0[BSSM_LAND2xSPECDIR_Shp] = 0xe0;
    g_auiPassTable3[BSSM_LAND2xSPECDIR_Shp] = 0x8;
    sppass = ShadowLightShader::spPass[BSSM_LAND2xSPECDIR_AShp];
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
        BSShader::SetupDefaultStage(spstage, 3, D3DTADDRESS_CLAMP, D3DTEXF_NONE);
        sppass->AppendStage(spstage);
    }
    sppass->SetVertexShader(ShadowLightShader::pVertexShader[104]);
    sppass->SetPixelShader(ShadowLightShader::pPixelShader[104]);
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
    g_auiPassKey[BSSM_LAND2xSPECDIR_AShp] = 0x200f2;
    g_auiPassValue[BSSM_LAND2xSPECDIR_AShp] = 0x138;
    g_auiPassTable0[BSSM_LAND2xSPECDIR_AShp] = 0xe0;
    g_auiPassTable3[BSSM_LAND2xSPECDIR_AShp] = 0x8;
}

// Builds a group of shadow light passes.
// Name & locals src: FNV PDB.
// FUNCTION PC1.2.1 0x00832740 XB1.2.1 0x82745F78 PC1.2 0x00841B70 PC1.1 0x008DD510 PC1.0 0x008DD2F0 XB1.0 ?.
void ShadowLightShader::PresetDiffusePtPasses_2x()
{
    NiPointer<NiD3DPass> sppass;
    NiPointer<NiD3DTextureStage> spstage = 0;
    sppass = ShadowLightShader::spPass[BSSM_2x_SPECULARDIR];
    if (sppass->GetStageCount() < 6)
    {
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 0, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->AppendStage(spstage);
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
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 4, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->SetStage(4, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 5, D3DTADDRESS_CLAMP, D3DTEXF_NONE);
        sppass->SetStage(5, spstage);
    }
    sppass->SetVertexShader(ShadowLightShader::pVertexShader[84]);
    sppass->SetPixelShader(ShadowLightShader::pPixelShader[84]);
    sppass->SetRenderState(D3DRS_ALPHABLENDENABLE, 1, false);
    sppass->SetRenderState(D3DRS_SRCBLEND, D3DBLEND_ONE, false);
    sppass->SetRenderState(D3DRS_DESTBLEND, D3DBLEND_ONE, false);
    sppass->SetRenderState(D3DRS_ALPHATESTENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ZENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZFUNC, D3DCMP_EQUAL, false);
    sppass->SetRenderState(D3DRS_ZWRITEENABLE, 0, false);
    sppass->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    g_auiPassKey[BSSM_2x_SPECULARDIR] = 0x20082;
    g_auiPassValue[BSSM_2x_SPECULARDIR] = 0x108;
    sppass = ShadowLightShader::spPass[BSSM_2x_SPECULARDIR_H];
    if (sppass->GetStageCount() < 6)
    {
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 0, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->AppendStage(spstage);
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
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 4, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->SetStage(4, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 5, D3DTADDRESS_CLAMP, D3DTEXF_NONE);
        sppass->SetStage(5, spstage);
    }
    sppass->SetVertexShader(ShadowLightShader::pVertexShader[84]);
    sppass->SetPixelShader(ShadowLightShader::pPixelShader[85]);
    sppass->SetRenderState(D3DRS_ALPHABLENDENABLE, 1, false);
    sppass->SetRenderState(D3DRS_SRCBLEND, D3DBLEND_ONE, false);
    sppass->SetRenderState(D3DRS_DESTBLEND, D3DBLEND_ONE, false);
    sppass->SetRenderState(D3DRS_ALPHATESTENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ZENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZFUNC, D3DCMP_EQUAL, false);
    sppass->SetRenderState(D3DRS_ZWRITEENABLE, 0, false);
    sppass->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    g_auiPassKey[BSSM_2x_SPECULARDIR_H] = 0x20082;
    g_auiPassValue[BSSM_2x_SPECULARDIR_H] = 0x108;
    sppass = ShadowLightShader::spPass[BSSM_2x_SPECULARDIR_S];
    if (sppass->GetStageCount() < 6)
    {
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 0, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->AppendStage(spstage);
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
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 4, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->SetStage(4, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 5, D3DTADDRESS_CLAMP, D3DTEXF_NONE);
        sppass->SetStage(5, spstage);
    }
    sppass->SetVertexShader(ShadowLightShader::pVertexShader[85]);
    sppass->SetPixelShader(ShadowLightShader::pPixelShader[84]);
    sppass->SetRenderState(D3DRS_ALPHABLENDENABLE, 1, false);
    sppass->SetRenderState(D3DRS_SRCBLEND, D3DBLEND_ONE, false);
    sppass->SetRenderState(D3DRS_DESTBLEND, D3DBLEND_ONE, false);
    sppass->SetRenderState(D3DRS_ALPHATESTENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ZENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZFUNC, D3DCMP_EQUAL, false);
    sppass->SetRenderState(D3DRS_ZWRITEENABLE, 0, false);
    sppass->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    g_auiPassKey[BSSM_2x_SPECULARDIR_S] = 0x60088;
    g_auiPassValue[BSSM_2x_SPECULARDIR_S] = 0x108;
    sppass = ShadowLightShader::spPass[BSSM_2x_SPECULARDIR_SH];
    if (sppass->GetStageCount() < 6)
    {
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 0, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->AppendStage(spstage);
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
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 4, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->SetStage(4, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 5, D3DTADDRESS_CLAMP, D3DTEXF_NONE);
        sppass->SetStage(5, spstage);
    }
    sppass->SetVertexShader(ShadowLightShader::pVertexShader[85]);
    sppass->SetPixelShader(ShadowLightShader::pPixelShader[85]);
    sppass->SetRenderState(D3DRS_ALPHABLENDENABLE, 1, false);
    sppass->SetRenderState(D3DRS_SRCBLEND, D3DBLEND_ONE, false);
    sppass->SetRenderState(D3DRS_DESTBLEND, D3DBLEND_ONE, false);
    sppass->SetRenderState(D3DRS_ALPHATESTENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ZENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZFUNC, D3DCMP_EQUAL, false);
    sppass->SetRenderState(D3DRS_ZWRITEENABLE, 0, false);
    sppass->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    g_auiPassKey[BSSM_2x_SPECULARDIR_SH] = 0x60088;
    g_auiPassValue[BSSM_2x_SPECULARDIR_SH] = 0x108;
    sppass = ShadowLightShader::spPass[BSSM_2x_SPECULARDIR_Shp];
    if (sppass->GetStageCount() < 6)
    {
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 0, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->AppendStage(spstage);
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
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 4, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->SetStage(4, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 5, D3DTADDRESS_CLAMP, D3DTEXF_NONE);
        sppass->SetStage(5, spstage);
    }
    sppass->SetVertexShader(ShadowLightShader::pVertexShader[86]);
    sppass->SetPixelShader(ShadowLightShader::pPixelShader[86]);
    sppass->SetRenderState(D3DRS_ALPHABLENDENABLE, 1, false);
    sppass->SetRenderState(D3DRS_SRCBLEND, D3DBLEND_ONE, false);
    sppass->SetRenderState(D3DRS_DESTBLEND, D3DBLEND_ONE, false);
    sppass->SetRenderState(D3DRS_ALPHATESTENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ZENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZFUNC, D3DCMP_EQUAL, false);
    sppass->SetRenderState(D3DRS_ZWRITEENABLE, 0, false);
    sppass->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    g_auiPassKey[BSSM_2x_SPECULARDIR_Shp] = 0x200f2;
    g_auiPassValue[BSSM_2x_SPECULARDIR_Shp] = 0x108;
    g_auiPassTable0[BSSM_2x_SPECULARDIR_Shp] = 0x60;
    sppass = ShadowLightShader::spPass[BSSM_2x_SPECULARDIR_HShp];
    if (sppass->GetStageCount() < 6)
    {
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 0, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->AppendStage(spstage);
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
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 4, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->SetStage(4, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 5, D3DTADDRESS_CLAMP, D3DTEXF_NONE);
        sppass->SetStage(5, spstage);
    }
    sppass->SetVertexShader(ShadowLightShader::pVertexShader[86]);
    sppass->SetPixelShader(ShadowLightShader::pPixelShader[87]);
    sppass->SetRenderState(D3DRS_ALPHABLENDENABLE, 1, false);
    sppass->SetRenderState(D3DRS_SRCBLEND, D3DBLEND_ONE, false);
    sppass->SetRenderState(D3DRS_DESTBLEND, D3DBLEND_ONE, false);
    sppass->SetRenderState(D3DRS_ALPHATESTENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ZENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZFUNC, D3DCMP_EQUAL, false);
    sppass->SetRenderState(D3DRS_ZWRITEENABLE, 0, false);
    sppass->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    g_auiPassKey[BSSM_2x_SPECULARDIR_HShp] = 0x200f2;
    g_auiPassValue[BSSM_2x_SPECULARDIR_HShp] = 0x108;
    g_auiPassTable0[BSSM_2x_SPECULARDIR_Shp] = 0x60;
    sppass = ShadowLightShader::spPass[BSSM_2x_SPECULARDIR_SShp];
    if (sppass->GetStageCount() < 6)
    {
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 0, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->AppendStage(spstage);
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
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 4, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->SetStage(4, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 5, D3DTADDRESS_CLAMP, D3DTEXF_NONE);
        sppass->SetStage(5, spstage);
    }
    sppass->SetVertexShader(ShadowLightShader::pVertexShader[87]);
    sppass->SetPixelShader(ShadowLightShader::pPixelShader[86]);
    sppass->SetRenderState(D3DRS_ALPHABLENDENABLE, 1, false);
    sppass->SetRenderState(D3DRS_SRCBLEND, D3DBLEND_ONE, false);
    sppass->SetRenderState(D3DRS_DESTBLEND, D3DBLEND_ONE, false);
    sppass->SetRenderState(D3DRS_ALPHATESTENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ZENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZFUNC, D3DCMP_EQUAL, false);
    sppass->SetRenderState(D3DRS_ZWRITEENABLE, 0, false);
    sppass->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    g_auiPassKey[BSSM_2x_SPECULARDIR_SShp] = 0x600f8;
    g_auiPassValue[BSSM_2x_SPECULARDIR_SShp] = 0x108;
    g_auiPassTable0[BSSM_2x_SPECULARDIR_SShp] = 0x60;
    sppass = ShadowLightShader::spPass[BSSM_2x_SPECULARDIR_SHShp];
    if (sppass->GetStageCount() < 6)
    {
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 0, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->AppendStage(spstage);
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
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 4, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->SetStage(4, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 5, D3DTADDRESS_CLAMP, D3DTEXF_NONE);
        sppass->SetStage(5, spstage);
    }
    sppass->SetVertexShader(ShadowLightShader::pVertexShader[87]);
    sppass->SetPixelShader(ShadowLightShader::pPixelShader[87]);
    sppass->SetRenderState(D3DRS_ALPHABLENDENABLE, 1, false);
    sppass->SetRenderState(D3DRS_SRCBLEND, D3DBLEND_ONE, false);
    sppass->SetRenderState(D3DRS_DESTBLEND, D3DBLEND_ONE, false);
    sppass->SetRenderState(D3DRS_ALPHATESTENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ZENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZFUNC, D3DCMP_EQUAL, false);
    sppass->SetRenderState(D3DRS_ZWRITEENABLE, 0, false);
    sppass->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    g_auiPassKey[BSSM_2x_SPECULARDIR_SHShp] = 0x600f8;
    g_auiPassValue[BSSM_2x_SPECULARDIR_SHShp] = 0x108;
    g_auiPassTable0[BSSM_2x_SPECULARDIR_SShp] = 0x60;
    sppass = ShadowLightShader::spPass[BSSM_2x_SPECULARPT];
    if (sppass->GetStageCount() < 6)
    {
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 0, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->AppendStage(spstage);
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
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 4, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->SetStage(4, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 5, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->SetStage(5, spstage);
    }
    sppass->SetVertexShader(ShadowLightShader::pVertexShader[88]);
    sppass->SetPixelShader(ShadowLightShader::pPixelShader[88]);
    sppass->SetRenderState(D3DRS_ALPHABLENDENABLE, 1, false);
    sppass->SetRenderState(D3DRS_SRCBLEND, D3DBLEND_ONE, false);
    sppass->SetRenderState(D3DRS_DESTBLEND, D3DBLEND_ONE, false);
    sppass->SetRenderState(D3DRS_ALPHATESTENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ZENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZFUNC, D3DCMP_EQUAL, false);
    sppass->SetRenderState(D3DRS_ZWRITEENABLE, 0, false);
    sppass->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    g_auiPassKey[BSSM_2x_SPECULARPT] = 0x20802;
    g_auiPassValue[BSSM_2x_SPECULARPT] = 0x108;
    sppass = ShadowLightShader::spPass[BSSM_2x_SPECULARPT_H];
    if (sppass->GetStageCount() < 6)
    {
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 0, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->AppendStage(spstage);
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
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 4, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->SetStage(4, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 5, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->SetStage(5, spstage);
    }
    sppass->SetVertexShader(ShadowLightShader::pVertexShader[88]);
    sppass->SetPixelShader(ShadowLightShader::pPixelShader[89]);
    sppass->SetRenderState(D3DRS_ALPHABLENDENABLE, 1, false);
    sppass->SetRenderState(D3DRS_SRCBLEND, D3DBLEND_ONE, false);
    sppass->SetRenderState(D3DRS_DESTBLEND, D3DBLEND_ONE, false);
    sppass->SetRenderState(D3DRS_ALPHATESTENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ZENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZFUNC, D3DCMP_EQUAL, false);
    sppass->SetRenderState(D3DRS_ZWRITEENABLE, 0, false);
    sppass->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    g_auiPassKey[BSSM_2x_SPECULARPT_H] = 0x20802;
    g_auiPassValue[BSSM_2x_SPECULARPT_H] = 0x108;
    sppass = ShadowLightShader::spPass[BSSM_2x_SPECULARPT_S];
    if (sppass->GetStageCount() < 6)
    {
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 0, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->AppendStage(spstage);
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
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 4, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->SetStage(4, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 5, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->SetStage(5, spstage);
    }
    sppass->SetVertexShader(ShadowLightShader::pVertexShader[89]);
    sppass->SetPixelShader(ShadowLightShader::pPixelShader[88]);
    sppass->SetRenderState(D3DRS_ALPHABLENDENABLE, 1, false);
    sppass->SetRenderState(D3DRS_SRCBLEND, D3DBLEND_ONE, false);
    sppass->SetRenderState(D3DRS_DESTBLEND, D3DBLEND_ONE, false);
    sppass->SetRenderState(D3DRS_ALPHATESTENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ZENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZFUNC, D3DCMP_EQUAL, false);
    sppass->SetRenderState(D3DRS_ZWRITEENABLE, 0, false);
    sppass->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    g_auiPassKey[BSSM_2x_SPECULARPT_S] = 0x60808;
    g_auiPassValue[BSSM_2x_SPECULARPT_S] = 0x108;
    sppass = ShadowLightShader::spPass[BSSM_2x_SPECULARPT_SH];
    if (sppass->GetStageCount() < 6)
    {
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 0, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->AppendStage(spstage);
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
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 4, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->SetStage(4, spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 5, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->SetStage(5, spstage);
    }
    sppass->SetVertexShader(ShadowLightShader::pVertexShader[89]);
    sppass->SetPixelShader(ShadowLightShader::pPixelShader[89]);
    sppass->SetRenderState(D3DRS_ALPHABLENDENABLE, 1, false);
    sppass->SetRenderState(D3DRS_SRCBLEND, D3DBLEND_ONE, false);
    sppass->SetRenderState(D3DRS_DESTBLEND, D3DBLEND_ONE, false);
    sppass->SetRenderState(D3DRS_ALPHATESTENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ZENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZFUNC, D3DCMP_EQUAL, false);
    sppass->SetRenderState(D3DRS_ZWRITEENABLE, 0, false);
    sppass->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    g_auiPassKey[BSSM_2x_SPECULARPT_SH] = 0x60808;
    g_auiPassValue[BSSM_2x_SPECULARPT_SH] = 0x108;
}

// Builds a group of shadow light passes.
// Name & locals src: FNV PDB.
// FUNCTION PC1.2.1 0x00831910 XB1.2.1 0x827451E8 PC1.2 0x00840D40 PC1.1 0x008DC600 PC1.0 0x008DC3E0 XB1.0 ?.
void ShadowLightShader::PresetADTSPasses_2x()
{
    NiPointer<NiD3DPass> sppass;
    NiPointer<NiD3DTextureStage> spstage = 0;
    sppass = ShadowLightShader::spPass[BSSM_DIFFUSEPT2];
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
    sppass->SetVertexShader(ShadowLightShader::pVertexShader[80]);
    sppass->SetPixelShader(ShadowLightShader::pPixelShader[82]);
    sppass->SetRenderState(D3DRS_ALPHABLENDENABLE, 1, false);
    sppass->SetRenderState(D3DRS_SRCBLEND, D3DBLEND_ONE, false);
    sppass->SetRenderState(D3DRS_DESTBLEND, D3DBLEND_ONE, false);
    sppass->SetRenderState(D3DRS_ALPHATESTENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ZENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZFUNC, D3DCMP_EQUAL, false);
    sppass->SetRenderState(D3DRS_ZWRITEENABLE, 0, false);
    sppass->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    g_auiPassKey[BSSM_DIFFUSEPT2] = 0x1802;
    g_auiPassValue[BSSM_DIFFUSEPT2] = 0x18;
    sppass = ShadowLightShader::spPass[BSSM_DIFFUSEPT2_S];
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
    sppass->SetVertexShader(ShadowLightShader::pVertexShader[81]);
    sppass->SetPixelShader(ShadowLightShader::pPixelShader[82]);
    sppass->SetRenderState(D3DRS_ALPHABLENDENABLE, 1, false);
    sppass->SetRenderState(D3DRS_SRCBLEND, D3DBLEND_ONE, false);
    sppass->SetRenderState(D3DRS_DESTBLEND, D3DBLEND_ONE, false);
    sppass->SetRenderState(D3DRS_ALPHATESTENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ZENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZFUNC, D3DCMP_EQUAL, false);
    sppass->SetRenderState(D3DRS_ZWRITEENABLE, 0, false);
    sppass->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    g_auiPassKey[BSSM_DIFFUSEPT2_S] = 0x41808;
    g_auiPassValue[BSSM_DIFFUSEPT2_S] = 0x18;
    sppass = ShadowLightShader::spPass[BSSM_DIFFUSEPT3];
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
    sppass->SetVertexShader(ShadowLightShader::pVertexShader[82]);
    sppass->SetPixelShader(ShadowLightShader::pPixelShader[83]);
    sppass->SetRenderState(D3DRS_ALPHABLENDENABLE, 1, false);
    sppass->SetRenderState(D3DRS_SRCBLEND, D3DBLEND_ONE, false);
    sppass->SetRenderState(D3DRS_DESTBLEND, D3DBLEND_ONE, false);
    sppass->SetRenderState(D3DRS_ALPHATESTENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ZENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZFUNC, D3DCMP_EQUAL, false);
    sppass->SetRenderState(D3DRS_ZWRITEENABLE, 0, false);
    sppass->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    g_auiPassKey[BSSM_DIFFUSEPT3] = 0x3802;
    g_auiPassValue[BSSM_DIFFUSEPT3] = 0x38;
    sppass = ShadowLightShader::spPass[BSSM_DIFFUSEPT3_S];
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
    sppass->SetVertexShader(ShadowLightShader::pVertexShader[83]);
    sppass->SetPixelShader(ShadowLightShader::pPixelShader[83]);
    sppass->SetRenderState(D3DRS_ALPHABLENDENABLE, 1, false);
    sppass->SetRenderState(D3DRS_SRCBLEND, D3DBLEND_ONE, false);
    sppass->SetRenderState(D3DRS_DESTBLEND, D3DBLEND_ONE, false);
    sppass->SetRenderState(D3DRS_ALPHATESTENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ZENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZFUNC, D3DCMP_EQUAL, false);
    sppass->SetRenderState(D3DRS_ZWRITEENABLE, 0, false);
    sppass->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    g_auiPassKey[BSSM_DIFFUSEPT3_S] = 0x43808;
    g_auiPassValue[BSSM_DIFFUSEPT3_S] = 0x38;
}

// Builds a group of shadow light passes.
// Name & locals src: FNV PDB.
// FUNCTION PC1.2.1 0x008357B0 XB1.2.1 0x82749718 PC1.2 0x00844BE0 PC1.1 0x008E0680 PC1.0 0x008E0460 XB1.0 ?.
void ShadowLightShader::PresetSpecularPasses_2x()
{
    NiPointer<NiD3DPass> sppass;
    NiPointer<NiD3DTextureStage> spstage = 0;
    sppass = ShadowLightShader::spPass[BSSM_2x_ENVMAP];
    if (sppass->GetStageCount() < 2)
    {
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 0, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->AppendStage(spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 1, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->AppendStage(spstage);
    }
    sppass->SetVertexShader(ShadowLightShader::pVertexShader[90]);
    sppass->SetPixelShader(ShadowLightShader::pPixelShader[90]);
    sppass->SetRenderState(D3DRS_ALPHABLENDENABLE, 1, false);
    sppass->SetRenderState(D3DRS_SRCBLEND, D3DBLEND_ONE, false);
    sppass->SetRenderState(D3DRS_DESTBLEND, D3DBLEND_ONE, false);
    sppass->SetRenderState(D3DRS_ALPHATESTENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ZENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZFUNC, D3DCMP_EQUAL, false);
    sppass->SetRenderState(D3DRS_ZWRITEENABLE, 0, false);
    sppass->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    g_auiPassKey[BSSM_2x_ENVMAP] = 0x20006;
    g_auiPassValue[BSSM_2x_ENVMAP] = 0x104;
    sppass = ShadowLightShader::spPass[BSSM_2x_ENVMAP_S];
    if (sppass->GetStageCount() < 2)
    {
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 0, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->AppendStage(spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 1, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->AppendStage(spstage);
    }
    sppass->SetVertexShader(ShadowLightShader::pVertexShader[91]);
    sppass->SetPixelShader(ShadowLightShader::pPixelShader[90]);
    sppass->SetRenderState(D3DRS_ALPHABLENDENABLE, 1, false);
    sppass->SetRenderState(D3DRS_SRCBLEND, D3DBLEND_ONE, false);
    sppass->SetRenderState(D3DRS_DESTBLEND, D3DBLEND_ONE, false);
    sppass->SetRenderState(D3DRS_ALPHATESTENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ZENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZFUNC, D3DCMP_EQUAL, false);
    sppass->SetRenderState(D3DRS_ZWRITEENABLE, 0, false);
    sppass->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    g_auiPassKey[BSSM_2x_ENVMAP_S] = 0x260008;
    g_auiPassValue[BSSM_2x_ENVMAP_S] = 0x104;
    sppass = ShadowLightShader::spPass[BSSM_2x_ENVMAP_W];
    if (sppass->GetStageCount() < 2)
    {
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 0, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->AppendStage(spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 1, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->AppendStage(spstage);
    }
    sppass->SetVertexShader(ShadowLightShader::pVertexShader[90]);
    sppass->SetPixelShader(ShadowLightShader::pPixelShader[91]);
    sppass->SetRenderState(D3DRS_ALPHABLENDENABLE, 1, false);
    sppass->SetRenderState(D3DRS_SRCBLEND, D3DBLEND_ONE, false);
    sppass->SetRenderState(D3DRS_DESTBLEND, D3DBLEND_ONE, false);
    sppass->SetRenderState(D3DRS_ALPHATESTENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ZENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZFUNC, D3DCMP_EQUAL, false);
    sppass->SetRenderState(D3DRS_ZWRITEENABLE, 0, false);
    sppass->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    g_auiPassKey[BSSM_2x_ENVMAP_W] = 0x20006;
    g_auiPassValue[BSSM_2x_ENVMAP_W] = 0x104;
    sppass = ShadowLightShader::spPass[BSSM_2x_ENVMAP_EYE];
    if (sppass->GetStageCount() < 2)
    {
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 0, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->AppendStage(spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 1, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->AppendStage(spstage);
    }
    sppass->SetVertexShader(ShadowLightShader::pVertexShader[92]);
    sppass->SetPixelShader(ShadowLightShader::pPixelShader[92]);
    sppass->SetRenderState(D3DRS_ALPHABLENDENABLE, 1, false);
    sppass->SetRenderState(D3DRS_SRCBLEND, D3DBLEND_ONE, false);
    sppass->SetRenderState(D3DRS_DESTBLEND, D3DBLEND_ONE, false);
    sppass->SetRenderState(D3DRS_ALPHATESTENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ZENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZFUNC, D3DCMP_EQUAL, false);
    sppass->SetRenderState(D3DRS_ZWRITEENABLE, 0, false);
    sppass->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    g_auiPassKey[BSSM_2x_ENVMAP_EYE] = 0x4020006;
    g_auiPassValue[BSSM_2x_ENVMAP_EYE] = 0x10c;
}

// Builds a group of shadow light passes.
// Name & locals src: FNV PDB.
// FUNCTION PC1.2.1 0x00839F90 XB1.2.1 0x8274E5E0 PC1.2 0x008493C0 PC1.1 0x008E4CC0 PC1.0 0x008E4AA0 XB1.0 ?.
void ShadowLightShader::PresetRenderNormalsPasses_2x()
{
    NiPointer<NiD3DPass> sppass;
    NiPointer<NiD3DTextureStage> spstage = 0;
    sppass = ShadowLightShader::spPass[BSSM_RENDERNORMALS];
    if (sppass->GetStageCount() < 1)
    {
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 0, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->AppendStage(spstage);
    }
    sppass->SetVertexShader(ShadowLightShader::pVertexShader[110]);
    sppass->SetPixelShader(ShadowLightShader::pPixelShader[110]);
    sppass->SetRenderState(D3DRS_ALPHABLENDENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ALPHATESTENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ZENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZFUNC, BS_ZFUNC_LESSEQUAL, false);
    sppass->SetRenderState(D3DRS_ZWRITEENABLE, 1, false);
    sppass->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    g_auiPassKey[BSSM_RENDERNORMALS] = 0x400002;
    g_auiPassValue[BSSM_RENDERNORMALS] = 0x20000;
    sppass = ShadowLightShader::spPass[BSSM_RENDERNORMALS_S];
    if (sppass->GetStageCount() < 1)
    {
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 0, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->AppendStage(spstage);
    }
    sppass->SetVertexShader(ShadowLightShader::pVertexShader[111]);
    sppass->SetPixelShader(ShadowLightShader::pPixelShader[110]);
    sppass->SetRenderState(D3DRS_ALPHABLENDENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ALPHATESTENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ZENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZFUNC, BS_ZFUNC_LESSEQUAL, false);
    sppass->SetRenderState(D3DRS_ZWRITEENABLE, 1, false);
    sppass->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    g_auiPassKey[BSSM_RENDERNORMALS_S] = 0x840008;
    g_auiPassValue[BSSM_RENDERNORMALS_S] = 0x20000;
    sppass = ShadowLightShader::spPass[BSSM_RENDERNORMALS_FIRE];
    if (sppass->GetStageCount() < 1)
    {
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 0, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->AppendStage(spstage);
    }
    sppass->SetVertexShader(ShadowLightShader::pVertexShader[112]);
    sppass->SetPixelShader(ShadowLightShader::pPixelShader[111]);
    sppass->SetRenderState(D3DRS_ALPHABLENDENABLE, 1, false);
    sppass->SetRenderState(D3DRS_SRCBLEND, D3DBLEND_SRCALPHA, false);
    sppass->SetRenderState(D3DRS_DESTBLEND, D3DBLEND_INVSRCALPHA, false);
    sppass->SetRenderState(D3DRS_ALPHATESTENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ZENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZFUNC, BS_ZFUNC_LESSEQUAL, false);
    sppass->SetRenderState(D3DRS_ZWRITEENABLE, 0, false);
    sppass->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    g_auiPassKey[BSSM_RENDERNORMALS_FIRE] = 0x1420002;
    g_auiPassValue[BSSM_RENDERNORMALS_FIRE] = 0x20000;
    sppass = ShadowLightShader::spPass[BSSM_RENDERNORMALS_CLEAR];
    sppass->SetVertexShader(ShadowLightShader::pVertexShader[113]);
    sppass->SetPixelShader(ShadowLightShader::pPixelShader[112]);
    sppass->SetRenderState(D3DRS_ALPHABLENDENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ALPHATESTENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ZENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ZWRITEENABLE, 0, false);
    sppass->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    g_auiPassKey[BSSM_RENDERNORMALS_CLEAR] = 0x2;
    g_auiPassValue[BSSM_RENDERNORMALS_CLEAR] = 0x0;
    sppass = ShadowLightShader::spPass[BSSM_RENDERNORMALS_CLEAR_S];
    sppass->SetVertexShader(ShadowLightShader::pVertexShader[114]);
    sppass->SetPixelShader(ShadowLightShader::pPixelShader[112]);
    sppass->SetRenderState(D3DRS_ALPHABLENDENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ALPHATESTENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ZENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ZWRITEENABLE, 0, false);
    sppass->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    g_auiPassKey[BSSM_RENDERNORMALS_CLEAR_S] = 0x40008;
    g_auiPassValue[BSSM_RENDERNORMALS_CLEAR_S] = 0x0;
}

// Builds a group of shadow light passes.
// Name & locals src: FNV PDB.
// FUNCTION PC1.2.1 0x00836230 XB1.2.1 0x8274A2F8 PC1.2 0x00845660 PC1.1 0x008E1110 PC1.0 0x008E0EF0 XB1.0 ?.
void ShadowLightShader::PresetEnvMapPasses_2x()
{
    NiPointer<NiD3DPass> sppass;
    NiPointer<NiD3DTextureStage> spstage = 0;
    sppass = ShadowLightShader::spPass[BSSM_DECAL];
    if (sppass->GetStageCount() < 2)
    {
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 0, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->AppendStage(spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 1, D3DTADDRESS_CLAMP, D3DTEXF_LINEAR);
        sppass->AppendStage(spstage);
    }
    sppass->SetVertexShader(ShadowLightShader::pVertexShader[93]);
    sppass->SetPixelShader(ShadowLightShader::pPixelShader[93]);
    sppass->SetRenderState(D3DRS_ALPHABLENDENABLE, 1, false);
    sppass->SetRenderState(D3DRS_SRCBLEND, D3DBLEND_DESTCOLOR, false);
    sppass->SetRenderState(D3DRS_DESTBLEND, D3DBLEND_INVSRCALPHA, false);
    sppass->SetRenderState(D3DRS_ALPHATESTENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ALPHAFUNC, D3DCMP_GREATER, false);
    sppass->SetRenderState(D3DRS_ALPHAREF, 0, false);
    sppass->SetRenderState(D3DRS_ZENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZFUNC, BS_ZFUNC_LESSEQUAL, false);
    sppass->SetRenderState(D3DRS_ZWRITEENABLE, 0, false);
    sppass->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    g_auiPassKey[BSSM_DECAL] = 0x2;
    g_auiPassValue[BSSM_DECAL] = 0x0;
    sppass = ShadowLightShader::spPass[BSSM_DECAL_A];
    if (sppass->GetStageCount() < 2)
    {
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 0, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->AppendStage(spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 1, D3DTADDRESS_CLAMP, D3DTEXF_LINEAR);
        sppass->AppendStage(spstage);
    }
    sppass->SetVertexShader(ShadowLightShader::pVertexShader[94]);
    sppass->SetPixelShader(ShadowLightShader::pPixelShader[94]);
    sppass->SetRenderState(D3DRS_ALPHABLENDENABLE, 1, false);
    sppass->SetRenderState(D3DRS_SRCBLEND, D3DBLEND_DESTCOLOR, false);
    sppass->SetRenderState(D3DRS_DESTBLEND, D3DBLEND_INVSRCALPHA, false);
    sppass->SetRenderState(D3DRS_ALPHATESTENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ALPHAFUNC, D3DCMP_GREATER, false);
    sppass->SetRenderState(D3DRS_ALPHAREF, 0, false);
    sppass->SetRenderState(D3DRS_ZENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZFUNC, BS_ZFUNC_LESSEQUAL, false);
    sppass->SetRenderState(D3DRS_ZWRITEENABLE, 0, false);
    sppass->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    g_auiPassKey[BSSM_DECAL_A] = 0x2;
    g_auiPassValue[BSSM_DECAL_A] = 0x0;
}

// Builds a group of shadow light passes.
// Name & locals src: FNV PDB.
// FUNCTION PC1.2.1 0x00839A50 XB1.2.1 0x8274E0A8 PC1.2 0x00848E80 PC1.1 0x008E4790 PC1.0 0x008E4570 XB1.0 ?.
void ShadowLightShader::PresetTextureEffectPasses_2x()
{
    NiPointer<NiD3DPass> sppass;
    NiPointer<NiD3DTextureStage> spstage = 0;
    sppass = ShadowLightShader::spPass[BSSM_2x_TEXEFFECT];
    if (sppass->GetStageCount() < 2)
    {
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 0, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->AppendStage(spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 1, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->AppendStage(spstage);
    }
    sppass->SetVertexShader(ShadowLightShader::pVertexShader[124]);
    sppass->SetPixelShader(ShadowLightShader::pPixelShader[122]);
    sppass->SetRenderState(D3DRS_ALPHABLENDENABLE, 1, false);
    sppass->SetRenderState(D3DRS_SRCBLEND, D3DBLEND_SRCALPHA, false);
    sppass->SetRenderState(D3DRS_DESTBLEND, D3DBLEND_INVSRCALPHA, false);
    sppass->SetRenderState(D3DRS_ALPHATESTENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ZENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZFUNC, D3DCMP_EQUAL, false);
    sppass->SetRenderState(D3DRS_ZWRITEENABLE, 0, false);
    sppass->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    g_auiPassKey[BSSM_2x_TEXEFFECT] = 0x0;
    g_auiPassValue[BSSM_2x_TEXEFFECT] = 0x0;
    sppass = ShadowLightShader::spPass[BSSM_2x_TEXEFFECT_S];
    if (sppass->GetStageCount() < 2)
    {
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 0, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->AppendStage(spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 1, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->AppendStage(spstage);
    }
    sppass->SetVertexShader(ShadowLightShader::pVertexShader[125]);
    sppass->SetPixelShader(ShadowLightShader::pPixelShader[122]);
    sppass->SetRenderState(D3DRS_ALPHABLENDENABLE, 1, false);
    sppass->SetRenderState(D3DRS_SRCBLEND, D3DBLEND_SRCALPHA, false);
    sppass->SetRenderState(D3DRS_DESTBLEND, D3DBLEND_INVSRCALPHA, false);
    sppass->SetRenderState(D3DRS_ALPHATESTENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ZENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZFUNC, D3DCMP_EQUAL, false);
    sppass->SetRenderState(D3DRS_ZWRITEENABLE, 0, false);
    sppass->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    g_auiPassKey[BSSM_2x_TEXEFFECT_S] = 0x0;
    g_auiPassValue[BSSM_2x_TEXEFFECT_S] = 0x0;
}

// Builds a group of shadow light passes.
// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x0083A7E0 XB1.2.1 0x8274EDA8 PC1.2 0x00849C10 PC1.1 0x008E5500 PC1.0 0x008E52E0 XB1.0 ?.
void ShadowLightShader::PresetDepthPasses_2x()
{
    NiPointer<NiD3DPass> sppass;
    NiPointer<NiD3DTextureStage> spstage = 0;
    sppass = ShadowLightShader::spPass[BSSM_LOCALMAP];
    sppass->SetVertexShader(ShadowLightShader::pVertexShader[121]);
    sppass->SetPixelShader(ShadowLightShader::pPixelShader[120]);
    sppass->SetRenderState(D3DRS_ALPHABLENDENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ALPHATESTENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ZENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZFUNC, BS_ZFUNC_LESSEQUAL, false);
    sppass->SetRenderState(D3DRS_ZWRITEENABLE, 1, false);
    g_auiPassKey[BSSM_LOCALMAP] = 0x400002;
    g_auiPassValue[BSSM_LOCALMAP] = 0x0;
    sppass = ShadowLightShader::spPass[BSSM_LOCALMAP_S];
    sppass->SetVertexShader(ShadowLightShader::pVertexShader[122]);
    sppass->SetPixelShader(ShadowLightShader::pPixelShader[120]);
    sppass->SetRenderState(D3DRS_ALPHABLENDENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ALPHATESTENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ZENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZFUNC, BS_ZFUNC_LESSEQUAL, false);
    sppass->SetRenderState(D3DRS_ZWRITEENABLE, 1, false);
    g_auiPassKey[BSSM_LOCALMAP_S] = 0x840008;
    g_auiPassValue[BSSM_LOCALMAP_S] = 0x0;
    sppass = ShadowLightShader::spPass[BSSM_LOCALMAP_CLEAR];
    sppass->SetVertexShader(ShadowLightShader::pVertexShader[123]);
    sppass->SetPixelShader(ShadowLightShader::pPixelShader[121]);
    sppass->SetRenderState(D3DRS_ALPHABLENDENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ALPHATESTENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ZENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZFUNC, D3DCMP_ALWAYS, false);
    sppass->SetRenderState(D3DRS_ZWRITEENABLE, 1, false);
    g_auiPassKey[BSSM_LOCALMAP_CLEAR] = 0x2;
    g_auiPassValue[BSSM_LOCALMAP_CLEAR] = 0x0;
}
