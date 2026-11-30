// File src: OR PDB (W:/Altar/Oblivion/Sources/VtsNullRenderer/RefractionShader.h).
#ifndef GAMEBRYO_REFRACTIONSHADER_H
#define GAMEBRYO_REFRACTIONSHADER_H

#include "BSShader/BSShader.h"
#include "BSShader/BSShaderManager.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DShader.h"
#include "Types.h"

class BSRenderedTexture;

// Type location src: inferred.
// CLASS RefractionShader. Name src: EXE
class RefractionShader : public BSImageSpaceShader
{
public:
    // Name src: inferred.
    // FUNCTION PC1.2.1 0x00800E20 XB1.2.1 0x8271D100 PC1.2 0x00810080 PC1.1 0x008A2730 PC1.0 0x008A1BC0 XB1.0 ?.
    static BSShaderManager::SDInfo* CreateShader();
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 F0x008052A0 XB1.2.1 ? PC1.2 F0x00813390 PC1.1 F0x00891490 PC1.0 F0x008600C0 XB1.0 ?.
    virtual UInt32 PreProcessPipeline(NiGeometry* pkGeometry, const NiSkinInstance* pkSkin, NiGeometryData::RendererData* pkRendererData, const NiPropertyState* pkState, const NiDynamicEffectState* pkEffects, const NiTransform& kWorld, const NiBound& kWorldBound);
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 F0x008000F0 XB1.2.1 ? PC1.2 F0x007BD5F0 PC1.1 F0x0085FF90 PC1.0 F0x00898D40 XB1.0 ?.
    virtual void ReloadShaders();
    // FUNCTION PC1.2.1 0x00800B70 XB1.2.1 0x8271CC68 PC1.2 0x0080FDD0 PC1.1 0x008A2460 PC1.0 0x008A18F0 XB1.0 ?.
    RefractionShader();
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x00800CF0 XB1.2.1 0x8271D880 PC1.2 0x0080FF50 PC1.1 0x008A25D0 PC1.0 0x008A1A60 XB1.0 ?.
    UInt32 UpdatePipeline(NiGeometry* apGeometry, const NiSkinInstance* apSkin, NiGeometryData::RendererData* apRendererData, const NiPropertyState* apState, const NiDynamicEffectState* apEffects, const NiTransform& arWorld, const NiBound& arWorldBound);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x008002F0 XB1.2.1 0x8271C8E8 PC1.2 0x0080F550 PC1.1 0x008A1B30 PC1.0 0x008A0FC0 XB1.0 ?.
    virtual bool SetupGeometry(NiGeometry* apGeometry);
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x00800750 XB1.2.1 0x8271CA80 PC1.2 0x0080F9B0 PC1.1 0x008A1FC0 PC1.0 0x008A1450 XB1.0 ?.
    virtual void LoadShaders();
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x00800900 XB1.2.1 0x8271D5B0 PC1.2 0x0080FB60 PC1.1 0x008A2160 PC1.0 0x008A15F0 XB1.0 ?.
    virtual bool LoadStagesAndPasses();
    // Name src: inferred.
    // FUNCTION PC1.2.1 F0x007F56E0 XB1.2.1 ? PC1.2 F0x00804940 PC1.1 0x008A2370 PC1.0 0x008A1800 XB1.0 ?.
    virtual void SetPassShaders();
    // Name src: inferred.
    // FUNCTION PC1.2.1 0x00800440 XB1.2.1 0x8271D268 PC1.2 0x0080F6A0 PC1.1 0x008A1CD0 PC1.0 0x008A1160 XB1.0 ?.
    void Render(NiGeometry* apGeometry, BSRenderedTexture** appSource, BSRenderedTexture** appTarget, bool abFullRect);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008002E0 XB1.2.1 0x8271CDF0 PC1.2 0x0080F540 PC1.1 0x008A1B20 PC1.0 0x008A0FB0 XB1.0 ?.
    virtual bool IsActive() const;
    // FUNCTION PC1.2.1 0x00800110 XB1.2.1 0x8271CE10 PC1.2 0x0080F370 PC1.1 0x008A1970 PC1.0 0x008A0DF0 XB1.0 ?.
    virtual ~RefractionShader();

    NiPointer<NiD3DVertexShader> aspVertexShader90[1]; // 90. Name src: inferred
    NiPointer<NiD3DPixelShader> aspPixelShader94[1]; // 94. Name src: inferred
    UInt32 uiMode;                       // 98. Name src: inferred
    NiD3DPassPtr aspPass9C[1];            // 9C. Name src: inferred
    NiPointer<NiTexture> pkTextureA0; // A0. Name src: inferred
    float afTexRatio0[4];                 // A4. Name src: inferred
    float afTexRatio1[4];                 // B4. Name src: inferred
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 F0x00800B10 XB1.2.1 ? PC1.2 F0x0080FD70 PC1.1 F0x008A2410 PC1.0 F0x008A18A0 XB1.0 ?.
    virtual void ClearPassStages();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x00741360 XB1.2.1 ? PC1.2 F0x004195D0 PC1.1 F0x004185F0 PC1.0 F0x00802B80 XB1.0 ?.
    virtual SInt32 GetShaderType();
};

// Returns the shared resource handle, creating it first when requested and missing.
// Name src: inferred.
// FUNCTION PC1.2.1 0x00800B30 XB1.2.1 0x8271CBF0 PC1.2 0x0080FD90 PC1.1 0x008A2420 PC1.0 0x008A18B0 XB1.0 ?.
BSRenderedTexture* GetNormalsTexture(bool abCreate);

// Name src: inferred.
// FUNCTION PC1.2.1 0x00800FB0 XB1.2.1 ? PC1.2 0x008104A0 PC1.1 0x008B1030 PC1.0 0x008B04E0 XB1.0 ?.
void SetShaderCachePath(const char* apName);

#endif
