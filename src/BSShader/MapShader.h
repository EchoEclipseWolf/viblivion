// File src: OR PDB (W:/Altar/Oblivion/Sources/VtsNullRenderer/MapShader.h).
#ifndef GAMEBRYO_MAPSHADER_H
#define GAMEBRYO_MAPSHADER_H

#include "BSShader/BSShader.h"
#include "BSShader/BSShaderManager.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DShader.h"
#include "Types.h"

// Shader object assignment the compiler expands in place.
// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.

// Type location src: inferred.
// CLASS MapShader. Name src: EXE
class MapShader : public BSImageSpaceShader
{
public:
    // Name src: inferred.
    // FUNCTION PC1.2.1 0x007AFBB0 XB1.2.1 0x826C7A78 PC1.2 0x007BE720 PC1.1 0x0085E990 PC1.0 0x0085E7C0 XB1.0 ?.
    static BSShaderManager::SDInfo* CreateShader();
    // GLOBAL PC1.2.1 0x00B42D44 XB1.2.1 0x82A873E8 PC1.2 0x00B9E87C PC1.1 0x00B6920C PC1.0 0x00B4F58C XB1.0 ?. Name src: OR PDB
    static NiPointer<NiTexture> spMapBackgroundTexture;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 F0x008052A0 XB1.2.1 ? PC1.2 F0x00813390 PC1.1 F0x00891490 PC1.0 F0x008600C0 XB1.0 ?.
    virtual UInt32 PreProcessPipeline(NiGeometry* pkGeometry, const NiSkinInstance* pkSkin, NiGeometryData::RendererData* pkRendererData, const NiPropertyState* pkState, const NiDynamicEffectState* pkEffects, const NiTransform& kWorld, const NiBound& kWorldBound);
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 F0x008000F0 XB1.2.1 ? PC1.2 F0x007BD5F0 PC1.1 F0x0085FF90 PC1.0 F0x00898D40 XB1.0 ?.
    virtual void ReloadShaders();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x00977C50 XB1.2.1 ? PC1.2 F0x004B20C0 PC1.1 F0x004A0610 PC1.0 F0x00775F20 XB1.0 ?.
    virtual bool IsActive() const;
    // FUNCTION PC1.2.1 F0x007016A0 XB1.2.1 ? PC1.2 F0x004C1420 PC1.1 F0x00401080 PC1.0 F0x006D1500 XB1.0 ?.
    MapShader();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x00955880 XB1.2.1 ? PC1.2 F0x007ADBE0 PC1.1 F0x00848840 PC1.0 F0x008022D0 XB1.0 ?.
    virtual SInt32 GetShaderType();
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x007AEF80 XB1.2.1 0x826C72D0 PC1.2 0x007BDA60 PC1.1 0x0085DCB0 PC1.0 0x0085DB80 XB1.0 ?.
    virtual bool SetupGeometry(NiGeometry* apGeometry);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x007AF9C0 XB1.2.1 0x826C8258 PC1.2 0x007BE530 PC1.1 0x0085E710 PC1.0 0x0085E540 XB1.0 ?.
    UInt32 UpdatePipeline(NiGeometry* apGeometry, const NiSkinInstance* apSkin, NiGeometryData::RendererData* apRendererData, const NiPropertyState* apState, const NiDynamicEffectState* apEffects, const NiTransform& arWorld, const NiBound& arWorldBound);
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x007AF800 XB1.2.1 0x82729EA0 PC1.2 F0x0081DCD0 PC1.1 0x0085E580 PC1.0 0x0085E3B0 XB1.0 ?.
    virtual void ClearPassStages();
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x007AF0A0 XB1.2.1 0x826C7420 PC1.2 0x007BDB80 PC1.1 0x0085DE30 PC1.0 0x0085DD00 XB1.0 ?.
    virtual void LoadShaders();
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x007AF240 XB1.2.1 0x826C7BE0 PC1.2 0x007BDD20 PC1.1 0x0085DFC0 PC1.0 0x0085DE90 XB1.0 ?.
    virtual bool LoadStagesAndPasses();
    // Name src: inferred.
    // FUNCTION PC1.2.1 0x007AF510 XB1.2.1 0x826C7EC8 PC1.2 0x007BDFF0 PC1.1 0x0085E290 PC1.0 F0x008604E0 XB1.0 ?.
    virtual void SetPassShaders();
    // Name src: inferred.
    // FUNCTION PC1.2.1 0x007AF5B0 XB1.2.1 0x826C7F10 PC1.2 0x007BE090 PC1.1 0x0085E330 PC1.0 0x0085E160 XB1.0 ?.
    void Render(NiGeometry* apGeometry, BSRenderedTexture** appSource, BSRenderedTexture** appTarget, bool abFullRect);
    // FUNCTION PC1.2.1 0x007AEDB0 XB1.2.1 0x826C77A0 PC1.2 0x007BD870 PC1.1 0x0085DB20 PC1.0 0x0085D9F0 XB1.0 ?.
    virtual ~MapShader();

    UInt32 uiMode;                       // 90. Name src: inferred
    NiD3DPassPtr spPass94[1];             // 94. Name src: inferred
    NiPointer<NiD3DVertexShader> aspVertexShaders[1];                  // 98. Name src: inferred
    NiPointer<NiD3DPixelShader> aspPixelShaders[1];                  // 9C. Name src: inferred
    float afTexRatio0[4];                 // A0. Name src: inferred
    NiColorA kCameraPos;                  // B0. Name src: inferred
    NiPointer<NiRefObject> spMapTexture;       // C0. Name src: inferred

    // Sets the texture the map pass samples (the cell's rendered local map).
    // Name src: inferred.
    // FUNCTION PC1.2.1 0x004CA340 XB1.2.1 ? PC1.2 0x004CA370 PC1.1 0x004C1E60 PC1.0 0x004C1C80 XB1.0 ?.
    void SetTexture(NiRefObject* apTexture);
};

#endif
