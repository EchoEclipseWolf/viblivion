// File src: FNV PDB (d:/_fallout3/platforms/common/code/bsshader/lighting30shader.h).
#ifndef GAMEBRYO_LIGHTING30SHADER_H
#define GAMEBRYO_LIGHTING30SHADER_H

#include "BSShader/BSShader.h"
#include "BSShader/BSShaderManager.h"
#include "BSShader/TallGrassGroup.h"
#include "BSShader/DistantLODGroup.h"
#include "BSShader/BSTextureManager.h"
#include "BSShader/BSBatchRenderer.h"
#include "BSShader/BSShaderManager.h"
#include "BSShader/ShaderBuffer.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DShader.h"
#include "Types.h"

class NiD3DPass;

// Type location src: FNV PDB.
// CLASS Lighting30Shader. Name src: EXE
class Lighting30Shader : public BSShader
{
public:
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x007FC7D0 XB1.2.1 0x8271A1F0 PC1.2 0x0080BA50 PC1.1 0x0089CB60 PC1.0 0x0089BFE0 XB1.0 ?.
    static BSShaderManager::SDInfo* CreateShader();
    // Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x007FAC40 XB1.2.1 0x82718270 PC1.2 0x00809EC0 PC1.1 0x0089AF20 PC1.0 0x0089A3A0 XB1.0 ?.
    Lighting30Shader(NiRefObject* apRef8C = 0, NiRefObject* apRef90 = 0, NiRefObject* apRef94 = 0, NiRefObject* apRef98 = 0);
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x007FECF0 XB1.2.1 0x827180B0 PC1.2 0x0080DF70 PC1.1 0x0089F240 PC1.0 0x0089E6C0 XB1.0 ?.
    virtual void ClearPassStages();
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x007FAF00 XB1.2.1 ? PC1.2 0x0080A180 PC1.1 0x0089B1C0 PC1.0 0x0089A640 XB1.0 ?.
    NiDeclareRTTI;
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x007FAAB0 XB1.2.1 0x82716D78 PC1.2 0x00809D30 PC1.1 0x0089AD50 PC1.0 0x0089A1D0 XB1.0 ?.
    virtual void ReloadShaders();
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x007FF350 XB1.2.1 0x8271BB68 PC1.2 0x0080E5D0 PC1.1 0x0089F950 PC1.0 0x0089EDD0 XB1.0 ?.
    virtual bool SetupGeometry(NiGeometry* apGeometry);
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x007FCC80 XB1.2.1 0x8271A850 PC1.2 0x0080BF00 PC1.1 0x0089CFC0 PC1.0 0x0089C440 XB1.0 ?.
    virtual void CreateConstantMaps();
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 F0x007FAA90 XB1.2.1 ? PC1.2 F0x0081A6F0 PC1.1 F0x008A9080 PC1.0 F0x008927C0 XB1.0 ?.
    virtual void LoadShaders();
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x007FD560 XB1.2.1 0x82716F30 PC1.2 0x0080C7E0 PC1.1 0x0089DA50 PC1.0 0x0089CED0 XB1.0 ?.
    virtual bool LoadVertexShaders();
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x007FDDE0 XB1.2.1 0x82717648 PC1.2 0x0080D060 PC1.1 0x0089E2B0 PC1.0 0x0089D730 XB1.0 ?.
    virtual void LoadPixelShaders();
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x007FEC30 XB1.2.1 0x8271B300 PC1.2 0x0080DEB0 PC1.1 0x0089F190 PC1.0 0x0089E610 XB1.0 ?.
    virtual bool LoadStagesAndPasses();
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x007FB250 XB1.2.1 0x82718948 PC1.2 0x0080A4D0 PC1.1 0x0089B4E0 PC1.0 0x0089A960 XB1.0 ?.
    virtual bool Initialize();
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x007FB470 XB1.2.1 0x82718BB8 PC1.2 0x0080A6F0 PC1.1 0x0089B6E0 PC1.0 0x0089AB60 XB1.0 ?.
    virtual UInt32 PreProcessPipeline(NiGeometry* apGeometry, const NiSkinInstance* apSkin, NiGeometryData::RendererData* apRendererData, const NiPropertyState* apState, const NiDynamicEffectState* apEffects, const NiTransform& arWorld, const NiBound& arWorldBound);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x007FF4A0 XB1.2.1 0x8271BC80 PC1.2 0x0080E720 PC1.1 0x0089FA80 PC1.0 0x0089EF00 XB1.0 ?.
    virtual UInt32 UpdatePipeline(NiGeometry* apGeometry, const NiSkinInstance* apSkin, NiGeometryData::RendererData* apRendererData, const NiPropertyState* apState, const NiDynamicEffectState* apEffects, const NiTransform& arWorld, const NiBound& arWorldBound);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x007FB6F0 XB1.2.1 0x82718F78 PC1.2 0x0080A970 PC1.1 0x0089B980 PC1.0 0x0089AE00 XB1.0 ?.
    virtual UInt32 SetupTransformations(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiSkinPartition::Partition* apPartition, NiGeometryData::RendererData* apRendererData, const NiPropertyState* apState, const NiDynamicEffectState* apEffects, const NiTransform& arWorld, const NiBound& arWorldBound);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x007FB400 XB1.2.1 0x82718B20 PC1.2 0x0080A680 PC1.1 0x0089B680 PC1.0 0x0089AB00 XB1.0 ?.
    virtual UInt32 SetupRenderingPass(NiGeometry* apGeometry, const NiSkinInstance* apSkin, NiGeometryData::RendererData* apRendererData, const NiPropertyState* apState, const NiDynamicEffectState* apEffects, const NiTransform& arWorld, const NiBound& arWorldBound);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x007FB390 XB1.2.1 ? PC1.2 0x0080A610 PC1.1 0x0089B610 PC1.0 0x0089AA90 XB1.0 ?.
    virtual void RecreateRendererData();
    // Sets up the shadow-mask pass textures and render states.
    // Name & args src: FNV PDB.
    // FUNCTION PC1.2.1 0x007FED20 XB1.2.1 0x8271B3C8 PC1.2 0x0080DFA0 PC1.1 0x0089F270 PC1.0 0x0089E6F0 XB1.0 ?.
    void UpdatePipelineTexEffect(BSShaderPPLightingProperty* apSource, NiD3DPass* apPass);
    // Builds the depth pass of the lighting shader.
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x007FF080 XB1.2.1 0x8271B7E8 PC1.2 0x0080E300 PC1.1 0x0089F630 PC1.0 0x0089EAB0 XB1.0 ?.
    UInt32 UpdateDepthMap(BSShaderPPLightingProperty* apSource, UInt32 auiType, const NiPropertyState* apArgs);
    // Rebuilds the lighting passes after slot 2A.
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x0085E660 XB1.2.1 0x82766FD0 PC1.2 0x0086DA90 PC1.1 0x00905D60 PC1.0 0x00905840 XB1.0 ?.
    void PresetStages();
    // Pass creation helpers.
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x00862B40 XB1.2.1 0x8276BE50 PC1.2 0x00871F70 PC1.1 0x0090A2E0 PC1.0 0x00909DC0 XB1.0 ?.
    NiD3DPass* UpdatePass(UInt32 auiType, void* apSource, bool abFlag);
    // Copies the fog and parallax constants of a geometry for the depth passes.
    // Name & args src: FNV PDB.
    // FUNCTION PC1.2.1 0x007FEE40 XB1.2.1 0x8271B548 PC1.2 0x0080E0C0 PC1.1 0x0089F3D0 PC1.0 0x0089E850 XB1.0 ?.
    void UpdateTexEffectConstants(NiGeometry* apGeometry, BSShaderProperty* apBSSProp, NiD3DPass* apPass);
    // Releases the stage textures of apTable from auiStart on.
    // Name & args src: FNV PDB.
    // FUNCTION PC1.2.1 0x00862600 XB1.2.1 0x8276B838 PC1.2 0x00871A30 PC1.1 0x00909D70 PC1.0 0x00909850 XB1.0 ?.
    void ClearUnusedStages(NiD3DPass* apPass, UInt32 auiFirstUnusedStage);
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x00862AD0 XB1.2.1 ? PC1.2 0x00871F00 PC1.1 0x0090A230 PC1.0 0x00909D10 XB1.0 ?.
    void SetPixelShader(NiD3DPass* apOwner, SInt32 aiLevel, UInt32 auiIndex);
    // Name & args src: FNV PDB.
    // FUNCTION PC1.2.1 0x00862660 XB1.2.1 0x8276B9C8 PC1.2 0x00871A90 PC1.1 0x00909DD0 PC1.0 0x009098B0 XB1.0 ?.
    void SetEnvironmentMap(NiD3DPass* apPass, void* apL30Prop, SInt32 auiPass);
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x00862730 XB1.2.1 ? PC1.2 0x00871B60 PC1.1 0x00909EA0 PC1.0 0x00909980 XB1.0 ?.
    void SetNormalMap(NiD3DPass* apPass, BSShaderPPLightingProperty* apL30Prop, UInt32 auiStageNum);
    // Name src: inferred.
    // FUNCTION PC1.2.1 0x008627C0 XB1.2.1 ? PC1.2 0x00871BF0 PC1.1 0x00909F30 PC1.0 0x00909A10 XB1.0 ?.
    float SetupDecalProjections(BSShaderLightingProperty* apOwner);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x007FAF10 XB1.2.1 0x827183C8 PC1.2 0x0080A190 PC1.1 0x0089B1D0 PC1.0 0x0089A650 XB1.0 ?.
    virtual SInt32 GetShaderType();
    // FUNCTION PC1.2.1 0x007FAF20 XB1.2.1 0x827183D0 PC1.2 0x0080A1A0 PC1.1 0x0089B1E0 PC1.0 0x0089A660 XB1.0 ?.
    virtual ~Lighting30Shader();

    NiPointer<NiD3DShaderConstantMap> spTexEffectPConstantMap; // 7C. Name src: FNV PDB
    NiPointer<NiD3DShaderConstantMap> spTexEffectVConstantMap; // 80. Name src: FNV PDB
    NiPointer<NiD3DShaderConstantMap> spDefaultPixelConstantMap; // 84. Name src: FNV PDB
    NiPointer<NiD3DShaderConstantMap> spDefaultVertexConstantMap; // 88. Name src: FNV PDB
    NiPointer<NiRefObject> spShaderDecl; // 8C. Name src: FNV PDB
    NiPointer<NiRefObject> spSkinnedShaderDecl; // 90. Name src: FNV PDB
    NiPointer<NiRefObject> spShaderDeclVC; // 94. Name src: FNV PDB
    NiPointer<NiRefObject> spSkinnedShaderDeclVC; // 98. Name src: FNV PDB
    NiD3DShaderConstantMapEntry* pkConstantGroup; // 9C "ConstantGroup" pixel constant entry. Name src: inferred
    // Updates the sun and glow constants for the 0x156..0x158 constant ids.
    // Name src: inferred.
    // FUNCTION PC1.2.1 0x007FAB60 XB1.2.1 0x82718100 PC1.2 0x00809DE0 PC1.1 0x0089AE20 PC1.0 0x0089A2A0 XB1.0 ?.
    void UpdateSkyConstants(class BSShaderPPLightingProperty* apLight, const class NiMaterialProperty* apMaterial, UInt32 auiId);
    // Name & args src: FNV PDB.
    // FUNCTION PC1.2.1 0x007FD260 XB1.2.1 0x8271AFD0 PC1.2 0x0080C4E0 PC1.1 0x0089D750 PC1.0 0x0089CBD0 XB1.0 ?.
    static void EnableConstantsForPass(UInt16 auiPassEnum, bool abAlphaPass);
    // Name & args src: FNV PDB.
    // FUNCTION PC1.2.1 F0x0060D0A0 XB1.2.1 ? PC1.2 F0x009569D0 PC1.1 F0x005287E0 PC1.0 F0x00463110 XB1.0 ?.
    static void DisableNonVolatileConstantsForPass(UInt32 auiPassEnum);
    // GLOBAL PC1.2.1 0x00B47288 XB1.2.1 ? PC1.2 0x00BA2E08 PC1.1 0x00B6D2F8 PC1.0 0x00B53670 XB1.0 ?. Name src: FNV PDB
    static NiPointer<NiD3DVertexShader> spVertexShader[32];
    // GLOBAL PC1.2.1 0x00B473D0 XB1.2.1 ? PC1.2 0x00BA2F50 PC1.1 0x00B6D378 PC1.0 0x00B536F0 XB1.0 ?. Name src: FNV PDB
    static NiD3DPassPtr spPass[54];
    // GLOBAL PC1.2.1 0x00B46B98 XB1.2.1 ? PC1.2 0x00BA2718 PC1.1 0x00B6D060 PC1.0 0x00B533D8 XB1.0 ?. Name src: FNV PDB
    static NiPointer<NiD3DShaderConstantMapEntry> pVertexConstantMapEntry[33];
    // GLOBAL PC1.2.1 0x00B46CC8 XB1.2.1 ? PC1.2 0x00BA2848 PC1.1 0x00B6D0E8 PC1.0 0x00B53460 XB1.0 ?. Name src: FNV PDB
    static NiColorA pVSConstant[33];
    // GLOBAL PC1.2.1 0x00B46F78 XB1.2.1 ? PC1.2 0x00BA2AF8 PC1.1 0x00B6CBE0 PC1.0 0x00B52F58 XB1.0 ?. Name src: FNV PDB
    static NiColorA pPSConstant[49];
    // GLOBAL PC1.2.1 0x00B46964 XB1.2.1 ? PC1.2 0x00BA24E4 PC1.1 0x00B6C90C PC1.0 0x00B52C84 XB1.0 ?. Name src: FNV PDB
    static bool bVSConstantEnable[33];
    // Per-pass masks of the vertex / pixel constants each lighting pass uses.
    // GLOBAL PC1.2.1 0x00B46988 XB1.2.1 ? PC1.2 0x00BA2508 PC1.1 0x00B6C930 PC1.0 0x00B52CA8 XB1.0 ?. Name src: FNV PDB
    static UInt32 ulVertexConstantFlags[54];
    // GLOBAL PC1.2.1 0x00B46A60 XB1.2.1 ? PC1.2 0x00BA25E0 PC1.1 0x00B6CA08 PC1.0 0x00B52D80 XB1.0 ?. Name src: FNV PDB
    static UInt32 ulPixelConstantFlags[54];
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x007FAAD0 XB1.2.1 ? PC1.2 0x00809D50 PC1.1 0x0089AD70 PC1.0 0x0089A1F0 XB1.0 ?.
    static void SetLightData(UInt32 uiIndex, NiColorA kValue);
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x007FAB00 XB1.2.1 ? PC1.2 0x00809D80 PC1.1 0x0089ADB0 PC1.0 0x0089A230 XB1.0 ?.
    static void SetLightColor(UInt32 uiIndex, NiColorA kValue);
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x007FAB30 XB1.2.1 ? PC1.2 0x00809DB0 PC1.1 0x0089ADF0 PC1.0 0x0089A270 XB1.0 ?.
    static void SetAmbientColor(NiColorA kValue);
    // GLOBAL PC1.2.1 0x00B46930 XB1.2.1 ? PC1.2 0x00BA24B0 PC1.1 0x00B6C8D8 PC1.0 0x00B52C50 XB1.0 ?. Name src: FNV PDB
    static bool bPSConstantEnable[49];
};


#endif
