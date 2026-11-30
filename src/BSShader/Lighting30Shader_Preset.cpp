// File src: FNV PDB (d:/_fallout3/platforms/common/code/bsshader/lighting30shader_preset.cpp).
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





























































extern NiPointer<NiD3DPixelShader> g_aspLighting30PixelShadersA[39];



// Adds the seven default texture stages to a lighting pass.
// Name & args src: FNV PDB.
// FUNCTION PC1.2.1 0x0085E570 XB1.2.1 0x82766E90 PC1.2 0x0086D9A0 PC1.1 0x00905C80 PC1.0 0x00905760 XB1.0 ?.
static void CreateDefaultStages(NiD3DPass* apPass)
{
    NiPointer<NiD3DTextureStage> spstage = 0;
    if (apPass->GetStageCount() < 7)
    {
        for (UInt32 i = 0; i < 7; ++i)
        {
            spstage = NiD3DTextureStage::CreateNewStage();
            BSShader::SetupDefaultStage(spstage, i, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
            apPass->AppendStage(spstage);
        }
    }
}

// Builds the lighting passes.
// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x0085E660 XB1.2.1 0x82766FD0 PC1.2 0x0086DA90 PC1.1 0x00905D60 PC1.0 0x00905840 XB1.0 ?.
void Lighting30Shader::PresetStages()
{
    NiPointer<NiD3DPass> sppass;
    NiPointer<NiD3DTextureStage> spstage = 0;
    sppass = Lighting30Shader::spPass[0];
    CreateDefaultStages(sppass);
    sppass->m_spVertexShader = Lighting30Shader::spVertexShader[30];
    sppass->m_spPixelShader = g_aspLighting30PixelShadersA[37];
    sppass->SetRenderState(D3DRS_ZENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZFUNC, BS_ZFUNC_LESSEQUAL, false);
    sppass->SetRenderState(D3DRS_ZWRITEENABLE, 0, false);
    sppass->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    sppass->SetRenderState(D3DRS_CULLMODE, D3DCULL_NONE, false);
    sppass->SetRenderState(D3DRS_COLORWRITEENABLE, 0, false);
    Lighting30Shader::ulVertexConstantFlags[0] = 0x812;
    Lighting30Shader::ulPixelConstantFlags[0] = 0x0;
    sppass = Lighting30Shader::spPass[1];
    CreateDefaultStages(sppass);
    sppass->m_spVertexShader = Lighting30Shader::spVertexShader[30];
    sppass->m_spPixelShader = g_aspLighting30PixelShadersA[37];
    sppass->SetRenderState(D3DRS_ZENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZFUNC, BS_ZFUNC_LESSEQUAL, false);
    sppass->SetRenderState(D3DRS_ZWRITEENABLE, 1, false);
    sppass->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    Lighting30Shader::ulVertexConstantFlags[1] = 0x2;
    Lighting30Shader::ulPixelConstantFlags[1] = 0x0;
    sppass = Lighting30Shader::spPass[2];
    CreateDefaultStages(sppass);
    sppass->m_spVertexShader = Lighting30Shader::spVertexShader[31];
    sppass->m_spPixelShader = g_aspLighting30PixelShadersA[38];
    sppass->SetRenderState(D3DRS_ZENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZFUNC, BS_ZFUNC_LESSEQUAL, false);
    sppass->SetRenderState(D3DRS_ZWRITEENABLE, 1, false);
    sppass->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    Lighting30Shader::ulVertexConstantFlags[2] = 0xc;
    Lighting30Shader::ulPixelConstantFlags[2] = 0x0;
    sppass = Lighting30Shader::spPass[3];
    CreateDefaultStages(sppass);
    sppass->SetVertexShader(Lighting30Shader::spVertexShader[0]);
    sppass->SetPixelShader(g_aspLighting30PixelShadersA[0]);
    sppass->SetRenderState(D3DRS_ZENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZFUNC, BS_ZFUNC_LESSEQUAL, false);
    sppass->SetRenderState(D3DRS_ZWRITEENABLE, 1, false);
    sppass->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    Lighting30Shader::ulVertexConstantFlags[3] = 0x30002;
    Lighting30Shader::ulPixelConstantFlags[3] = 0x16;
    sppass = Lighting30Shader::spPass[4];
    CreateDefaultStages(sppass);
    sppass->m_spVertexShader = Lighting30Shader::spVertexShader[1];
    sppass->SetPixelShader(g_aspLighting30PixelShadersA[0]);
    sppass->SetRenderState(D3DRS_ZENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZFUNC, BS_ZFUNC_LESSEQUAL, false);
    sppass->SetRenderState(D3DRS_ZWRITEENABLE, 1, false);
    sppass->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    Lighting30Shader::ulVertexConstantFlags[4] = 0x3000c;
    Lighting30Shader::ulPixelConstantFlags[4] = 0x16;
    sppass = Lighting30Shader::spPass[5];
    CreateDefaultStages(sppass);
    sppass->m_spVertexShader = Lighting30Shader::spVertexShader[2];
    sppass->m_spPixelShader = g_aspLighting30PixelShadersA[2];
    sppass->SetRenderState(D3DRS_ZENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZFUNC, BS_ZFUNC_LESSEQUAL, false);
    sppass->SetRenderState(D3DRS_ZWRITEENABLE, 1, false);
    sppass->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    Lighting30Shader::ulVertexConstantFlags[5] = 0x30002;
    Lighting30Shader::ulPixelConstantFlags[5] = 0x1e;
    sppass = Lighting30Shader::spPass[6];
    CreateDefaultStages(sppass);
    sppass->SetVertexShader(Lighting30Shader::spVertexShader[0]);
    sppass->m_spPixelShader = g_aspLighting30PixelShadersA[4];
    sppass->SetRenderState(D3DRS_ZENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZFUNC, BS_ZFUNC_LESSEQUAL, false);
    sppass->SetRenderState(D3DRS_ZWRITEENABLE, 1, false);
    sppass->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    Lighting30Shader::ulVertexConstantFlags[6] = 0x30002;
    Lighting30Shader::ulPixelConstantFlags[6] = 0x16;
    sppass = Lighting30Shader::spPass[7];
    CreateDefaultStages(sppass);
    sppass->SetVertexShader(Lighting30Shader::spVertexShader[0]);
    sppass->m_spPixelShader = g_aspLighting30PixelShadersA[6];
    sppass->SetRenderState(D3DRS_ZENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZFUNC, BS_ZFUNC_LESSEQUAL, false);
    sppass->SetRenderState(D3DRS_ZWRITEENABLE, 1, false);
    sppass->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    Lighting30Shader::ulVertexConstantFlags[7] = 0x30002;
    Lighting30Shader::ulPixelConstantFlags[7] = 0x16;
    sppass = Lighting30Shader::spPass[8];
    CreateDefaultStages(sppass);
    sppass->m_spVertexShader = Lighting30Shader::spVertexShader[1];
    sppass->m_spPixelShader = g_aspLighting30PixelShadersA[6];
    sppass->SetRenderState(D3DRS_ZENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZFUNC, BS_ZFUNC_LESSEQUAL, false);
    sppass->SetRenderState(D3DRS_ZWRITEENABLE, 1, false);
    sppass->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    Lighting30Shader::ulVertexConstantFlags[8] = 0x3000c;
    Lighting30Shader::ulPixelConstantFlags[8] = 0x16;
    sppass = Lighting30Shader::spPass[9];
    CreateDefaultStages(sppass);
    sppass->SetVertexShader(Lighting30Shader::spVertexShader[0]);
    sppass->m_spPixelShader = g_aspLighting30PixelShadersA[8];
    sppass->SetRenderState(D3DRS_ZENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZFUNC, BS_ZFUNC_LESSEQUAL, false);
    sppass->SetRenderState(D3DRS_ZWRITEENABLE, 1, false);
    sppass->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    Lighting30Shader::ulVertexConstantFlags[9] = 0x30002;
    Lighting30Shader::ulPixelConstantFlags[9] = 0x36;
    sppass = Lighting30Shader::spPass[10];
    CreateDefaultStages(sppass);
    sppass->m_spVertexShader = Lighting30Shader::spVertexShader[1];
    sppass->m_spPixelShader = g_aspLighting30PixelShadersA[8];
    sppass->SetRenderState(D3DRS_ZENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZFUNC, BS_ZFUNC_LESSEQUAL, false);
    sppass->SetRenderState(D3DRS_ZWRITEENABLE, 1, false);
    sppass->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    Lighting30Shader::ulVertexConstantFlags[10] = 0x3000c;
    Lighting30Shader::ulPixelConstantFlags[10] = 0x36;
    sppass = Lighting30Shader::spPass[11];
    CreateDefaultStages(sppass);
    sppass->m_spVertexShader = Lighting30Shader::spVertexShader[2];
    sppass->SetPixelShader(g_aspLighting30PixelShadersA[0]);
    sppass->SetRenderState(D3DRS_ZENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZFUNC, BS_ZFUNC_LESSEQUAL, false);
    sppass->SetRenderState(D3DRS_ZWRITEENABLE, 1, false);
    sppass->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    Lighting30Shader::ulVertexConstantFlags[11] = 0x30002;
    Lighting30Shader::ulPixelConstantFlags[11] = 0x16;
    sppass = Lighting30Shader::spPass[12];
    CreateDefaultStages(sppass);
    sppass->m_spVertexShader = Lighting30Shader::spVertexShader[3];
    sppass->SetPixelShader(g_aspLighting30PixelShadersA[0]);
    sppass->SetRenderState(D3DRS_ZENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZFUNC, BS_ZFUNC_LESSEQUAL, false);
    sppass->SetRenderState(D3DRS_ZWRITEENABLE, 1, false);
    sppass->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    Lighting30Shader::ulVertexConstantFlags[12] = 0x3000c;
    Lighting30Shader::ulPixelConstantFlags[12] = 0x16;
    sppass = Lighting30Shader::spPass[13];
    CreateDefaultStages(sppass);
    sppass->m_spVertexShader = Lighting30Shader::spVertexShader[2];
    sppass->m_spPixelShader = g_aspLighting30PixelShadersA[4];
    sppass->SetRenderState(D3DRS_ZENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZFUNC, BS_ZFUNC_LESSEQUAL, false);
    sppass->SetRenderState(D3DRS_ZWRITEENABLE, 1, false);
    sppass->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    Lighting30Shader::ulVertexConstantFlags[13] = 0x30012;
    Lighting30Shader::ulPixelConstantFlags[13] = 0x16;
    sppass = Lighting30Shader::spPass[14];
    CreateDefaultStages(sppass);
    sppass->m_spVertexShader = Lighting30Shader::spVertexShader[2];
    sppass->m_spPixelShader = g_aspLighting30PixelShadersA[8];
    sppass->SetRenderState(D3DRS_ZENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZFUNC, BS_ZFUNC_LESSEQUAL, false);
    sppass->SetRenderState(D3DRS_ZWRITEENABLE, 1, false);
    sppass->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    Lighting30Shader::ulVertexConstantFlags[14] = 0x30002;
    Lighting30Shader::ulPixelConstantFlags[14] = 0x36;
    sppass = Lighting30Shader::spPass[15];
    CreateDefaultStages(sppass);
    sppass->SetVertexShader(Lighting30Shader::spVertexShader[3]);
    sppass->SetPixelShader(g_aspLighting30PixelShadersA[8]);
    sppass->SetRenderState(D3DRS_ZENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZFUNC, BS_ZFUNC_LESSEQUAL, false);
    sppass->SetRenderState(D3DRS_ZWRITEENABLE, 1, false);
    sppass->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    Lighting30Shader::ulVertexConstantFlags[15] = 0x3000c;
    Lighting30Shader::ulPixelConstantFlags[15] = 0x36;
    sppass = Lighting30Shader::spPass[16];
    CreateDefaultStages(sppass);
    sppass->SetVertexShader(Lighting30Shader::spVertexShader[4]);
    sppass->SetPixelShader(g_aspLighting30PixelShadersA[10]);
    sppass->SetRenderState(D3DRS_ZENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZFUNC, BS_ZFUNC_LESSEQUAL, false);
    sppass->SetRenderState(D3DRS_ZWRITEENABLE, 1, false);
    sppass->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    Lighting30Shader::ulPixelConstantFlags[16] = 0x16;
    Lighting30Shader::ulVertexConstantFlags[16] = 0xc430002;
    sppass = Lighting30Shader::spPass[17];
    CreateDefaultStages(sppass);
    sppass->SetVertexShader(Lighting30Shader::spVertexShader[5]);
    sppass->SetPixelShader(g_aspLighting30PixelShadersA[10]);
    sppass->SetRenderState(D3DRS_ZENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZFUNC, BS_ZFUNC_LESSEQUAL, false);
    sppass->SetRenderState(D3DRS_ZWRITEENABLE, 1, false);
    sppass->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    Lighting30Shader::ulPixelConstantFlags[17] = 0x16;
    Lighting30Shader::ulVertexConstantFlags[17] = 0xc43000c;
    sppass = Lighting30Shader::spPass[18];
    CreateDefaultStages(sppass);
    sppass->SetVertexShader(Lighting30Shader::spVertexShader[6]);
    sppass->SetPixelShader(g_aspLighting30PixelShadersA[12]);
    sppass->SetRenderState(D3DRS_ZENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZFUNC, BS_ZFUNC_LESSEQUAL, false);
    sppass->SetRenderState(D3DRS_ZWRITEENABLE, 1, false);
    sppass->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    Lighting30Shader::ulPixelConstantFlags[18] = 0x1e;
    Lighting30Shader::ulVertexConstantFlags[18] = 0xc430002;
    sppass = Lighting30Shader::spPass[19];
    CreateDefaultStages(sppass);
    sppass->SetVertexShader(Lighting30Shader::spVertexShader[4]);
    sppass->SetPixelShader(g_aspLighting30PixelShadersA[14]);
    sppass->SetRenderState(D3DRS_ZENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZFUNC, BS_ZFUNC_LESSEQUAL, false);
    sppass->SetRenderState(D3DRS_ZWRITEENABLE, 1, false);
    sppass->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    Lighting30Shader::ulPixelConstantFlags[19] = 0x16;
    Lighting30Shader::ulVertexConstantFlags[19] = 0xc430002;
    sppass = Lighting30Shader::spPass[20];
    CreateDefaultStages(sppass);
    sppass->SetVertexShader(Lighting30Shader::spVertexShader[4]);
    sppass->SetPixelShader(g_aspLighting30PixelShadersA[16]);
    sppass->SetRenderState(D3DRS_ZENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZFUNC, BS_ZFUNC_LESSEQUAL, false);
    sppass->SetRenderState(D3DRS_ZWRITEENABLE, 1, false);
    sppass->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    Lighting30Shader::ulPixelConstantFlags[20] = 0x16;
    Lighting30Shader::ulVertexConstantFlags[20] = 0xc430002;
    sppass = Lighting30Shader::spPass[21];
    CreateDefaultStages(sppass);
    sppass->SetVertexShader(Lighting30Shader::spVertexShader[5]);
    sppass->SetPixelShader(g_aspLighting30PixelShadersA[16]);
    sppass->SetRenderState(D3DRS_ZENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZFUNC, BS_ZFUNC_LESSEQUAL, false);
    sppass->SetRenderState(D3DRS_ZWRITEENABLE, 1, false);
    sppass->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    Lighting30Shader::ulPixelConstantFlags[21] = 0x16;
    Lighting30Shader::ulVertexConstantFlags[21] = 0xc43000c;
    sppass = Lighting30Shader::spPass[22];
    CreateDefaultStages(sppass);
    sppass->SetVertexShader(Lighting30Shader::spVertexShader[4]);
    sppass->SetPixelShader(g_aspLighting30PixelShadersA[18]);
    sppass->SetRenderState(D3DRS_ZENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZFUNC, BS_ZFUNC_LESSEQUAL, false);
    sppass->SetRenderState(D3DRS_ZWRITEENABLE, 1, false);
    sppass->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    Lighting30Shader::ulPixelConstantFlags[22] = 0x36;
    Lighting30Shader::ulVertexConstantFlags[22] = 0xc430002;
    sppass = Lighting30Shader::spPass[23];
    CreateDefaultStages(sppass);
    sppass->SetVertexShader(Lighting30Shader::spVertexShader[5]);
    sppass->SetPixelShader(g_aspLighting30PixelShadersA[18]);
    sppass->SetRenderState(D3DRS_ZENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZFUNC, BS_ZFUNC_LESSEQUAL, false);
    sppass->SetRenderState(D3DRS_ZWRITEENABLE, 1, false);
    sppass->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    Lighting30Shader::ulPixelConstantFlags[23] = 0x36;
    Lighting30Shader::ulVertexConstantFlags[23] = 0xc43000c;
    sppass = Lighting30Shader::spPass[24];
    CreateDefaultStages(sppass);
    sppass->SetVertexShader(Lighting30Shader::spVertexShader[6]);
    sppass->SetPixelShader(g_aspLighting30PixelShadersA[10]);
    sppass->SetRenderState(D3DRS_ZENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZFUNC, BS_ZFUNC_LESSEQUAL, false);
    sppass->SetRenderState(D3DRS_ZWRITEENABLE, 1, false);
    sppass->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    Lighting30Shader::ulPixelConstantFlags[24] = 0x16;
    Lighting30Shader::ulVertexConstantFlags[24] = 0xc430002;
    sppass = Lighting30Shader::spPass[25];
    CreateDefaultStages(sppass);
    sppass->SetVertexShader(Lighting30Shader::spVertexShader[7]);
    sppass->SetPixelShader(g_aspLighting30PixelShadersA[10]);
    sppass->SetRenderState(D3DRS_ZENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZFUNC, BS_ZFUNC_LESSEQUAL, false);
    sppass->SetRenderState(D3DRS_ZWRITEENABLE, 1, false);
    sppass->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    Lighting30Shader::ulPixelConstantFlags[25] = 0x16;
    Lighting30Shader::ulVertexConstantFlags[25] = 0xc43000c;
    sppass = Lighting30Shader::spPass[26];
    CreateDefaultStages(sppass);
    sppass->SetVertexShader(Lighting30Shader::spVertexShader[6]);
    sppass->SetPixelShader(g_aspLighting30PixelShadersA[14]);
    sppass->SetRenderState(D3DRS_ZENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZFUNC, BS_ZFUNC_LESSEQUAL, false);
    sppass->SetRenderState(D3DRS_ZWRITEENABLE, 1, false);
    sppass->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    Lighting30Shader::ulPixelConstantFlags[26] = 0x16;
    Lighting30Shader::ulVertexConstantFlags[26] = 0xc430002;
    sppass = Lighting30Shader::spPass[27];
    CreateDefaultStages(sppass);
    sppass->SetVertexShader(Lighting30Shader::spVertexShader[6]);
    sppass->SetPixelShader(g_aspLighting30PixelShadersA[18]);
    sppass->SetRenderState(D3DRS_ZENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZFUNC, BS_ZFUNC_LESSEQUAL, false);
    sppass->SetRenderState(D3DRS_ZWRITEENABLE, 1, false);
    sppass->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    Lighting30Shader::ulPixelConstantFlags[27] = 0x36;
    Lighting30Shader::ulVertexConstantFlags[27] = 0xc430002;
    sppass = Lighting30Shader::spPass[28];
    CreateDefaultStages(sppass);
    sppass->SetVertexShader(Lighting30Shader::spVertexShader[7]);
    sppass->SetPixelShader(g_aspLighting30PixelShadersA[18]);
    sppass->SetRenderState(D3DRS_ZENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZFUNC, BS_ZFUNC_LESSEQUAL, false);
    sppass->SetRenderState(D3DRS_ZWRITEENABLE, 1, false);
    sppass->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    Lighting30Shader::ulPixelConstantFlags[28] = 0x36;
    Lighting30Shader::ulVertexConstantFlags[28] = 0xc43000c;
    sppass = Lighting30Shader::spPass[29];
    if (sppass->GetStageCount() < 2)
    {
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 0, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->AppendStage(spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 0, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->AppendStage(spstage);
    }
    sppass->SetVertexShader(Lighting30Shader::spVertexShader[8]);
    sppass->SetPixelShader(g_aspLighting30PixelShadersA[20]);
    sppass->SetRenderState(D3DRS_ZENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZFUNC, BS_ZFUNC_LESSEQUAL, false);
    sppass->SetRenderState(D3DRS_ZWRITEENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ALPHABLENDENABLE, 1, false);
    sppass->SetRenderState(D3DRS_SRCBLEND, D3DBLEND_ONE, false);
    sppass->SetRenderState(D3DRS_DESTBLEND, D3DBLEND_ONE, false);
    sppass->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    Lighting30Shader::ulPixelConstantFlags[29] = 0x10;
    Lighting30Shader::ulVertexConstantFlags[29] = 0x8802;
    sppass = Lighting30Shader::spPass[30];
    if (sppass->GetStageCount() < 2)
    {
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 0, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->AppendStage(spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 0, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->AppendStage(spstage);
    }
    sppass->SetVertexShader(Lighting30Shader::spVertexShader[8]);
    sppass->SetPixelShader(g_aspLighting30PixelShadersA[21]);
    sppass->SetRenderState(D3DRS_ZENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZFUNC, BS_ZFUNC_LESSEQUAL, false);
    sppass->SetRenderState(D3DRS_ZWRITEENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ALPHABLENDENABLE, 1, false);
    sppass->SetRenderState(D3DRS_SRCBLEND, D3DBLEND_ONE, false);
    sppass->SetRenderState(D3DRS_DESTBLEND, D3DBLEND_ONE, false);
    sppass->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    Lighting30Shader::ulPixelConstantFlags[30] = 0x10;
    Lighting30Shader::ulVertexConstantFlags[30] = 0x8802;
    sppass = Lighting30Shader::spPass[31];
    if (sppass->GetStageCount() < 2)
    {
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 0, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->AppendStage(spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 0, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->AppendStage(spstage);
    }
    sppass->SetVertexShader(Lighting30Shader::spVertexShader[9]);
    sppass->SetPixelShader(g_aspLighting30PixelShadersA[20]);
    sppass->SetRenderState(D3DRS_ZENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZFUNC, BS_ZFUNC_LESSEQUAL, false);
    sppass->SetRenderState(D3DRS_ZWRITEENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ALPHABLENDENABLE, 1, false);
    sppass->SetRenderState(D3DRS_SRCBLEND, D3DBLEND_ONE, false);
    sppass->SetRenderState(D3DRS_DESTBLEND, D3DBLEND_ONE, false);
    sppass->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    Lighting30Shader::ulPixelConstantFlags[31] = 0x10;
    Lighting30Shader::ulVertexConstantFlags[31] = 0x8802;
    sppass = Lighting30Shader::spPass[32];
    if (sppass->GetStageCount() < 2)
    {
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 0, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->AppendStage(spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 0, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->AppendStage(spstage);
    }
    sppass->SetVertexShader(Lighting30Shader::spVertexShader[9]);
    sppass->SetPixelShader(g_aspLighting30PixelShadersA[21]);
    sppass->SetRenderState(D3DRS_ZENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZFUNC, BS_ZFUNC_LESSEQUAL, false);
    sppass->SetRenderState(D3DRS_ZWRITEENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ALPHABLENDENABLE, 1, false);
    sppass->SetRenderState(D3DRS_SRCBLEND, D3DBLEND_ONE, false);
    sppass->SetRenderState(D3DRS_DESTBLEND, D3DBLEND_ONE, false);
    sppass->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    Lighting30Shader::ulPixelConstantFlags[32] = 0x10;
    Lighting30Shader::ulVertexConstantFlags[32] = 0x8802;
    sppass = Lighting30Shader::spPass[33];
    if (sppass->GetStageCount() < 2)
    {
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 0, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->AppendStage(spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 0, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->AppendStage(spstage);
    }
    sppass->SetVertexShader(Lighting30Shader::spVertexShader[10]);
    sppass->SetPixelShader(g_aspLighting30PixelShadersA[20]);
    sppass->SetRenderState(D3DRS_ZENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZFUNC, BS_ZFUNC_LESSEQUAL, false);
    sppass->SetRenderState(D3DRS_ZWRITEENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ALPHABLENDENABLE, 1, false);
    sppass->SetRenderState(D3DRS_SRCBLEND, D3DBLEND_ONE, false);
    sppass->SetRenderState(D3DRS_DESTBLEND, D3DBLEND_ONE, false);
    sppass->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    Lighting30Shader::ulPixelConstantFlags[33] = 0x10;
    Lighting30Shader::ulVertexConstantFlags[33] = 0x1000800c;
    sppass = Lighting30Shader::spPass[34];
    if (sppass->GetStageCount() < 2)
    {
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 0, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->AppendStage(spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 0, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->AppendStage(spstage);
    }
    sppass->SetVertexShader(Lighting30Shader::spVertexShader[11]);
    sppass->SetPixelShader(g_aspLighting30PixelShadersA[20]);
    sppass->SetRenderState(D3DRS_ZENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZFUNC, BS_ZFUNC_LESSEQUAL, false);
    sppass->SetRenderState(D3DRS_ZWRITEENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ALPHABLENDENABLE, 1, false);
    sppass->SetRenderState(D3DRS_SRCBLEND, D3DBLEND_ONE, false);
    sppass->SetRenderState(D3DRS_DESTBLEND, D3DBLEND_ONE, false);
    sppass->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    Lighting30Shader::ulPixelConstantFlags[34] = 0x10;
    Lighting30Shader::ulVertexConstantFlags[34] = 0x1000800c;
    sppass = Lighting30Shader::spPass[35];
    if (sppass->GetStageCount() < 2)
    {
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 0, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->AppendStage(spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 0, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->AppendStage(spstage);
    }
    sppass->SetVertexShader(Lighting30Shader::spVertexShader[12]);
    sppass->SetPixelShader(g_aspLighting30PixelShadersA[22]);
    sppass->SetRenderState(D3DRS_ZENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZFUNC, BS_ZFUNC_LESSEQUAL, false);
    sppass->SetRenderState(D3DRS_ZWRITEENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ALPHABLENDENABLE, 1, false);
    sppass->SetRenderState(D3DRS_SRCBLEND, D3DBLEND_ONE, false);
    sppass->SetRenderState(D3DRS_DESTBLEND, D3DBLEND_ONE, false);
    sppass->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    Lighting30Shader::ulVertexConstantFlags[35] = 0x208802;
    Lighting30Shader::ulPixelConstantFlags[35] = 0x10;
    sppass = Lighting30Shader::spPass[36];
    CreateDefaultStages(sppass);
    sppass->SetVertexShader(Lighting30Shader::spVertexShader[13]);
    sppass->SetPixelShader(g_aspLighting30PixelShadersA[23]);
    sppass->SetRenderState(D3DRS_ZENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZFUNC, BS_ZFUNC_LESSEQUAL, false);
    sppass->SetRenderState(D3DRS_ZWRITEENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ALPHABLENDENABLE, 1, false);
    sppass->SetRenderState(D3DRS_SRCBLEND, D3DBLEND_DESTCOLOR, false);
    sppass->SetRenderState(D3DRS_DESTBLEND, D3DBLEND_ZERO, false);
    sppass->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    sppass->SetRenderState(D3DRS_CLIPPLANEENABLE, 63, true);
    Lighting30Shader::ulVertexConstantFlags[36] = 0x30802;
    Lighting30Shader::ulPixelConstantFlags[36] = 0xc10;
    sppass = Lighting30Shader::spPass[37];
    CreateDefaultStages(sppass);
    sppass->SetVertexShader(Lighting30Shader::spVertexShader[14]);
    sppass->SetPixelShader(g_aspLighting30PixelShadersA[23]);
    sppass->SetRenderState(D3DRS_ZENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZFUNC, BS_ZFUNC_LESSEQUAL, false);
    sppass->SetRenderState(D3DRS_ZWRITEENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ALPHABLENDENABLE, 1, false);
    sppass->SetRenderState(D3DRS_SRCBLEND, D3DBLEND_DESTCOLOR, false);
    sppass->SetRenderState(D3DRS_DESTBLEND, D3DBLEND_ZERO, false);
    sppass->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    sppass->SetRenderState(D3DRS_CLIPPLANEENABLE, 63, true);
    Lighting30Shader::ulVertexConstantFlags[37] = 0x30802;
    Lighting30Shader::ulPixelConstantFlags[37] = 0xc10;
    sppass = Lighting30Shader::spPass[38];
    CreateDefaultStages(sppass);
    sppass->SetVertexShader(Lighting30Shader::spVertexShader[15]);
    sppass->SetPixelShader(g_aspLighting30PixelShadersA[23]);
    sppass->SetRenderState(D3DRS_ZENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZFUNC, BS_ZFUNC_LESSEQUAL, false);
    sppass->SetRenderState(D3DRS_ZWRITEENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ALPHABLENDENABLE, 1, false);
    sppass->SetRenderState(D3DRS_SRCBLEND, D3DBLEND_DESTCOLOR, false);
    sppass->SetRenderState(D3DRS_DESTBLEND, D3DBLEND_ZERO, false);
    sppass->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    sppass->SetRenderState(D3DRS_CLIPPLANEENABLE, 63, true);
    Lighting30Shader::ulVertexConstantFlags[38] = 0x3080c;
    Lighting30Shader::ulPixelConstantFlags[38] = 0xc10;
    sppass = Lighting30Shader::spPass[39];
    CreateDefaultStages(sppass);
    sppass->SetVertexShader(Lighting30Shader::spVertexShader[16]);
    sppass->SetPixelShader(g_aspLighting30PixelShadersA[23]);
    sppass->SetRenderState(D3DRS_ZENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZFUNC, BS_ZFUNC_LESSEQUAL, false);
    sppass->SetRenderState(D3DRS_ZWRITEENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ALPHABLENDENABLE, 1, false);
    sppass->SetRenderState(D3DRS_SRCBLEND, D3DBLEND_DESTCOLOR, false);
    sppass->SetRenderState(D3DRS_DESTBLEND, D3DBLEND_ZERO, false);
    sppass->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    sppass->SetRenderState(D3DRS_CLIPPLANEENABLE, 63, true);
    Lighting30Shader::ulVertexConstantFlags[39] = 0x3080c;
    Lighting30Shader::ulPixelConstantFlags[39] = 0xc10;
    sppass = Lighting30Shader::spPass[40];
    CreateDefaultStages(sppass);
    sppass->m_kStages.GetAt(1)->SetClampMode(NiTexturingProperty::CLAMP_S_CLAMP_T);
    sppass->SetVertexShader(Lighting30Shader::spVertexShader[17]);
    sppass->SetPixelShader(g_aspLighting30PixelShadersA[24]);
    sppass->SetRenderState(D3DRS_ZENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZFUNC, BS_ZFUNC_LESSEQUAL, false);
    sppass->SetRenderState(D3DRS_ZWRITEENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ALPHABLENDENABLE, 1, false);
    sppass->SetRenderState(D3DRS_SRCBLEND, D3DBLEND_DESTCOLOR, false);
    sppass->SetRenderState(D3DRS_DESTBLEND, D3DBLEND_INVSRCALPHA, false);
    sppass->SetRenderState(D3DRS_ALPHATESTENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ALPHAFUNC, D3DCMP_GREATER, false);
    sppass->SetRenderState(D3DRS_ALPHAREF, 0, false);
    sppass->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    Lighting30Shader::ulVertexConstantFlags[40] = 0x2;
    Lighting30Shader::ulPixelConstantFlags[40] = 0x0;
    sppass = Lighting30Shader::spPass[41];
    CreateDefaultStages(sppass);
    sppass->m_kStages.GetAt(1)->SetClampMode(NiTexturingProperty::CLAMP_S_CLAMP_T);
    sppass->SetVertexShader(Lighting30Shader::spVertexShader[17]);
    sppass->SetPixelShader(g_aspLighting30PixelShadersA[25]);
    sppass->SetRenderState(D3DRS_ZENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZFUNC, BS_ZFUNC_LESSEQUAL, false);
    sppass->SetRenderState(D3DRS_ZWRITEENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ALPHABLENDENABLE, 1, false);
    sppass->SetRenderState(D3DRS_SRCBLEND, D3DBLEND_DESTCOLOR, false);
    sppass->SetRenderState(D3DRS_DESTBLEND, D3DBLEND_INVSRCALPHA, false);
    sppass->SetRenderState(D3DRS_ALPHATESTENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ALPHAFUNC, D3DCMP_GREATER, false);
    sppass->SetRenderState(D3DRS_ALPHAREF, 0, false);
    sppass->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    Lighting30Shader::ulVertexConstantFlags[41] = 0x2;
    Lighting30Shader::ulPixelConstantFlags[41] = 0x0;
    sppass = Lighting30Shader::spPass[44];
    if (sppass->GetStageCount() < 1)
    {
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 0, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->AppendStage(spstage);
    }
    sppass->SetVertexShader(Lighting30Shader::spVertexShader[20]);
    sppass->SetPixelShader(g_aspLighting30PixelShadersA[28]);
    sppass->SetRenderState(D3DRS_ALPHABLENDENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ALPHATESTENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ZENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZFUNC, BS_ZFUNC_LESSEQUAL, false);
    sppass->SetRenderState(D3DRS_ZWRITEENABLE, 1, false);
    sppass->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    Lighting30Shader::ulVertexConstantFlags[44] = 0x12;
    Lighting30Shader::ulPixelConstantFlags[44] = 0x200;
    sppass = Lighting30Shader::spPass[45];
    if (sppass->GetStageCount() < 1)
    {
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 0, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->AppendStage(spstage);
    }
    sppass->SetVertexShader(Lighting30Shader::spVertexShader[21]);
    sppass->SetPixelShader(g_aspLighting30PixelShadersA[29]);
    sppass->SetRenderState(D3DRS_ALPHABLENDENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ALPHATESTENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ZENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZFUNC, BS_ZFUNC_LESSEQUAL, false);
    sppass->SetRenderState(D3DRS_ZWRITEENABLE, 1, false);
    sppass->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    Lighting30Shader::ulVertexConstantFlags[45] = 0x2c;
    Lighting30Shader::ulPixelConstantFlags[45] = 0x200;
    sppass = Lighting30Shader::spPass[46];
    if (sppass->GetStageCount() < 1)
    {
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 0, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->AppendStage(spstage);
    }
    sppass->SetVertexShader(Lighting30Shader::spVertexShader[22]);
    sppass->SetPixelShader(g_aspLighting30PixelShadersA[30]);
    sppass->SetRenderState(D3DRS_ALPHABLENDENABLE, 1, false);
    sppass->SetRenderState(D3DRS_SRCBLEND, D3DBLEND_SRCALPHA, false);
    sppass->SetRenderState(D3DRS_DESTBLEND, D3DBLEND_INVSRCALPHA, false);
    sppass->SetRenderState(D3DRS_ALPHATESTENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ZENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZFUNC, BS_ZFUNC_LESSEQUAL, false);
    sppass->SetRenderState(D3DRS_ZWRITEENABLE, 0, false);
    sppass->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    Lighting30Shader::ulVertexConstantFlags[46] = 0x108012;
    Lighting30Shader::ulPixelConstantFlags[46] = 0x200;
    sppass = Lighting30Shader::spPass[47];
    sppass->SetVertexShader(Lighting30Shader::spVertexShader[23]);
    sppass->SetPixelShader(g_aspLighting30PixelShadersA[31]);
    sppass->SetRenderState(D3DRS_ALPHABLENDENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ALPHATESTENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ZENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ZWRITEENABLE, 0, false);
    sppass->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    Lighting30Shader::ulVertexConstantFlags[47] = 0x2;
    Lighting30Shader::ulPixelConstantFlags[47] = 0x0;
    sppass = Lighting30Shader::spPass[48];
    sppass->SetVertexShader(Lighting30Shader::spVertexShader[24]);
    sppass->SetPixelShader(g_aspLighting30PixelShadersA[32]);
    sppass->SetRenderState(D3DRS_ALPHABLENDENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ALPHATESTENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ZENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ZWRITEENABLE, 0, false);
    sppass->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    Lighting30Shader::ulVertexConstantFlags[48] = 0xc;
    Lighting30Shader::ulPixelConstantFlags[48] = 0x0;
    sppass = Lighting30Shader::spPass[52];
    if (sppass->GetStageCount() < 2)
    {
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 0, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->AppendStage(spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 1, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->AppendStage(spstage);
    }
    sppass->SetVertexShader(Lighting30Shader::spVertexShader[28]);
    sppass->SetPixelShader(g_aspLighting30PixelShadersA[35]);
    sppass->SetRenderState(D3DRS_ALPHABLENDENABLE, 1, false);
    sppass->SetRenderState(D3DRS_SRCBLEND, D3DBLEND_SRCALPHA, false);
    sppass->SetRenderState(D3DRS_DESTBLEND, D3DBLEND_INVSRCALPHA, false);
    sppass->SetRenderState(D3DRS_ALPHATESTENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ZENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZFUNC, D3DCMP_EQUAL, false);
    sppass->SetRenderState(D3DRS_ZWRITEENABLE, 0, false);
    sppass->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    Lighting30Shader::ulVertexConstantFlags[52] = 0x0;
    Lighting30Shader::ulPixelConstantFlags[52] = 0x0;
    sppass = Lighting30Shader::spPass[53];
    if (sppass->GetStageCount() < 2)
    {
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 0, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->AppendStage(spstage);
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 1, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->AppendStage(spstage);
    }
    sppass->SetVertexShader(Lighting30Shader::spVertexShader[29]);
    sppass->SetPixelShader(g_aspLighting30PixelShadersA[36]);
    sppass->SetRenderState(D3DRS_ALPHABLENDENABLE, 1, false);
    sppass->SetRenderState(D3DRS_SRCBLEND, D3DBLEND_SRCALPHA, false);
    sppass->SetRenderState(D3DRS_DESTBLEND, D3DBLEND_INVSRCALPHA, false);
    sppass->SetRenderState(D3DRS_ALPHATESTENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ZENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZFUNC, D3DCMP_EQUAL, false);
    sppass->SetRenderState(D3DRS_ZWRITEENABLE, 0, false);
    sppass->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    Lighting30Shader::ulVertexConstantFlags[53] = 0x0;
    Lighting30Shader::ulPixelConstantFlags[53] = 0x0;
    sppass = Lighting30Shader::spPass[42];
    if (sppass->GetStageCount() < 1)
    {
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 0, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->AppendStage(spstage);
    }
    sppass->SetVertexShader(Lighting30Shader::spVertexShader[18]);
    sppass->SetPixelShader(g_aspLighting30PixelShadersA[26]);
    sppass->SetRenderState(D3DRS_ALPHABLENDENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ZENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZFUNC, BS_ZFUNC_LESSEQUAL, false);
    sppass->SetRenderState(D3DRS_ZWRITEENABLE, 1, false);
    sppass->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    Lighting30Shader::ulVertexConstantFlags[42] = 0x12;
    Lighting30Shader::ulPixelConstantFlags[42] = 0x400;
    sppass = Lighting30Shader::spPass[43];
    if (sppass->GetStageCount() < 1)
    {
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 0, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->AppendStage(spstage);
    }
    sppass->SetVertexShader(Lighting30Shader::spVertexShader[19]);
    sppass->SetPixelShader(g_aspLighting30PixelShadersA[26]);
    sppass->SetRenderState(D3DRS_ALPHABLENDENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ZENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZFUNC, BS_ZFUNC_LESSEQUAL, false);
    sppass->SetRenderState(D3DRS_ZWRITEENABLE, 1, false);
    sppass->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    Lighting30Shader::ulVertexConstantFlags[43] = 0x2c;
    Lighting30Shader::ulPixelConstantFlags[43] = 0x400;
    sppass = Lighting30Shader::spPass[49];
    sppass->SetVertexShader(Lighting30Shader::spVertexShader[25]);
    sppass->SetPixelShader(g_aspLighting30PixelShadersA[33]);
    sppass->SetRenderState(D3DRS_ALPHABLENDENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ALPHATESTENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ZENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZFUNC, BS_ZFUNC_LESSEQUAL, false);
    sppass->SetRenderState(D3DRS_ZWRITEENABLE, 1, false);
    sppass->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    Lighting30Shader::ulVertexConstantFlags[49] = 0x12;
    Lighting30Shader::ulPixelConstantFlags[49] = 0x0;
    sppass = Lighting30Shader::spPass[50];
    sppass->SetVertexShader(Lighting30Shader::spVertexShader[26]);
    sppass->SetPixelShader(g_aspLighting30PixelShadersA[33]);
    sppass->SetRenderState(D3DRS_ALPHABLENDENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ALPHATESTENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ZENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZFUNC, BS_ZFUNC_LESSEQUAL, false);
    sppass->SetRenderState(D3DRS_ZWRITEENABLE, 1, false);
    sppass->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    Lighting30Shader::ulVertexConstantFlags[50] = 0x2c;
    Lighting30Shader::ulPixelConstantFlags[50] = 0x0;
    sppass = Lighting30Shader::spPass[51];
    sppass->SetVertexShader(Lighting30Shader::spVertexShader[27]);
    sppass->SetPixelShader(g_aspLighting30PixelShadersA[34]);
    sppass->SetRenderState(D3DRS_ALPHABLENDENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ALPHATESTENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ZENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZFUNC, D3DCMP_ALWAYS, false);
    sppass->SetRenderState(D3DRS_ZWRITEENABLE, 1, false);
    sppass->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    Lighting30Shader::ulVertexConstantFlags[51] = 0x2;
    Lighting30Shader::ulPixelConstantFlags[51] = 0x0;
}
