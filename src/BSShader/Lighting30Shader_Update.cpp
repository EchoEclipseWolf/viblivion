// File src: FNV PDB (d:/_fallout3/platforms/common/code/bsshader/lighting30shader_update.cpp).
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
#include "BSShader/Lighting30ShaderProperty.h"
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
#include "BSShared/BSCullingProcess.h"
#include "BSShared/BSStream.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DDefines.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DPass.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DSCM_Pixel.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DSCM_Vertex.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DShader.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DShaderConstantMap.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DTextureStage.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DUtility.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiDX9PixelFormat.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiDX9Renderer.h"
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
#include "Gamebryo2.0/CORELIBS/NiMain/NiTexture.h"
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
#include "Types.h"
#include <windows.h>

// Picks the shared pass of a type and fills its stages from the shader property.
// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x00862B40 XB1.2.1 0x8276BE50 PC1.2 0x00871F70 PC1.1 0x0090A2E0 PC1.0 0x00909DC0 XB1.0 ?.
NiD3DPass* Lighting30Shader::UpdatePass(UInt32 auiType, void* apSource, bool abFlag)
{
    Lighting30Shader* pThis = this;
    BSShaderPPLightingProperty* pSource = (BSShaderPPLightingProperty*)apSource;
    NiD3DPass* pPass = 0;
    SInt32 iType = (SInt32)auiType;
    switch (iType)
    {
    case BSSM_3XOCCLUSION:
        pPass = Lighting30Shader::spPass[0];
        break;
    case BSSM_3XZONLY:
        pPass = Lighting30Shader::spPass[1];
        break;
    case BSSM_3XZONLY_S:
        pPass = Lighting30Shader::spPass[2];
        break;
    case BSSM_3XLIGHTING:
        pPass = Lighting30Shader::spPass[3];
        if (abFlag)
            SetPixelShader((NiD3DPass*)pPass, auiType, 1);
        else
            SetPixelShader((NiD3DPass*)pPass, auiType, 0);
        break;
    case BSSM_3XLIGHTING_S:
        pPass = Lighting30Shader::spPass[4];
        if (abFlag)
            SetPixelShader((NiD3DPass*)pPass, auiType, 1);
        else
            SetPixelShader((NiD3DPass*)pPass, auiType, 0);
        break;
    case BSSM_3XLIGHTING_HAIR:
        pPass = Lighting30Shader::spPass[5];
        Lighting30Shader::pPSConstant[2] = ((Lighting30ShaderProperty*)pSource)->kHairTintColor;
        if (abFlag)
            SetPixelShader((NiD3DPass*)pPass, auiType, 3);
        else
            SetPixelShader((NiD3DPass*)pPass, auiType, 2);
        pPass->GetStage(4)->SetTexture((NiTexture*)(g_spLighting30TargetD));
        pPass->GetStage(5)->SetTexture((NiTexture*)(NiRefObject*)((Lighting30ShaderProperty*)pSource)->spHairLayerMap);
        break;
    case BSSM_3XLIGHTING_Px:
        pPass = Lighting30Shader::spPass[6];
        if (abFlag)
            SetPixelShader((NiD3DPass*)pPass, auiType, 5);
        else
            SetPixelShader((NiD3DPass*)pPass, auiType, 4);
        break;
    case BSSM_3XLIGHTING_Fg:
        pPass = Lighting30Shader::spPass[7];
        if (abFlag)
            SetPixelShader((NiD3DPass*)pPass, auiType, 7);
        else
            SetPixelShader((NiD3DPass*)pPass, auiType, 6);
        pPass->GetStage(4)->SetTexture((NiTexture*)(pSource->GetDiffuseTexture(1)));
        pPass->GetStage(5)->SetTexture((NiTexture*)(pSource->GetNormalTexture(1)));
        break;
    case BSSM_3XLIGHTING_SFg:
        pPass = Lighting30Shader::spPass[8];
        if (abFlag)
            SetPixelShader((NiD3DPass*)pPass, auiType, 7);
        else
            SetPixelShader((NiD3DPass*)pPass, auiType, 6);
        pPass->GetStage(4)->SetTexture((NiTexture*)(pSource->GetDiffuseTexture(1)));
        pPass->GetStage(5)->SetTexture((NiTexture*)(pSource->GetNormalTexture(1)));
        break;
    case BSSM_3XLIGHTING_G:
        pPass = Lighting30Shader::spPass[9];
        if (abFlag)
            SetPixelShader((NiD3DPass*)pPass, auiType, 9);
        else
            SetPixelShader((NiD3DPass*)pPass, auiType, 8);
        pPass->GetStage(6)->SetTexture((NiTexture*)(pSource->GetGlowTexture(0)));
        break;
    case BSSM_3XLIGHTING_SG:
        pPass = Lighting30Shader::spPass[10];
        if (abFlag)
            SetPixelShader((NiD3DPass*)pPass, auiType, 9);
        else
            SetPixelShader((NiD3DPass*)pPass, auiType, 8);
        pPass->GetStage(6)->SetTexture((NiTexture*)(pSource->GetGlowTexture(0)));
        break;
    case BSSM_3XLIGHTING_Vc:
        pPass = Lighting30Shader::spPass[11];
        if (abFlag)
            SetPixelShader((NiD3DPass*)pPass, auiType, 1);
        else
            SetPixelShader((NiD3DPass*)pPass, auiType, 0);
        break;
    case BSSM_3XLIGHTING_VcS:
        pPass = Lighting30Shader::spPass[12];
        if (abFlag)
            SetPixelShader((NiD3DPass*)pPass, auiType, 1);
        else
            SetPixelShader((NiD3DPass*)pPass, auiType, 0);
        break;
    case BSSM_3XLIGHTING_VcPx:
        pPass = Lighting30Shader::spPass[13];
        if (abFlag)
            SetPixelShader((NiD3DPass*)pPass, auiType, 5);
        else
            SetPixelShader((NiD3DPass*)pPass, auiType, 4);
        break;
    case BSSM_3XLIGHTING_VcG:
        pPass = Lighting30Shader::spPass[14];
        if (abFlag)
            SetPixelShader((NiD3DPass*)pPass, auiType, 9);
        else
            SetPixelShader((NiD3DPass*)pPass, auiType, 8);
        pPass->GetStage(6)->SetTexture((NiTexture*)(pSource->GetGlowTexture(0)));
        break;
    case BSSM_3XLIGHTING_VcSG:
        pPass = Lighting30Shader::spPass[15];
        if (abFlag)
            SetPixelShader((NiD3DPass*)pPass, auiType, 9);
        else
            SetPixelShader((NiD3DPass*)pPass, auiType, 8);
        pPass->GetStage(6)->SetTexture((NiTexture*)(pSource->GetGlowTexture(0)));
        break;
    case BSSM_3XLIGHTING_Shp:
        pPass = Lighting30Shader::spPass[16];
        if (abFlag)
            SetPixelShader((NiD3DPass*)pPass, auiType, 0xB);
        else
            SetPixelShader((NiD3DPass*)pPass, auiType, 0xA);
        break;
    case BSSM_3XLIGHTING_SShp:
        pPass = Lighting30Shader::spPass[17];
        if (abFlag)
            SetPixelShader((NiD3DPass*)pPass, auiType, 0xB);
        else
            SetPixelShader((NiD3DPass*)pPass, auiType, 0xA);
        break;
    case BSSM_3XLIGHTING_HAIRShp:
        pPass = Lighting30Shader::spPass[18];
        Lighting30Shader::pPSConstant[2] = ((Lighting30ShaderProperty*)pSource)->kHairTintColor;
        if (abFlag)
            SetPixelShader((NiD3DPass*)pPass, auiType, 0xD);
        else
            SetPixelShader((NiD3DPass*)pPass, auiType, 0xC);
        pPass->GetStage(4)->SetTexture((NiTexture*)(g_spLighting30TargetD));
        pPass->GetStage(5)->SetTexture((NiTexture*)(NiRefObject*)((Lighting30ShaderProperty*)pSource)->spHairLayerMap);
        break;
    case BSSM_3XLIGHTING_PxShp:
        pPass = Lighting30Shader::spPass[19];
        if (abFlag)
            SetPixelShader((NiD3DPass*)pPass, auiType, 0xF);
        else
            SetPixelShader((NiD3DPass*)pPass, auiType, 0xE);
        break;
    case BSSM_3XLIGHTING_FgShp:
        pPass = Lighting30Shader::spPass[20];
        if (abFlag)
            SetPixelShader((NiD3DPass*)pPass, auiType, 0x11);
        else
            SetPixelShader((NiD3DPass*)pPass, auiType, 0x10);
        pPass->GetStage(4)->SetTexture((NiTexture*)(pSource->GetDiffuseTexture(1)));
        pPass->GetStage(5)->SetTexture((NiTexture*)(pSource->GetNormalTexture(1)));
        break;
    case BSSM_3XLIGHTING_SFgShp:
        pPass = Lighting30Shader::spPass[21];
        if (abFlag)
            SetPixelShader((NiD3DPass*)pPass, auiType, 0x11);
        else
            SetPixelShader((NiD3DPass*)pPass, auiType, 0x10);
        pPass->GetStage(4)->SetTexture((NiTexture*)(pSource->GetDiffuseTexture(1)));
        pPass->GetStage(5)->SetTexture((NiTexture*)(pSource->GetNormalTexture(1)));
        break;
    case BSSM_3XLIGHTING_GShp:
        pPass = Lighting30Shader::spPass[22];
        if (abFlag)
            SetPixelShader((NiD3DPass*)pPass, auiType, 0x13);
        else
            SetPixelShader((NiD3DPass*)pPass, auiType, 0x12);
        pPass->GetStage(6)->SetTexture((NiTexture*)(pSource->GetGlowTexture(0)));
        break;
    case BSSM_3XLIGHTING_SGShp:
        pPass = Lighting30Shader::spPass[23];
        if (abFlag)
            SetPixelShader((NiD3DPass*)pPass, auiType, 0x13);
        else
            SetPixelShader((NiD3DPass*)pPass, auiType, 0x12);
        pPass->GetStage(6)->SetTexture((NiTexture*)(pSource->GetGlowTexture(0)));
        break;
    case BSSM_3XLIGHTING_VcShp:
        pPass = Lighting30Shader::spPass[24];
        if (abFlag)
            SetPixelShader((NiD3DPass*)pPass, auiType, 0xB);
        else
            SetPixelShader((NiD3DPass*)pPass, auiType, 0xA);
        break;
    case BSSM_3XLIGHTING_VcSShp:
        pPass = Lighting30Shader::spPass[25];
        if (abFlag)
            SetPixelShader((NiD3DPass*)pPass, auiType, 0xB);
        else
            SetPixelShader((NiD3DPass*)pPass, auiType, 0xA);
        break;
    case BSSM_3XLIGHTING_VcPxShp:
        pPass = Lighting30Shader::spPass[26];
        if (abFlag)
            SetPixelShader((NiD3DPass*)pPass, auiType, 0xF);
        else
            SetPixelShader((NiD3DPass*)pPass, auiType, 0xE);
        break;
    case BSSM_3XLIGHTING_VcGShp:
        pPass = Lighting30Shader::spPass[27];
        if (abFlag)
            SetPixelShader((NiD3DPass*)pPass, auiType, 0x13);
        else
            SetPixelShader((NiD3DPass*)pPass, auiType, 0x12);
        pPass->GetStage(6)->SetTexture((NiTexture*)(pSource->GetGlowTexture(0)));
        break;
    case BSSM_3XLIGHTING_VcSGShp:
        pPass = Lighting30Shader::spPass[28];
        if (abFlag)
            SetPixelShader((NiD3DPass*)pPass, auiType, 0x13);
        else
            SetPixelShader((NiD3DPass*)pPass, auiType, 0x12);
        pPass->GetStage(6)->SetTexture((NiTexture*)(pSource->GetGlowTexture(0)));
        break;
    case BSSM_3XENVMAP:
        pPass = Lighting30Shader::spPass[29];
        SetEnvironmentMap(pPass, pSource, (SInt32)auiType);
        SetNormalMap(pPass, (BSShaderPPLightingProperty*)pSource, 0);
        break;
    case BSSM_3XENVMAP_W:
        pPass = Lighting30Shader::spPass[30];
        SetEnvironmentMap(pPass, pSource, (SInt32)auiType);
        SetNormalMap(pPass, (BSShaderPPLightingProperty*)pSource, 0);
        break;
    case BSSM_3XENVMAP_Vc:
        pPass = Lighting30Shader::spPass[31];
        SetEnvironmentMap(pPass, pSource, (SInt32)auiType);
        SetNormalMap(pPass, (BSShaderPPLightingProperty*)pSource, 0);
        break;
    case BSSM_3XENVMAP_WVc:
        pPass = Lighting30Shader::spPass[32];
        SetEnvironmentMap(pPass, pSource, (SInt32)auiType);
        SetNormalMap(pPass, (BSShaderPPLightingProperty*)pSource, 0);
        break;
    case BSSM_3XENVMAP_S:
        pPass = Lighting30Shader::spPass[33];
        SetEnvironmentMap(pPass, pSource, (SInt32)auiType);
        SetNormalMap(pPass, (BSShaderPPLightingProperty*)pSource, 0);
        break;
    case BSSM_3XENVMAP_SVc:
        pPass = Lighting30Shader::spPass[34];
        SetEnvironmentMap(pPass, pSource, (SInt32)auiType);
        SetNormalMap(pPass, (BSShaderPPLightingProperty*)pSource, 0);
        break;
    case BSSM_3XENVMAP_EYE:
        pPass = Lighting30Shader::spPass[35];
        SetEnvironmentMap(pPass, pSource, (SInt32)auiType);
        SetNormalMap(pPass, (BSShaderPPLightingProperty*)pSource, 0);
        break;
    case BSSM_3XLIGHTING_SIMPLESHADOW:
        pPass = Lighting30Shader::spPass[36];
        break;
    case BSSM_3XLIGHTING_SIMPLESHADOW_Vc:
        pPass = Lighting30Shader::spPass[37];
        break;
    case BSSM_3XLIGHTING_SIMPLESHADOW_S:
        pPass = Lighting30Shader::spPass[38];
        break;
    case BSSM_3XLIGHTING_SIMPLESHADOW_VcS:
        pPass = Lighting30Shader::spPass[39];
        break;
    case BSSM_3XDECAL:
        pPass = Lighting30Shader::spPass[40];
        pPass->GetStage(0)->SetTexture((NiTexture*)(pSource->GetDiffuseTexture(0)));
        pPass->GetStage(1)->SetTexture((NiTexture*)(g_spLighting30TargetE));
        ClearUnusedStages(pPass, 2);
        Lighting30Shader::pVSConstant[18].r = SetupDecalProjections((BSShaderLightingProperty*)pSource);
        Lighting30Shader::pPSConstant[6].r = Lighting30Shader::pVSConstant[18].r;
        break;
    case BSSM_3XDECAL_A:
        pPass = Lighting30Shader::spPass[41];
        pPass->GetStage(0)->SetTexture((NiTexture*)(pSource->GetDiffuseTexture(0)));
        pPass->GetStage(1)->SetTexture((NiTexture*)(g_spLighting30TargetE));
        ClearUnusedStages(pPass, 2);
        Lighting30Shader::pVSConstant[18].r = SetupDecalProjections((BSShaderLightingProperty*)pSource);
        Lighting30Shader::pPSConstant[6].r = Lighting30Shader::pVSConstant[18].r;
        break;
    case BSSM_3XTEXEFFECT:
        pPass = Lighting30Shader::spPass[52];
        pThis->UpdatePipelineTexEffect((BSShaderPPLightingProperty*)pSource, pPass);
        break;
    case BSSM_3XTEXEFFECT_S:
        pPass = Lighting30Shader::spPass[53];
        pThis->UpdatePipelineTexEffect((BSShaderPPLightingProperty*)pSource, pPass);
        break;
    case BSSM_3XDEPTHMAP:
        pPass = Lighting30Shader::spPass[42];
        pPass->GetStage(0)->SetTexture((NiTexture*)(pSource->GetDiffuseTexture(0)));
        ClearUnusedStages(pPass, 1);
        break;
    case BSSM_3XDEPTHMAP_S:
        pPass = Lighting30Shader::spPass[43];
        pPass->GetStage(0)->SetTexture((NiTexture*)(pSource->GetDiffuseTexture(0)));
        ClearUnusedStages(pPass, 1);
        break;
    case BSSM_3XRENDERNORMALS:
        pPass = Lighting30Shader::spPass[44];
        pPass->GetStage(0)->SetTexture(pSource->GetNormalTexture(0) ? (NiTexture*)(pSource->GetNormalTexture(0)) : (NiTexture*)(g_spShaderFlatNormalTexture));
        ClearUnusedStages(pPass, 1);
        break;
    case BSSM_3XRENDERNORMALS_S:
        pPass = Lighting30Shader::spPass[45];
        pPass->GetStage(0)->SetTexture(pSource->GetNormalTexture(0) ? (NiTexture*)(pSource->GetNormalTexture(0)) : (NiTexture*)(g_spShaderFlatNormalTexture));
        ClearUnusedStages(pPass, 1);
        break;
    case BSSM_3XRENDERNORMALS_FIRE:
        pPass = Lighting30Shader::spPass[46];
        pPass->GetStage(0)->SetTexture(pSource->GetNormalTexture(0) ? (NiTexture*)(pSource->GetNormalTexture(0)) : (NiTexture*)(g_spShaderFlatNormalTexture));
        ClearUnusedStages(pPass, 1);
        break;
    case BSSM_3XRENDERNORMALS_CLEAR:
        pPass = Lighting30Shader::spPass[47];
        ClearUnusedStages(pPass, 0);
        break;
    case BSSM_3XRENDERNORMALS_CLEAR_S:
        pPass = Lighting30Shader::spPass[48];
        ClearUnusedStages(pPass, 0);
        break;
    case BSSM_3XLOCALMAP:
        pPass = Lighting30Shader::spPass[49];
        ClearUnusedStages(pPass, 0);
        break;
    case BSSM_3XLOCALMAP_S:
        pPass = Lighting30Shader::spPass[50];
        ClearUnusedStages(pPass, 0);
        break;
    case BSSM_3XLOCALMAP_CLEAR:
        pPass = Lighting30Shader::spPass[51];
        ClearUnusedStages(pPass, 0);
        break;
    }
    return pPass;
}

// Name & args src: FNV PDB.
// FUNCTION PC1.2.1 0x00862660 XB1.2.1 0x8276B9C8 PC1.2 0x00871A90 PC1.1 0x00909DD0 PC1.0 0x009098B0 XB1.0 ?.
void Lighting30Shader::SetEnvironmentMap(NiD3DPass* apPass, void* apL30Prop, SInt32 auiPass)
{
    BSShaderProperty* pProp = (BSShaderProperty*)apL30Prop;
    UInt16 ucSceneIndex = pProp->ulFlags >> 28;
    ShadowSceneNode* pDefault = BSShaderManager::GetShadowSceneNode(ucSceneIndex);
    NiTexture* pTexture;
    if (auiPass != BSSM_3XENVMAP_W && auiPass != BSSM_3XENVMAP_WVc && pProp->GetFlag(0x20000))
        pTexture = g_spShaderEyeReflectionMap;
    else if (auiPass != BSSM_3XENVMAP_W && auiPass != BSSM_3XENVMAP_WVc && g_bHDRPassSelect && pProp->GetFlag(0x200000))
        pTexture = g_spShaderReflectionMap;
    else if (!pDefault)
        pTexture = 0;
    else if (BSShaderManager::bDynamicWindowReflections)
        pTexture = pDefault->pWindowReflectionEnvMap->GetTexture();
    else
        pTexture = g_spShaderReflectionMap;
    if (!pTexture)
        pTexture = g_spShaderReflectionMap;
    NiD3DTextureStage* pstage = apPass->GetStage(1);
    pstage->m_pkTexture = (NiTexture*)pTexture;
#if OBLIVION_VERSION >= OBLIVION_1_2_0214
    pstage->SetClampMode(NiTexturingProperty::CLAMP_S_CLAMP_T);  // 1.0/1.1 keep the stage's clamp mode
#endif
}
