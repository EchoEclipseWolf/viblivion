// File src: FNV PDB (d:/_fallout3/platforms/common/code/bsshader/speedtreefrondshader.h).
#ifndef GAMEBRYO_SPEEDTREEFRONDSHADER_H
#define GAMEBRYO_SPEEDTREEFRONDSHADER_H

#include "BSShader/BSShader.h"
#include "BSShader/BSShaderManager.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DPass.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DShader.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DShaderProgram.h"
#include "Types.h"

// Type location src: FNV PDB.
// CLASS SpeedTreeFrondShader. Name src: EXE
class SpeedTreeFrondShader : public BSShader
{
public:
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x0080EE10 XB1.2.1 0x8272A088 PC1.2 0x0081E240 PC1.1 0x008AD860 PC1.0 0x008ACCF0 XB1.0 ?.
    static BSShaderManager::SDInfo* CreateShader();
    // FUNCTION PC1.2.1 0x0080E8C0 XB1.2.1 0x82729EB8 PC1.2 0x0081DCF0 PC1.1 0x008AD360 PC1.0 0x008AC7F0 XB1.0 ?.
    SpeedTreeFrondShader();
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x0080E0A0 XB1.2.1 0x82729550 PC1.2 0x0081D4B0 PC1.1 0x008ACB20 PC1.0 0x008ABFB0 XB1.0 ?.
    NiDeclareRTTI;
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x0080E730 XB1.2.1 0x82729F90 PC1.2 0x0081DB40 PC1.1 0x008AD1E0 PC1.0 0x008AC670 XB1.0 ?.
    void LoadStagesAndPasses();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0080E0B0 XB1.2.1 0x82729560 PC1.2 0x0081D4C0 PC1.1 0x008ACB30 PC1.0 0x008ABFC0 XB1.0 ?.
    virtual SInt32 GetShaderType();
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x0080DDA0 XB1.2.1 ? PC1.2 0x0081D1B0 PC1.1 0x008AC840 PC1.0 0x008ABCD0 XB1.0 ?.
    virtual UInt32 SetupTransformations(NiGeometry* geometry, const NiSkinInstance* skin, const NiSkinPartition::Partition* partition, NiGeometryData::RendererData* rendererData, const NiPropertyState* state, const NiDynamicEffectState* effects, const NiTransform& world, const NiBound& worldBound);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x0080E9A0 XB1.2.1 0x8272A270 PC1.2 0x0081DDD0 PC1.1 0x008AD430 PC1.0 0x008AC8C0 XB1.0 ?.
    UInt32 UpdatePipeline(NiGeometry* apGeometry, const NiSkinInstance* apSkin, NiGeometryData::RendererData* apRendererData, const NiPropertyState* apState, const NiDynamicEffectState* apEffects, const NiTransform& arWorld, const NiBound& arWorldBound);
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x0080E500 XB1.2.1 0x82729950 PC1.2 0x0081D910 PC1.1 0x008ACF90 PC1.0 0x008AC420 XB1.0 ?.
    virtual void CreateConstantMaps();
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x0080E0C0 XB1.2.1 0x82729568 PC1.2 0x0081D4D0 PC1.1 0x008ACB40 PC1.0 0x008ABFD0 XB1.0 ?.
    virtual void LoadShaders();
    // FUNCTION PC1.2.1 0x0080DF80 XB1.2.1 0x82729350 PC1.2 0x0081D390 PC1.1 0x008ACA10 PC1.0 0x008ABEA0 XB1.0 ?.
    virtual ~SpeedTreeFrondShader();

    NiPointer<NiD3DVertexShader> aspVertexShaders[4]; // 7C. Name src: inferred
    NiPointer<NiD3DPixelShader> aspPixelShaders[2]; // 8C. Name src: inferred
    NiPointer<NiD3DPass> spPass94;   // 94. Name src: inferred
    float afPointLightPos[4];             // 98. Name src: inferred
    float afDirectionalLightDir[4];       // A8. Name src: inferred
public:
    // Name src: Gamebryo 1.2.2.6. Args src: FNV PDB.
    // FUNCTION PC1.2.1 F0x006FE080 XB1.2.1 ? PC1.2 F0x00401230 PC1.1 F0x006D2060 PC1.0 F0x00401500 XB1.0 ?.
    virtual bool SetupGeometry(NiGeometry* apGeometry);
public:
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 F0x007AF800 XB1.2.1 ? PC1.2 0x0081DCD0 PC1.1 F0x0085E580 PC1.0 F0x0085E3B0 XB1.0 ?.
    virtual void ClearPassStages();
public:
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 F0x0080DD90 XB1.2.1 ? PC1.2 F0x007FF350 PC1.1 F0x008943F0 PC1.0 F0x0088BAB0 XB1.0 ?.
    virtual void ReloadShaders();
};

#endif
