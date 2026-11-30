// File src: OR PDB (W:/Altar/Oblivion/Sources/VtsNullRenderer/BlurShader_P20.h).
#ifndef GAMEBRYO_BLURSHADER_P20_H
#define GAMEBRYO_BLURSHADER_P20_H

#include "BSShader/BSShader.h"
#include "BSShader/BSShaderManager.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DShader.h"
#include "Types.h"

// Type location src: inferred.
// CLASS BlurShader_P20. Name src: EXE
class BlurShader_P20 : public BSImageSpaceShader
{
public:
    // Name src: inferred.
    // FUNCTION PC1.2.1 0x007EAE80 XB1.2.1 0x82728700 PC1.2 0x007FA090 PC1.1 0x00890F40 PC1.0 0x00890CB0 XB1.0 ?.
    static BSShaderManager::SDInfo* CreateShader();
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 F0x008052A0 XB1.2.1 ? PC1.2 F0x00813390 PC1.1 F0x00891490 PC1.0 F0x008600C0 XB1.0 ?.
    virtual UInt32 PreProcessPipeline(NiGeometry* pkGeometry, const NiSkinInstance* pkSkin, NiGeometryData::RendererData* pkRendererData, const NiPropertyState* pkState, const NiDynamicEffectState* pkEffects, const NiTransform& kWorld, const NiBound& kWorldBound);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x007E9C00 XB1.2.1 ? PC1.2 F0x007BEA00 PC1.1 0x0088FCB0 PC1.0 F0x0085EA70 XB1.0 ?.
    virtual bool IsActive() const;
    // FUNCTION PC1.2.1 0x007EAB50 XB1.2.1 0x82728580 PC1.2 0x007F9D60 PC1.1 0x00890C00 PC1.0 0x00890970 XB1.0 ?.
    BlurShader_P20();
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x007E9C10 XB1.2.1 0x82728070 PC1.2 0x007F8E20 PC1.1 0x0088FCC0 PC1.0 0x0088FA30 XB1.0 ?.
    virtual bool SetupGeometry(NiGeometry* apGeometry);
    // Name src: inferred.
    // FUNCTION PC1.2.1 0x007E9DB0 XB1.2.1 0x82728868 PC1.2 0x007F8FC0 PC1.1 0x0088FEB0 PC1.0 0x0088FC20 XB1.0 ?.
    void Render(NiGeometry* apGeometry, BSRenderedTexture** appSource, BSRenderedTexture** appTarget, bool abFullRect);
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x007EA510 XB1.2.1 0x827282A0 PC1.2 0x007F9720 PC1.1 0x008905D0 PC1.0 0x00890340 XB1.0 ?.
    virtual void LoadShaders();
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x007EA890 XB1.2.1 0x82728F58 PC1.2 0x007F9AA0 PC1.1 0x00890940 PC1.0 0x008906B0 XB1.0 ?.
    virtual bool LoadStagesAndPasses();
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x007EAC80 XB1.2.1 0x827291C8 PC1.2 0x007F9E90 PC1.1 0x00890D20 PC1.0 0x00890A90 XB1.0 ?.
    UInt32 UpdatePipeline(NiGeometry* apGeometry, const NiSkinInstance* apSkin, NiGeometryData::RendererData* apRendererData, const NiPropertyState* apState, const NiDynamicEffectState* apEffects, const NiTransform& arWorld, const NiBound& arWorldBound);
    // FUNCTION PC1.2.1 0x007E9AF0 XB1.2.1 0x82727E98 PC1.2 0x007F8D10 PC1.1 0x0088FBB0 PC1.0 0x0088F930 XB1.0 ?.
    virtual ~BlurShader_P20();

    UInt32 uiMode;                        // 90. Name src: inferred
    NiPointer<NiD3DVertexShader> apkVertexShaders[5]; // 94. Name src: inferred
    NiPointer<NiD3DPixelShader> apkPixelShaders[5]; // A8. Name src: inferred
    SInt32 uiBlend;                       // BC. Name src: inferred
    float afAlphaAdd[4];                  // C0. Name src: inferred
public:
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 F0x007E9AE0 XB1.2.1 ? PC1.2 F0x007F8D00 PC1.1 F0x0088FBA0 PC1.0 F0x0088F920 XB1.0 ?.
    virtual void ReloadShaders();
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x007AFE90 XB1.2.1 ? PC1.2 F0x007BEA10 PC1.1 F0x00417FB0 PC1.0 F0x00803500 XB1.0 ?.
    virtual SInt32 GetShaderType();
};

extern bool g_bBlurP20Debug;

#endif
