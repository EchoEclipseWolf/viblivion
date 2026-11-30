// File src: FNV PDB (d:/_fallout3/platforms/common/code/bsshader/geometrydecalshader.h).
#ifndef GAMEBRYO_GEOMETRYDECALSHADER_H
#define GAMEBRYO_GEOMETRYDECALSHADER_H

#include "BSShader/BSShader.h"
#include "BSShader/BSShaderManager.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DShader.h"
#include "Types.h"

// Type location src: FNV PDB.
// CLASS GeometryDecalShader. Name src: EXE
class GeometryDecalShader : public BSShader
{
public:
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x00806210 XB1.2.1 0x8271FC48 PC1.2 0x00815760 PC1.1 0x008A3D60 PC1.0 0x008A3200 XB1.0 ?.
    static BSShaderManager::SDInfo* CreateShader();
    // FUNCTION PC1.2.1 0x00805D90 XB1.2.1 0x8271EB00 PC1.2 0x008152E0 PC1.1 0x008A38C0 PC1.0 0x008A2D60 XB1.0 ?.
    GeometryDecalShader();
    // Creates both decal passes and finishes the shader setup.
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x00805670 XB1.2.1 0x8271F158 PC1.2 0x00814BC0 PC1.1 0x008A31A0 PC1.0 0x008A2640 XB1.0 ?.
    bool LoadStagesAndPasses();
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x00805060 XB1.2.1 ? PC1.2 0x008145D0 PC1.1 0x008A2B00 PC1.0 0x008A1F90 XB1.0 ?.
    NiDeclareRTTI;
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x00805080 XB1.2.1 0x8271E7C8 PC1.2 0x008145F0 PC1.1 0x008A2B10 PC1.0 0x008A1FB0 XB1.0 ?.
    virtual void CreateConstantMaps();
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x00805D40 XB1.2.1 0x8271F860 PC1.2 0x00815290 PC1.1 0x008A3870 PC1.0 0x008A2D10 XB1.0 ?.
    virtual void ReloadShaders();
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x00805740 XB1.2.1 0x8271F228 PC1.2 0x00814C90 PC1.1 0x008A3260 PC1.0 0x008A2700 XB1.0 ?.
    virtual void PresetPasses();
    // Prepares the decal passes before slot 2A.
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x00805320 XB1.2.1 0x8271EF30 PC1.2 0x00814870 PC1.1 0x008A2E60 PC1.0 0x008A2300 XB1.0 ?.
    void LoadShaders();
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x00805D60 XB1.2.1 0x8271EAB8 PC1.2 0x008152B0 PC1.1 0x008A3890 PC1.0 0x008A2D30 XB1.0 ?.
    virtual void ClearPassStages();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00805070 XB1.2.1 ? PC1.2 0x008145E0 PC1.1 0x00806DA0 PC1.0 0x008A1FA0 XB1.0 ?.
    virtual SInt32 GetShaderType();
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x00805F20 XB1.2.1 0x8271F8F0 PC1.2 0x00815470 PC1.1 0x008A3A40 PC1.0 0x008A2EE0 XB1.0 ?.
    UInt32 UpdatePipeline(NiGeometry* apGeometry, const NiSkinInstance* apSkin, NiGeometryData::RendererData* apRendererData, const NiPropertyState* apState, const NiDynamicEffectState* apEffects, const NiTransform& arWorld, const NiBound& arWorldBound);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x008052C0 XB1.2.1 0x8271EEA8 PC1.2 0x00814810 PC1.1 0x008A2E00 PC1.0 0x008A22A0 XB1.0 ?.
    virtual UInt32 SetupTransformations(NiGeometry* geometry, const NiSkinInstance* skin, const NiSkinPartition::Partition* partition, NiGeometryData::RendererData* rendererData, const NiPropertyState* state, const NiDynamicEffectState* effects, const NiTransform& world, const NiBound& worldBound);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x00806490 XB1.2.1 0x8271FE80 PC1.2 0x008159E0 PC1.1 0x008A3FC0 PC1.0 0x008A3460 XB1.0 ?.
    virtual bool SetupGeometry(NiGeometry* apGeometry);
    // FUNCTION PC1.2.1 0x00804DE0 XB1.2.1 0x8271EBB8 PC1.2 0x00814350 PC1.1 0x008A28A0 PC1.0 0x008A1D30 XB1.0 ?.
    virtual ~GeometryDecalShader();

    NiD3DPassPtr aspPasses7C[2];          // 7C. Name src: inferred
    NiPointer<NiD3DVertexShader> aspVertexShaders[2];   // 84. Name src: inferred
    NiPointer<NiD3DPixelShader> aspPixelShaders[2];   // 8C. Name src: inferred
    NiPointer<NiD3DShaderConstantMapEntry> spWorldViewProjEntry; // 94. Name src: inferred
    NiPointer<NiD3DShaderConstantMapEntry> spSkinWorldViewProjEntry; // 98. Name src: inferred
    NiPointer<NiD3DShaderConstantMapEntry> spBoneMatrix3Entry; // 9C. Name src: inferred
public:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x008052A0 XB1.2.1 0x826D1828 PC1.2 F0x00813390 PC1.1 F0x00891490 PC1.0 F0x008600C0 XB1.0 ?.
    virtual UInt32 PreProcessPipeline(NiGeometry* pkGeometry, const NiSkinInstance* pkSkin, NiGeometryData::RendererData* pkRendererData, const NiPropertyState* pkState, const NiDynamicEffectState* pkEffects, const NiTransform& kWorld, const NiBound& kWorldBound);
public:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 F0x007E2D40 XB1.2.1 ? PC1.2 F0x007EE570 PC1.1 F0x00886F90 PC1.0 F0x00888AF0 XB1.0 ?.
    virtual bool Initialize();
public:
    // GLOBAL PC1.2.1 0x00B47604 XB1.2.1 ? PC1.2 0x00BA3184 PC1.1 0x00B6D584 PC1.0 0x00B538FC XB1.0 ?. Name src: FNV PDB
    static NiPointer<NiDX9ShaderDeclaration> spShaderDecl;
public:
    // GLOBAL PC1.2.1 0x00B47608 XB1.2.1 ? PC1.2 0x00BA3188 PC1.1 0x00B6D590 PC1.0 0x00B53908 XB1.0 ?. Name src: FNV PDB
    static NiPointer<NiDX9ShaderDeclaration> spSkinnedShaderDecl;
};

#endif
