// File src: FNV PDB (d:/_fallout3/platforms/common/code/bsshader/parallaxshader.h).
#ifndef GAMEBRYO_PARALLAXSHADER_H
#define GAMEBRYO_PARALLAXSHADER_H

#include "BSShader/BSShaderManager.h"
#include "BSShader/ShadowLightShader.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DShaderProgram.h"
#include "Types.h"

// Type location src: FNV PDB.
// CLASS ParallaxShader. Name src: EXE
class ParallaxShader : public ShadowLightShader
{
public:
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x008091D0 XB1.2.1 0x82721DB8 PC1.2 0x008184E0 PC1.1 0x008A6D40 PC1.0 0x008A6200 XB1.0 ?.
    static BSShaderManager::SDInfo* CreateShader();
    // FUNCTION PC1.2.1 0x00809080 XB1.2.1 0x82720910 PC1.2 0x00818390 PC1.1 0x008A6C00 PC1.0 0x008A60C0 XB1.0 ?.
    ParallaxShader(NiD3DShaderDeclaration* apDecl = 0, NiRefObject* apB = 0);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x008066D0 XB1.2.1 ? PC1.2 0x00815C40 PC1.1 0x008A41E0 PC1.0 0x008A36A0 XB1.0 ?.
    NiDeclareRTTI;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x008094D0 XB1.2.1 0x82722B60 PC1.2 0x008187E0 PC1.1 0x008A7000 PC1.0 0x008A64C0 XB1.0 ?.
    virtual bool SetupGeometry(NiGeometry* apGeometry);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x008066E0 XB1.2.1 0x82720BD8 PC1.2 0x00815C50 PC1.1 0x008A41F0 PC1.0 0x008A36B0 XB1.0 ?.
    virtual bool Initialize();
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x00809660 XB1.2.1 0x82722D08 PC1.2 0x00815AE0 PC1.1 0x008A7180 PC1.0 0x008A3550 XB1.0 ?.
    virtual void ReloadShaders();
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x00808DF0 XB1.2.1 0x827229A8 PC1.2 F0x0081A000 PC1.1 0x008A6990 PC1.0 0x008A5E50 XB1.0 ?.
    virtual void CreateConstantMaps();
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x00809050 XB1.2.1 0x827208C0 PC1.2 0x00818360 PC1.1 0x008A6BD0 PC1.0 0x008A6090 XB1.0 ?.
    virtual void ClearPassStages();
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x008649A0 XB1.2.1 0x8276E8D8 PC1.2 0x00873E00 PC1.1 0x0090BEC0 PC1.0 0x0090B9F0 XB1.0 ?.
    virtual bool LoadStagesAndPasses();
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x00807450 XB1.2.1 0x8271FFF0 PC1.2 0x008169C0 PC1.1 0x008A4FA0 PC1.0 0x008A4460 XB1.0 ?.
    virtual bool LoadVertexShaders();
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x00808190 XB1.2.1 0x827221A8 PC1.2 0x00817700 PC1.1 0x008A5D00 PC1.0 0x008A51C0 XB1.0 ?.
    virtual void LoadPixelShaders();
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x00864950 XB1.2.1 0x8276E838 PC1.2 0x00873DB0 PC1.1 0x0090BE80 PC1.0 0x0090B9B0 XB1.0 ?.
    virtual void PresetPasses();
    // Name & locals src: FNV PDB.
    // FUNCTION PC1.2.1 0x00864A60 XB1.2.1 0x8276E9A8 PC1.2 0x00873EC0 PC1.1 0x0090BF70 PC1.0 0x0090BAA0 XB1.0 ?.
    virtual void PresetADPasses_2x();
    // Name & locals src: FNV PDB.
    // FUNCTION PC1.2.1 0x00868910 XB1.2.1 0x82772DA0 PC1.2 0x00877D70 PC1.1 0x0090FFC0 PC1.0 0x0090FAF0 XB1.0 ?.
    virtual void PresetADTPasses_2x();
    // Name & locals src: FNV PDB.
    // FUNCTION PC1.2.1 0x0086CC90 XB1.2.1 0x82777858 PC1.2 0x0087C0F0 PC1.1 0x00914550 PC1.0 0x00914080 XB1.0 ?.
    virtual void PresetADTSPasses_2x();
    // Name & locals src: FNV PDB.
    // FUNCTION PC1.2.1 0x00870970 XB1.2.1 0x8277B9C8 PC1.2 0x0087FDD0 PC1.1 0x009183A0 PC1.0 0x00917ED0 XB1.0 ?.
    virtual void PresetDiffusePtPasses_2x();
    // Name & locals src: FNV PDB.
    // FUNCTION PC1.2.1 0x008717B0 XB1.2.1 0x8277C750 PC1.2 0x00880C10 PC1.1 0x009192C0 PC1.0 0x00918DF0 XB1.0 ?.
    virtual void PresetTexturePasses_2x();
    // Name & locals src: FNV PDB.
    // FUNCTION PC1.2.1 0x00871C30 XB1.2.1 0x8277CBB0 PC1.2 0x00881090 PC1.1 0x00919750 PC1.0 0x00919280 XB1.0 ?.
    virtual void PresetSpecularPasses_2x();
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x008067F0 XB1.2.1 0x82720D18 PC1.2 0x00815D60 PC1.1 0x008A42F0 PC1.0 0x008A37B0 XB1.0 ?.
    UInt32 UpdatePipeline(NiGeometry* apGeometry, const NiSkinInstance* apSkin, NiGeometryData::RendererData* apRendererData, const NiPropertyState* apState, const NiDynamicEffectState* apEffects, const NiTransform& arWorld, const NiBound& arWorldBound);
    // Name src: inferred.
    // FUNCTION PC1.2.1 0x008736F0 XB1.2.1 0x8277E7A0 PC1.2 0x00882B50 PC1.1 0x0091B380 PC1.0 0x0091AEB0 XB1.0 ?.
    void UpdatePipeline2x_AD2_Px(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apProperty);
    // Name src: inferred.
    // FUNCTION PC1.2.1 0x008738A0 XB1.2.1 ? PC1.2 0x00882D00 PC1.1 0x0091B520 PC1.0 0x0091B050 XB1.0 ?.
    void UpdatePipeline2x_AD2_GPx(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apProperty);
    // Name src: inferred.
    // FUNCTION PC1.2.1 0x00873AA0 XB1.2.1 0x8277E9E0 PC1.2 0x00882F00 PC1.1 0x0091B710 PC1.0 0x0091B240 XB1.0 ?.
    void UpdatePipeline2x_AD2_SPx(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apProperty);
    // Name src: inferred.
    // FUNCTION PC1.2.1 0x00873C50 XB1.2.1 0x8277EAF8 PC1.2 0x008830B0 PC1.1 0x0091B8B0 PC1.0 0x0091B3E0 XB1.0 ?.
    void UpdatePipeline2x_AD2_SGPx(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apProperty);
    // Name src: inferred.
    // FUNCTION PC1.2.1 0x00873E50 XB1.2.1 0x8277EC28 PC1.2 0x008832B0 PC1.1 0x0091BAA0 PC1.0 0x0091B5D0 XB1.0 ?.
    void UpdatePipeline2x_AD2_PxShp(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apProperty);
    // Name src: inferred.
    // FUNCTION PC1.2.1 0x00874090 XB1.2.1 0x8277ED70 PC1.2 0x008834F0 PC1.1 0x0091BCD0 PC1.0 0x0091B800 XB1.0 ?.
    void UpdatePipeline2x_AD2_GPxShp(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apProperty);
    // Name src: inferred.
    // FUNCTION PC1.2.1 0x00874310 XB1.2.1 0x8277EED0 PC1.2 0x00883770 PC1.1 0x0091BF30 PC1.0 0x0091BA60 XB1.0 ?.
    void UpdatePipeline2x_AD2_SPxShp(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apProperty);
    // Name src: inferred.
    // FUNCTION PC1.2.1 0x00874550 XB1.2.1 ? PC1.2 0x008839B0 PC1.1 0x0091C160 PC1.0 0x0091BC90 XB1.0 ?.
    void UpdatePipeline2x_AD2_SGPxShp(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apProperty);
    // Name src: inferred.
    // FUNCTION PC1.2.1 0x008747D0 XB1.2.1 ? PC1.2 0x00883C30 PC1.1 0x0091C3C0 PC1.0 0x0091BEF0 XB1.0 ?.
    void UpdatePipeline2x_AD3_Px(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apProperty);
    // Name src: inferred.
    // FUNCTION PC1.2.1 0x00874980 XB1.2.1 0x8277E8B0 PC1.2 0x00883DE0 PC1.1 0x0091C560 PC1.0 0x0091C090 XB1.0 ?.
    void UpdatePipeline2x_AD3_GPx(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apProperty);
    // Name src: inferred.
    // FUNCTION PC1.2.1 0x00874B80 XB1.2.1 0x8277F178 PC1.2 0x00883FE0 PC1.1 0x0091C750 PC1.0 0x0091C280 XB1.0 ?.
    void UpdatePipeline2x_AD3_SPx(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apProperty);
    // Name src: inferred.
    // FUNCTION PC1.2.1 0x00874D30 XB1.2.1 ? PC1.2 0x00884190 PC1.1 0x0091C8F0 PC1.0 0x0091C420 XB1.0 ?.
    void UpdatePipeline2x_AD3_SGPx(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apProperty);
    // Name src: inferred.
    // FUNCTION PC1.2.1 0x00874F30 XB1.2.1 ? PC1.2 0x00884390 PC1.1 0x0091CAE0 PC1.0 0x0091C610 XB1.0 ?.
    void UpdatePipeline2x_AD3_PxShp(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apProperty);
    // Name src: inferred.
    // FUNCTION PC1.2.1 0x00875170 XB1.2.1 ? PC1.2 0x008845D0 PC1.1 0x0091CD10 PC1.0 0x0091C840 XB1.0 ?.
    void UpdatePipeline2x_AD3_GPxShp(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apProperty);
    // Name src: inferred.
    // FUNCTION PC1.2.1 0x008753F0 XB1.2.1 ? PC1.2 0x00884850 PC1.1 0x0091CF70 PC1.0 0x0091CAA0 XB1.0 ?.
    void UpdatePipeline2x_AD3_SPxShp(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apProperty);
    // Name src: inferred.
    // FUNCTION PC1.2.1 0x00875630 XB1.2.1 ? PC1.2 0x00884A90 PC1.1 0x0091D1A0 PC1.0 0x0091CCD0 XB1.0 ?.
    void UpdatePipeline2x_AD3_SGPxShp(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apProperty);
    // Name src: inferred.
    // FUNCTION PC1.2.1 0x008758B0 XB1.2.1 ? PC1.2 0x00884D10 PC1.1 0x0091D400 PC1.0 0x0091CF30 XB1.0 ?.
    void UpdatePipeline2x_ADT_Px(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apProperty);
    // Name src: inferred.
    // FUNCTION PC1.2.1 0x00875A10 XB1.2.1 0x8277FC58 PC1.2 0x00884E70 PC1.1 0x0091D550 PC1.0 0x0091D080 XB1.0 ?.
    void UpdatePipeline2x_ADT_GPx(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apProperty);
    // Name src: inferred.
    // FUNCTION PC1.2.1 0x00875BD0 XB1.2.1 0x8277FB58 PC1.2 0x00885030 PC1.1 0x0091D700 PC1.0 0x0091D230 XB1.0 ?.
    void UpdatePipeline2x_ADT_SPx(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apProperty);
    // Name src: inferred.
    // FUNCTION PC1.2.1 0x00875D30 XB1.2.1 0x8277FE70 PC1.2 0x00885190 PC1.1 0x0091D850 PC1.0 0x0091D380 XB1.0 ?.
    void UpdatePipeline2x_ADT_SGPx(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apProperty);
    // Name src: inferred.
    // FUNCTION PC1.2.1 0x00875EF0 XB1.2.1 0x8277FF88 PC1.2 0x00885350 PC1.1 0x0091DA00 PC1.0 0x0091D530 XB1.0 ?.
    void UpdatePipeline2x_ADT_PxShp(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apProperty);
    // Name src: inferred.
    // FUNCTION PC1.2.1 0x008760F0 XB1.2.1 0x827800B8 PC1.2 0x00885550 PC1.1 0x0091DBF0 PC1.0 0x0091D720 XB1.0 ?.
    void UpdatePipeline2x_ADT_GPxShp(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apProperty);
    // Name src: inferred.
    // FUNCTION PC1.2.1 0x00876340 XB1.2.1 0x82780200 PC1.2 0x008857A0 PC1.1 0x0091DE10 PC1.0 0x0091D940 XB1.0 ?.
    void UpdatePipeline2x_ADT_SPxShp(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apProperty);
    // Name src: inferred.
    // FUNCTION PC1.2.1 0x00876540 XB1.2.1 0x82780330 PC1.2 0x008859A0 PC1.1 0x0091E000 PC1.0 0x0091DB30 XB1.0 ?.
    void UpdatePipeline2x_ADT_SGPxShp(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apProperty);
    // Name src: inferred.
    // FUNCTION PC1.2.1 0x00876790 XB1.2.1 0x82780478 PC1.2 0x00885BF0 PC1.1 0x0091E220 PC1.0 0x0091DD50 XB1.0 ?.
    void UpdatePipeline2x_ADT2_Px(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apProperty);
    // Name src: inferred.
    // FUNCTION PC1.2.1 0x00876940 XB1.2.1 0x82780590 PC1.2 0x00885DA0 PC1.1 0x0091E3C0 PC1.0 0x0091DEF0 XB1.0 ?.
    void UpdatePipeline2x_ADT2_GPx(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apProperty);
    // Name src: inferred.
    // FUNCTION PC1.2.1 0x00876B40 XB1.2.1 ? PC1.2 0x00885FA0 PC1.1 0x0091E5B0 PC1.0 0x0091E0E0 XB1.0 ?.
    void UpdatePipeline2x_ADT2_SPx(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apProperty);
    // Name src: inferred.
    // FUNCTION PC1.2.1 0x00876CF0 XB1.2.1 ? PC1.2 0x00886150 PC1.1 0x0091E750 PC1.0 0x0091E280 XB1.0 ?.
    void UpdatePipeline2x_ADT2_SGPx(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apProperty);
    // Name src: inferred.
    // FUNCTION PC1.2.1 0x00876EF0 XB1.2.1 0x82780908 PC1.2 0x00886350 PC1.1 0x0091E940 PC1.0 0x0091E470 XB1.0 ?.
    void UpdatePipeline2x_ADT2_PxShp(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apProperty);
    // Name src: inferred.
    // FUNCTION PC1.2.1 0x00877130 XB1.2.1 ? PC1.2 0x00886590 PC1.1 0x0091EB70 PC1.0 0x0091E6A0 XB1.0 ?.
    void UpdatePipeline2x_ADT2_GPxShp(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apProperty);
    // Name src: inferred.
    // FUNCTION PC1.2.1 0x008773B0 XB1.2.1 ? PC1.2 0x00886810 PC1.1 0x0091EDD0 PC1.0 0x0091E900 XB1.0 ?.
    void UpdatePipeline2x_ADT2_SPxShp(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apProperty);
    // Name src: inferred.
    // FUNCTION PC1.2.1 0x008775F0 XB1.2.1 ? PC1.2 0x00886A50 PC1.1 0x0091F000 PC1.0 0x0091EB30 XB1.0 ?.
    void UpdatePipeline2x_ADT2_SGPxShp(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apProperty);
    // Name src: inferred.
    // FUNCTION PC1.2.1 0x00877870 XB1.2.1 ? PC1.2 0x00886CD0 PC1.1 0x0091F260 PC1.0 0x0091ED90 XB1.0 ?.
    void UpdatePipeline2x_ADTS_Px(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apProperty);
    // Name src: inferred.
    // FUNCTION PC1.2.1 0x00877A20 XB1.2.1 ? PC1.2 0x00886E80 PC1.1 0x0091F400 PC1.0 0x0091EF30 XB1.0 ?.
    void UpdatePipeline2x_ADTS_GPx(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apProperty);
    // Name src: inferred.
    // FUNCTION PC1.2.1 0x00877C30 XB1.2.1 ? PC1.2 0x00887090 PC1.1 0x0091F5F0 PC1.0 0x0091F120 XB1.0 ?.
    void UpdatePipeline2x_ADTS_SPx(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apProperty);
    // Name src: inferred.
    // FUNCTION PC1.2.1 0x00877DE0 XB1.2.1 ? PC1.2 0x00887240 PC1.1 0x0091F790 PC1.0 0x0091F2C0 XB1.0 ?.
    void UpdatePipeline2x_ADTS_SGPx(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apProperty);
    // Name src: inferred.
    // FUNCTION PC1.2.1 0x00877FF0 XB1.2.1 ? PC1.2 0x00887450 PC1.1 0x0091F980 PC1.0 0x0091F4B0 XB1.0 ?.
    void UpdatePipeline2x_ADTS_PxShp(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apProperty);
    // Name src: inferred.
    // FUNCTION PC1.2.1 0x00878240 XB1.2.1 ? PC1.2 0x008876A0 PC1.1 0x0091FBB0 PC1.0 0x0091F6E0 XB1.0 ?.
    void UpdatePipeline2x_ADTS_GPxShp(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apProperty);
    // Name src: inferred.
    // FUNCTION PC1.2.1 0x008784C0 XB1.2.1 ? PC1.2 0x00887920 PC1.1 0x0091FE20 PC1.0 0x0091F950 XB1.0 ?.
    void UpdatePipeline2x_ADTS_SPxShp(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apProperty);
    // Name src: inferred.
    // FUNCTION PC1.2.1 0x00878710 XB1.2.1 ? PC1.2 0x00887B70 PC1.1 0x00920050 PC1.0 0x0091FB80 XB1.0 ?.
    void UpdatePipeline2x_ADTS_SGPxShp(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apProperty);
    // Name src: inferred.
    // FUNCTION PC1.2.1 0x00878990 XB1.2.1 0x82781C88 PC1.2 0x00887DF0 PC1.1 0x009202C0 PC1.0 0x0091FDF0 XB1.0 ?.
    void UpdatePipeline2x_ADTS2_Px(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apProperty);
    // Name src: inferred.
    // FUNCTION PC1.2.1 0x00878B40 XB1.2.1 0x82781DA0 PC1.2 0x00887FA0 PC1.1 0x00920460 PC1.0 0x0091FF90 XB1.0 ?.
    void UpdatePipeline2x_ADTS2_GPx(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apProperty);
    // Name src: inferred.
    // FUNCTION PC1.2.1 0x00878D50 XB1.2.1 0x82781C88 PC1.2 0x008881B0 PC1.1 0x00920650 PC1.0 0x00920180 XB1.0 ?.
    void UpdatePipeline2x_ADTS2_SPx(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apProperty);
    // Name src: inferred.
    // FUNCTION PC1.2.1 0x00878F00 XB1.2.1 0x82781DA0 PC1.2 0x00888360 PC1.1 0x009207F0 PC1.0 0x00920320 XB1.0 ?.
    void UpdatePipeline2x_ADTS2_SGPx(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apProperty);
    // Name src: inferred.
    // FUNCTION PC1.2.1 0x00879110 XB1.2.1 0x82781ED8 PC1.2 0x00888570 PC1.1 0x009209E0 PC1.0 0x00920510 XB1.0 ?.
    void UpdatePipeline2x_ADTS2_PxShp(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apProperty);
    // Name src: inferred.
    // FUNCTION PC1.2.1 0x00879360 XB1.2.1 0x82782050 PC1.2 0x008887C0 PC1.1 0x00920C10 PC1.0 0x00920740 XB1.0 ?.
    void UpdatePipeline2x_ADTS2_GPxShp(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apProperty);
    // Name src: inferred.
    // FUNCTION PC1.2.1 0x008795E0 XB1.2.1 0x827821E8 PC1.2 0x00888A40 PC1.1 0x00920E80 PC1.0 0x009209B0 XB1.0 ?.
    void UpdatePipeline2x_ADTS2_SPxShp(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apProperty);
    // Name src: inferred.
    // FUNCTION PC1.2.1 0x00879830 XB1.2.1 0x82782360 PC1.2 0x00888C90 PC1.1 0x009210B0 PC1.0 0x00920BE0 XB1.0 ?.
    void UpdatePipeline2x_ADTS2_SGPxShp(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apProperty);
    // Name src: inferred.
    // FUNCTION PC1.2.1 0x00879AB0 XB1.2.1 0x827824F8 PC1.2 0x00888F10 PC1.1 0x00921320 PC1.0 0x00920E50 XB1.0 ?.
    void UpdatePipeline2x_DIFFUSEPT2_Px(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apProperty);
    // Name src: inferred.
    // FUNCTION PC1.2.1 0x00879C40 XB1.2.1 0x827825E8 PC1.2 0x008890A0 PC1.1 0x009214A0 PC1.0 0x00920FD0 XB1.0 ?.
    void UpdatePipeline2x_DIFFUSEPT2_SPx(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apProperty);
    // Name src: inferred.
    // FUNCTION PC1.2.1 0x00879DD0 XB1.2.1 0x827826D8 PC1.2 0x00889230 PC1.1 0x00921620 PC1.0 0x00921150 XB1.0 ?.
    void UpdatePipeline2x_DIFFUSEPT3_Px(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apProperty);
    // Name src: inferred.
    // FUNCTION PC1.2.1 0x00879F60 XB1.2.1 0x827827C8 PC1.2 0x008893C0 PC1.1 0x009217A0 PC1.0 0x009212D0 XB1.0 ?.
    void UpdatePipeline2x_DIFFUSEPT3_SPx(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apProperty);
    // Name src: inferred.
    // FUNCTION PC1.2.1 0x0087A0F0 XB1.2.1 ? PC1.2 0x00889550 PC1.1 0x00921920 PC1.0 0x00921450 XB1.0 ?.
    void UpdatePipeline2x_TEXTURE_Px(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apProperty);
    // Name src: inferred.
    // FUNCTION PC1.2.1 0x0087A1E0 XB1.2.1 0x827828B8 PC1.2 0x00889640 PC1.1 0x00921A00 PC1.0 0x00921530 XB1.0 ?.
    void UpdatePipeline2x_TEXTURE_SPx(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apProperty);
    // Name src: inferred.
    // FUNCTION PC1.2.1 0x0087A2D0 XB1.2.1 0x82782A18 PC1.2 0x00889730 PC1.1 0x00921AE0 PC1.0 0x00921610 XB1.0 ?.
    void UpdatePipeline2x_SPECULARDIR_Px(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apProperty);
    // Name src: inferred.
    // FUNCTION PC1.2.1 0x0087A420 XB1.2.1 0x82782B10 PC1.2 0x00889880 PC1.1 0x00921C20 PC1.0 0x00921750 XB1.0 ?.
    void UpdatePipeline2x_SPECULARDIR_SPx(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apProperty);
    // Name src: inferred.
    // FUNCTION PC1.2.1 0x0087A570 XB1.2.1 0x82782C08 PC1.2 0x008899D0 PC1.1 0x00921D60 PC1.0 0x00921890 XB1.0 ?.
    void UpdatePipeline2x_SPECULARDIR_PxShp(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apProperty);
    // Name src: inferred.
    // FUNCTION PC1.2.1 0x0087A750 XB1.2.1 0x82782D30 PC1.2 0x00889BB0 PC1.1 0x00921F30 PC1.0 0x00921A60 XB1.0 ?.
    void UpdatePipeline2x_SPECULARDIR_SPxShp(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apProperty);
    // Name src: inferred.
    // FUNCTION PC1.2.1 0x0087A930 XB1.2.1 0x82782E58 PC1.2 0x00889D90 PC1.1 0x00922100 PC1.0 0x00921C30 XB1.0 ?.
    void UpdatePipeline2x_SPECULARPT_Px(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apProperty);
    // Name src: inferred.
    // FUNCTION PC1.2.1 0x0087AAC0 XB1.2.1 0x82782F68 PC1.2 0x00889F20 PC1.1 0x00922290 PC1.0 0x00921DC0 XB1.0 ?.
    void UpdatePipeline2x_SPECULARPT_SPx(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apProperty);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x008067A0 XB1.2.1 0x8271FF68 PC1.2 0x00815D10 PC1.1 0x008A42A0 PC1.0 0x008A3760 XB1.0 ?.
    virtual void RecreateRendererData();
    // FUNCTION PC1.2.1 0x00806590 XB1.2.1 0x827209B8 PC1.2 0x00815B00 PC1.1 0x008A40B0 PC1.0 0x008A3570 XB1.0 ?.
    virtual ~ParallaxShader();

    NiPointer<NiD3DVertexShader> apkVertexShaders[0x24]; // 9C. Name src: inferred
    NiPointer<NiD3DPixelShader> apkPixelShaders[0x1E]; // 12C. Name src: inferred
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x0073FD50 XB1.2.1 ? PC1.2 F0x004A5520 PC1.1 F0x0081E460 PC1.0 F0x00632E30 XB1.0 ?.
    virtual SInt32 GetShaderType();
};

extern UInt32 g_auiPassKey[0x1A4];

extern UInt32 g_auiPassValue[0x1A4];

extern NiD3DPassPtr g_aspParallaxPasses[60];

#endif
