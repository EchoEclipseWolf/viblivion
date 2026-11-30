// File src: FNV PDB (d:/_fallout3/platforms/common/code/bsshader/speedtreebranchshader_update.cpp).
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
#include "BSShader/GethitShader.h"

extern float g_fShaderSlotDefaultScale;

// Name & args src: FNV PDB.
// FUNCTION PC1.2.1 0x0085BF20 XB1.2.1 0x82765770 PC1.2 0x0086B350 PC1.1 0x00931110 PC1.0 0x00930C10 XB1.0 ?.
void SpeedTreeBranchShader::EnableConstantsForPass(UInt32 usPassEnum)
{
    ShadowLightShader::EnableConstantsForPass(usPassEnum, 0);
}

// Name & args & locals src: FNV PDB.
// FUNCTION PC1.2.1 0x0085BEA0 XB1.2.1 0x82765780 PC1.2 0x0086B2D0 PC1.1 0x00931080 PC1.0 0x00930B80 XB1.0 ?.
void SpeedTreeBranchShader::UpdateTogglesConstant(NiGeometry* apGeometry, BSFogProperty* apFog, NiMaterialProperty* apMat)
{
    NiColorA ptoggle = NiColorA::BLACK;
    ptoggle.r = 1.0f;
    if (apFog)
        ptoggle.g = 1.0f;
    if (apMat)
        ptoggle.b = apMat->GetShineness();
    else
#if OBLIVION_VERSION >= OBLIVION_1_2_0214
        ptoggle.b = g_fShaderSlotDefaultScale;
#else
        ptoggle.b = 30.0f; // 1.0/1.1 store the literal, no global read
#endif
    SetLightColorSlot(0x1F, ptoggle);
}

// Binds the textures of one pass and adds it to the render list.
// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x0085BF40 XB1.2.1 ? PC1.2 0x0086B370 PC1.1 0x00931130 PC1.0 0x00930C30 XB1.0 ?.
void SpeedTreeBranchShader::UpdatePipeline1x_AMBIENT(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apProperty, bool abSkipAdd)
{
    NiD3DPass* ppass = g_aspSpeedTreeBranchPasses[0];
    if (!abSkipAdd)
    {
        m_kPasses.SetAt(m_uiPassCount, ppass);
        ++m_uiPassCount;
    }
}

// Binds the textures of one pass and adds it to the render list.
// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x0085BFD0 XB1.2.1 ? PC1.2 0x0086B400 PC1.1 0x009311B0 PC1.0 0x00930CB0 XB1.0 ?.
void SpeedTreeBranchShader::UpdatePipeline1x_AMBDIFFTEX(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apProperty, bool abSkipAdd)
{
    NiD3DPass* ppass = g_aspSpeedTreeBranchPasses[1];
    NiD3DTextureStage* pstage = ppass->m_kStages.GetAt(0);
    pstage->m_pkTexture = (NiTexture*)((BSShaderPPLightingProperty*)apProperty)->GetDiffuseTexture(0);
    pstage = ppass->m_kStages.GetAt(1);
    pstage->m_pkTexture = (NiTexture*)ShadowLightShader::GetNormalMap(apProperty, 0);
    if (!abSkipAdd)
    {
        m_kPasses.SetAt(m_uiPassCount, ppass);
        ++m_uiPassCount;
    }
}

// Binds the textures of one pass and adds it to the render list.
// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x0085C110 XB1.2.1 ? PC1.2 0x0086B540 PC1.1 0x009312E0 PC1.0 0x00930DE0 XB1.0 ?.
void SpeedTreeBranchShader::UpdatePipeline1x_AMBDIFFTEX_F(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apProperty, bool abSkipAdd)
{
    NiFogProperty* pFog = apState->GetFog();
    NiD3DPass* ppass = g_aspSpeedTreeBranchPasses[2];
    SetFogParameters((BSFogProperty*)pFog);
    NiD3DTextureStage* pstage = ppass->m_kStages.GetAt(0);
    pstage->m_pkTexture = (NiTexture*)((BSShaderPPLightingProperty*)apProperty)->GetDiffuseTexture(0);
    pstage = ppass->m_kStages.GetAt(1);
    pstage->m_pkTexture = (NiTexture*)ShadowLightShader::GetNormalMap(apProperty, 0);
    if (!abSkipAdd)
    {
        m_kPasses.SetAt(m_uiPassCount, ppass);
        ++m_uiPassCount;
    }
}

// Binds the textures of one pass and adds it to the render list.
// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x0085C250 XB1.2.1 ? PC1.2 0x0086B680 PC1.1 0x00931420 PC1.0 0x00930F20 XB1.0 ?.
void SpeedTreeBranchShader::UpdatePipeline1x_AMBDIFFDIRANDPT(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apProperty, bool abSkipAdd)
{
    BSShaderLightingProperty::pShaderLightConstants[9] = BSShaderLightingProperty::pShaderLightConstants[10];
    NiFogProperty* pFog = apState->GetFog();
    NiD3DPass* ppass = g_aspSpeedTreeBranchPasses[3];
    SetFogParameters((BSFogProperty*)pFog);
    NiD3DTextureStage* pstage = ppass->m_kStages.GetAt(0);
    pstage->m_pkTexture = (NiTexture*)ShadowLightShader::GetNormalMap(apProperty, 0);
    if (!abSkipAdd)
    {
        m_kPasses.SetAt(m_uiPassCount, ppass);
        ++m_uiPassCount;
    }
}

// Binds the textures of one pass and adds it to the render list.
// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x0085D380 XB1.2.1 0x82766180 PC1.2 0x0086C7B0 PC1.1 0x009324C0 PC1.0 0x00931FC0 XB1.0 ?.
void SpeedTreeBranchShader::UpdatePipeline2x_AD2(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apProperty, bool abSkipAdd)
{
    NiFogProperty* pFog = apState->GetFog();
    NiD3DPass* ppass = g_aspSpeedTreeBranchPasses[10];
    SetFogParameters((BSFogProperty*)pFog);
    UpdateTogglesConstant(apGeometry, (BSFogProperty*)pFog, 0);
    NiD3DTextureStage* pstage = ppass->m_kStages.GetAt(0);
    pstage->m_pkTexture = (NiTexture*)((BSShaderPPLightingProperty*)apProperty)->GetDiffuseTexture(0);
    ShadowLightShader::SetTextureMode(pstage, apProperty);
    pstage = ppass->m_kStages.GetAt(1);
    pstage->m_pkTexture = (NiTexture*)ShadowLightShader::GetNormalMap(apProperty, 0);
    ShadowLightShader::SetTextureMode(pstage, apProperty);
    if (!abSkipAdd)
    {
        m_kPasses.SetAt(m_uiPassCount, ppass);
        ++m_uiPassCount;
    }
}

// Binds the textures of one pass and adds it to the render list.
// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x0085D500 XB1.2.1 0x827662A0 PC1.2 0x0086C930 PC1.1 0x00932630 PC1.0 0x00932130 XB1.0 ?.
void SpeedTreeBranchShader::UpdatePipeline2x_AD2_Shp(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apProperty, bool abSkipAdd)
{
    NiFogProperty* pFog = apState->GetFog();
    NiD3DPass* ppass = g_aspSpeedTreeBranchPasses[11];
    SetFogParameters((BSFogProperty*)pFog);
    UpdateTogglesConstant(apGeometry, (BSFogProperty*)pFog, 0);
    NiD3DTextureStage* pstage = ppass->m_kStages.GetAt(0);
    pstage->m_pkTexture = (NiTexture*)((BSShaderPPLightingProperty*)apProperty)->GetDiffuseTexture(0);
    ShadowLightShader::SetTextureMode(pstage, apProperty);
    pstage = ppass->m_kStages.GetAt(1);
    pstage->m_pkTexture = (NiTexture*)ShadowLightShader::GetNormalMap(apProperty, 0);
    ShadowLightShader::SetTextureMode(pstage, apProperty);
    pstage = ppass->m_kStages.GetAt(5);
    pstage->m_pkTexture = (NiTexture*)g_spCanopyShadowTexture;
    pstage = ppass->m_kStages.GetAt(6);
    pstage->m_pkTexture = (NiTexture*)g_spCanopyShadowMaskTexture;
    if (!abSkipAdd)
    {
        m_kPasses.SetAt(m_uiPassCount, ppass);
        ++m_uiPassCount;
    }
}

// Binds the textures of one pass and adds it to the render list.
// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x0085D720 XB1.2.1 0x827663F0 PC1.2 0x0086CB50 PC1.1 0x00932830 PC1.0 0x00932330 XB1.0 ?.
void SpeedTreeBranchShader::UpdatePipeline2x_AD3(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apProperty, bool abSkipAdd)
{
    NiFogProperty* pFog = apState->GetFog();
    NiD3DPass* ppass = g_aspSpeedTreeBranchPasses[12];
    SetFogParameters((BSFogProperty*)pFog);
    UpdateTogglesConstant(apGeometry, (BSFogProperty*)pFog, 0);
    NiD3DTextureStage* pstage = ppass->m_kStages.GetAt(0);
    pstage->m_pkTexture = (NiTexture*)((BSShaderPPLightingProperty*)apProperty)->GetDiffuseTexture(0);
    ShadowLightShader::SetTextureMode(pstage, apProperty);
    pstage = ppass->m_kStages.GetAt(1);
    pstage->m_pkTexture = (NiTexture*)ShadowLightShader::GetNormalMap(apProperty, 0);
    ShadowLightShader::SetTextureMode(pstage, apProperty);
    if (!abSkipAdd)
    {
        m_kPasses.SetAt(m_uiPassCount, ppass);
        ++m_uiPassCount;
    }
}

// Binds the textures of one pass and adds it to the render list.
// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x0085D8A0 XB1.2.1 0x82766510 PC1.2 0x0086CCD0 PC1.1 0x009329A0 PC1.0 0x009324A0 XB1.0 ?.
void SpeedTreeBranchShader::UpdatePipeline2x_AD3_Shp(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apProperty, bool abSkipAdd)
{
    NiFogProperty* pFog = apState->GetFog();
    NiD3DPass* ppass = g_aspSpeedTreeBranchPasses[13];
    SetFogParameters((BSFogProperty*)pFog);
    UpdateTogglesConstant(apGeometry, (BSFogProperty*)pFog, 0);
    NiD3DTextureStage* pstage = ppass->m_kStages.GetAt(0);
    pstage->m_pkTexture = (NiTexture*)((BSShaderPPLightingProperty*)apProperty)->GetDiffuseTexture(0);
    ShadowLightShader::SetTextureMode(pstage, apProperty);
    pstage = ppass->m_kStages.GetAt(1);
    pstage->m_pkTexture = (NiTexture*)ShadowLightShader::GetNormalMap(apProperty, 0);
    ShadowLightShader::SetTextureMode(pstage, apProperty);
    pstage = ppass->m_kStages.GetAt(5);
    pstage->m_pkTexture = (NiTexture*)g_spCanopyShadowTexture;
    pstage = ppass->m_kStages.GetAt(6);
    pstage->m_pkTexture = (NiTexture*)g_spCanopyShadowMaskTexture;
    if (!abSkipAdd)
    {
        m_kPasses.SetAt(m_uiPassCount, ppass);
        ++m_uiPassCount;
    }
}

// Binds the textures of one pass and adds it to the render list.
// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x0085C870 XB1.2.1 0x82765948 PC1.2 0x0086BCA0 PC1.1 0x00931A10 PC1.0 0x00931510 XB1.0 ?.
void SpeedTreeBranchShader::UpdatePipeline2x_ADT(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apProperty, bool abSkipAdd)
{
    NiMaterialProperty* pColor = apState->GetMaterial();
    NiD3DPass* ppass = g_aspSpeedTreeBranchPasses[14];
    ShadowLightShader::AddEmitToAmbient((NiMaterialProperty*)pColor);
    NiFogProperty* pFog = apState->GetFog();
    SetFogParameters((BSFogProperty*)pFog);
    UpdateTogglesConstant(apGeometry, (BSFogProperty*)pFog, 0);
    NiD3DTextureStage* pstage = ppass->m_kStages.GetAt(0);
    pstage->m_pkTexture = (NiTexture*)((BSShaderPPLightingProperty*)apProperty)->GetDiffuseTexture(0);
    ShadowLightShader::SetTextureMode(pstage, apProperty);
    pstage = ppass->m_kStages.GetAt(1);
    pstage->m_pkTexture = (NiTexture*)ShadowLightShader::GetNormalMap(apProperty, 0);
    ShadowLightShader::SetTextureMode(pstage, apProperty);
    if (!abSkipAdd)
    {
        m_kPasses.SetAt(m_uiPassCount, ppass);
        ++m_uiPassCount;
    }
}

// Binds the textures of one pass and adds it to the render list.
// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x0085CA00 XB1.2.1 0x82765A78 PC1.2 0x0086BE30 PC1.1 0x00931B90 PC1.0 0x00931690 XB1.0 ?.
void SpeedTreeBranchShader::UpdatePipeline2x_ADT_Shp(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apProperty, bool abSkipAdd)
{
    NiMaterialProperty* pColor = apState->GetMaterial();
    NiD3DPass* ppass = g_aspSpeedTreeBranchPasses[15];
    ShadowLightShader::AddEmitToAmbient((NiMaterialProperty*)pColor);
    NiFogProperty* pFog = apState->GetFog();
    SetFogParameters((BSFogProperty*)pFog);
    UpdateTogglesConstant(apGeometry, (BSFogProperty*)pFog, 0);
    NiD3DTextureStage* pstage = ppass->m_kStages.GetAt(0);
    pstage->m_pkTexture = (NiTexture*)((BSShaderPPLightingProperty*)apProperty)->GetDiffuseTexture(0);
    ShadowLightShader::SetTextureMode(pstage, apProperty);
    pstage = ppass->m_kStages.GetAt(1);
    pstage->m_pkTexture = (NiTexture*)ShadowLightShader::GetNormalMap(apProperty, 0);
    ShadowLightShader::SetTextureMode(pstage, apProperty);
    pstage = ppass->m_kStages.GetAt(6);
    pstage->m_pkTexture = (NiTexture*)g_spCanopyShadowTexture;
    pstage = ppass->m_kStages.GetAt(7);
    pstage->m_pkTexture = (NiTexture*)g_spCanopyShadowMaskTexture;
    if (!abSkipAdd)
    {
        m_kPasses.SetAt(m_uiPassCount, ppass);
        ++m_uiPassCount;
    }
}

// Binds the textures of one pass and adds it to the render list.
// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x0085CC20 XB1.2.1 0x82765BD8 PC1.2 0x0086C050 PC1.1 F0x00931A10 PC1.0 F0x00931510 XB1.0 ?.
void SpeedTreeBranchShader::UpdatePipeline2x_ADT2(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apProperty, bool abSkipAdd)
{
    NiMaterialProperty* pColor = apState->GetMaterial();
    NiD3DPass* ppass = g_aspSpeedTreeBranchPasses[16];
    ShadowLightShader::AddEmitToAmbient((NiMaterialProperty*)pColor);
    NiFogProperty* pFog = apState->GetFog();
    SetFogParameters((BSFogProperty*)pFog);
    UpdateTogglesConstant(apGeometry, (BSFogProperty*)pFog, 0);
    NiD3DTextureStage* pstage = ppass->m_kStages.GetAt(0);
    pstage->m_pkTexture = (NiTexture*)((BSShaderPPLightingProperty*)apProperty)->GetDiffuseTexture(0);
    ShadowLightShader::SetTextureMode(pstage, apProperty);
    pstage = ppass->m_kStages.GetAt(1);
    pstage->m_pkTexture = (NiTexture*)ShadowLightShader::GetNormalMap(apProperty, 0);
    ShadowLightShader::SetTextureMode(pstage, apProperty);
    if (!abSkipAdd)
    {
        m_kPasses.SetAt(m_uiPassCount, ppass);
        ++m_uiPassCount;
    }
}

// Binds the textures of one pass and adds it to the render list.
// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x0085CDB0 XB1.2.1 0x82765D08 PC1.2 0x0086C1E0 PC1.1 0x00931F20 PC1.0 0x00931A20 XB1.0 ?.
void SpeedTreeBranchShader::UpdatePipeline2x_ADT2_Shp(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apProperty, bool abSkipAdd)
{
    NiMaterialProperty* pColor = apState->GetMaterial();
    NiD3DPass* ppass = g_aspSpeedTreeBranchPasses[17];
    ShadowLightShader::AddEmitToAmbient((NiMaterialProperty*)pColor);
    NiFogProperty* pFog = apState->GetFog();
    SetFogParameters((BSFogProperty*)pFog);
    UpdateTogglesConstant(apGeometry, (BSFogProperty*)pFog, 0);
    NiD3DTextureStage* pstage = ppass->m_kStages.GetAt(0);
    pstage->m_pkTexture = (NiTexture*)((BSShaderPPLightingProperty*)apProperty)->GetDiffuseTexture(0);
    ShadowLightShader::SetTextureMode(pstage, apProperty);
    pstage = ppass->m_kStages.GetAt(1);
    pstage->m_pkTexture = (NiTexture*)ShadowLightShader::GetNormalMap(apProperty, 0);
    ShadowLightShader::SetTextureMode(pstage, apProperty);
    pstage = ppass->m_kStages.GetAt(6);
    pstage->m_pkTexture = (NiTexture*)g_spCanopyShadowTexture;
    pstage = ppass->m_kStages.GetAt(7);
    pstage->m_pkTexture = (NiTexture*)g_spCanopyShadowMaskTexture;
    if (!abSkipAdd)
    {
        m_kPasses.SetAt(m_uiPassCount, ppass);
        ++m_uiPassCount;
    }
}

// Binds the textures of one pass and adds it to the render list.
// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x0085CFD0 XB1.2.1 0x82765E68 PC1.2 0x0086C400 PC1.1 0x00932130 PC1.0 0x00931C30 XB1.0 ?.
void SpeedTreeBranchShader::UpdatePipeline2x_ADTS(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apProperty, bool abSkipAdd)
{
    NiMaterialProperty* pColor = apState->GetMaterial();
    NiD3DPass* ppass = g_aspSpeedTreeBranchPasses[18];
    ShadowLightShader::AddEmitToAmbient((NiMaterialProperty*)pColor);
    NiFogProperty* pFog = apState->GetFog();
    SetFogParameters((BSFogProperty*)pFog);
    UpdateTogglesConstant(apGeometry, (BSFogProperty*)pFog, apState->GetMaterial());
    NiD3DTextureStage* pstage = ppass->m_kStages.GetAt(0);
    pstage->m_pkTexture = (NiTexture*)((BSShaderPPLightingProperty*)apProperty)->GetDiffuseTexture(0);
    ShadowLightShader::SetTextureMode(pstage, apProperty);
    pstage = ppass->m_kStages.GetAt(1);
    pstage->m_pkTexture = (NiTexture*)ShadowLightShader::GetNormalMap(apProperty, 0);
    ShadowLightShader::SetTextureMode(pstage, apProperty);
    if (!abSkipAdd)
    {
        m_kPasses.SetAt(m_uiPassCount, ppass);
        ++m_uiPassCount;
    }
}

// Binds the textures of one pass and adds it to the render list.
// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x0085D160 XB1.2.1 0x827667C0 PC1.2 0x0086C590 PC1.1 0x009322B0 PC1.0 0x00931DB0 XB1.0 ?.
void SpeedTreeBranchShader::UpdatePipeline2x_ADTS_Shp(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apProperty, bool abSkipAdd)
{
    NiMaterialProperty* pColor = apState->GetMaterial();
    NiD3DPass* ppass = g_aspSpeedTreeBranchPasses[19];
    ShadowLightShader::AddEmitToAmbient((NiMaterialProperty*)pColor);
    NiFogProperty* pFog = apState->GetFog();
    SetFogParameters((BSFogProperty*)pFog);
    UpdateTogglesConstant(apGeometry, (BSFogProperty*)pFog, apState->GetMaterial());
    NiD3DTextureStage* pstage = ppass->m_kStages.GetAt(0);
    pstage->m_pkTexture = (NiTexture*)((BSShaderPPLightingProperty*)apProperty)->GetDiffuseTexture(0);
    ShadowLightShader::SetTextureMode(pstage, apProperty);
    pstage = ppass->m_kStages.GetAt(1);
    pstage->m_pkTexture = (NiTexture*)ShadowLightShader::GetNormalMap(apProperty, 0);
    ShadowLightShader::SetTextureMode(pstage, apProperty);
    pstage = ppass->m_kStages.GetAt(6);
    pstage->m_pkTexture = (NiTexture*)g_spCanopyShadowTexture;
    pstage = ppass->m_kStages.GetAt(7);
    pstage->m_pkTexture = (NiTexture*)g_spCanopyShadowMaskTexture;
    if (!abSkipAdd)
    {
        m_kPasses.SetAt(m_uiPassCount, ppass);
        ++m_uiPassCount;
    }
}

// Binds the textures of one pass and adds it to the render list.
// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x0085DAC0 XB1.2.1 0x82766660 PC1.2 0x0086CEF0 PC1.1 0x00932BA0 PC1.0 0x009326A0 XB1.0 ?.
void SpeedTreeBranchShader::UpdatePipeline2x_ADTS2(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apProperty, bool abSkipAdd)
{
    NiMaterialProperty* pColor = apState->GetMaterial();
    NiD3DPass* ppass = g_aspSpeedTreeBranchPasses[20];
    ShadowLightShader::AddEmitToAmbient((NiMaterialProperty*)pColor);
    NiFogProperty* pFog = apState->GetFog();
    SetFogParameters((BSFogProperty*)pFog);
    UpdateTogglesConstant(apGeometry, (BSFogProperty*)pFog, apState->GetMaterial());
    NiD3DTextureStage* pstage = ppass->m_kStages.GetAt(0);
    pstage->m_pkTexture = (NiTexture*)((BSShaderPPLightingProperty*)apProperty)->GetDiffuseTexture(0);
    ShadowLightShader::SetTextureMode(pstage, apProperty);
    pstage = ppass->m_kStages.GetAt(1);
    pstage->m_pkTexture = (NiTexture*)ShadowLightShader::GetNormalMap(apProperty, 0);
    ShadowLightShader::SetTextureMode(pstage, apProperty);
    if (!abSkipAdd)
    {
        m_kPasses.SetAt(m_uiPassCount, ppass);
        ++m_uiPassCount;
    }
}

// Binds the textures of one pass and adds it to the render list.
// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x0085DC50 XB1.2.1 0x827667C0 PC1.2 0x0086D080 PC1.1 0x00932D20 PC1.0 0x00932820 XB1.0 ?.
void SpeedTreeBranchShader::UpdatePipeline2x_ADTS2_Shp(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apProperty, bool abSkipAdd)
{
    NiMaterialProperty* pColor = apState->GetMaterial();
    NiD3DPass* ppass = g_aspSpeedTreeBranchPasses[21];
    ShadowLightShader::AddEmitToAmbient((NiMaterialProperty*)pColor);
    NiFogProperty* pFog = apState->GetFog();
    SetFogParameters((BSFogProperty*)pFog);
    UpdateTogglesConstant(apGeometry, (BSFogProperty*)pFog, apState->GetMaterial());
    NiD3DTextureStage* pstage = ppass->m_kStages.GetAt(0);
    pstage->m_pkTexture = (NiTexture*)((BSShaderPPLightingProperty*)apProperty)->GetDiffuseTexture(0);
    ShadowLightShader::SetTextureMode(pstage, apProperty);
    pstage = ppass->m_kStages.GetAt(1);
    pstage->m_pkTexture = (NiTexture*)ShadowLightShader::GetNormalMap(apProperty, 0);
    ShadowLightShader::SetTextureMode(pstage, apProperty);
    pstage = ppass->m_kStages.GetAt(6);
    pstage->m_pkTexture = (NiTexture*)g_spCanopyShadowTexture;
    pstage = ppass->m_kStages.GetAt(7);
    pstage->m_pkTexture = (NiTexture*)g_spCanopyShadowMaskTexture;
    if (!abSkipAdd)
    {
        m_kPasses.SetAt(m_uiPassCount, ppass);
        ++m_uiPassCount;
    }
}

// Binds the textures of one pass and adds it to the render list.
// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x0085C370 XB1.2.1 ? PC1.2 0x0086B7A0 PC1.1 0x00931530 PC1.0 0x00931030 XB1.0 ?.
void SpeedTreeBranchShader::UpdatePipeline1x_DIFFUSEDIR(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apProperty, bool abSkipAdd)
{
    NiD3DPass* ppass = g_aspSpeedTreeBranchPasses[4];
    NiD3DTextureStage* pstage = ppass->m_kStages.GetAt(0);
    pstage->m_pkTexture = (NiTexture*)ShadowLightShader::GetNormalMap(apProperty, 0);
    if (!abSkipAdd)
    {
        m_kPasses.SetAt(m_uiPassCount, ppass);
        ++m_uiPassCount;
    }
}

// Binds the textures of one pass and adds it to the render list.
// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x0085C450 XB1.2.1 ? PC1.2 0x0086B880 PC1.1 0x00931610 PC1.0 0x00931110 XB1.0 ?.
void SpeedTreeBranchShader::UpdatePipeline1x_DIFFUSEPT(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apProperty, bool abSkipAdd)
{
    NiD3DPass* ppass = g_aspSpeedTreeBranchPasses[5];
    NiD3DTextureStage* pstage = ppass->m_kStages.GetAt(0);
    pstage->m_pkTexture = (NiTexture*)ShadowLightShader::GetNormalMap(apProperty, 0);
    if (!abSkipAdd)
    {
        m_kPasses.SetAt(m_uiPassCount, ppass);
        ++m_uiPassCount;
    }
}

// Binds the textures of one pass and adds it to the render list.
// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x0085DE70 XB1.2.1 0x82766920 PC1.2 0x0086D2A0 PC1.1 0x00932F30 PC1.0 0x00932A30 XB1.0 ?.
void SpeedTreeBranchShader::UpdatePipeline2x_DIFFUSEPT2(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apProperty, bool abSkipAdd)
{
    NiD3DPass* ppass = g_aspSpeedTreeBranchPasses[22];
    NiD3DTextureStage* pstage = ppass->m_kStages.GetAt(0);
    pstage->m_pkTexture = (NiTexture*)ShadowLightShader::GetNormalMap(apProperty, 0);
    ShadowLightShader::SetTextureMode(pstage, apProperty);
    if (!abSkipAdd)
    {
        m_kPasses.SetAt(m_uiPassCount, ppass);
        ++m_uiPassCount;
    }
}

// Binds the textures of one pass and adds it to the render list.
// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x0085DF60 XB1.2.1 0x827669D0 PC1.2 0x0086D390 PC1.1 F0x00932F30 PC1.0 F0x00932A30 XB1.0 ?.
void SpeedTreeBranchShader::UpdatePipeline2x_DIFFUSEPT3(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apProperty, bool abSkipAdd)
{
    NiD3DPass* ppass = g_aspSpeedTreeBranchPasses[23];
    NiD3DTextureStage* pstage = ppass->m_kStages.GetAt(0);
    pstage->m_pkTexture = (NiTexture*)ShadowLightShader::GetNormalMap(apProperty, 0);
    ShadowLightShader::SetTextureMode(pstage, apProperty);
    if (!abSkipAdd)
    {
        m_kPasses.SetAt(m_uiPassCount, ppass);
        ++m_uiPassCount;
    }
}

// Binds the textures of one pass and adds it to the render list.
// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x0085C530 XB1.2.1 ? PC1.2 0x0086B960 PC1.1 0x009316F0 PC1.0 0x009311F0 XB1.0 ?.
void SpeedTreeBranchShader::UpdatePipeline1x_TEXTURE(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apProperty, bool abSkipAdd)
{
    NiD3DPass* ppass = g_aspSpeedTreeBranchPasses[6];
    NiD3DTextureStage* pstage = ppass->m_kStages.GetAt(0);
    pstage->m_pkTexture = (NiTexture*)((BSShaderPPLightingProperty*)apProperty)->GetDiffuseTexture(0);
    if (!abSkipAdd)
    {
        m_kPasses.SetAt(m_uiPassCount, ppass);
        ++m_uiPassCount;
    }
}

// Binds the textures of one pass and adds it to the render list.
// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x0085E160 XB1.2.1 0x82766B80 PC1.2 0x0086D590 PC1.1 0x00933210 PC1.0 0x00932D10 XB1.0 ?.
void SpeedTreeBranchShader::UpdatePipeline2x_SPECULARDIR_Shp(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apProperty, bool abSkipAdd)
{
    NiD3DPass* ppass = g_aspSpeedTreeBranchPasses[25];
    UpdateTogglesConstant(apGeometry, 0, apState->GetMaterial());
    NiD3DTextureStage* pstage = ppass->m_kStages.GetAt(0);
    pstage->m_pkTexture = (NiTexture*)ShadowLightShader::GetNormalMap(apProperty, 0);
    ShadowLightShader::SetTextureMode(pstage, apProperty);
    pstage = ppass->m_kStages.GetAt(1);
    pstage->m_pkTexture = (NiTexture*)g_spCanopyShadowTexture;
    pstage = ppass->m_kStages.GetAt(2);
    pstage->m_pkTexture = (NiTexture*)g_spCanopyShadowMaskTexture;
    if (!abSkipAdd)
    {
        m_kPasses.SetAt(m_uiPassCount, ppass);
        ++m_uiPassCount;
    }
}

// Binds the textures of one pass and adds it to the render list.
// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x0085E300 XB1.2.1 0x82766CA0 PC1.2 0x0086D730 PC1.1 0x009333A0 PC1.0 0x00932EA0 XB1.0 ?.
void SpeedTreeBranchShader::UpdatePipeline2x_SPECULARPT(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apProperty, bool abSkipAdd)
{
    NiD3DPass* ppass = g_aspSpeedTreeBranchPasses[26];
    UpdateTogglesConstant(apGeometry, 0, apState->GetMaterial());
    NiD3DTextureStage* pstage = ppass->m_kStages.GetAt(0);
    pstage->m_pkTexture = (NiTexture*)ShadowLightShader::GetNormalMap(apProperty, 0);
    ShadowLightShader::SetTextureMode(pstage, apProperty);
    if (!abSkipAdd)
    {
        m_kPasses.SetAt(m_uiPassCount, ppass);
        ++m_uiPassCount;
    }
}

// Binds the textures of one pass and adds it to the render list.
// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x0085E050 XB1.2.1 0x82766A80 PC1.2 0x0086D480 PC1.1 0x00933110 PC1.0 0x00932C10 XB1.0 ?.
void SpeedTreeBranchShader::UpdatePipeline2x_SPECULARDIR(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apProperty, bool abSkipAdd)
{
    NiD3DPass* ppass = g_aspSpeedTreeBranchPasses[24];
    UpdateTogglesConstant(apGeometry, 0, apState->GetMaterial());
    NiD3DTextureStage* pstage = ppass->m_kStages.GetAt(0);
    pstage->m_pkTexture = (NiTexture*)ShadowLightShader::GetNormalMap(apProperty, 0);
    ShadowLightShader::SetTextureMode(pstage, apProperty);
    if (!abSkipAdd)
    {
        m_kPasses.SetAt(m_uiPassCount, ppass);
        ++m_uiPassCount;
    }
}
