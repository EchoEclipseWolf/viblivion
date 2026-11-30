// File src: FNV PDB (d:/_fallout3/platforms/common/code/bsshader/distantlodshader.h).
#ifndef GAMEBRYO_DISTANTLODSHADER_H
#define GAMEBRYO_DISTANTLODSHADER_H

#include "BSShader/BSShader.h"
#include "BSShader/BSShaderManager.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DShader.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DShaderProgram.h"
#include "Types.h"

// Type location src: FNV PDB.
// CLASS DistantLODShader. Name src: EXE
class DistantLODShader : public BSShader
{
public:
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x008122A0 XB1.2.1 0x8272D9A0 PC1.2 0x008216D0 PC1.1 0x008B0D60 PC1.0 0x008B01F0 XB1.0 ?.
    static BSShaderManager::SDInfo* CreateShader();
    // Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x00811C20 XB1.2.1 0x8272D2A0 PC1.2 0x00821050 PC1.1 0x008B0670 PC1.0 0x008AFB00 XB1.0 ?.
    DistantLODShader(NiD3DShaderDeclaration* apDecl);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x00810EF0 XB1.2.1 0x8272CAB0 PC1.2 0x00820320 PC1.1 0x008AF950 PC1.0 0x008AEDE0 XB1.0 ?.
    NiDeclareRTTI;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x00811250 XB1.2.1 0x8272D4F8 PC1.2 0x00820680 PC1.1 0x008AFCE0 PC1.0 0x008AF170 XB1.0 ?.
    virtual UInt32 PreProcessPipeline(NiGeometry* pkGeometry, const NiSkinInstance* pkSkin, NiGeometryData::RendererData* pkRendererData, const NiPropertyState* pkState, const NiDynamicEffectState* pkEffects, const NiTransform& kWorld, const NiBound& kWorldBound);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x00810F90 XB1.2.1 0x8272CB70 PC1.2 0x008203C0 PC1.1 0x008AF9E0 PC1.0 0x008AEE70 XB1.0 ?.
    virtual bool SetupGeometry(NiGeometry* apGeometry);
    // Name & args src: FNV PDB.
    // FUNCTION PC1.2.1 0x00810F10 XB1.2.1 0x8272CAC8 PC1.2 0x00820340 PC1.1 0x008AF970 PC1.0 0x008AEE00 XB1.0 ?.
    virtual void SetCurrentPass(UInt32 value, UInt8 flag);
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x00811C10 XB1.2.1 0x8272D288 PC1.2 0x00821040 PC1.1 0x008B0660 PC1.0 0x008AFAF0 XB1.0 ?.
    virtual void ClearPassStages();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00810F00 XB1.2.1 0x8272CAC0 PC1.2 0x00820330 PC1.1 0x008AF960 PC1.0 0x008AEDF0 XB1.0 ?.
    virtual SInt32 GetShaderType();
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x00811640 XB1.2.1 0x8272CFA0 PC1.2 0x00820A70 PC1.1 0x008B0090 PC1.0 0x008AF520 XB1.0 ?.
    virtual void LoadShaders();
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x00812470 XB1.2.1 0x8272E1A8 PC1.2 0x008218A0 PC1.1 0x008B0F10 PC1.0 0x008B03A0 XB1.0 ?.
    virtual bool LoadStagesAndPasses();
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x008112A0 XB1.2.1 0x8272D560 PC1.2 0x008206D0 PC1.1 0x008AFD20 PC1.0 0x008AF1B0 XB1.0 ?.
    virtual UInt32 SetupTransformations(NiGeometry* geometry, const NiSkinInstance* skin, const NiSkinPartition::Partition* partition, NiGeometryData::RendererData* rendererData, const NiPropertyState* state, const NiDynamicEffectState* effects, const NiTransform& world, const NiBound& worldBound);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x00811ED0 XB1.2.1 0x8272DD38 PC1.2 0x00821300 PC1.1 0x008B0930 PC1.0 0x008AFDC0 XB1.0 ?.
    UInt32 UpdatePipeline(NiGeometry* apGeometry, const NiSkinInstance* apSkin, NiGeometryData::RendererData* apRendererData, const NiPropertyState* apState, const NiDynamicEffectState* apEffects, const NiTransform& arWorld, const NiBound& arWorldBound);
    // Rebuilds the shared pass data.
    // Uploads the cached LOD instance data.
    // Name src: inferred.
    // FUNCTION PC1.2.1 0x008115C0 XB1.2.1 0x8272D918 PC1.2 0x008209F0 PC1.1 0x008B0010 PC1.0 0x008AF4A0 XB1.0 ?.
    void UpdateInstanceData(void* apProperty);
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x00811A30 XB1.2.1 0x8272DB48 PC1.2 0x00820E60 PC1.1 0x008B0480 PC1.0 0x008AF910 XB1.0 ?.
    void PresetStages();
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x00810F30 XB1.2.1 0x8272CAD8 PC1.2 0x00820360 PC1.1 0x008AF990 PC1.0 0x008AEE20 XB1.0 ?.
    virtual void RecreateRendererData();
    // FUNCTION PC1.2.1 0x00810DB0 XB1.2.1 0x8272C8A0 PC1.2 0x008201E0 PC1.1 0x008AF810 PC1.0 0x008AECA0 XB1.0 ?.
    virtual ~DistantLODShader();

    NiD3DPassPtr aspPasses[1];            // 7C. Name src: inferred
    float fPad80;                         // 80. Name src: inferred
    UInt32 uiValue84;                     // 84. Name src: inferred
    UInt8 ucFlag88;                       // 88. Name src: inferred
    UInt8 aucPad89[3];                    // 89. Name src: inferred
    NiPointer<NiD3DVertexShader> apkVertexShaders[4]; // 8C. Name src: inferred
    NiPointer<NiD3DPixelShader> apkPixelShaders[2]; // 9C. Name src: inferred
    void* pvInstanceData;                 // A4. Name src: inferred
    NiD3DShaderConstantMapEntry* pkInstanceDataEntry; // A8. Name src: inferred
    UInt16 usInstanceCount;               // AC. Name src: inferred
    UInt8 aucPadAE[2];                    // AE. Name src: inferred
    float afAmbientColor[4];              // B0. Name src: inferred
    float afDiffuseLightDirection[4];     // C0. Name src: inferred
    float afDiffuseLightColor[4];         // D0. Name src: inferred
    float afAlphaTestRef[4];              // E0. Name src: inferred
    float afEyeVector[4];                 // F0. Name src: inferred
    float afEyeRightVector[4];            // 100. Name src: inferred
public:
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 F0x0080DD90 XB1.2.1 ? PC1.2 F0x007FF350 PC1.1 F0x008943F0 PC1.0 F0x0088BAB0 XB1.0 ?.
    virtual void ReloadShaders();
};

#endif
