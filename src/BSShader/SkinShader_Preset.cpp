// File src: FNV PDB (d:/_fallout3/platforms/common/code/bsshader/skinshader_preset.cpp).
#include "BSShader/BSShaderManager.h"
#include "BSShader/BSShaderProperty.h"
#include "BSShader/TallGrassGroup.h"
#include "BSShader/DistantLODGroup.h"
#include "BSShader/BSTextureManager.h"
#include "BSShader/BSBatchRenderer.h"
#include "BSShader/BSShaderManager.h"
#include "BSShader/ShaderBuffer.h"
#include "BSShader/ShadowLightShader.h"
#include "BSShader/SkinShader.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DPass.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DShader.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DShaderConstantMap.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DTextureStage.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiColor.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiGeometry.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMaterialProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPropertyState.h"
#include "Oblivion/BSFogProperty.h"
#include "BSShader/ParallaxShader.h"

// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x0087AC50 XB1.2.1 0x82783078 PC1.2 0x0088A0B0 PC1.1 0x00922420 PC1.0 0x00921F50 XB1.0 ?.
bool SkinShader::LoadStagesAndPasses()
{
    for (UInt32 i = 0; i < 20; ++i)
        g_aspSkinPasses[i] = NiD3DPass::CreateNewPass();
    PresetPasses();
    return true;
}

// Builds the skin passes.
// Name & locals src: FNV PDB.
// FUNCTION PC1.2.1 0x0087AD10 XB1.2.1 0x82783148 PC1.2 0x0088A170 PC1.1 0x009224D0 PC1.0 0x00922000 XB1.0 ?.
void SkinShader::PresetPasses()
{
    NiPointer<NiD3DPass> sppass;
    NiPointer<NiD3DTextureStage> spstage;
    sppass = g_aspSkinPasses[0];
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
    sppass->SetVertexShader(apkVertexShaders[8]);
    sppass->SetPixelShader(apkPixelShaders[4]);
    sppass->SetRenderState(D3DRS_COLORWRITEENABLE, 15, false);
    sppass->SetRenderState(D3DRS_ALPHABLENDENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ALPHATESTENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ZENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZFUNC, BS_ZFUNC_LESSEQUAL, false);
    sppass->SetRenderState(D3DRS_ZWRITEENABLE, 1, false);
    sppass->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    g_auiPassKey[BSSM_AD2_Fg] = 0x21082;
    g_auiPassValue[BSSM_AD2_Fg] = 0x1c;
    sppass = g_aspSkinPasses[1];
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
    sppass->SetVertexShader(apkVertexShaders[9]);
    sppass->SetPixelShader(apkPixelShaders[4]);
    sppass->SetRenderState(D3DRS_COLORWRITEENABLE, 15, false);
    sppass->SetRenderState(D3DRS_ALPHABLENDENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ALPHATESTENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ZENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZFUNC, BS_ZFUNC_LESSEQUAL, false);
    sppass->SetRenderState(D3DRS_ZWRITEENABLE, 1, false);
    sppass->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    g_auiPassKey[BSSM_AD2_SFg] = 0x61088;
    g_auiPassValue[BSSM_AD2_SFg] = 0x1c;
    sppass = g_aspSkinPasses[2];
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
    sppass->SetVertexShader(apkVertexShaders[10]);
    sppass->SetPixelShader(apkPixelShaders[5]);
    sppass->SetRenderState(D3DRS_COLORWRITEENABLE, 15, false);
    sppass->SetRenderState(D3DRS_ALPHABLENDENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ALPHATESTENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ZENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZFUNC, BS_ZFUNC_LESSEQUAL, false);
    sppass->SetRenderState(D3DRS_ZWRITEENABLE, 1, false);
    sppass->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    g_auiPassKey[BSSM_AD2_FgShp] = 0x210f2;
    g_auiPassValue[BSSM_AD2_FgShp] = 0x1c;
    sppass = g_aspSkinPasses[3];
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
    sppass->SetVertexShader(apkVertexShaders[11]);
    sppass->SetPixelShader(apkPixelShaders[5]);
    sppass->SetRenderState(D3DRS_COLORWRITEENABLE, 15, false);
    sppass->SetRenderState(D3DRS_ALPHABLENDENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ALPHATESTENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ZENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZFUNC, BS_ZFUNC_LESSEQUAL, false);
    sppass->SetRenderState(D3DRS_ZWRITEENABLE, 1, false);
    sppass->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    g_auiPassKey[BSSM_AD2_SFgShp] = 0x610f8;
    g_auiPassValue[BSSM_AD2_SFgShp] = 0x1c;
    sppass = g_aspSkinPasses[4];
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
    sppass->SetVertexShader(apkVertexShaders[12]);
    sppass->SetPixelShader(apkPixelShaders[6]);
    sppass->SetRenderState(D3DRS_COLORWRITEENABLE, 15, false);
    sppass->SetRenderState(D3DRS_ALPHABLENDENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ALPHATESTENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ZENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZFUNC, BS_ZFUNC_LESSEQUAL, false);
    sppass->SetRenderState(D3DRS_ZWRITEENABLE, 1, false);
    sppass->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    g_auiPassKey[BSSM_AD3_Fg] = 0x23082;
    g_auiPassValue[BSSM_AD3_Fg] = 0x3c;
    sppass = g_aspSkinPasses[5];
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
    sppass->SetVertexShader(apkVertexShaders[13]);
    sppass->SetPixelShader(apkPixelShaders[6]);
    sppass->SetRenderState(D3DRS_COLORWRITEENABLE, 15, false);
    sppass->SetRenderState(D3DRS_ALPHABLENDENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ALPHATESTENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ZENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZFUNC, BS_ZFUNC_LESSEQUAL, false);
    sppass->SetRenderState(D3DRS_ZWRITEENABLE, 1, false);
    sppass->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    g_auiPassKey[BSSM_AD3_SFg] = 0x63088;
    g_auiPassValue[BSSM_AD3_SFg] = 0x3c;
    sppass = g_aspSkinPasses[6];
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
    sppass->SetVertexShader(apkVertexShaders[14]);
    sppass->SetPixelShader(apkPixelShaders[7]);
    sppass->SetRenderState(D3DRS_COLORWRITEENABLE, 15, false);
    sppass->SetRenderState(D3DRS_ALPHABLENDENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ALPHATESTENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ZENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZFUNC, BS_ZFUNC_LESSEQUAL, false);
    sppass->SetRenderState(D3DRS_ZWRITEENABLE, 1, false);
    sppass->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    g_auiPassKey[BSSM_AD3_FgShp] = 0x230f2;
    g_auiPassValue[BSSM_AD3_FgShp] = 0x3c;
    sppass = g_aspSkinPasses[7];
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
    sppass->SetVertexShader(apkVertexShaders[15]);
    sppass->SetPixelShader(apkPixelShaders[7]);
    sppass->SetRenderState(D3DRS_COLORWRITEENABLE, 15, false);
    sppass->SetRenderState(D3DRS_ALPHABLENDENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ALPHATESTENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ZENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZFUNC, BS_ZFUNC_LESSEQUAL, false);
    sppass->SetRenderState(D3DRS_ZWRITEENABLE, 1, false);
    sppass->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    g_auiPassKey[BSSM_AD3_SFgShp] = 0x630f8;
    g_auiPassValue[BSSM_AD3_SFgShp] = 0x3c;
    sppass = g_aspSkinPasses[8];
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
    sppass->SetRenderState(D3DRS_COLORWRITEENABLE, 15, false);
    sppass->SetRenderState(D3DRS_ALPHABLENDENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ALPHATESTENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ZENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZFUNC, BS_ZFUNC_LESSEQUAL, false);
    sppass->SetRenderState(D3DRS_ZWRITEENABLE, 1, false);
    sppass->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    g_auiPassKey[BSSM_ADT_Fg] = 0x38082;
    g_auiPassValue[BSSM_ADT_Fg] = 0x10c;
    sppass = g_aspSkinPasses[9];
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
    sppass->SetRenderState(D3DRS_COLORWRITEENABLE, 15, false);
    sppass->SetRenderState(D3DRS_ALPHABLENDENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ALPHATESTENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ZENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZFUNC, BS_ZFUNC_LESSEQUAL, false);
    sppass->SetRenderState(D3DRS_ZWRITEENABLE, 1, false);
    sppass->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    g_auiPassKey[BSSM_ADT_SFg] = 0x78088;
    g_auiPassValue[BSSM_ADT_SFg] = 0x10c;
    sppass = g_aspSkinPasses[10];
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
    sppass->SetPixelShader(apkPixelShaders[1]);
    sppass->SetRenderState(D3DRS_COLORWRITEENABLE, 15, false);
    sppass->SetRenderState(D3DRS_ALPHABLENDENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ALPHATESTENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ZENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZFUNC, BS_ZFUNC_LESSEQUAL, false);
    sppass->SetRenderState(D3DRS_ZWRITEENABLE, 1, false);
    sppass->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    g_auiPassKey[BSSM_ADT_FgShp] = 0x380f2;
    g_auiPassValue[BSSM_ADT_FgShp] = 0x10c;
    sppass = g_aspSkinPasses[11];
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
    sppass->SetPixelShader(apkPixelShaders[1]);
    sppass->SetRenderState(D3DRS_COLORWRITEENABLE, 15, false);
    sppass->SetRenderState(D3DRS_ALPHABLENDENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ALPHATESTENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ZENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZFUNC, BS_ZFUNC_LESSEQUAL, false);
    sppass->SetRenderState(D3DRS_ZWRITEENABLE, 1, false);
    sppass->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    g_auiPassKey[BSSM_ADT_SFgShp] = 0x780f8;
    g_auiPassValue[BSSM_ADT_SFgShp] = 0x10c;
    sppass = g_aspSkinPasses[12];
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
    sppass->SetPixelShader(apkPixelShaders[2]);
    sppass->SetRenderState(D3DRS_COLORWRITEENABLE, 15, false);
    sppass->SetRenderState(D3DRS_ALPHABLENDENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ALPHATESTENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ZENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZFUNC, BS_ZFUNC_LESSEQUAL, false);
    sppass->SetRenderState(D3DRS_ZWRITEENABLE, 1, false);
    sppass->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    g_auiPassKey[BSSM_ADT2_Fg] = 0x39082;
    g_auiPassValue[BSSM_ADT2_Fg] = 0x11c;
    sppass = g_aspSkinPasses[13];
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
    sppass->SetPixelShader(apkPixelShaders[2]);
    sppass->SetRenderState(D3DRS_COLORWRITEENABLE, 15, false);
    sppass->SetRenderState(D3DRS_ALPHABLENDENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ALPHATESTENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ZENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZFUNC, BS_ZFUNC_LESSEQUAL, false);
    sppass->SetRenderState(D3DRS_ZWRITEENABLE, 1, false);
    sppass->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    g_auiPassKey[BSSM_ADT2_SFg] = 0x79088;
    g_auiPassValue[BSSM_ADT2_SFg] = 0x11c;
    sppass = g_aspSkinPasses[14];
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
    sppass->SetPixelShader(apkPixelShaders[3]);
    sppass->SetRenderState(D3DRS_COLORWRITEENABLE, 15, false);
    sppass->SetRenderState(D3DRS_ALPHABLENDENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ALPHATESTENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ZENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZFUNC, BS_ZFUNC_LESSEQUAL, false);
    sppass->SetRenderState(D3DRS_ZWRITEENABLE, 1, false);
    sppass->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    g_auiPassKey[BSSM_ADT2_FgShp] = 0x390f2;
    g_auiPassValue[BSSM_ADT2_FgShp] = 0x11c;
    sppass = g_aspSkinPasses[15];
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
    sppass->SetPixelShader(apkPixelShaders[3]);
    sppass->SetRenderState(D3DRS_COLORWRITEENABLE, 15, false);
    sppass->SetRenderState(D3DRS_ALPHABLENDENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ALPHATESTENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ZENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZFUNC, BS_ZFUNC_LESSEQUAL, false);
    sppass->SetRenderState(D3DRS_ZWRITEENABLE, 1, false);
    sppass->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    g_auiPassKey[BSSM_ADT2_SFgShp] = 0x790f8;
    g_auiPassValue[BSSM_ADT2_SFgShp] = 0x11c;
    sppass = g_aspSkinPasses[16];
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
    sppass->SetVertexShader(apkVertexShaders[16]);
    sppass->SetPixelShader(apkPixelShaders[8]);
    sppass->SetRenderState(D3DRS_COLORWRITEENABLE, 15, false);
    sppass->SetRenderState(D3DRS_ALPHABLENDENABLE, 1, false);
    sppass->SetRenderState(D3DRS_SRCBLEND, D3DBLEND_ONE, false);
    sppass->SetRenderState(D3DRS_DESTBLEND, D3DBLEND_ONE, false);
    sppass->SetRenderState(D3DRS_ALPHATESTENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ZENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZFUNC, D3DCMP_EQUAL, false);
    sppass->SetRenderState(D3DRS_ZWRITEENABLE, 0, false);
    sppass->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    g_auiPassKey[BSSM_DIFFUSEPT2_Fg] = 0x39802;
    g_auiPassValue[BSSM_DIFFUSEPT2_Fg] = 0x1c;
    sppass = g_aspSkinPasses[17];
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
    sppass->SetVertexShader(apkVertexShaders[17]);
    sppass->SetPixelShader(apkPixelShaders[8]);
    sppass->SetRenderState(D3DRS_COLORWRITEENABLE, 15, false);
    sppass->SetRenderState(D3DRS_ALPHABLENDENABLE, 1, false);
    sppass->SetRenderState(D3DRS_SRCBLEND, D3DBLEND_ONE, false);
    sppass->SetRenderState(D3DRS_DESTBLEND, D3DBLEND_ONE, false);
    sppass->SetRenderState(D3DRS_ALPHATESTENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ZENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZFUNC, D3DCMP_EQUAL, false);
    sppass->SetRenderState(D3DRS_ZWRITEENABLE, 0, false);
    sppass->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    g_auiPassKey[BSSM_DIFFUSEPT2_SFg] = 0x79808;
    g_auiPassValue[BSSM_DIFFUSEPT2_SFg] = 0x1c;
    sppass = g_aspSkinPasses[18];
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
    sppass->SetVertexShader(apkVertexShaders[18]);
    sppass->SetPixelShader(apkPixelShaders[9]);
    sppass->SetRenderState(D3DRS_COLORWRITEENABLE, 15, false);
    sppass->SetRenderState(D3DRS_ALPHABLENDENABLE, 1, false);
    sppass->SetRenderState(D3DRS_SRCBLEND, D3DBLEND_ONE, false);
    sppass->SetRenderState(D3DRS_DESTBLEND, D3DBLEND_ONE, false);
    sppass->SetRenderState(D3DRS_ALPHATESTENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ZENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZFUNC, D3DCMP_EQUAL, false);
    sppass->SetRenderState(D3DRS_ZWRITEENABLE, 0, false);
    sppass->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    g_auiPassKey[BSSM_DIFFUSEPT3_Fg] = 0x3b802;
    g_auiPassValue[BSSM_DIFFUSEPT3_Fg] = 0x3c;
    sppass = g_aspSkinPasses[19];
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
    sppass->SetVertexShader(apkVertexShaders[19]);
    sppass->SetPixelShader(apkPixelShaders[9]);
    sppass->SetRenderState(D3DRS_COLORWRITEENABLE, 15, false);
    sppass->SetRenderState(D3DRS_ALPHABLENDENABLE, 1, false);
    sppass->SetRenderState(D3DRS_SRCBLEND, D3DBLEND_ONE, false);
    sppass->SetRenderState(D3DRS_DESTBLEND, D3DBLEND_ONE, false);
    sppass->SetRenderState(D3DRS_ALPHATESTENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ZENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZFUNC, D3DCMP_EQUAL, false);
    sppass->SetRenderState(D3DRS_ZWRITEENABLE, 0, false);
    sppass->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    g_auiPassKey[BSSM_DIFFUSEPT3_SFg] = 0x7b808;
    g_auiPassValue[BSSM_DIFFUSEPT3_SFg] = 0x3c;
}
