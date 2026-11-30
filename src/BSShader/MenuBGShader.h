// File src: OR PDB (W:/Altar/Oblivion/Sources/VtsNullRenderer/MenuBGShader.h).
#ifndef GAMEBRYO_MENUBGSHADER_H
#define GAMEBRYO_MENUBGSHADER_H

#include "BSShader/BSShader.h"
#include "BSShader/BSShaderManager.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DShader.h"
#include "Types.h"

// Shader object assignment the compiler expands in place.
// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.

// Type location src: inferred.
// CLASS MenuBGShader. Name src: EXE
class MenuBGShader : public BSImageSpaceShader
{
public:
    // Name src: inferred.
    // FUNCTION PC1.2.1 0x007B1F20 XB1.2.1 0x826D4450 PC1.2 0x007C0AB0 PC1.1 0x00860D40 PC1.0 0x00860C20 XB1.0 ?.
    static BSShaderManager::SDInfo* CreateShader();
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 F0x008052A0 XB1.2.1 ? PC1.2 F0x00813390 PC1.1 F0x00891490 PC1.0 0x008600C0 XB1.0 ?.
    virtual UInt32 PreProcessPipeline(NiGeometry* pkGeometry, const NiSkinInstance* pkSkin, NiGeometryData::RendererData* pkRendererData, const NiPropertyState* pkState, const NiDynamicEffectState* pkEffects, const NiTransform& kWorld, const NiBound& kWorldBound);
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 F0x008000F0 XB1.2.1 ? PC1.2 F0x007BD5F0 PC1.1 F0x0085FF90 PC1.0 F0x00898D40 XB1.0 ?.
    virtual void ReloadShaders();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x00977C50 XB1.2.1 ? PC1.2 F0x004B20C0 PC1.1 F0x004A0610 PC1.0 F0x00775F20 XB1.0 ?.
    virtual bool IsActive() const;
    // FUNCTION PC1.2.1 0x007B1C70 XB1.2.1 0x826D4050 PC1.2 0x007C0800 PC1.1 0x00860A40 PC1.0 0x00860920 XB1.0 ?.
    MenuBGShader();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x007E56E0 XB1.2.1 0x82859040 PC1.2 0x007BFF20 PC1.1 0x008171E0 PC1.0 0x00814F30 XB1.0 ?.
    virtual SInt32 GetShaderType();
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x007B1E00 XB1.2.1 0x826D4D30 PC1.2 0x007C0990 PC1.1 0x00860BC0 PC1.0 0x00860AA0 XB1.0 ?.
    UInt32 UpdatePipeline(NiGeometry* apGeometry, const NiSkinInstance* apSkin, NiGeometryData::RendererData* apRendererData, const NiPropertyState* apState, const NiDynamicEffectState* apEffects, const NiTransform& arWorld, const NiBound& arWorldBound);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x007B13A0 XB1.2.1 0x826D3DA8 PC1.2 0x007BFF30 PC1.1 0x00860130 PC1.0 0x0085FF50 XB1.0 ?.
    virtual bool SetupGeometry(NiGeometry* apGeometry);
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x007B14C0 XB1.2.1 0x826D3F00 PC1.2 0x007C0050 PC1.1 0x008602A0 PC1.0 0x008600E0 XB1.0 ?.
    virtual void LoadShaders();
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x007B1670 XB1.2.1 0x826D45B8 PC1.2 0x007C0200 PC1.1 0x00860450 PC1.0 0x00860290 XB1.0 ?.
    virtual bool LoadStagesAndPasses();
    // Name src: inferred.
    // FUNCTION PC1.2.1 F0x007AF510 XB1.2.1 ? PC1.2 F0x007BDFF0 PC1.1 F0x0085E290 PC1.0 0x008604E0 XB1.0 ?.
    virtual void SetPassShaders();
    // Name src: inferred.
    // FUNCTION PC1.2.1 0x007B18C0 XB1.2.1 0x826D4828 PC1.2 0x007C0450 PC1.1 0x008606A0 PC1.0 0x00860580 XB1.0 ?.
    void Render(NiGeometry* apGeometry, BSRenderedTexture** appSource, BSRenderedTexture** appTarget, bool abFullRect);
    // FUNCTION PC1.2.1 0x007B1200 XB1.2.1 0x826D41D8 PC1.2 0x007BFD80 PC1.1 0x0085FFB0 PC1.0 0x0085FDD0 XB1.0 ?.
    virtual ~MenuBGShader();

    UInt32 uiMode;                        // 90. Name src: inferred
    NiD3DPassPtr spPass94[1];             // 94. Name src: inferred
    NiPointer<NiD3DVertexShader> aspVertexShaders[1];               // 98. Name src: inferred
    NiPointer<NiD3DPixelShader> aspPixelShaders[1];               // 9C. Name src: inferred
    float afTexRatio0[4];                 // A0. Name src: inferred
    bool bPadB0;                          // B0. Name src: inferred
    UInt8 aucPadB1[3];                    // B1. Name src: inferred
    NiPointer<NiTexture> pkTextureB4;     // B4. Name src: inferred
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 F0x007AF800 XB1.2.1 ? PC1.2 F0x0081DCD0 PC1.1 F0x0085E580 PC1.0 F0x0085E3B0 XB1.0 ?.
    virtual void ClearPassStages();
};

extern float g_fMenuBGBlendValue;

#endif
