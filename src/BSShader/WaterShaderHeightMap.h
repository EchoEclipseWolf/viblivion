// File src: OR PDB (W:/Altar/Oblivion/Sources/VtsNullRenderer/WaterShaderHeightMap.h).
#ifndef GAMEBRYO_WATERSHADERHEIGHTMAP_H
#define GAMEBRYO_WATERSHADERHEIGHTMAP_H

#include "Gamebryo2.0/CORELIBS/NiMain/NiColor.h"
#include "BSShader/BSShader.h"
#include "BSShader/BSShaderManager.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DShader.h"
#include "Types.h"

// Type location src: OR PDB.
// CLASS WaterShaderHeightMap. Name src: EXE
class WaterShaderHeightMap : public BSImageSpaceShader
{
public:
    // Name src: inferred.
    // FUNCTION PC1.2.1 0x007E1430 XB1.2.1 0x826FC738 PC1.2 0x007F0430 PC1.1 0x00880FD0 PC1.0 0x00882B60 XB1.0 ?.
    static BSShaderManager::SDInfo* CreateShader();
    // GLOBAL PC1.2.1 0x00B45FD4 XB1.2.1 ? PC1.2 0x00BA1B54 PC1.1 0x00B6BDCC PC1.0 0x00B526F0 XB1.0 ?. Name src: OR PDB
    static float fFrequency;
    // GLOBAL PC1.2.1 0x00B45FD8 XB1.2.1 ? PC1.2 0x00BA1B58 PC1.1 0x00000044 PC1.0 0x00000044 XB1.0 ?. Name src: OR PDB
    static float fAmplitude;
    // GLOBAL PC1.2.1 0x00B45FC4 XB1.2.1 ? PC1.2 0x00BA1B44 PC1.1 0x0000003C PC1.0 0x0000003C XB1.0 ?. Name src: OR PDB
    static float fWindVelocity;
    // GLOBAL PC1.2.1 0x00B45FC0 XB1.2.1 ? PC1.2 0x00BA1B40 PC1.1 0x00000040 PC1.0 0x00000040 XB1.0 ?. Name src: OR PDB
    static float fWindDirection;
    // GLOBAL PC1.2.1 0x00B45FE4 XB1.2.1 ? PC1.2 0x00BA1B64 PC1.1 0x00B6BDDC PC1.0 0x00B52700 XB1.0 ?. Name src: OR PDB
    static NiColorA fInvResolution;
    // GLOBAL PC1.2.1 0x00B45FD0 XB1.2.1 ? PC1.2 0x00BA1B50 PC1.1 0x00B6BDC8 PC1.0 0x00B526EC XB1.0 ?. Name src: OR PDB
    static bool bUseWaterHiRes;
    // GLOBAL PC1.2.1 0x00B45FD1 XB1.2.1 ? PC1.2 0x00BA1B51 PC1.1 0x00B6BDD4 PC1.0 0x00B526F8 XB1.0 ?. Name src: OR PDB
    static bool bNormals;
    // GLOBAL PC1.2.1 0x00B45FCC XB1.2.1 ? PC1.2 0x00BA1B4C PC1.1 0x00B6BDC4 PC1.0 0x00B526E8 XB1.0 ?. Name src: OR PDB
    static SInt32 iLog2GridResolution;
    // GLOBAL PC1.2.1 0x00B45FC8 XB1.2.1 ? PC1.2 0x00BA1B48 PC1.1 0x00B6BDC0 PC1.0 0x00B526E4 XB1.0 ?. Name src: OR PDB
    static SInt32 iGridResolution;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x00977C50 XB1.2.1 ? PC1.2 F0x004B20C0 PC1.1 F0x004A0610 PC1.0 F0x00775F20 XB1.0 ?.
    virtual bool IsActive() const;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x007DFA20 XB1.2.1 0x826FB110 PC1.2 0x007EEA20 PC1.1 0x0087F7B0 PC1.0 0x00881340 XB1.0 ?.
    NiDeclareRTTI;
    // FUNCTION PC1.2.1 0x007E0ED0 XB1.2.1 0x826FAF70 PC1.2 0x007EFED0 PC1.1 0x00880AB0 PC1.0 0x00882640 XB1.0 ?.
    WaterShaderHeightMap();
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x007E1120 XB1.2.1 0x826FC490 PC1.2 0x007F0120 PC1.1 0x00880CE0 PC1.0 0x00882870 XB1.0 ?.
    UInt32 UpdatePipeline(NiGeometry* apGeometry, const NiSkinInstance* apSkin, NiGeometryData::RendererData* apRendererData, const NiPropertyState* apState, const NiDynamicEffectState* apEffects, const NiTransform& arWorld, const NiBound& arWorldBound);
    // Name src: inferred.
    // FUNCTION PC1.2.1 0x007E17D0 XB1.2.1 0x826FC8B0 PC1.2 0x007F07D0 PC1.1 0x00881400 PC1.0 0x00882F90 XB1.0 ?.
    void Render(NiGeometry* apGeometry, BSRenderedTexture** appSource, BSRenderedTexture** appTarget, bool abFullRect);
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x007DFA30 XB1.2.1 0x826FA978 PC1.2 0x007EEA30 PC1.1 0x0087F7C0 PC1.0 0x00881350 XB1.0 ?.
    virtual void CreateConstantMaps();
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x007E0EB0 XB1.2.1 0x826FAF58 PC1.2 0x007EFEB0 PC1.1 0x00880AA0 PC1.0 0x00882630 XB1.0 ?.
    virtual void ClearPassStages();
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x007E0260 XB1.2.1 0x826FB850 PC1.2 0x007EF260 PC1.1 0x00880040 PC1.0 0x00881BD0 XB1.0 ?.
    virtual void ReloadShaders();
    // Anisotropic lobe weight for a pair of direction terms, driven by the global wind parameters.
    // Name src: inferred.
    // FUNCTION PC1.2.1 0x007DF640 XB1.2.1 0x826FA850 PC1.2 0x007EE640 PC1.1 0x0087F440 PC1.0 0x00880FD0 XB1.0 ?.
    float Phillips(float kx, float ky);
    // Name src: inferred.
    // FUNCTION PC1.2.1 0x007E06B0 XB1.2.1 0x826FBE60 PC1.2 0x007EF6B0 PC1.1 0x008803C0 PC1.0 0x00881F50 XB1.0 ?.
    void FillWaterUtilityTextures(bool* abFirstTimeThrough);
    // Name src: inferred.
    // FUNCTION PC1.2.1 0x007E0840 XB1.2.1 0x826FC020 PC1.2 0x007EF840 PC1.1 0x00880520 PC1.0 0x008820B0 XB1.0 ?.
    void FillWaterUtilityBuffers();
    // Builds the temporary grid rows and feeds them to the setup helpers.
    // Name src: inferred.
    // FUNCTION PC1.2.1 0x007E15C0 XB1.2.1 0x826FD368 PC1.2 0x007F05C0 PC1.1 0x00881150 PC1.0 0x00882CE0 XB1.0 ?.
    void Do_InitializeUtilityBuffers();
    // Releases every cached height map texture.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x007E0CB0 XB1.2.1 0x826FAE28 PC1.2 0x007EFCB0 PC1.1 0x008808B0 PC1.0 0x00882440 XB1.0 ?.
    void FreeUpTextureMemory();
    // Creates the missing height map textures and builds the grid.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x007E1710 XB1.2.1 0x826FB888 PC1.2 0x007F0710 PC1.1 0x00881280 PC1.0 0x00882E10 XB1.0 ?.
    void InitializeUtilityBuffers();
    // Name src: inferred.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool IsLoaded() { return bReady; }
    // Name src: inferred.
    // FUNCTION PC1.2.1 0x007E0270 XB1.2.1 0x826FB9A0 PC1.2 0x007EF270 PC1.1 0x00880050 PC1.0 0x00881BE0 XB1.0 ?.
    void FillFFTUtilityTextures(SInt32 iResolution, SInt32 iLog2Resolution);
    // Name src: inferred.
    // FUNCTION PC1.2.1 0x007DFBD0 XB1.2.1 0x826FAB88 PC1.2 0x007EEBD0 PC1.1 0x0087F9A0 PC1.0 0x00881530 XB1.0 ?.
    void LoadHeightMapShaders();
    // Name src: inferred.
    // FUNCTION PC1.2.1 0x007DFEE0 XB1.2.1 0x826FB590 PC1.2 0x007EEEE0 PC1.1 0x0087FCC0 PC1.0 0x00881850 XB1.0 ?.
    bool CreateHeightMapPass();
    // FUNCTION PC1.2.1 0x007DF7A0 XB1.2.1 0x826FB120 PC1.2 0x007EE7A0 PC1.1 0x0087F550 PC1.0 0x008810E0 XB1.0 ?.
    virtual ~WaterShaderHeightMap();

    float afTexRatio0[4];                 // 90. Name src: inferred
    float afTexRatio1[4];                 // A0. Name src: inferred
    NiPointer<NiD3DVertexShader> m_spVertexShader; // B0. Name src: inferred
    NiPointer<NiD3DPixelShader> apkPixelShaders[7]; // B4. Name src: inferred
    UInt32 uiMode;                        // D0. Name src: inferred
    NiD3DPassPtr spPassD4;                // D4. Name src: inferred
    NiPointer<BSRenderedTexture> spTexture0; // D8. Name src: inferred
    NiPointer<BSRenderedTexture> spTexture1; // DC. Name src: inferred
    NiPointer<BSRenderedTexture> spTexture2; // E0. Name src: inferred
    NiPointer<BSRenderedTexture> spTexture3; // E4. Name src: inferred
    NiPointer<BSRenderedTexture> spTexture4; // E8. Name src: inferred
    NiPointer<BSRenderedTexture> spTexture5; // EC. Name src: inferred
    NiPointer<BSRenderedTexture> spF0;    // F0. Name src: inferred
    NiPointer<BSRenderedTexture> spF4;    // F4. Name src: inferred
    float** ppfRowsF8;                    // F8. Name src: inferred
    float** ppfRowsFC;                    // FC. Name src: inferred
    float m_fTime;                          // 100. Name src: inferred
    float m_fPassNum;                       // 104. Name src: inferred
    bool bReady;                            // 108 height map textures and grid built. Name src: inferred
    UInt8 pad109[3];  // Name src: inferred
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 F0x007DF560 XB1.2.1 ? PC1.2 F0x007EE560 PC1.1 F0x00884450 PC1.0 F0x00885FC0 XB1.0 ?.
    virtual bool SetupGeometry(NiGeometry* apGeometry);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 F0x007DF570 XB1.2.1 ? PC1.2 F0x00808DE0 PC1.1 F0x00886FC0 PC1.0 F0x00888B00 XB1.0 ?.
    virtual UInt32 PreProcessPipeline(NiGeometry* pkGeometry, const NiSkinInstance* pkSkin, NiGeometryData::RendererData* pkRendererData, const NiPropertyState* pkState, const NiDynamicEffectState* pkEffects, const NiTransform& kWorld, const NiBound& kWorldBound);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 F0x007E2D40 XB1.2.1 ? PC1.2 F0x007EE570 PC1.1 F0x00886F90 PC1.0 F0x00888AF0 XB1.0 ?.
    virtual bool Initialize();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x008C4830 XB1.2.1 ? PC1.2 F0x00418E80 PC1.1 F0x00417FD0 PC1.0 F0x00807960 XB1.0 ?.
    virtual SInt32 GetShaderType();
};

// Draws a random value from a tabulated distribution and maps it to base + scale * sample.
// Name src: inferred.
// FUNCTION PC1.2.1 0x007DF580 XB1.2.1 0x826FA770 PC1.2 0x007EE580 PC1.1 0x0087F390 PC1.0 0x00880F20 XB1.0 ?.
float GetRandomSample(float afBase, float afScale);

extern WaterShaderHeightMap* g_pkWaterShaderHeightMap;

#endif
