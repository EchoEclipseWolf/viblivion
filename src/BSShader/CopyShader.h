// File src: inferred.
#ifndef GAMEBRYO_COPYSHADER_H
#define GAMEBRYO_COPYSHADER_H

#include "BSShader/BSShader.h"
#include "BSShader/BSShaderManager.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DShader.h"
#include "Types.h"

// Type location src: inferred.
// CLASS CopyShader. Name src: EXE
class CopyShader : public BSImageSpaceShader
{
public:
    // Name src: inferred.
    // FUNCTION PC1.2.1 0x00804C50 XB1.2.1 0x826F1BA8 PC1.2 0x008141C0 PC1.1 0x008A1800 PC1.0 0x008A0C80 XB1.0 ?.
    static BSShaderManager::SDInfo* CreateShader();
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 F0x008052A0 XB1.2.1 ? PC1.2 0x00813390 PC1.1 F0x00891490 PC1.0 F0x008600C0 XB1.0 ?.
    virtual UInt32 PreProcessPipeline(NiGeometry* pkGeometry, const NiSkinInstance* pkSkin, NiGeometryData::RendererData* pkRendererData, const NiPropertyState* pkState, const NiDynamicEffectState* pkEffects, const NiTransform& kWorld, const NiBound& kWorldBound);
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x008000F0 XB1.2.1 0x826C7280 PC1.2 0x007BD5F0 PC1.1 0x0085FF90 PC1.0 0x00898D40 XB1.0 ?.
    virtual void ReloadShaders();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x00977C50 XB1.2.1 ? PC1.2 F0x004B20C0 PC1.1 F0x004A0610 PC1.0 F0x00775F20 XB1.0 ?.
    virtual bool IsActive() const;
    // FUNCTION PC1.2.1 0x00804790 XB1.2.1 0x826F1A28 PC1.2 0x00813D00 PC1.1 0x008A1340 PC1.0 0x008A07C0 XB1.0 ?.
    CopyShader();
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x00803C90 XB1.2.1 0x826F1550 PC1.2 0x008131E0 PC1.1 0x008A0840 PC1.0 0x0089FCC0 XB1.0 ?.
    virtual bool SetupGeometry(NiGeometry* apGeometry);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x008048E0 XB1.2.1 0x826F2540 PC1.2 0x00813E50 PC1.1 0x008A1470 PC1.0 0x008A08F0 XB1.0 ?.
    UInt32 UpdatePipeline(NiGeometry* apGeometry, const NiSkinInstance* apSkin, NiGeometryData::RendererData* apRendererData, const NiPropertyState* apState, const NiDynamicEffectState* apEffects, const NiTransform& arWorld, const NiBound& arWorldBound);
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x008041B0 XB1.2.1 0x826F1780 PC1.2 0x00813720 PC1.1 0x008A0D40 PC1.0 0x008A01C0 XB1.0 ?.
    virtual void LoadShaders();
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x00804510 XB1.2.1 0x826F22D0 PC1.2 0x00813A80 PC1.1 0x008A10C0 PC1.0 0x008A0540 XB1.0 ?.
    virtual bool LoadStagesAndPasses();
    // Name src: inferred.
    // FUNCTION PC1.2.1 0x008046C0 XB1.2.1 0x826F2490 PC1.2 0x00813C30 PC1.1 0x008A1270 PC1.0 0x008A06F0 XB1.0 ?.
    virtual void SetPassShaders();
    // Name src: inferred.
    // FUNCTION PC1.2.1 0x00803E40 XB1.2.1 0x826F1D10 PC1.2 0x008133B0 PC1.1 0x008A0A30 PC1.0 0x0089FEB0 XB1.0 ?.
    void Render(NiGeometry* apGeometry, BSRenderedTexture** appSource, BSRenderedTexture** appTarget, bool abFullRect);
    // FUNCTION PC1.2.1 0x00803B80 XB1.2.1 0x826F1370 PC1.2 0x008130D0 PC1.1 0x008A0730 PC1.0 0x0089FBB0 XB1.0 ?.
    virtual ~CopyShader();

    NiPointer<NiD3DVertexShader> apkVertexShaders[2]; // 90. Name src: inferred
    NiPointer<NiD3DPixelShader> apkPixelShaders[3]; // 98. Name src: inferred
    UInt32 uiMode;                        // A4. Name src: inferred
    float afTexRatio0[4];                 // A8. Name src: inferred
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x0073D5D0 XB1.2.1 ? PC1.2 F0x0090AE30 PC1.1 - PC1.0 - XB1.0 ?.
    virtual SInt32 GetShaderType();
};

#endif
