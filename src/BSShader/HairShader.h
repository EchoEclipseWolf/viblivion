// File src: FNV PDB (d:/_fallout3/platforms/common/code/bsshader/hairshader.h).
#ifndef GAMEBRYO_HAIRSHADER_H
#define GAMEBRYO_HAIRSHADER_H

#include "BSShader/BSShaderManager.h"
#include "BSShader/ShadowLightShader.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DShaderProgram.h"
#include "Types.h"

// Type location src: FNV PDB.
// CLASS HairShader. Name src: EXE
class HairShader : public ShadowLightShader
{
public:
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x0080D940 XB1.2.1 0x82726660 PC1.2 0x0081CD60 PC1.1 0x008AB5A0 PC1.0 0x008AAA30 XB1.0 ?.
    static BSShaderManager::SDInfo* CreateShader();
    // Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x0080CF20 XB1.2.1 0x82725700 PC1.2 0x0081C340 PC1.1 0x008AABA0 PC1.0 0x008AA030 XB1.0 ?.
    HairShader(NiD3DShaderDeclaration* apDecl = 0, NiRefObject* apB = 0);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x0080B5C0 XB1.2.1 0x827257D0 PC1.2 0x0081A9E0 PC1.1 0x008A9340 PC1.0 0x008A87D0 XB1.0 ?.
    NiDeclareRTTI;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x0080B5D0 XB1.2.1 0x82725D38 PC1.2 0x0081A9F0 PC1.1 0x008A9350 PC1.0 0x008A87E0 XB1.0 ?.
    virtual bool Initialize();
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x0080D110 XB1.2.1 0x82726F40 PC1.2 0x0081C530 PC1.1 0x008AAD80 PC1.0 0x008AA210 XB1.0 ?.
    UInt32 UpdatePipeline(NiGeometry* apGeometry, const NiSkinInstance* apSkin, NiGeometryData::RendererData* apRendererData, const NiPropertyState* apState, const NiDynamicEffectState* apEffects, const NiTransform& arWorld, const NiBound& arWorldBound);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x0080B7A0 XB1.2.1 0x82725F48 PC1.2 0x0081ABC0 PC1.1 0x008A94F0 PC1.0 0x008A8980 XB1.0 ?.
    virtual UInt32 SetupTransformations(NiGeometry* apGeometry, const NiSkinInstance* apSkin, const NiSkinPartition::Partition* apPartition, NiGeometryData::RendererData* apRendererData, const NiPropertyState* apState, const NiDynamicEffectState* apEffects, const NiTransform& arWorld, const NiBound& arWorldBound);
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x0080C560 XB1.2.1 0x82725408 PC1.2 0x0081B980 PC1.1 0x008AA1F0 PC1.0 0x008A9680 XB1.0 ?.
    virtual void LoadPixelShaders();
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x0080BFB0 XB1.2.1 0x82724FE0 PC1.2 0x0081B3D0 PC1.1 0x008A9C30 PC1.0 0x008A90C0 XB1.0 ?.
    virtual bool LoadVertexShaders();
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x0080C8B0 XB1.2.1 0x82726A50 PC1.2 0x0081BCD0 PC1.1 0x008AA540 PC1.0 0x008A99D0 XB1.0 ?.
    virtual bool LoadStagesAndPasses();
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x0080CC90 XB1.2.1 ? PC1.2 0x0081C0B0 PC1.1 0x008AA930 PC1.0 0x008A9DC0 XB1.0 ?.
    virtual void CreateConstantMaps();
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x0080CEF0 XB1.2.1 0x827256B0 PC1.2 0x0081C310 PC1.1 0x008AAB70 PC1.0 0x008AA000 XB1.0 ?.
    virtual void ClearPassStages();
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x0080B2E0 XB1.2.1 0x82723638 PC1.2 0x0081A6E0 PC1.1 0x008A9070 PC1.0 0x008A8520 XB1.0 ?.
    virtual UInt32 PreProcessPipeline(NiGeometry* pkGeometry, const NiSkinInstance* pkSkin, NiGeometryData::RendererData* pkRendererData, const NiPropertyState* pkState, const NiDynamicEffectState* pkEffects, const NiTransform& kWorld, const NiBound& kWorldBound);
    // Name src: inferred.
    // FUNCTION PC1.2.1 0x0080B2F0 XB1.2.1 0x82724EF0 PC1.2 0x0081A710 PC1.1 0x008A90A0 PC1.0 0x008A8530 XB1.0 ?.
    virtual bool PreparePasses();
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x0080B710 XB1.2.1 0x82724EF8 PC1.2 0x0081AB30 PC1.1 0x008A9470 PC1.0 0x008A8900 XB1.0 ?.
    virtual void RecreateRendererData();
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x0080DC40 XB1.2.1 0x82727D80 PC1.2 0x0081D060 PC1.1 0x008AB860 PC1.0 0x008AACF0 XB1.0 ?.
    virtual bool SetupGeometry(NiGeometry* apGeometry);
    // FUNCTION PC1.2.1 0x0080B300 XB1.2.1 0x827257E0 PC1.2 0x0081A720 PC1.1 0x008A90B0 PC1.0 0x008A8540 XB1.0 ?.
    virtual ~HairShader();

    NiD3DPassPtr aspPasses[2];            // 9C. Name src: inferred
    NiPointer<NiD3DVertexShader> apkVertexShadersA[7]; // A4. Name src: inferred
    NiPointer<NiD3DPixelShader> apkPixelShadersA[3];   // C0. Name src: inferred
    NiPointer<NiD3DVertexShader> apkVertexShadersB[7]; // CC. Name src: inferred
    NiPointer<NiD3DPixelShader> apkPixelShadersB[3];   // E8. Name src: inferred
    NiPointer<NiRefObject> spHairShaderDecl;       // F4. Name src: inferred
    NiPointer<NiRefObject> spSkinnedHairShaderDecl;       // F8. Name src: inferred
public:
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 F0x0080DD90 XB1.2.1 ? PC1.2 F0x007FF350 PC1.1 F0x008943F0 PC1.0 F0x0088BAB0 XB1.0 ?.
    virtual void ReloadShaders();
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x008CF6B0 XB1.2.1 ? PC1.2 F0x008D4DD0 PC1.1 F0x00759B60 PC1.0 F0x00800FA0 XB1.0 ?.
    virtual SInt32 GetShaderType();
};

#endif
