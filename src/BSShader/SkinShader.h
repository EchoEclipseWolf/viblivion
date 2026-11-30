// File src: FNV PDB (d:/_fallout3/platforms/common/code/bsshader/skinshader.h).
#ifndef GAMEBRYO_SKINSHADER_H
#define GAMEBRYO_SKINSHADER_H

#include "BSShader/BSShaderManager.h"
#include "BSShader/ShadowLightShader.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DShaderProgram.h"
#include "Types.h"

// Type location src: FNV PDB.
// CLASS SkinShader. Name src: EXE
class SkinShader : public ShadowLightShader
{
public:
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x0080AE90 XB1.2.1 0x82724928 PC1.2 0x0081A3E0 PC1.1 0x008A8C80 PC1.0 0x008A8130 XB1.0 ?.
    static BSShaderManager::SDInfo* CreateShader();
    // Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x0080AD40 XB1.2.1 0x82723640 PC1.2 0x0081A290 PC1.1 0x008A8B40 PC1.0 0x008A7FF0 XB1.0 ?.
    SkinShader(NiD3DShaderDeclaration* apDecl = 0, NiRefObject* apB = 0);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x008097C0 XB1.2.1 0x827236D8 PC1.2 0x00818AB0 PC1.1 0x008A72D0 PC1.0 0x008A6770 XB1.0 ?.
    NiDeclareRTTI;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x008097D0 XB1.2.1 0x82723908 PC1.2 0x00818AC0 PC1.1 0x008A72E0 PC1.0 0x008A6790 XB1.0 ?.
    virtual bool Initialize();
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 F0x00808DF0 XB1.2.1 ? PC1.2 0x0081A000 PC1.1 0x008A88D0 PC1.0 0x008A7D80 XB1.0 ?.
    virtual void CreateConstantMaps();
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x0080AD10 XB1.2.1 0x827235F0 PC1.2 0x0081A260 PC1.1 0x008A8B10 PC1.0 0x008A7FC0 XB1.0 ?.
    virtual void ClearPassStages();
    // Name & locals src: FNV PDB.
    // FUNCTION PC1.2.1 0x0087AD10 XB1.2.1 0x82783148 PC1.2 0x0088A170 PC1.1 0x009224D0 PC1.0 0x00922000 XB1.0 ?.
    virtual void PresetPasses();
    // FUNCTION PC1.2.1 0x0080B190 XB1.2.1 0x82724D68 PC1.2 F0x007E0D00 PC1.1 0x008A8F40 PC1.0 0x008A83F0 XB1.0 ?.
    virtual bool SetupGeometry(NiGeometry* apGeometry);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x008098E0 XB1.2.1 0x82723A48 PC1.2 0x00818BD0 PC1.1 0x008A73E0 PC1.0 0x008A6890 XB1.0 ?.
    UInt32 UpdatePipeline(NiGeometry* apGeometry, const NiSkinInstance* apSkin, NiGeometryData::RendererData* apRendererData, const NiPropertyState* apState, const NiDynamicEffectState* apEffects, const NiTransform& arWorld, const NiBound& arWorldBound);
    // Name src: inferred.
    // FUNCTION PC1.2.1 0x0087FA20 XB1.2.1 0x82788600 PC1.2 0x0088EE80 PC1.1 0x009273C0 PC1.0 0x00926EF0 XB1.0 ?.
    void UpdatePipeline2x_AD2_Fg(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apProperty);
    // Name src: inferred.
    // FUNCTION PC1.2.1 0x0087FBD0 XB1.2.1 ? PC1.2 0x0088F030 PC1.1 0x00927560 PC1.0 0x00927090 XB1.0 ?.
    void UpdatePipeline2x_AD2_SFg(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apProperty);
    // Name src: inferred.
    // FUNCTION PC1.2.1 0x0087FD80 XB1.2.1 ? PC1.2 0x0088F1E0 PC1.1 0x00927700 PC1.0 0x00927230 XB1.0 ?.
    void UpdatePipeline2x_AD2_FgShp(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apProperty);
    // Name src: inferred.
    // FUNCTION PC1.2.1 0x0087FFC0 XB1.2.1 ? PC1.2 0x0088F420 PC1.1 0x00927930 PC1.0 0x00927460 XB1.0 ?.
    void UpdatePipeline2x_AD2_SFgShp(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apProperty);
    // Name src: inferred.
    // FUNCTION PC1.2.1 0x00880200 XB1.2.1 0x82788710 PC1.2 0x0088F660 PC1.1 0x00927B60 PC1.0 0x00927690 XB1.0 ?.
    void UpdatePipeline2x_AD3_Fg(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apProperty);
    // Name src: inferred.
    // FUNCTION PC1.2.1 0x008803B0 XB1.2.1 0x82788AB8 PC1.2 0x0088F810 PC1.1 0x00927D00 PC1.0 0x00927830 XB1.0 ?.
    void UpdatePipeline2x_AD3_SFg(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apProperty);
    // Name src: inferred.
    // FUNCTION PC1.2.1 0x00880560 XB1.2.1 0x82788CE8 PC1.2 0x0088F9C0 PC1.1 0x00927EA0 PC1.0 0x009279D0 XB1.0 ?.
    void UpdatePipeline2x_AD3_FgShp(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apProperty);
    // Name src: inferred.
    // FUNCTION PC1.2.1 0x008807A0 XB1.2.1 0x82788E30 PC1.2 0x0088FC00 PC1.1 0x009280D0 PC1.0 0x00927C00 XB1.0 ?.
    void UpdatePipeline2x_AD3_SFgShp(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apProperty);
    // Name src: inferred.
    // FUNCTION PC1.2.1 0x008809E0 XB1.2.1 0x82788F78 PC1.2 0x0088FE40 PC1.1 0x00928300 PC1.0 0x00927E30 XB1.0 ?.
    void UpdatePipeline2x_ADT_Fg(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apProperty);
    // Name src: inferred.
    // FUNCTION PC1.2.1 0x00880C00 XB1.2.1 0x827890C8 PC1.2 0x00890060 PC1.1 0x00928510 PC1.0 0x00928040 XB1.0 ?.
    void UpdatePipeline2x_ADT_SFg(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apProperty);
    // Name src: inferred.
    // FUNCTION PC1.2.1 0x00880E20 XB1.2.1 0x82789218 PC1.2 0x00890280 PC1.1 0x00928720 PC1.0 0x00928250 XB1.0 ?.
    void UpdatePipeline2x_ADT_FgShp(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apProperty);
    // Name src: inferred.
    // FUNCTION PC1.2.1 0x008810E0 XB1.2.1 0x82789398 PC1.2 0x00890540 PC1.1 0x009289C0 PC1.0 0x009284F0 XB1.0 ?.
    void UpdatePipeline2x_ADT_SFgShp(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apProperty);
    // Name src: inferred.
    // FUNCTION PC1.2.1 0x008813A0 XB1.2.1 0x82789518 PC1.2 0x00890800 PC1.1 0x00928C60 PC1.0 0x00928790 XB1.0 ?.
    void UpdatePipeline2x_ADT2_Fg(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apProperty);
    // Name src: inferred.
    // FUNCTION PC1.2.1 0x00881610 XB1.2.1 0x82789680 PC1.2 0x00890A70 PC1.1 0x00928EB0 PC1.0 0x009289E0 XB1.0 ?.
    void UpdatePipeline2x_ADT2_SFg(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apProperty);
    // Name src: inferred.
    // FUNCTION PC1.2.1 0x00881880 XB1.2.1 0x827897E8 PC1.2 0x00890CE0 PC1.1 0x00929100 PC1.0 0x00928C30 XB1.0 ?.
    void UpdatePipeline2x_ADT2_FgShp(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apProperty);
    // Name src: inferred.
    // FUNCTION PC1.2.1 0x00881B80 XB1.2.1 0x82789980 PC1.2 0x00890FE0 PC1.1 0x009293F0 PC1.0 0x00928F20 XB1.0 ?.
    void UpdatePipeline2x_ADT2_SFgShp(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apProperty);
    // Name src: inferred.
    // FUNCTION PC1.2.1 0x00881E80 XB1.2.1 0x82789B18 PC1.2 0x008912E0 PC1.1 0x009296E0 PC1.0 0x00929210 XB1.0 ?.
    void UpdatePipeline2x_DIFFUSEPT2_Fg(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apProperty);
    // Name src: inferred.
    // FUNCTION PC1.2.1 0x00881FD0 XB1.2.1 0x82789C00 PC1.2 0x00891430 PC1.1 0x00929830 PC1.0 0x00929360 XB1.0 ?.
    void UpdatePipeline2x_DIFFUSEPT2_SFg(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apProperty);
    // Name src: inferred.
    // FUNCTION PC1.2.1 0x00882120 XB1.2.1 0x82789CE8 PC1.2 0x00891580 PC1.1 0x00929980 PC1.0 0x009294B0 XB1.0 ?.
    void UpdatePipeline2x_DIFFUSEPT3_Fg(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apProperty);
    // Name src: inferred.
    // FUNCTION PC1.2.1 0x00882270 XB1.2.1 0x82789DD0 PC1.2 0x008916D0 PC1.1 0x00929AD0 PC1.0 0x00929600 XB1.0 ?.
    void UpdatePipeline2x_DIFFUSEPT3_SFg(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiPropertyState* apState, BSShaderProperty* apProperty);
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x0087AC50 XB1.2.1 0x82783078 PC1.2 0x0088A0B0 PC1.1 0x00922420 PC1.0 0x00921F50 XB1.0 ?.
    virtual bool LoadStagesAndPasses();
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x0080A180 XB1.2.1 0x82722DE0 PC1.2 0x00819470 PC1.1 0x008A7D60 PC1.0 0x008A7210 XB1.0 ?.
    virtual bool LoadVertexShaders();
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x00809890 XB1.2.1 0x82722D58 PC1.2 0x00818B80 PC1.1 0x008A7390 PC1.0 0x008A6840 XB1.0 ?.
    virtual void RecreateRendererData();
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x0080A940 XB1.2.1 0x82723318 PC1.2 0x00819C30 PC1.1 0x008A8540 PC1.0 0x008A79F0 XB1.0 ?.
    virtual void LoadPixelShaders();
    // FUNCTION PC1.2.1 0x00809680 XB1.2.1 0x827236E8 PC1.2 0x00818970 PC1.1 0x008A71A0 PC1.0 0x008A6640 XB1.0 ?.
    virtual ~SkinShader();

    NiPointer<NiD3DVertexShader> apkVertexShaders[0x14]; // 9C. Name src: inferred
    NiPointer<NiD3DPixelShader> apkPixelShaders[0x0A];   // EC. Name src: inferred
public:
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 F0x00809660 XB1.2.1 ? PC1.2 F0x00815AE0 PC1.1 F0x008A7180 PC1.0 F0x008A3550 XB1.0 ?.
    virtual void ReloadShaders();
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x0073DAA0 XB1.2.1 ? PC1.2 F0x00909940 PC1.1 F0x00418600 PC1.0 0x008A6780 XB1.0 ?.
    virtual SInt32 GetShaderType();
};

extern NiD3DPassPtr g_aspSkinPasses[20];

#endif
