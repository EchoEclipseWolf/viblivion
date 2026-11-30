// File src: OR PDB (W:/Altar/Oblivion/Sources/VtsNullRenderer/DebugShader.h).
#ifndef GAMEBRYO_DEBUGSHADER_H
#define GAMEBRYO_DEBUGSHADER_H

#include "BSShader/BSShader.h"
#include "BSShader/BSShaderManager.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DShader.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiScreenElements.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiScreenElementsData.h"
#include "Types.h"
class BSRenderedTexture;

// Type location src: FNV PDB.
// CLASS DebugShader. Name src: EXE
class DebugShader : public BSShader
{
public:
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x007FA910 XB1.2.1 0x82716C18 PC1.2 0x00809BB0 PC1.1 0x008AC6D0 PC1.0 0x008ABB60 XB1.0 ?.
    static BSShaderManager::SDInfo* CreateShader();
    // FUNCTION PC1.2.1 0x007FA730 XB1.2.1 0x82715F70 PC1.2 0x008099D0 PC1.1 0x008AC500 PC1.0 0x008AB990 XB1.0 ?.
    DebugShader();
    // Name src: Gamebryo 1.2.2.6. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x007F9B40 XB1.2.1 0x82715E28 PC1.2 0x00808DD0 PC1.1 0x008AB990 PC1.0 0x008AAE20 XB1.0 ?.
    virtual bool SetupGeometry(NiGeometry* apGeometry);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x007F9D00 XB1.2.1 0x82716068 PC1.2 0x00808FA0 PC1.1 0x008ABB30 PC1.0 0x008AAFC0 XB1.0 ?.
    virtual SInt32 GetShaderType();
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x007FA580 XB1.2.1 0x827169E8 PC1.2 0x00809820 PC1.1 0x008AC380 PC1.0 0x008AB810 XB1.0 ?.
    virtual bool Initialize();
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x007FA460 XB1.2.1 0x82715F68 PC1.2 0x00809700 PC1.1 0x008AC290 PC1.0 0x008AB720 XB1.0 ?.
    virtual void ReloadShaders();
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x007FA220 XB1.2.1 0x827166C8 PC1.2 0x008094C0 PC1.1 0x008AC050 PC1.0 0x008AB4E0 XB1.0 ?.
    bool LoadStagesAndPasses();
    // Name & args src: FNV PDB.
    // FUNCTION PC1.2.1 0x007FA470 XB1.2.1 0x827168D8 PC1.2 0x00809710 PC1.1 0x008AC2A0 PC1.0 0x008AB730 XB1.0 ?.
    void SetTextureToRender(NiTexture* apTexture);
    // Name src: Gamebryo 1.2.2.6. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x007FA890 XB1.2.1 0x82716B90 PC1.2 0x00809B30 PC1.1 0x008AC650 PC1.0 0x008ABAE0 XB1.0 ?.
    UInt32 UpdatePipeline(NiGeometry* apGeometry, const NiSkinInstance* apSkin, NiGeometryData::RendererData* apRendererData, const NiPropertyState* apState, const NiDynamicEffectState* apEffects, const NiTransform& arWorld, const NiBound& arWorldBound);
    // Name & args src: FNV PDB.
    // FUNCTION PC1.2.1 0x007F9D10 XB1.2.1 0x82716298 PC1.2 0x00808FB0 PC1.1 0x008ABB40 PC1.0 0x008AAFD0 XB1.0 ?.
    void RenderEffect(BSRenderedTexture* apTarget);
    // Name & locals src: FNV PDB.
    // FUNCTION PC1.2.1 0x007FA090 XB1.2.1 0x82715E30 PC1.2 0x00809330 PC1.1 0x008ABEC0 PC1.0 0x008AB350 XB1.0 ?.
    void LoadShaders();
    // FUNCTION PC1.2.1 0x007F9B50 XB1.2.1 0x82716070 PC1.2 0x00808DF0 PC1.1 0x008AB9A0 PC1.0 0x008AAE30 XB1.0 ?.
    virtual ~DebugShader();

    NiPointer<NiTexture> spTextureToRender[0x10]; // 7C. Name src: FNV PDB
    NiPointer<NiScreenElements> spScreenTriShape; // BC. Name src: FNV PDB
    NiPointer<NiRefObject> spVertexShader;       // C0. Name src: FNV PDB
    NiPointer<NiRefObject> spPixelShader;       // C4. Name src: FNV PDB
    UInt32 curTexIdx;                // C8. Name src: FNV PDB
public:
    // Name src: Gamebryo 1.2.2.6. Args src: FNV PDB.
    // FUNCTION PC1.2.1 F0x007DF570 XB1.2.1 ? PC1.2 0x00808DE0 PC1.1 F0x00886FC0 PC1.0 F0x00888B00 XB1.0 ?.
    virtual UInt32 PreProcessPipeline(NiGeometry* apGeometry, const NiSkinInstance* apSkin, NiGeometryData::RendererData* apBuffData, const NiPropertyState* apState, const NiDynamicEffectState* apEffects, const NiTransform& aWorld, const NiBound& aWorldBound);
};

#endif
