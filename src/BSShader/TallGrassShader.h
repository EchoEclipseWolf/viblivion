// File src: OR PDB (W:/Altar/Oblivion/Sources/VtsNullRenderer/TallGrassShader.h).
#ifndef GAMEBRYO_TALLGRASSSHADER_H
#define GAMEBRYO_TALLGRASSSHADER_H

#include "BSShader/BSShader.h"
#include "BSShader/BSShaderManager.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DShader.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DShaderProgram.h"
#include "Types.h"

// CLASS TallGrassShader. Name src: EXE
class TallGrassShaderProperty;

// Type location src: FNV PDB.
class TallGrassShader : public BSShader
{
public:
    // GLOBAL PC1.2.1 0x00B46070 XB1.2.1 ? PC1.2 0x00BA1BF0 PC1.1 0x00B6C058 PC1.0 0x00B52978 XB1.0 ?. Name src: FNV PDB
    static NiColorA pGroupedVertexConstants[9];
#ifdef VIBLIVION
    // G-152: added to the game clock (seconds of game time) the grass wind reads in the draw, the share of a fixed 60 Hz
    // tick banked since the last (Main).
    static float fTimeLead;
#endif
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x007E9840 XB1.2.1 0x827035F0 PC1.2 0x007F8A60 PC1.1 0x0088DB60 PC1.0 0x0088F6B0 XB1.0 ?.
    static BSShaderManager::SDInfo* CreateShader();
    // Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x007E8BB0 XB1.2.1 0x82702788 PC1.2 0x007F7DD0 PC1.1 0x0088CF00 PC1.0 0x0088EA50 XB1.0 ?.
    TallGrassShader(NiD3DShaderDeclaration* apDecl = 0);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x007E5E70 XB1.2.1 0x82701600 PC1.2 0x007F4E90 PC1.1 0x0088A0B0 PC1.0 0x0088BC00 XB1.0 ?.
    NiDeclareRTTI;
    // Name src: Gamebryo 1.2.2.6. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x007E8E10 XB1.2.1 0x82704318 PC1.2 0x007F8030 PC1.1 0x0088D130 PC1.0 0x0088EC80 XB1.0 ?.
    UInt32 UpdatePipeline(NiGeometry* apGeometry, const NiSkinInstance* apSkin, NiGeometryData::RendererData* apRendererData, const NiPropertyState* apState, const NiDynamicEffectState* apEffects, const NiTransform& arWorld, const NiBound& arWorldBound);
    // Name src: Gamebryo 1.2.2.6. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x007E6180 XB1.2.1 0x827029E8 PC1.2 0x007F51A0 PC1.1 0x0088A3E0 PC1.0 0x0088BF30 XB1.0 ?.
    virtual UInt32 PreProcessPipeline(NiGeometry* pkGeometry, const NiSkinInstance* pkSkin, NiGeometryData::RendererData* pkRendererData, const NiPropertyState* pkState, const NiDynamicEffectState* pkEffects, const NiTransform& kWorld, const NiBound& kWorldBound);
    // Name src: Gamebryo 1.2.2.6. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x007E6710 XB1.2.1 0x82703168 PC1.2 0x007F5730 PC1.1 0x0088A980 PC1.0 0x0088C4D0 XB1.0 ?.
    virtual UInt32 SetupTransformations(NiGeometry* geometry, const NiSkinInstance* skin, const NiSkinPartition::Partition* partition, NiGeometryData::RendererData* rendererData, const NiPropertyState* state, const NiDynamicEffectState* effects, const NiTransform& world, const NiBound& worldBound);
    // Applies the shadow light transforms of the grass.
    // Name & args src: FNV PDB.
    // FUNCTION PC1.2.1 0x007E6310 XB1.2.1 0x82702BC8 PC1.2 0x007F5330 PC1.1 0x0088A520 PC1.0 0x0088C070 XB1.0 ?.
    void UpdateShadowLights(const NiSkinInstance* skin, const NiTransform& world);
    // Name & args src: FNV PDB.
    // FUNCTION PC1.2.1 0x007E61C0 XB1.2.1 0x82702A48 PC1.2 0x007F51E0 PC1.1 0x0088A420 PC1.0 0x0088BF70 XB1.0 ?.
    void UpdatePointLights(void* apProperty, const D3DXMATRIX* apInverse, float afScale, SInt32 aiMode);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x007E5F10 XB1.2.1 0x827016B8 PC1.2 0x007F4F30 PC1.1 0x0088A130 PC1.0 0x0088BC80 XB1.0 ?.
    virtual bool SetupGeometry(NiGeometry* apGeometry);
    // Name & args src: FNV PDB.
    // FUNCTION PC1.2.1 0x007E5E90 XB1.2.1 0x82701610 PC1.2 0x007F4EB0 PC1.1 0x0088A0C0 PC1.0 0x0088BC10 XB1.0 ?.
    virtual void SetCurrentPass(UInt32 value, UInt8 flag);
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x0080DD90 XB1.2.1 ? PC1.2 0x007FF350 PC1.1 0x008943F0 PC1.0 0x0088BAB0 XB1.0 ?.
    virtual void ReloadShaders();
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x007E8B80 XB1.2.1 0x82702740 PC1.2 0x007F7BA0 PC1.1 0x0088CED0 PC1.0 0x0088EA20 XB1.0 ?.
    virtual void ClearPassStages();
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x007E6B10 XB1.2.1 0x82701A20 PC1.2 0x007F5B30 PC1.1 0x0088AD50 PC1.0 0x0088C8A0 XB1.0 ?.
    virtual void LoadShaders();
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x007E9A20 XB1.2.1 0x82704E80 PC1.2 0x007F8C40 PC1.1 0x0088DD20 PC1.0 0x0088F870 XB1.0 ?.
    virtual bool LoadStagesAndPasses();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x007E5E80 XB1.2.1 0x8285A7C0 PC1.2 0x007F4EA0 PC1.1 0x00816480 PC1.0 0x00816440 XB1.0 ?.
    virtual SInt32 GetShaderType();
    // Uploads the cached grass instance data.
    // Name & args src: FNV PDB.
    // FUNCTION PC1.2.1 0x007E6A90 XB1.2.1 0x82703568 PC1.2 0x007F5AB0 PC1.1 0x0088ACD0 PC1.0 0x0088C820 XB1.0 ?.
    void SetupConstants(NiGeometry* apGeometry, TallGrassShaderProperty* apProperty);
    // Name & locals src: FNV PDB.
    // FUNCTION PC1.2.1 0x007E7F70 XB1.2.1 0x827037C0 PC1.2 0x007F6F90 PC1.1 0x0088C230 PC1.0 0x0088DD80 XB1.0 ?.
    void PresetStages();
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x007E5EB0 XB1.2.1 0x82701620 PC1.2 0x007F4ED0 PC1.1 0x0088A0E0 PC1.0 0x0088BC30 XB1.0 ?.
    virtual void RecreateRendererData();
    // FUNCTION PC1.2.1 0x007E5D30 XB1.2.1 ? PC1.2 0x007F4D50 PC1.1 0x00889F70 PC1.0 0x0088BAC0 XB1.0 ?.
    virtual ~TallGrassShader();

    NiD3DPassPtr spPass[3];                 // 7C. Name src: FNV PDB
    float fWindTimer;                         // 88. Name src: FNV PDB
    UInt32 ePass;                     // 8C. Name src: FNV PDB
    UInt8 bFirstPass;                       // 90. Name src: FNV PDB
    UInt8 aucPad91[3];                    // 91. Name src: inferred
    NiPointer<NiD3DVertexShader> spVertexShaders[40]; // 94. Name src: FNV PDB
    NiPointer<NiD3DPixelShader> spPixelShaders[9]; // 134. Name src: FNV PDB
    void* pGrassInstanceData;                 // 158. Name src: FNV PDB
    NiD3DShaderConstantMapEntry* pGrassInstanceDataEntry; // 15C. Name src: FNV PDB
    UInt16 iInstanceDataCount;               // 160. Name src: FNV PDB
    UInt8 aucPad162[2];                   // 162. Name src: inferred
    float pfPointLightColor[4];           // 164. Name src: FNV PDB
    float pfPointLightData[4];            // 174. Name src: FNV PDB
    float pfAlphaTestRef[4];              // 184. Name src: FNV PDB
};

// Name src: inferred.
// FUNCTION PC1.2.1 0x007E5D00 XB1.2.1 ? PC1.2 0x007F4D20 PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
UInt32 GetShadowDistance();

extern float g_fCanopyShadowGrassMult;

extern NiColorA g_afDecalOffset[8];

extern NiColorA g_akDecalFade[8];

#endif
