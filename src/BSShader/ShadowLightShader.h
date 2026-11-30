// File src: OR PDB (W:/Altar/Oblivion/Sources/VtsNullRenderer/ShadowLightShader.h).
#ifndef GAMEBRYO_SHADOWLIGHTSHADER_H
#define GAMEBRYO_SHADOWLIGHTSHADER_H

#include "BSShader/BSShader.h"
#include "BSShader/BSShaderManager.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DShader.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DShaderProgram.h"
#include "Types.h"

class BSShaderProperty;
class NiD3DTextureStage;
class NiTexture;
class NiMaterialProperty;
class BSShaderPPLightingProperty;
class BSFogProperty;

// Type location src: FNV PDB.
// CLASS ShadowLightShader. Name src: EXE
class ShadowLightShader : public BSShader
{
public:
#ifdef XENON
    // The Xbox build keeps the constant map entries as plain pointers (no reference counting).
    typedef NiD3DShaderConstantMapEntry* ConstantMapEntryPtr;
#else
    typedef NiPointer<NiD3DShaderConstantMapEntry> ConstantMapEntryPtr;
#endif
    // GLOBAL PC1.2.1 0x00B44EE8 XB1.2.1 ? PC1.2 0x00BA0A68 PC1.1 0x00B6B04C PC1.0 0x00B513CC XB1.0 ?. Name src: FNV PDB
    static D3DXVECTOR4 ShadowProjData;
    // GLOBAL PC1.2.1 0x00B44EF8 XB1.2.1 ? PC1.2 0x00BA0A78 PC1.1 0x00B6B058 PC1.0 0x00B513D8 XB1.0 ?. Name src: FNV PDB
    static D3DXVECTOR4 ShadowProjTransform;
    // GLOBAL PC1.2.1 0x00B44F08 XB1.2.1 ? PC1.2 0x00BA0A88 PC1.1 0x00B6B0E8 PC1.0 0x00B51468 XB1.0 ?. Name src: FNV PDB
    static NiColorA pEyePosition;
    // GLOBAL PC1.2.1 0x00B44F18 XB1.2.1 ? PC1.2 0x00BA0A98 PC1.1 0x00B6B0F8 PC1.0 0x00B51478 XB1.0 ?. Name src: FNV PDB
    static NiColorA pEyeVector;
    // GLOBAL PC1.2.1 0x00B44F28 XB1.2.1 ? PC1.2 0x00BA0AA8 PC1.1 0x00B6B108 PC1.0 0x00B51488 XB1.0 ?. Name src: FNV PDB
    static NiColorA pWorldBoundCenter;
    // GLOBAL PC1.2.1 0x00B44F38 XB1.2.1 ? PC1.2 0x00BA0AB8 PC1.1 0x00B6B128 PC1.0 0x00B514A8 XB1.0 ?. Name src: FNV PDB
    static NiColorA FillColor;
    // GLOBAL PC1.2.1 0x00B44F48 XB1.2.1 ? PC1.2 0x00BA0AC8 PC1.1 0x00B6B030 PC1.0 0x00B513B0 XB1.0 ?. Name src: FNV PDB
    static NiColorA RimColor;
    // GLOBAL PC1.2.1 0x00B44F58 XB1.2.1 ? PC1.2 0x00BA0AD8 PC1.1 0x00B6B138 PC1.0 0x00B514B8 XB1.0 ?. Name src: FNV PDB
    static NiColorA fVars;
    // GLOBAL PC1.2.1 0x00B44F68 XB1.2.1 ? PC1.2 0x00BA0AE8 PC1.1 0x00000004 PC1.0 0x00000004 XB1.0 ?. Name src: FNV PDB
    static NiColorA TexEffectFogColor;
    // GLOBAL PC1.2.1 0x00B44F78 XB1.2.1 ? PC1.2 0x00BA0AF8 PC1.1 0x00B6B158 PC1.0 0x00B514D8 XB1.0 ?. Name src: FNV PDB
    static NiColorA TexEffectFogParam;
    // GLOBAL PC1.2.1 0x00B44F98 XB1.2.1 ? PC1.2 0x00BA0B18 PC1.1 0x00B6B678 PC1.0 0x00B519F8 XB1.0 ?. Name src: FNV PDB
    static D3DXMATRIX ShadowProjMatrix;
    // GLOBAL PC1.2.1 0x00B44FD8 XB1.2.1 ? PC1.2 0x00BA0B58 PC1.1 0x00B6B068 PC1.0 0x00B513E8 XB1.0 ?. Name src: FNV PDB
    static NiColorA pLightData[4];
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x007CBDC0 XB1.2.1 0x826E8328 PC1.2 0x007DABF0 PC1.1 0x008743A0 PC1.0 0x00874190 XB1.0 ?.
    static BSShaderManager::SDInfo* CreateShader();
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x007C9230 XB1.2.1 0x826E5490 PC1.2 0x007D8060 PC1.1 0x008716A0 PC1.0 0x00871490 XB1.0 ?.
    virtual UInt32 SetupTransformations(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiSkinPartition::Partition* apPartition, NiGeometryData::RendererData* apRendererData, const NiPropertyState* apState, const NiDynamicEffectState* apEffects, const NiTransform& arWorld, const NiBound& arWorldBound);
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x007CC280 XB1.2.1 0x826E8998 PC1.2 0x007DB0B0 PC1.1 0x00874800 PC1.0 0x008745F0 XB1.0 ?.
    virtual void CreateConstantMaps();
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x007C8710 XB1.2.1 0x826E44C8 PC1.2 0x007D74B0 PC1.1 0x00870C00 PC1.0 0x008709F0 XB1.0 ?.
    virtual void ReloadShaders();
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x00848950 XB1.2.1 0x82757FD0 PC1.2 0x00857D80 PC1.1 0x008F2C90 PC1.0 0x008F2A70 XB1.0 ?.
    void UpdatePipeline2x_TEXEFFECT(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp);
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x00848AD0 XB1.2.1 0x82758180 PC1.2 0x00857F00 PC1.1 0x008F2E50 PC1.0 0x008F2C30 XB1.0 ?.
    void UpdatePipeline2x_TEXEFFECT_S(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp);
    // Uploads the texture-effect constants of a property.
    // Name & args src: FNV PDB.
    // FUNCTION PC1.2.1 0x007D1C90 XB1.2.1 0x826EABA8 PC1.2 0x007E0AC0 PC1.1 0x0087A7A0 PC1.0 0x0087A5D0 XB1.0 ?.
    void UpdateTexEffectConstants(NiGeometry* apGeometry, BSShaderProperty* apProp);
    // Light slot positions into model space (member helper; the body does not use this).
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x007C9140 XB1.2.1 0x826E13F8 PC1.2 0x007D7F70 PC1.1 0x008715C0 PC1.0 0x008713B0 XB1.0 ?.
#if OBLIVION_VERSION < OBLIVION_1_2_0214
    // 1.0/1.1 take the pass type signed (signed range test).
    void UpdatePointLights(const D3DXMATRIX* apMatrix, float afScale, SInt32 auiType, const NiSkinInstance* apSkin);
#else
    void UpdatePointLights(const D3DXMATRIX* apMatrix, float afScale, UInt32 auiType, const NiSkinInstance* apSkin);
#endif
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x00848E50 XB1.2.1 0x827585A0 PC1.2 0x00858280 PC1.1 0x008F3200 PC1.0 0x008F2FE0 XB1.0 ?.
    void SetFogParameters(const BSFogProperty* apFog);
    // Stores the normalized light direction rotated into the space of a transform (member helper; the body does not use this).
    // Name src: inferred.
    // FUNCTION PC1.2.1 0x007C8520 XB1.2.1 0x826E5180 PC1.2 0x007D72C0 PC1.1 - PC1.0 - XB1.0 ?.
    void SetLightDirection(const NiTransform* apkTransform);
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x0083AD30 XB1.2.1 0x8274F2E8 PC1.2 0x0084A160 PC1.1 0x008E5A40 PC1.0 0x008E5820 XB1.0 ?.
    void UpdatePipeline2x_ADT(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp);
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x0083AEB0 XB1.2.1 0x8274F408 PC1.2 0x0084A2E0 PC1.1 0x008E5BB0 PC1.0 0x008E5990 XB1.0 ?.
    void UpdatePipeline2x_ADT_Mn(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp);
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x0083B0F0 XB1.2.1 0x8274F5B0 PC1.2 0x0084A520 PC1.1 0x008E5DB0 PC1.0 0x008E5B90 XB1.0 ?.
    void UpdatePipeline2x_ADT_G(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp);
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x0083B2E0 XB1.2.1 0x8274F708 PC1.2 0x0084A710 PC1.1 0x008E5F90 PC1.0 0x008E5D70 XB1.0 ?.
    void UpdatePipeline2x_ADT_H(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp);
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x0083B4F0 XB1.2.1 0x8274F2E8 PC1.2 0x0084A920 PC1.1 0x008E6190 PC1.0 0x008E5F70 XB1.0 ?.
    void UpdatePipeline2x_ADT_S(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp);
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x0083B670 XB1.2.1 ? PC1.2 0x0084AAA0 PC1.1 0x008E6300 PC1.0 0x008E60E0 XB1.0 ?.
    void UpdatePipeline2x_ADT_SG(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp);
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x0083B860 XB1.2.1 ? PC1.2 0x0084AC90 PC1.1 0x008E64E0 PC1.0 0x008E62C0 XB1.0 ?.
    void UpdatePipeline2x_ADT_SH(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp);
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x0083BA70 XB1.2.1 0x8274FC80 PC1.2 0x0084AEA0 PC1.1 0x008E66E0 PC1.0 0x008E64C0 XB1.0 ?.
    void UpdatePipeline2x_ADT_Sbb(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp);
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x0083BBF0 XB1.2.1 0x8274FDA0 PC1.2 0x0084B020 PC1.1 0x008E6850 PC1.0 0x008E6630 XB1.0 ?.
    void UpdatePipeline2x_ADT_Shp(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp);
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x0083BE10 XB1.2.1 0x8274FEF0 PC1.2 0x0084B240 PC1.1 0x008E6A60 PC1.0 0x008E6840 XB1.0 ?.
    void UpdatePipeline2x_ADT_MnShp(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp);
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x0083BFE0 XB1.2.1 0x82750028 PC1.2 0x0084B410 PC1.1 0x008E6C70 PC1.0 0x008E6A50 XB1.0 ?.
    void UpdatePipeline2x_ADT_GShp(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp);
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x0083C270 XB1.2.1 0x827501B0 PC1.2 0x0084B6A0 PC1.1 0x008E6EE0 PC1.0 0x008E6CC0 XB1.0 ?.
    void UpdatePipeline2x_ADT_HShp(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp);
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x0083C520 XB1.2.1 ? PC1.2 0x0084B950 PC1.1 0x008E7170 PC1.0 0x008E6F50 XB1.0 ?.
    void UpdatePipeline2x_ADT_SShp(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp);
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x0083C740 XB1.2.1 ? PC1.2 0x0084BB70 PC1.1 0x008E7380 PC1.0 0x008E7160 XB1.0 ?.
    void UpdatePipeline2x_ADT_SGShp(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp);
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x0083C9D0 XB1.2.1 ? PC1.2 0x0084BE00 PC1.1 0x008E75F0 PC1.0 0x008E73D0 XB1.0 ?.
    void UpdatePipeline2x_ADT_SHShp(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp);
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x0083CC80 XB1.2.1 ? PC1.2 0x0084C0B0 PC1.1 0x008E7880 PC1.0 0x008E7660 XB1.0 ?.
    void UpdatePipeline2x_ADT2(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp);
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x0083CE00 XB1.2.1 0x8274F9A8 PC1.2 0x0084C230 PC1.1 0x008E79F0 PC1.0 0x008E77D0 XB1.0 ?.
    void UpdatePipeline2x_ADT2_G(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp);
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x0083CFF0 XB1.2.1 ? PC1.2 0x0084C420 PC1.1 0x008E7BD0 PC1.0 0x008E79B0 XB1.0 ?.
    void UpdatePipeline2x_ADT2_H(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp);
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x0083D200 XB1.2.1 0x8274F2E8 PC1.2 0x0084C630 PC1.1 0x008E7DD0 PC1.0 0x008E7BB0 XB1.0 ?.
    void UpdatePipeline2x_ADT2_S(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp);
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x0083D380 XB1.2.1 0x8274F5B0 PC1.2 0x0084C7B0 PC1.1 0x008E7F40 PC1.0 0x008E7D20 XB1.0 ?.
    void UpdatePipeline2x_ADT2_SG(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp);
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x0083D570 XB1.2.1 0x82750638 PC1.2 0x0084C9A0 PC1.1 0x008E8120 PC1.0 0x008E7F00 XB1.0 ?.
    void UpdatePipeline2x_ADT2_SH(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp);
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x0083D780 XB1.2.1 0x8274FDA0 PC1.2 0x0084CBB0 PC1.1 0x008E8320 PC1.0 0x008E8100 XB1.0 ?.
    void UpdatePipeline2x_ADT2_Shp(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp);
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x0083D9A0 XB1.2.1 0x82750908 PC1.2 0x0084CDD0 PC1.1 0x008E8530 PC1.0 0x008E8310 XB1.0 ?.
    void UpdatePipeline2x_ADT2_GShp(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp);
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x0083DC30 XB1.2.1 0x82750A60 PC1.2 0x0084D060 PC1.1 0x008E87A0 PC1.0 0x008E8580 XB1.0 ?.
    void UpdatePipeline2x_ADT2_HShp(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp);
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x0083DEE0 XB1.2.1 0x8274FDA0 PC1.2 0x0084D310 PC1.1 0x008E8A30 PC1.0 0x008E8810 XB1.0 ?.
    void UpdatePipeline2x_ADT2_SShp(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp);
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x0083E100 XB1.2.1 0x82750D00 PC1.2 0x0084D530 PC1.1 0x008E8C40 PC1.0 0x008E8A20 XB1.0 ?.
    void UpdatePipeline2x_ADT2_SGShp(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp);
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x0083E390 XB1.2.1 0x82750E58 PC1.2 0x0084D7C0 PC1.1 0x008E8EB0 PC1.0 0x008E8C90 XB1.0 ?.
    void UpdatePipeline2x_ADT2_SHShp(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp);
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x0083E640 XB1.2.1 0x82750FD8 PC1.2 0x0084DA70 PC1.1 0x008E9140 PC1.0 0x008E8F20 XB1.0 ?.
    void UpdatePipeline2x_ADTS(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp);
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x0083E7C0 XB1.2.1 0x82751128 PC1.2 0x0084DBF0 PC1.1 0x008E92C0 PC1.0 0x008E90A0 XB1.0 ?.
    void UpdatePipeline2x_ADTS_G(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp);
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x0083E9B0 XB1.2.1 0x827512B0 PC1.2 0x0084DDE0 PC1.1 0x008E94A0 PC1.0 0x008E9280 XB1.0 ?.
    void UpdatePipeline2x_ADTS_H(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp);
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x0083EBC0 XB1.2.1 0x82751460 PC1.2 0x0084DFF0 PC1.1 0x008E96A0 PC1.0 0x008E9480 XB1.0 ?.
    void UpdatePipeline2x_ADTS_S(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp);
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x0083ED40 XB1.2.1 0x827515B0 PC1.2 0x0084E170 PC1.1 0x008E9820 PC1.0 0x008E9600 XB1.0 ?.
    void UpdatePipeline2x_ADTS_SG(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp);
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x0083EF30 XB1.2.1 0x82751738 PC1.2 0x0084E360 PC1.1 0x008E9A00 PC1.0 0x008E97E0 XB1.0 ?.
    void UpdatePipeline2x_ADTS_SH(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp);
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x0083F140 XB1.2.1 0x82752AE8 PC1.2 0x0084E570 PC1.1 0x008E9C00 PC1.0 0x008E99E0 XB1.0 ?.
    void UpdatePipeline2x_ADTS_Shp(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp);
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x0083F360 XB1.2.1 0x82751A38 PC1.2 0x0084E790 PC1.1 0x008E9E10 PC1.0 0x008E9BF0 XB1.0 ?.
    void UpdatePipeline2x_ADTS_GShp(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp);
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x0083F5F0 XB1.2.1 0x82751BC8 PC1.2 0x0084EA20 PC1.1 0x008EA080 PC1.0 0x008E9E60 XB1.0 ?.
    void UpdatePipeline2x_ADTS_HShp(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp);
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x0083F8A0 XB1.2.1 0x82752AE8 PC1.2 0x0084ECD0 PC1.1 0x008EA310 PC1.0 0x008EA0F0 XB1.0 ?.
    void UpdatePipeline2x_ADTS_SShp(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp);
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x0083FAC0 XB1.2.1 0x82751EA8 PC1.2 0x0084EEF0 PC1.1 0x008EA520 PC1.0 0x008EA300 XB1.0 ?.
    void UpdatePipeline2x_ADTS_SGShp(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp);
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x0083FD50 XB1.2.1 0x82752028 PC1.2 0x0084F180 PC1.1 0x008EA790 PC1.0 0x008EA570 XB1.0 ?.
    void UpdatePipeline2x_ADTS_SHShp(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp);
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x00840000 XB1.2.1 0x827521E8 PC1.2 0x0084F430 PC1.1 0x008EAA20 PC1.0 0x008EA800 XB1.0 ?.
    void UpdatePipeline2x_ADTS2(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp);
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x00840180 XB1.2.1 0x82752368 PC1.2 0x0084F5B0 PC1.1 0x008EABA0 PC1.0 0x008EA980 XB1.0 ?.
    void UpdatePipeline2x_ADTS2_G(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp);
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x00840370 XB1.2.1 ? PC1.2 0x0084F7A0 PC1.1 0x008EAD80 PC1.0 0x008EAB60 XB1.0 ?.
    void UpdatePipeline2x_ADTS2_H(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp);
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x00840580 XB1.2.1 0x82752528 PC1.2 0x0084F9B0 PC1.1 0x008EAF80 PC1.0 0x008EAD60 XB1.0 ?.
    void UpdatePipeline2x_ADTS2_S(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp);
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x00840700 XB1.2.1 0x82752678 PC1.2 0x0084FB30 PC1.1 0x008EB100 PC1.0 0x008EAEE0 XB1.0 ?.
    void UpdatePipeline2x_ADTS2_SG(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp);
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x008408F0 XB1.2.1 0x82752808 PC1.2 0x0084FD20 PC1.1 0x008EB2E0 PC1.0 0x008EB0C0 XB1.0 ?.
    void UpdatePipeline2x_ADTS2_SH(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp);
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x00840B00 XB1.2.1 0x82752AE8 PC1.2 0x0084FF30 PC1.1 0x008EB4E0 PC1.0 0x008EB2C0 XB1.0 ?.
    void UpdatePipeline2x_ADTS2_Shp(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp);
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x00840D20 XB1.2.1 0x82752AE8 PC1.2 0x00850150 PC1.1 0x008EB6F0 PC1.0 0x008EB4D0 XB1.0 ?.
    void UpdatePipeline2x_ADTS2_GShp(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp);
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x00840FB0 XB1.2.1 0x82752C38 PC1.2 0x008503E0 PC1.1 0x008EB960 PC1.0 0x008EB740 XB1.0 ?.
    void UpdatePipeline2x_ADTS2_HShp(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp);
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x00841260 XB1.2.1 0x82752DC0 PC1.2 0x00850690 PC1.1 0x008EBBF0 PC1.0 0x008EB9D0 XB1.0 ?.
    void UpdatePipeline2x_ADTS2_SShp(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp);
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x00841480 XB1.2.1 0x82752F10 PC1.2 0x008508B0 PC1.1 0x008EBE00 PC1.0 0x008EBBE0 XB1.0 ?.
    void UpdatePipeline2x_ADTS2_SGShp(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp);
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x00841710 XB1.2.1 ? PC1.2 0x00850B40 PC1.1 0x008EC070 PC1.0 0x008EBE50 XB1.0 ?.
    void UpdatePipeline2x_ADTS2_SHShp(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp);
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x008419C0 XB1.2.1 0x82753098 PC1.2 0x00850DF0 PC1.1 0x008EC300 PC1.0 0x008EC0E0 XB1.0 ?.
    void UpdatePipeline2x_AD2(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp);
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x00841B40 XB1.2.1 0x827531B8 PC1.2 0x00850F70 PC1.1 0x008EC470 PC1.0 0x008EC250 XB1.0 ?.
    void UpdatePipeline2x_AD2_G(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp);
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x00841D30 XB1.2.1 0x82753310 PC1.2 0x00851160 PC1.1 0x008EC650 PC1.0 0x008EC430 XB1.0 ?.
    void UpdatePipeline2x_AD2_S(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp);
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x00841EB0 XB1.2.1 0x82753430 PC1.2 0x008512E0 PC1.1 0x008EC7C0 PC1.0 0x008EC5A0 XB1.0 ?.
    void UpdatePipeline2x_AD2_SG(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp);
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x008420A0 XB1.2.1 ? PC1.2 0x008514D0 PC1.1 0x008EC9A0 PC1.0 0x008EC780 XB1.0 ?.
    void UpdatePipeline2x_AD2_Shp(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp);
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x008422C0 XB1.2.1 ? PC1.2 0x008516F0 PC1.1 0x008ECBB0 PC1.0 0x008EC990 XB1.0 ?.
    void UpdatePipeline2x_AD2_GShp(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp);
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x00842550 XB1.2.1 ? PC1.2 0x00851980 PC1.1 0x008ECE20 PC1.0 0x008ECC00 XB1.0 ?.
    void UpdatePipeline2x_AD2_SShp(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp);
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x00842770 XB1.2.1 ? PC1.2 0x00851BA0 PC1.1 0x008ED030 PC1.0 0x008ECE10 XB1.0 ?.
    void UpdatePipeline2x_AD2_SGShp(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp);
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x00842A00 XB1.2.1 0x8274F888 PC1.2 0x00851E30 PC1.1 0x008ED2A0 PC1.0 0x008ED080 XB1.0 ?.
    void UpdatePipeline2x_AD3(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp);
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x00842B80 XB1.2.1 ? PC1.2 0x00851FB0 PC1.1 0x008ED410 PC1.0 0x008ED1F0 XB1.0 ?.
    void UpdatePipeline2x_AD3_G(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp);
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x00842D70 XB1.2.1 ? PC1.2 0x008521A0 PC1.1 0x008ED5F0 PC1.0 0x008ED3D0 XB1.0 ?.
    void UpdatePipeline2x_AD3_S(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp);
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x00842EF0 XB1.2.1 ? PC1.2 0x00852320 PC1.1 0x008ED760 PC1.0 0x008ED540 XB1.0 ?.
    void UpdatePipeline2x_AD3_SG(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp);
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x008430E0 XB1.2.1 ? PC1.2 0x00852510 PC1.1 0x008ED940 PC1.0 0x008ED720 XB1.0 ?.
    void UpdatePipeline2x_AD3_Shp(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp);
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x00843300 XB1.2.1 ? PC1.2 0x00852730 PC1.1 0x008EDB50 PC1.0 0x008ED930 XB1.0 ?.
    void UpdatePipeline2x_AD3_GShp(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp);
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x00843590 XB1.2.1 ? PC1.2 0x008529C0 PC1.1 0x008EDDC0 PC1.0 0x008EDBA0 XB1.0 ?.
    void UpdatePipeline2x_AD3_SShp(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp);
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x008437B0 XB1.2.1 ? PC1.2 0x00852BE0 PC1.1 0x008EDFD0 PC1.0 0x008EDDB0 XB1.0 ?.
    void UpdatePipeline2x_AD3_SGShp(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp);
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x00843A40 XB1.2.1 0x827545D8 PC1.2 0x00852E70 PC1.1 0x008EE240 PC1.0 0x008EE020 XB1.0 ?.
    void UpdatePipeline2x_DIFFUSEPT2(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp);
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x00843B30 XB1.2.1 ? PC1.2 0x00852F60 PC1.1 0x008EE330 PC1.0 0x008EE110 XB1.0 ?.
    void UpdatePipeline2x_DIFFUSEPT2_S(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp);
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x00843C10 XB1.2.1 0x82754688 PC1.2 0x00853040 PC1.1 0x008EE410 PC1.0 0x008EE1F0 XB1.0 ?.
    void UpdatePipeline2x_DIFFUSEPT3(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp);
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x00843CF0 XB1.2.1 0x82754728 PC1.2 0x00853120 PC1.1 0x008EE4F0 PC1.0 0x008EE2D0 XB1.0 ?.
    void UpdatePipeline2x_DIFFUSEPT3_S(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp);
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x00843DD0 XB1.2.1 0x827547C8 PC1.2 0x00853200 PC1.1 0x008EE5D0 PC1.0 0x008EE3B0 XB1.0 ?.
    void UpdatePipeline2x_SPECULARDIR(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp);
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x00843ED0 XB1.2.1 0x82754868 PC1.2 0x00853300 PC1.1 0x008EE6C0 PC1.0 0x008EE4A0 XB1.0 ?.
    void UpdatePipeline2x_SPECULARDIR_H(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp);
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x00843FD0 XB1.2.1 0x82754958 PC1.2 0x00853400 PC1.1 0x008EE7B0 PC1.0 0x008EE590 XB1.0 ?.
    void UpdatePipeline2x_SPECULARDIR_S(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp);
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x008440D0 XB1.2.1 ? PC1.2 0x00853500 PC1.1 0x008EE8A0 PC1.0 0x008EE680 XB1.0 ?.
    void UpdatePipeline2x_SPECULARDIR_SH(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp);
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x008441D0 XB1.2.1 0x82754A48 PC1.2 0x00853600 PC1.1 0x008EE990 PC1.0 0x008EE770 XB1.0 ?.
    void UpdatePipeline2x_SPECULARDIR_Shp(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp);
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x00844370 XB1.2.1 ? PC1.2 0x008537A0 PC1.1 0x008EEB20 PC1.0 0x008EE900 XB1.0 ?.
    void UpdatePipeline2x_SPECULARDIR_HShp(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp);
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x00844510 XB1.2.1 0x82754B68 PC1.2 0x00853940 PC1.1 0x008EECB0 PC1.0 0x008EEA90 XB1.0 ?.
    void UpdatePipeline2x_SPECULARDIR_SShp(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp);
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x008446B0 XB1.2.1 ? PC1.2 0x00853AE0 PC1.1 0x008EEE40 PC1.0 0x008EEC20 XB1.0 ?.
    void UpdatePipeline2x_SPECULARDIR_SHShp(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp);
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x00844850 XB1.2.1 0x82754C88 PC1.2 0x00853C80 PC1.1 0x008EEFD0 PC1.0 0x008EEDB0 XB1.0 ?.
    void UpdatePipeline2x_SPECULARPT(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp);
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x00844950 XB1.2.1 0x82754D78 PC1.2 0x00853D80 PC1.1 0x008EF0C0 PC1.0 0x008EEEA0 XB1.0 ?.
    void UpdatePipeline2x_SPECULARPT_H(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp);
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x00844A50 XB1.2.1 ? PC1.2 0x00853E80 PC1.1 0x008EF1B0 PC1.0 0x008EEF90 XB1.0 ?.
    void UpdatePipeline2x_SPECULARPT_S(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp);
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x00844B50 XB1.2.1 ? PC1.2 0x00853F80 PC1.1 0x008EF2A0 PC1.0 0x008EF080 XB1.0 ?.
    void UpdatePipeline2x_SPECULARPT_SH(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp);
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x00844C50 XB1.2.1 0x82754E68 PC1.2 0x00854080 PC1.1 0x008EF390 PC1.0 0x008EF170 XB1.0 ?.
    void UpdatePipeline2x_ENVMAP(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp);
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x00844E30 XB1.2.1 0x82755008 PC1.2 0x00854260 PC1.1 0x008EF580 PC1.0 0x008EF360 XB1.0 ?.
    void UpdatePipeline2x_ENVMAP_S(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp);
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x00845010 XB1.2.1 0x827551A8 PC1.2 0x00854440 PC1.1 0x008EF770 PC1.0 0x008EF550 XB1.0 ?.
    void UpdatePipeline2x_ENVMAP_W(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp);
    // Called with this in ecx from UpdatePipeline; the body does not read it.
    // Name src: inferred.
    // FUNCTION PC1.2.1 0x007C87C0 XB1.2.1 0x826E45E8 PC1.2 0x007D7560 PC1.1 0x00870CB0 PC1.0 0x00870AA0 XB1.0 ?.
    void UpdateSkyConstants(BSShaderPPLightingProperty* apLight, const NiMaterialProperty* apMaterial, UInt32 auiId);
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x00851CA0 XB1.2.1 0x82759D48 PC1.2 0x008610D0 PC1.1 0x008FB820 PC1.0 0x008FB600 XB1.0 ?.
    void UpdatePipeline1x_TEXEFFECT(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp);
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x00851E70 XB1.2.1 0x82759EF8 PC1.2 0x008612A0 PC1.1 0x008FBA30 PC1.0 0x008FB810 XB1.0 ?.
    void UpdatePipeline1x_TEXEFFECT_S(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp);
    // Empty pass builder.
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 F0x005E1850 XB1.2.1 ? PC1.2 F0x0060CEE0 PC1.1 F0x005D6250 PC1.0 F0x007C8D20 XB1.0 ?.
    void UpdatePipeline1x_AMBDIFFTEX_GFgA(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp);
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 F0x005E1850 XB1.2.1 ? PC1.2 F0x0060CEE0 PC1.1 F0x005D6250 PC1.0 F0x007C8D20 XB1.0 ?.
    void UpdatePipeline1x_AMBDIFFTEX_SGFgA(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp);
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 F0x005E1850 XB1.2.1 ? PC1.2 F0x0060CEE0 PC1.1 F0x005D6250 PC1.0 F0x007C8D20 XB1.0 ?.
    void UpdatePipeline1x_AMBDIFFTEX_FGFgA(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp);
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 F0x005E1850 XB1.2.1 ? PC1.2 F0x0060CEE0 PC1.1 F0x005D6250 PC1.0 F0x007C8D20 XB1.0 ?.
    void UpdatePipeline1x_AMBDIFFTEX_SFGFgA(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp);
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x008451B0 XB1.2.1 0x82755310 PC1.2 0x008545E0 PC1.1 0x008EF910 PC1.0 0x008EF6F0 XB1.0 ?.
    void UpdatePipeline2x_ENVMAP_EYE(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp);
    // Name src: inferred.
    // FUNCTION PC1.2.1 0x008453F0 XB1.2.1 0x82755538 PC1.2 0x00854820 PC1.1 0x008EFB40 PC1.0 0x008EF920 XB1.0 ?.
    void UpdatePipeline1x_DECAL(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp);
    // Name src: inferred.
    // FUNCTION PC1.2.1 0x00845870 XB1.2.1 0x82755900 PC1.2 0x00854CA0 PC1.1 0x008EFFA0 PC1.0 0x008EFD80 XB1.0 ?.
    void UpdatePipeline1x_DECAL_A(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp);
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x00845CF0 XB1.2.1 0x82755CE0 PC1.2 0x00855120 PC1.1 0x008F0400 PC1.0 0x008F01E0 XB1.0 ?.
    void UpdatePipeline2x_SIMPLESHADOW(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp);
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x00845EC0 XB1.2.1 0x82755E28 PC1.2 0x008552F0 PC1.1 0x008F0610 PC1.0 0x008F03F0 XB1.0 ?.
    void UpdatePipeline2x_SIMPLESHADOW_S(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp);
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x00848190 XB1.2.1 0x82757910 PC1.2 0x008575C0 PC1.1 0x008F2530 PC1.0 0x008F2310 XB1.0 ?.
    void UpdatePipeline2x_DEPTHMAP_At(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp);
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x00848300 XB1.2.1 0x82757A50 PC1.2 0x00857730 PC1.1 0x008F2690 PC1.0 0x008F2470 XB1.0 ?.
    void UpdatePipeline2x_DEPTHMAP_SAt(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp);
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x008483E0 XB1.2.1 0x82757AF8 PC1.2 0x00857810 PC1.1 0x008F2770 PC1.0 0x008F2550 XB1.0 ?.
    void UpdatePipeline2x_RENDERNORMALS(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp);
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x008484C0 XB1.2.1 0x82757B98 PC1.2 0x008578F0 PC1.1 0x008F2850 PC1.0 0x008F2630 XB1.0 ?.
    void UpdatePipeline2x_RENDERNORMALS_S(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp);
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x008485A0 XB1.2.1 0x82757C38 PC1.2 0x008579D0 PC1.1 0x008F2930 PC1.0 0x008F2710 XB1.0 ?.
    void UpdatePipeline2x_RENDERNORMALS_FIRE(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp);
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x008490F0 XB1.2.1 0x827588F8 PC1.2 0x00858520 PC1.1 0x008F34B0 PC1.0 0x008F3290 XB1.0 ?.
    void UpdatePipeline1x_AMBIENT_OCCLUSION(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp);
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x008492B0 XB1.2.1 0x827591B8 PC1.2 0x008586E0 PC1.1 0x008F3690 PC1.0 0x008F3470 XB1.0 ?.
    void UpdatePipeline1x_AMBIENT_G(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp);
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x00849440 XB1.2.1 ? PC1.2 0x00858870 PC1.1 0x008F3810 PC1.0 0x008F35F0 XB1.0 ?.
    void UpdatePipeline1x_AMBIENT_At(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp);
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x00849550 XB1.2.1 ? PC1.2 0x00858980 PC1.1 0x008F3910 PC1.0 0x008F36F0 XB1.0 ?.
    void UpdatePipeline1x_AMBIENT_GAt(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp);
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x00849770 XB1.2.1 ? PC1.2 0x00858BA0 PC1.1 0x008F3B20 PC1.0 0x008F3900 XB1.0 ?.
    void UpdatePipeline1x_AMBIENT_SG(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp);
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x00849900 XB1.2.1 ? PC1.2 0x00858D30 PC1.1 0x008F3CA0 PC1.0 0x008F3A80 XB1.0 ?.
    void UpdatePipeline1x_AMBIENT_SAt(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp);
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x00849A10 XB1.2.1 ? PC1.2 0x00858E40 PC1.1 0x008F3DA0 PC1.0 0x008F3B80 XB1.0 ?.
    void UpdatePipeline1x_AMBIENT_SGAt(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp);
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x00849BA0 XB1.2.1 ? PC1.2 0x00858FD0 PC1.1 0x008F3F20 PC1.0 0x008F3D00 XB1.0 ?.
    void UpdatePipeline1x_AMBDIFFTEX(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp);
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x00849D60 XB1.2.1 ? PC1.2 0x00859190 PC1.1 0x008F40C0 PC1.0 0x008F3EA0 XB1.0 ?.
    void UpdatePipeline1x_AMBDIFFTEX_Vc(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp);
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x00849F20 XB1.2.1 ? PC1.2 0x00859350 PC1.1 0x008F4260 PC1.0 0x008F4040 XB1.0 ?.
    void UpdatePipeline1x_AMBDIFFTEX_F(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp);
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x0084A100 XB1.2.1 ? PC1.2 0x00859530 PC1.1 0x008F4410 PC1.0 0x008F41F0 XB1.0 ?.
    void UpdatePipeline1x_AMBDIFFTEX_FVc(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp);
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x0084A2E0 XB1.2.1 ? PC1.2 0x00859710 PC1.1 0x008F45C0 PC1.0 0x008F43A0 XB1.0 ?.
    void UpdatePipeline1x_AMBDIFFTEX_G(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp);
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x0084A510 XB1.2.1 ? PC1.2 0x00859940 PC1.1 0x008F47C0 PC1.0 0x008F45A0 XB1.0 ?.
    void UpdatePipeline1x_AMBDIFFTEX_GVc(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp);
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x0084A740 XB1.2.1 ? PC1.2 0x00859B70 PC1.1 0x008F49C0 PC1.0 0x008F47A0 XB1.0 ?.
    void UpdatePipeline1x_AMBDIFFTEX_FG(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp);
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x0084A980 XB1.2.1 ? PC1.2 0x00859DB0 PC1.1 0x008F4BD0 PC1.0 0x008F49B0 XB1.0 ?.
    void UpdatePipeline1x_AMBDIFFTEX_FGVc(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp);
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x0084ABC0 XB1.2.1 ? PC1.2 0x00859FF0 PC1.1 0x008F4DE0 PC1.0 0x008F4BC0 XB1.0 ?.
    void UpdatePipeline1x_AMBDIFFTEX_Fg(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp);
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x0084AE80 XB1.2.1 ? PC1.2 0x0085A2B0 PC1.1 0x008F5080 PC1.0 0x008F4E60 XB1.0 ?.
    void UpdatePipeline1x_AMBDIFFTEX_A(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp);
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x0084B040 XB1.2.1 ? PC1.2 0x0085A470 PC1.1 0x008F5220 PC1.0 0x008F5000 XB1.0 ?.
    void UpdatePipeline1x_AMBDIFFTEX_AVc(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp);
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x0084B200 XB1.2.1 ? PC1.2 0x0085A630 PC1.1 0x008F53C0 PC1.0 0x008F51A0 XB1.0 ?.
    void UpdatePipeline1x_AMBDIFFTEX_FA(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp);
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x0084B3E0 XB1.2.1 ? PC1.2 0x0085A810 PC1.1 0x008F5570 PC1.0 0x008F5350 XB1.0 ?.
    void UpdatePipeline1x_AMBDIFFTEX_FAVc(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp);
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x0084B5C0 XB1.2.1 ? PC1.2 0x0085A9F0 PC1.1 0x008F5720 PC1.0 0x008F5500 XB1.0 ?.
    void UpdatePipeline1x_AMBDIFFTEX_GA(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp);
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x0084B7F0 XB1.2.1 ? PC1.2 0x0085AC20 PC1.1 0x008F5920 PC1.0 0x008F5700 XB1.0 ?.
    void UpdatePipeline1x_AMBDIFFTEX_FgA(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp);
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x0084BAB0 XB1.2.1 ? PC1.2 0x0085AEE0 PC1.1 0x008F5BC0 PC1.0 0x008F59A0 XB1.0 ?.
    void UpdatePipeline1x_AMBDIFFTEX_FFg(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp);
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x0084BD80 XB1.2.1 ? PC1.2 0x0085B1B0 PC1.1 0x008F5E70 PC1.0 0x008F5C50 XB1.0 ?.
    void UpdatePipeline1x_AMBDIFFTEX_FGA(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp);
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x0084BFC0 XB1.2.1 ? PC1.2 0x0085B3F0 PC1.1 0x008F6080 PC1.0 0x008F5E60 XB1.0 ?.
    void UpdatePipeline1x_AMBDIFFTEX_FGAVc(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp);
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x0084C200 XB1.2.1 ? PC1.2 0x0085B630 PC1.1 0x008F6290 PC1.0 0x008F6070 XB1.0 ?.
    void UpdatePipeline1x_AMBDIFFTEX_S(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp);
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x0084C3C0 XB1.2.1 ? PC1.2 0x0085B7F0 PC1.1 0x008F6430 PC1.0 0x008F6210 XB1.0 ?.
    void UpdatePipeline1x_AMBDIFFTEX_SVc(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp);
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x0084C580 XB1.2.1 ? PC1.2 0x0085B9B0 PC1.1 0x008F65D0 PC1.0 0x008F63B0 XB1.0 ?.
    void UpdatePipeline1x_AMBDIFFTEX_SF(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp);
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x0084C760 XB1.2.1 ? PC1.2 0x0085BB90 PC1.1 0x008F6780 PC1.0 0x008F6560 XB1.0 ?.
    void UpdatePipeline1x_AMBDIFFTEX_SFVc(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp);
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x0084C940 XB1.2.1 ? PC1.2 0x0085BD70 PC1.1 0x008F6930 PC1.0 0x008F6710 XB1.0 ?.
    void UpdatePipeline1x_AMBDIFFTEX_SG(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp);
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x0084CB70 XB1.2.1 ? PC1.2 0x0085BFA0 PC1.1 0x008F6B30 PC1.0 0x008F6910 XB1.0 ?.
    void UpdatePipeline1x_AMBDIFFTEX_SFG(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp);
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x0084CDB0 XB1.2.1 ? PC1.2 0x0085C1E0 PC1.1 0x008F6D40 PC1.0 0x008F6B20 XB1.0 ?.
    void UpdatePipeline1x_AMBDIFFTEX_SFGVc(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp);
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x0084CFF0 XB1.2.1 ? PC1.2 0x0085C420 PC1.1 0x008F6F50 PC1.0 0x008F6D30 XB1.0 ?.
    void UpdatePipeline1x_AMBDIFFTEX_SFg(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp);
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x0084D2B0 XB1.2.1 ? PC1.2 0x0085C6E0 PC1.1 0x008F71F0 PC1.0 0x008F6FD0 XB1.0 ?.
    void UpdatePipeline1x_AMBDIFFTEX_SFFg(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp);
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x0084D580 XB1.2.1 ? PC1.2 0x0085C9B0 PC1.1 0x008F74A0 PC1.0 0x008F7280 XB1.0 ?.
    void UpdatePipeline1x_AMBDIFFTEX_SA(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp);
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x0084D740 XB1.2.1 ? PC1.2 0x0085CB70 PC1.1 0x008F7640 PC1.0 0x008F7420 XB1.0 ?.
    void UpdatePipeline1x_AMBDIFFTEX_SAVc(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp);
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x0084D900 XB1.2.1 ? PC1.2 0x0085CD30 PC1.1 0x008F77E0 PC1.0 0x008F75C0 XB1.0 ?.
    void UpdatePipeline1x_AMBDIFFTEX_SFA(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp);
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x0084DAE0 XB1.2.1 ? PC1.2 0x0085CF10 PC1.1 0x008F7990 PC1.0 0x008F7770 XB1.0 ?.
    void UpdatePipeline1x_AMBDIFFTEX_SFAVc(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp);
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x0084DCC0 XB1.2.1 ? PC1.2 0x0085D0F0 PC1.1 0x008F7B40 PC1.0 0x008F7920 XB1.0 ?.
    void UpdatePipeline1x_AMBDIFFTEX_SGA(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp);
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x0084DEF0 XB1.2.1 ? PC1.2 0x0085D320 PC1.1 0x008F7D40 PC1.0 0x008F7B20 XB1.0 ?.
    void UpdatePipeline1x_AMBDIFFTEX_SGAVc(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp);
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x0084E120 XB1.2.1 ? PC1.2 0x0085D550 PC1.1 0x008F7F40 PC1.0 0x008F7D20 XB1.0 ?.
    void UpdatePipeline1x_AMBDIFFTEX_SFgA(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp);
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x0084E3E0 XB1.2.1 ? PC1.2 0x0085D810 PC1.1 0x008F81E0 PC1.0 0x008F7FC0 XB1.0 ?.
    void UpdatePipeline1x_AMBDIFFTEX_SFGA(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp);
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x0084E620 XB1.2.1 ? PC1.2 0x0085DA50 PC1.1 0x008F83F0 PC1.0 0x008F81D0 XB1.0 ?.
    void UpdatePipeline1x_AMBDIFFTEX_SFGAVc(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp);
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x0084E860 XB1.2.1 ? PC1.2 0x0085DC90 PC1.1 0x008F8600 PC1.0 0x008F83E0 XB1.0 ?.
    void UpdatePipeline1x_AMBDIFFDIRANDPT(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp);
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x0084E9E0 XB1.2.1 ? PC1.2 0x0085DE10 PC1.1 0x008F8760 PC1.0 0x008F8540 XB1.0 ?.
    void UpdatePipeline1x_AMBDIFFDIRANDPT_S(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp);
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x0084EB60 XB1.2.1 ? PC1.2 0x0085DF90 PC1.1 0x008F88C0 PC1.0 0x008F86A0 XB1.0 ?.
    void UpdatePipeline1x_DIFFUSEDIR(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp);
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x0084EC90 XB1.2.1 ? PC1.2 0x0085E0C0 PC1.1 0x008F89F0 PC1.0 0x008F87D0 XB1.0 ?.
    void UpdatePipeline1x_DIFFUSEPT(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp);
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x0084EDC0 XB1.2.1 ? PC1.2 0x0085E1F0 PC1.1 0x008F8B20 PC1.0 0x008F8900 XB1.0 ?.
    void UpdatePipeline1x_DIFFUSEDIR_S(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp);
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x0084EEF0 XB1.2.1 ? PC1.2 0x0085E320 PC1.1 0x008F8C50 PC1.0 0x008F8A30 XB1.0 ?.
    void UpdatePipeline1x_DIFFUSEPT_S(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp);
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x0084F020 XB1.2.1 0x82758A00 PC1.2 0x0085E450 PC1.1 0x008F8D80 PC1.0 0x008F8B60 XB1.0 ?.
    void UpdatePipeline1x_TEXTURE(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp);
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x0084F120 XB1.2.1 0x82758AD0 PC1.2 0x0085E550 PC1.1 0x008F8E70 PC1.0 0x008F8C50 XB1.0 ?.
    void UpdatePipeline1x_TEXTURE_Fg(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp);
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x0084F340 XB1.2.1 ? PC1.2 0x0085E770 PC1.1 0x008F9070 PC1.0 0x008F8E50 XB1.0 ?.
    void UpdatePipeline1x_TEXTURE_H(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp);
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x0084F4F0 XB1.2.1 0x82758A00 PC1.2 0x0085E920 PC1.1 0x008F9210 PC1.0 0x008F8FF0 XB1.0 ?.
    void UpdatePipeline1x_TEXTURE_S(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp);
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x0084F5F0 XB1.2.1 0x82758E90 PC1.2 0x0085EA20 PC1.1 0x008F9300 PC1.0 0x008F90E0 XB1.0 ?.
    void UpdatePipeline1x_TEXTURE_Vc(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp);
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x0084F6F0 XB1.2.1 0x82758F60 PC1.2 0x0085EB20 PC1.1 0x008F93F0 PC1.0 0x008F91D0 XB1.0 ?.
    void UpdatePipeline1x_TEXTURE_SVc(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp);
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x0084F7F0 XB1.2.1 ? PC1.2 0x0085EC20 PC1.1 0x008F94E0 PC1.0 0x008F92C0 XB1.0 ?.
    void UpdatePipeline1x_TEXTURE_SFg(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp);
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x0084FA10 XB1.2.1 0x82759030 PC1.2 0x0085EE40 PC1.1 0x008F96E0 PC1.0 0x008F94C0 XB1.0 ?.
    void UpdatePipeline1x_SPECULARDIR(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp);
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x0084FB40 XB1.2.1 ? PC1.2 0x0085EF70 PC1.1 0x008F9810 PC1.0 0x008F95F0 XB1.0 ?.
    void UpdatePipeline1x_SPECULARPT(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp);
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x0084FC70 XB1.2.1 ? PC1.2 0x0085F0A0 PC1.1 0x008F9940 PC1.0 0x008F9720 XB1.0 ?.
    void UpdatePipeline1x_SPECULARDIR_S(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp);
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x0084FDA0 XB1.2.1 ? PC1.2 0x0085F1D0 PC1.1 0x008F9A70 PC1.0 0x008F9850 XB1.0 ?.
    void UpdatePipeline1x_SPECULARPT_S(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp);
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x0084FED0 XB1.2.1 ? PC1.2 0x0085F300 PC1.1 0x008F9BA0 PC1.0 0x008F9980 XB1.0 ?.
    void UpdatePipeline1x_ENVMAP(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp);
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x008500A0 XB1.2.1 ? PC1.2 0x0085F4D0 PC1.1 0x008F9D60 PC1.0 0x008F9B40 XB1.0 ?.
    void UpdatePipeline1x_ENVMAP_Vc(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp);
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x00850270 XB1.2.1 ? PC1.2 0x0085F6A0 PC1.1 0x008F9F20 PC1.0 0x008F9D00 XB1.0 ?.
    void UpdatePipeline1x_ENVMAP_S(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp);
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x00850440 XB1.2.1 ? PC1.2 0x0085F870 PC1.1 0x008FA0E0 PC1.0 0x008F9EC0 XB1.0 ?.
    void UpdatePipeline1x_ENVMAP_SVc(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp);
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x008506B0 XB1.2.1 ? PC1.2 0x0085FAE0 PC1.1 0x008FA330 PC1.0 0x008FA110 XB1.0 ?.
    void UpdatePipeline1x_FOG_A(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp);
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x00850840 XB1.2.1 ? PC1.2 0x0085FC70 PC1.1 0x008FA4A0 PC1.0 0x008FA280 XB1.0 ?.
    void UpdatePipeline1x_FOG_SA(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp);
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x00850930 XB1.2.1 ? PC1.2 0x0085FD60 PC1.1 0x008FA580 PC1.0 0x008FA360 XB1.0 ?.
    void UpdatePipeline1x_SELFILLUMALPHA(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp);
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x00850A40 XB1.2.1 ? PC1.2 0x0085FE70 PC1.1 0x008FA680 PC1.0 0x008FA460 XB1.0 ?.
    void UpdatePipeline1x_SELFILLUMALPHA_S(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp);
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x008480C0 XB1.2.1 0x82757828 PC1.2 0x008574F0 PC1.1 0x008F23E0 PC1.0 0x008F21C0 XB1.0 ?.
    void UpdatePipeline2x_DEPTHMAP(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp);
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x00848270 XB1.2.1 0x827579B8 PC1.2 0x008576A0 PC1.1 0x008F2610 PC1.0 0x008F23F0 XB1.0 ?.
    void UpdatePipeline2x_DEPTHMAP_S(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp);
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x00848680 XB1.2.1 0x82757CD8 PC1.2 0x00857AB0 PC1.1 0x008F2A10 PC1.0 0x008F27F0 XB1.0 ?.
    void UpdatePipeline2x_RENDERNORMALS_CLEAR(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp);
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x00848710 XB1.2.1 0x82757D70 PC1.2 0x00857B40 PC1.1 0x008F2A90 PC1.0 0x008F2870 XB1.0 ?.
    void UpdatePipeline2x_RENDERNORMALS_CLEAR_S(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp);
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x008487A0 XB1.2.1 0x82757E08 PC1.2 0x00857BD0 PC1.1 0x008F2B10 PC1.0 0x008F28F0 XB1.0 ?.
    void UpdatePipeline2x_LOCALMAP(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp);
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x00848830 XB1.2.1 0x82757EA0 PC1.2 0x00857C60 PC1.1 0x008F2B90 PC1.0 0x008F2970 XB1.0 ?.
    void UpdatePipeline2x_LOCALMAP_S(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp);
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x008488C0 XB1.2.1 0x82757F38 PC1.2 0x00857CF0 PC1.1 0x008F2C10 PC1.0 0x008F29F0 XB1.0 ?.
    void UpdatePipeline2x_LOCALMAP_CLEAR(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp);
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x00849220 XB1.2.1 0x82758DC0 PC1.2 0x00858650 PC1.1 0x008F3600 PC1.0 0x008F33E0 XB1.0 ?.
    void UpdatePipeline1x_AMBIENT(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp);
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x008496E0 XB1.2.1 ? PC1.2 0x00858B10 PC1.1 0x008F3A90 PC1.0 0x008F3870 XB1.0 ?.
    void UpdatePipeline1x_AMBIENT_S(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp);
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x00850610 XB1.2.1 0x827592E8 PC1.2 0x0085FA40 PC1.1 0x008FA2A0 PC1.0 0x008FA080 XB1.0 ?.
    void UpdatePipeline1x_FOG(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp);
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x008507A0 XB1.2.1 0x82759388 PC1.2 0x0085FBD0 PC1.1 0x008FA410 PC1.0 0x008FA1F0 XB1.0 ?.
    void UpdatePipeline1x_FOG_S(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp);
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x00850B50 XB1.2.1 ? PC1.2 0x0085FF80 PC1.1 0x008FA780 PC1.0 0x008FA560 XB1.0 ?.
    void UpdatePipeline1x_SELFILLUMALPHABLOCK(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp);
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x00850BE0 XB1.2.1 ? PC1.2 0x00860010 PC1.1 0x008FA800 PC1.0 0x008FA5E0 XB1.0 ?.
    void UpdatePipeline1x_SELFILLUMALPHABLOCK_S(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp);
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x00852030 XB1.2.1 0x8275A098 PC1.2 0x00861460 PC1.1 0x008FBC40 PC1.0 0x008FBA20 XB1.0 ?.
    void UpdatePipeline1x_BSSM_ZONLY(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp);
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x008520C0 XB1.2.1 0x8275A128 PC1.2 0x008614F0 PC1.1 0x008FBCC0 PC1.0 0x008FBAA0 XB1.0 ?.
    void UpdatePipeline1x_BSSM_ZONLY_S(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp);
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x00846090 XB1.2.1 0x82755F70 PC1.2 0x008554C0 PC1.1 0x008F0820 PC1.0 0x008F0600 XB1.0 ?.
    void UpdatePipeline2x_SIMPLESHADOW_LAND(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp);
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x00846250 XB1.2.1 0x82756088 PC1.2 0x00855680 PC1.1 0x008F0A00 PC1.0 0x008F07E0 XB1.0 ?.
    void UpdatePipeline2x_LANDAD_Shp(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp, bool abAdd);
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x00846570 XB1.2.1 0x827562A8 PC1.2 0x008559A0 PC1.1 0x008F0D00 PC1.0 0x008F0AE0 XB1.0 ?.
    void UpdatePipeline2x_LANDAD_AShp(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp, bool abAdd);
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x00846890 XB1.2.1 0x827564C8 PC1.2 0x00855CC0 PC1.1 - PC1.0 - XB1.0 -.
    void UpdatePipeline2x_LANDLO_A(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp, bool abAdd);
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x00846C50 XB1.2.1 0x82756800 PC1.2 0x00856080 PC1.1 0x008F1000 PC1.0 0x008F0DE0 XB1.0 ?.
    void UpdatePipeline2x_LAND2xDIFF(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp, bool abAdd);
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x00850C70 XB1.2.1 0x82759428 PC1.2 0x008600A0 PC1.1 0x008FA880 PC1.0 0x008FA660 XB1.0 ?.
    void UpdatePipeline1x_LANDAD(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp, bool abAdd);
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x00850F60 XB1.2.1 0x82759668 PC1.2 0x00860390 PC1.1 0x008FAB50 PC1.0 0x008FA930 XB1.0 ?.
    void UpdatePipeline1x_LANDAD_A(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp, bool abAdd);
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x00851250 XB1.2.1 0x827598A8 PC1.2 0x00860680 PC1.1 0x008FAE20 PC1.0 0x008FAC00 XB1.0 ?.
    void UpdatePipeline1x_LAND_G(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp, bool abAdd);
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x00851520 XB1.2.1 0x82759AF8 PC1.2 0x00860950 PC1.1 0x008FB0E0 PC1.0 0x008FAEC0 XB1.0 ?.
    void UpdatePipeline1x_LAND_GA(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp, bool abAdd);
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x008517F0 XB1.2.1 ? PC1.2 0x00860C20 PC1.1 0x008FB3A0 PC1.0 0x008FB180 XB1.0 ?.
    void UpdatePipeline1x_LANDDIFF(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp, bool abAdd);
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x008519B0 XB1.2.1 ? PC1.2 0x00860DE0 PC1.1 0x008FB550 PC1.0 0x008FB330 XB1.0 ?.
    void UpdatePipeline1x_LANDDIFF_A(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp, bool abAdd);
    // Name src: inferred.
    // FUNCTION PC1.2.1 0x00846DC0 XB1.2.1 0x827568F8 PC1.2 0x008561F0 PC1.1 0x008F1160 PC1.0 0x008F0F40 XB1.0 ?.
    void UpdatePipeline2x_LAND2xSPECDIR(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp, bool abAdd);
    // Name src: inferred.
    // FUNCTION PC1.2.1 0x00846F90 XB1.2.1 0x82756A88 PC1.2 0x008563C0 PC1.1 0x008F1320 PC1.0 0x008F1100 XB1.0 ?.
    void UpdatePipeline2x_LAND2xSPEC(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp, bool abAdd);
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x00847160 XB1.2.1 0x82756C18 PC1.2 0x00856590 PC1.1 0x008F14E0 PC1.0 0x008F12C0 XB1.0 ?.
    void UpdatePipeline2x_LAND2xDIFF_A(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp, bool abAdd);
    // Name src: inferred.
    // FUNCTION PC1.2.1 0x00847400 XB1.2.1 0x82756E08 PC1.2 0x00856830 PC1.1 0x008F1760 PC1.0 0x008F1540 XB1.0 ?.
    void UpdatePipeline2x_LAND2xSPECDIR_A(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp, bool abAdd);
    // Name src: inferred.
    // FUNCTION PC1.2.1 0x008476F0 XB1.2.1 0x82757078 PC1.2 0x00856B20 PC1.1 0x008F1A40 PC1.0 0x008F1820 XB1.0 ?.
    void UpdatePipeline2x_LAND2xSPEC_A(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp, bool abAdd);
    // Name src: inferred.
    // FUNCTION PC1.2.1 0x008479E0 XB1.2.1 0x827572E8 PC1.2 0x00856E10 PC1.1 0x008F1D20 PC1.0 0x008F1B00 XB1.0 ?.
    void UpdatePipeline2x_LAND2xSPECDIR_Shp(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp, bool abAdd);
    // Name src: inferred.
    // FUNCTION PC1.2.1 0x00847D50 XB1.2.1 0x82757588 PC1.2 0x00857180 PC1.1 0x008F2080 PC1.0 0x008F1E60 XB1.0 ?.
    void UpdatePipeline2x_LAND2xSPECDIR_AShp(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apBSSProp, bool abAdd);
    // Name & args src: FNV PDB.
    // FUNCTION PC1.2.1 0x00848FA0 XB1.2.1 0x82758320 PC1.2 0x008583D0 PC1.1 0x008F3360 PC1.0 0x008F3140 XB1.0 ?.
    void SetTextureMode(NiD3DTextureStage* apStage, BSShaderProperty* apProp);
    // Name & args src: FNV PDB.
    // FUNCTION PC1.2.1 0x00848FD0 XB1.2.1 0x82758808 PC1.2 0x00858400 PC1.1 0x008F3390 PC1.0 0x008F3170 XB1.0 ?.
    NiTexture* GetNormalMap(BSShaderProperty* apProp, UInt32 aiIndex);
    NiTexture* GetEnvMap(BSShaderProperty* apProperty);
    // Name & locals src: FNV PDB.
    // FUNCTION PC1.2.1 0x00820910 XB1.2.1 0x82732DB8 PC1.2 0x0082FD40 PC1.1 0x008CB010 PC1.0 0x008CADF0 XB1.0 ?.
    void PresetZOnlyPasses_1x();
    // Name & locals src: FNV PDB.
    // FUNCTION PC1.2.1 0x00814430 XB1.2.1 ? PC1.2 0x00823860 PC1.1 0x008BE810 PC1.0 0x008BE5F0 XB1.0 ?.
    void PresetAmbientPasses_1x();
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x00815DB0 XB1.2.1 ? PC1.2 0x008251E0 PC1.1 0x008C01B0 PC1.0 0x008BFF90 XB1.0 ?.
    void PresetAmbDiffTexPasses_1x();
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x0081AA00 XB1.2.1 ? PC1.2 0x00829E30 PC1.1 0x008C4F50 PC1.0 0x008C4D30 XB1.0 ?.
    void PresetAmbDiffDirAndPtPasses_1x();
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x0081B120 XB1.2.1 ? PC1.2 0x0082A550 PC1.1 0x008C5790 PC1.0 0x008C5570 XB1.0 ?.
    void PresetDiffuseLightPasses_1x();
    // Name & locals src: FNV PDB.
    // FUNCTION PC1.2.1 0x0081BCE0 XB1.2.1 0x82730280 PC1.2 0x0082B110 PC1.1 0x008C6270 PC1.0 0x008C6050 XB1.0 ?.
    void PresetTexturePasses_1x();
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x0081D090 XB1.2.1 ? PC1.2 0x0082C4C0 PC1.1 0x008C7630 PC1.0 0x008C7410 XB1.0 ?.
    void PresetSpecularPasses_1x();
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x0081DC40 XB1.2.1 ? PC1.2 0x0082D070 PC1.1 0x008C8310 PC1.0 0x008C80F0 XB1.0 ?.
    void PresetEnvMapPasses_1x();
    // Name & locals src: FNV PDB.
    // FUNCTION PC1.2.1 0x0081EA70 XB1.2.1 0x82731518 PC1.2 0x0082DEA0 PC1.1 0x008C9160 PC1.0 0x008C8F40 XB1.0 ?.
    void PresetFogPasses_1x();
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x008203D0 XB1.2.1 ? PC1.2 0x0082F800 PC1.1 0x008CAAE0 PC1.0 0x008CA8C0 XB1.0 ?.
    void PresetTextureEffectPasses_1x();
    // Name & locals src: FNV PDB.
    // FUNCTION PC1.2.1 0x0082D990 XB1.2.1 0x82740D10 PC1.2 0x0083CDC0 PC1.1 0x008D8500 PC1.0 0x008D82E0 XB1.0 ?.
    void PresetADPasses_2x();
    // Name & locals src: FNV PDB.
    // FUNCTION PC1.2.1 0x00820C00 XB1.2.1 0x82733068 PC1.2 0x00830030 PC1.1 0x008CB2F0 PC1.0 0x008CB0D0 XB1.0 ?.
    void PresetADTPasses_2x();
    // Name src: inferred.
    // FUNCTION PC1.2.1 0x00828280 XB1.2.1 0x8273AC28 PC1.2 0x008376B0 PC1.1 0x008D2BB0 PC1.0 0x008D2990 XB1.0 ?.
    void PresetADTSShadowPasses_2x();
    // Name & locals src: FNV PDB.
    // FUNCTION PC1.2.1 0x00831910 XB1.2.1 0x827451E8 PC1.2 0x00840D40 PC1.1 0x008DC600 PC1.0 0x008DC3E0 XB1.0 ?.
    void PresetADTSPasses_2x();
    // Name & locals src: FNV PDB.
    // FUNCTION PC1.2.1 0x00832740 XB1.2.1 0x82745F78 PC1.2 0x00841B70 PC1.1 0x008DD510 PC1.0 0x008DD2F0 XB1.0 ?.
    void PresetDiffusePtPasses_2x();
    // Name & locals src: FNV PDB.
    // FUNCTION PC1.2.1 0x008357B0 XB1.2.1 0x82749718 PC1.2 0x00844BE0 PC1.1 0x008E0680 PC1.0 0x008E0460 XB1.0 ?.
    void PresetSpecularPasses_2x();
    // Name & locals src: FNV PDB.
    // FUNCTION PC1.2.1 0x00836230 XB1.2.1 0x8274A2F8 PC1.2 0x00845660 PC1.1 0x008E1110 PC1.0 0x008E0EF0 XB1.0 ?.
    void PresetEnvMapPasses_2x();
    // Name & locals src: FNV PDB.
    // FUNCTION PC1.2.1 0x00836810 XB1.2.1 0x8274A8D8 PC1.2 0x00845C40 PC1.1 0x008E16F0 PC1.0 0x008E14D0 XB1.0 ?.
    void PresetLandscape_2x();
    // Name & locals src: FNV PDB.
    // FUNCTION PC1.2.1 0x00839F90 XB1.2.1 0x8274E5E0 PC1.2 0x008493C0 PC1.1 0x008E4CC0 PC1.0 0x008E4AA0 XB1.0 ?.
    void PresetRenderNormalsPasses_2x();
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x0083A7E0 XB1.2.1 0x8274EDA8 PC1.2 0x00849C10 PC1.1 0x008E5500 PC1.0 0x008E52E0 XB1.0 ?.
    void PresetDepthPasses_2x();
    // Name & locals src: FNV PDB.
    // FUNCTION PC1.2.1 0x00839A50 XB1.2.1 0x8274E0A8 PC1.2 0x00848E80 PC1.1 0x008E4790 PC1.0 0x008E4570 XB1.0 ?.
    void PresetTextureEffectPasses_2x();
    // Name & locals src: FNV PDB.
    // FUNCTION PC1.2.1 0x0081F330 XB1.2.1 0x82731DA0 PC1.2 0x0082E760 PC1.1 0x008C9A30 PC1.0 0x008C9810 XB1.0 ?.
    void PresetLandscape_1x();
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x007D1C60 XB1.2.1 0x826E4598 PC1.2 0x007E0A90 PC1.1 0x0087A770 PC1.0 0x0087A5A0 XB1.0 ?.
    virtual void ClearPassStages();
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x007C8B20 XB1.2.1 0x826E4848 PC1.2 0x007D7950 PC1.1 0x00871000 PC1.0 0x00870DF0 XB1.0 ?.
    NiDeclareRTTI;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x007C9110 XB1.2.1 0x826E5130 PC1.2 0x007D7F40 PC1.1 0x00871590 PC1.0 0x00871380 XB1.0 ?.
    virtual UInt32 PreProcessPipeline(NiGeometry* pkGeometry, const NiSkinInstance* pkSkin, NiGeometryData::RendererData* pkRendererData, const NiPropertyState* pkState, const NiDynamicEffectState* pkEffects, const NiTransform& kWorld, const NiBound& kWorldBound);
    // Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x007C88B0 XB1.2.1 0x826E4750 PC1.2 0x007D76E0 PC1.1 0x00870DB0 PC1.0 0x00870BA0 XB1.0 ?.
    ShadowLightShader(NiD3DShaderDeclaration* apDecl = 0, NiRefObject* apB = 0, NiRefObject* apC = 0, NiRefObject* apD = 0);
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x007FAA90 XB1.2.1 0x82724EA0 PC1.2 0x0081A6F0 PC1.1 0x008A9080 PC1.0 0x008927C0 XB1.0 ?.
    virtual void LoadShaders();
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x007CD090 XB1.2.1 0x826E1590 PC1.2 0x007DBEC0 PC1.1 0x00875CE0 PC1.0 0x00875AD0 XB1.0 ?.
    virtual bool LoadVertexShaders();
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x007CEFD0 XB1.2.1 0x826E2DF8 PC1.2 0x007DDE00 PC1.1 0x00877B80 PC1.0 0x00877970 XB1.0 ?.
    virtual void LoadPixelShaders();
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x007D1170 XB1.2.1 0x826E9E60 PC1.2 0x007DFFA0 PC1.1 0x00879C50 PC1.0 0x00879A80 XB1.0 ?.
    virtual bool LoadStagesAndPasses();
    // Name src: inferred.
    // FUNCTION PC1.2.1 F0x00977C50 XB1.2.1 ? PC1.2 F0x004B20C0 PC1.1 F0x004A0610 PC1.0 F0x00775F20 XB1.0 ?.
    virtual bool PreparePasses();
    // Name & args & locals src: FNV PDB.
    // FUNCTION PC1.2.1 0x0083ABE0 XB1.2.1 0x8274F230 PC1.2 0x0084A010 PC1.1 0x008E58E0 PC1.0 0x008E56C0 XB1.0 ?.
    virtual void UpdateTogglesConstant(NiGeometry* apGeometry, BSFogProperty* apFog, NiMaterialProperty* apMat);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x007C8F50 XB1.2.1 0x826E4F60 PC1.2 0x007D7D80 PC1.1 0x008713F0 PC1.0 0x008711E0 XB1.0 ?.
    virtual bool Initialize();
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x007C90B0 XB1.2.1 0x826E1358 PC1.2 0x007D7EE0 PC1.1 0x00871530 PC1.0 0x00871320 XB1.0 ?.
    virtual void RecreateRendererData();
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x007C9F30 XB1.2.1 0x826E63C0 PC1.2 0x007D8D60 PC1.1 0x008724D0 PC1.0 0x008722C0 XB1.0 ?.
    UInt32 UpdatePipeline(NiGeometry* apGeometry, const NiSkinInstance* apSkin, NiGeometryData::RendererData* apRendererData, const NiPropertyState* apState, const NiDynamicEffectState* apEffects, const NiTransform& arWorld, const NiBound& arWorldBound);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 F0x0080B190 XB1.2.1 ? PC1.2 0x007E0D00 PC1.1 0x0087AA00 PC1.0 0x0087A830 XB1.0 ?.
    virtual bool SetupGeometry(NiGeometry* apGeometry);
    // FUNCTION PC1.2.1 0x007C8B30 XB1.2.1 0x826E4858 PC1.2 0x007D7960 PC1.1 0x00871010 PC1.0 0x00870E00 XB1.0 ?.
    virtual ~ShadowLightShader();

    NiPointer<NiD3DShaderDeclaration> m_spDecl7C; // 7C. Name src: inferred
    NiPointer<NiRefObject> spSkinnedShaderDecl;       // 80. Name src: FNV PDB
    NiPointer<NiRefObject> spModelSpaceNormShaderDecl;       // 84. Name src: FNV PDB
    NiPointer<NiRefObject> spSplatTexturingShaderDecl;       // 88. Name src: FNV PDB
    NiPointer<NiD3DShaderConstantMap> spTexEffectPConstantMap;       // 8C. Name src: FNV PDB
    NiPointer<NiD3DShaderConstantMap> spTexEffectVConstantMap;       // 90. Name src: FNV PDB
    NiPointer<NiD3DShaderConstantMap> spDefaultPixelConstantMap;       // 94. Name src: FNV PDB
    NiPointer<NiD3DShaderConstantMap> spDefaultVertexConstantMap;       // 98. Name src: FNV PDB
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x0091FEA0 XB1.2.1 ? PC1.2 F0x0060E1E0 PC1.1 F0x00818790 PC1.0 F0x0063A1D0 XB1.0 ?.
    virtual SInt32 GetShaderType();
    // Name & args & locals src: FNV PDB.
    // FUNCTION PC1.2.1 0x00848C40 XB1.2.1 0x82758388 PC1.2 0x00858070 PC1.1 0x008F3000 PC1.0 0x008F2DE0 XB1.0 ?.
    void AddEmitToAmbient(const NiMaterialProperty* apMat);
    // Name & args & locals src: FNV PDB.
    // FUNCTION PC1.2.1 0x00848DA0 XB1.2.1 0x827584E0 PC1.2 0x008581D0 PC1.1 0x008F3160 PC1.0 0x008F2F40 XB1.0 ?.
    void SetEmitConstant(const NiMaterialProperty* apMat);
    // Name & args src: FNV PDB.
    // FUNCTION PC1.2.1 0x007D1320 XB1.2.1 0x826E9FC0 PC1.2 0x007E0150 PC1.1 0x00879E00 PC1.0 0x00879C30 XB1.0 ?.
    static void EnableConstantsForPass(UInt32 auiPassEnum, bool abAlphaPass);
    // GLOBAL PC1.2.1 0x00B45088 XB1.2.1 0x82A897D0 PC1.2 0x00BA0C08 PC1.1 0x00B6B438 PC1.0 0x00B517B8 XB1.0 ?. Name src: FNV PDB
    static NiPointer<NiD3DPixelShader> pPixelShader[SHADOWLIGHT_PIXEL_SHADER_COUNT];
    // GLOBAL PC1.2.1 0x00B45290 XB1.2.1 ? PC1.2 0x00BA0E10 PC1.1 0x00B6B1B0 PC1.0 0x00B51530 XB1.0 ?. Name src: FNV PDB
    static NiPointer<NiD3DVertexShader> pVertexShader[129];
    // GLOBAL PC1.2.1 0x00B455A0 XB1.2.1 ? PC1.2 0x00BA1120 PC1.1 0x00B6B6F8 PC1.0 0x00B51A78 XB1.0 ?. Name src: FNV PDB
    static NiD3DPassPtr spPass[BSSM_SHADOWLIGHT_PASS_COUNT];
    // GLOBAL PC1.2.1 0x00B45018 XB1.2.1 ? PC1.2 0x00BA0B98 PC1.1 0x00B6B3C8 PC1.0 0x00B51748 XB1.0 ?. Name src: FNV PDB
    static ConstantMapEntryPtr pVertexConstantMapEntry[27];
    // GLOBAL PC1.2.1 0x00B45518 XB1.2.1 ? PC1.2 0x00BA1098 PC1.1 0x00B6B168 PC1.0 0x00B514E8 XB1.0 ?. Name src: FNV PDB
    static ConstantMapEntryPtr pPixelConstantMapEntry[17];
};

// Name src: inferred.
// FUNCTION PC1.2.1 0x007D1800 XB1.2.1 0x826EA570 PC1.2 0x007E0630 PC1.1 0x0087A2F0 PC1.0 0x0087A120 XB1.0 ?.
void EnableConstantsForPassKey(UInt16 ausKey);
// Name src: inferred.
// FUNCTION PC1.2.1 0x004EA010 XB1.2.1 ? PC1.2 0x004E9FE0 PC1.1 0x004DFD20 PC1.0 0x004DFF40 XB1.0 ?.
void SetWaterShadowFlag(bool abFlag, float afUnused);
// Name src: inferred.
// FUNCTION PC1.2.1 0x0083AC70 XB1.2.1 ? PC1.2 0x0084A0A0 PC1.1 0x008E5980 PC1.0 0x008E5760 XB1.0 ?.
void EnableEntriesForPass(UInt32 auiPass);

extern UInt32 g_auiPassTable0[0x1A4];

extern UInt32 g_auiPassTable3[0x1A4];

extern float g_fShadowLightFogScale;

extern float g_fSpeedTreeSpecMult;

extern float g_afDecalCount[4];

extern float g_afDecalProjections[128];

extern float g_fSceneSkySunValue;

extern float g_fSceneSkyGlowValue;

extern float g_fSIEmitMult;

extern NiColorA g_akShadowLightLightDirs[];

extern int g_iLoadedGridSize;

extern bool g_bLODLandPass;

#endif
