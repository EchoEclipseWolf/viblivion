// File src: OR PDB (W:/Altar/Oblivion/Sources/VtsNullRenderer/BlurShader.h).
#ifndef GAMEBRYO_BLURSHADER_H
#define GAMEBRYO_BLURSHADER_H

#include "BSShader/BSShader.h"
#include "BSShader/BSShaderManager.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DShader.h"
#include "Types.h"

// Type location src: inferred.
// CLASS BlurShader. Name src: EXE
class BlurShader : public BSImageSpaceShader
{
public:
    // Name src: inferred.
    // FUNCTION PC1.2.1 0x007B1070 XB1.2.1 0x826CFEF8 PC1.2 0x007BFBF0 PC1.1 0x0085FE20 PC1.0 0x0085FC60 XB1.0 ?.
    static BSShaderManager::SDInfo* CreateShader();
    // Enum src: OR PDB.
    // Type location src: OR PDB.
    enum eBlendType
    {
        BLEND_BASE_ONLY = 0,
        BLEND_BLUR_ONLY = 1,
        BLEND_BASE_BLUR = 2,
        BLEND_COUNT = 3,
    };
    // GLOBAL PC1.2.1 0x00B2C1E4 XB1.2.1 ? PC1.2 0x00B27054 PC1.1 0x00AE7660 PC1.0 0x00AD2050 XB1.0 ?. Name src: OR PDB
    static eBlendType iBlendType;
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x007B06C0 XB1.2.1 0x826CFA18 PC1.2 0x007BF240 PC1.1 0x0085F4A0 PC1.0 0x0085F2E0 XB1.0 ?.
    virtual void LoadShaders();
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x007B09A0 XB1.2.1 0x826D0608 PC1.2 0x007BF520 PC1.1 0x0085F760 PC1.0 0x0085F5A0 XB1.0 ?.
    virtual bool LoadStagesAndPasses();
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x007AFEA0 XB1.2.1 0x826CF7A8 PC1.2 0x007BEA20 PC1.1 0x0085EC40 PC1.0 0x0085EA80 XB1.0 ?.
    virtual bool SetupGeometry(NiGeometry* apGeometry);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x007B0070 XB1.2.1 0x826CFDC8 PC1.2 0x007BEBF0 PC1.1 0x0085EE60 PC1.0 0x0085ECA0 XB1.0 ?.
    virtual UInt32 PreProcessPipeline(NiGeometry* apGeometry, const NiSkinInstance* apSkin, NiGeometryData::RendererData* apRendererData, const NiPropertyState* apState, const NiDynamicEffectState* apEffects, const NiTransform& arWorld, const NiBound& arWorldBound);
    // FUNCTION PC1.2.1 0x007B0BD0 XB1.2.1 0x826CFC58 PC1.2 0x007BF750 PC1.1 0x0085F990 PC1.0 0x0085F7D0 XB1.0 ?.
    BlurShader();
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x007E9AE0 XB1.2.1 0x826CF570 PC1.2 0x007F8D00 PC1.1 0x0088FBA0 PC1.0 0x0088F920 XB1.0 ?.
    virtual void ReloadShaders();
    // Name src: inferred.
    // FUNCTION PC1.2.1 0x007B0170 XB1.2.1 0x826D0060 PC1.2 0x007BECF0 PC1.1 0x0085EF60 PC1.0 0x0085EDA0 XB1.0 ?.
    void Render(NiGeometry* apGeometry, BSRenderedTexture** appSource, BSRenderedTexture** appTarget, bool abFullRect) throw();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x007E9C00 XB1.2.1 0x82728060 PC1.2 0x007BEA00 PC1.1 F0x0088FCB0 PC1.0 0x0085EA70 XB1.0 ?.
    virtual bool IsActive() const;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x007B0D20 XB1.2.1 0x826D07F0 PC1.2 0x007BF8A0 PC1.1 0x0085FAD0 PC1.0 0x0085F910 XB1.0 ?.
    UInt32 UpdatePipeline(NiGeometry* apGeometry, const NiSkinInstance* apSkin, NiGeometryData::RendererData* apRendererData, const NiPropertyState* apState, const NiDynamicEffectState* apEffects, const NiTransform& arWorld, const NiBound& arWorldBound);
    // FUNCTION PC1.2.1 0x007AFD40 XB1.2.1 0x826CF580 PC1.2 0x007BE8B0 PC1.1 0x0085EB00 PC1.0 0x0085E930 XB1.0 ?.
    virtual ~BlurShader();

    UInt32 uiMode;                        // 90. Name src: inferred
    NiPointer<NiD3DVertexShader> apkVertexShaders[3]; // 94. Name src: inferred
    NiPointer<NiD3DPixelShader> apkPixelShaders[3]; // A0. Name src: inferred
    SInt32 m_iBlendType;                    // AC. Name src: inferred
    float afXTexCoordOffsets[4];                     // B0. Name src: inferred
    float afYTexCoordOffsets[4];                     // C0. Name src: inferred
    float afAlphaAdd[4];                  // D0. Name src: inferred
    NiPointer<NiTexture> pkTextureE0;     // E0. Name src: inferred

    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x007AFE90 XB1.2.1 ? PC1.2 F0x007BEA10 PC1.1 F0x00417FB0 PC1.0 F0x00803500 XB1.0 ?.
    virtual SInt32 GetShaderType();
};

#endif
