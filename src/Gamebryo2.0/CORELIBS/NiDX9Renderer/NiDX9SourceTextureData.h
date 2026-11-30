// File src: OR PDB (W:/Altar/Oblivion/Sources/VtsNullRenderer/NiDX9SourceTextureData.h).
#ifndef GAMEBRYO_NIDX9SOURCETEXTUREDATA_H
#define GAMEBRYO_NIDX9SOURCETEXTUREDATA_H

#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiDX9TextureData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPalette.h"

class NiPixelData;

extern UInt32 g_sourceTextureMemory;
extern UInt32 g_sourceTexturePageWaste;
extern UInt32 g_sourceCubeMapMemory;
extern UInt32 g_sourceCubeMapPageWaste;

// CLASS NiDX9SourceTextureData. Name src: EXE
class NiSourceTexture;
// Type location src: Gamebryo 2.3.0.1.
class NiDX9SourceTextureData : public NiDX9TextureData
{
public:
    // Args src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x00760BF0 XB1.2.1 ? PC1.2 0x00899AB0 PC1.1 0x006C5670 PC1.0 0x006C5550 XB1.0 ?.
    __declspec(nothrow) NiDX9SourceTextureData(NiTexture* owner, NiDX9Renderer* renderer);
    // FUNCTION PC1.2.1 0x00760C60 XB1.2.1 0x825D0EA8 PC1.2 0x00899B30 PC1.1 0x006C56D0 PC1.0 0x006C55B0 XB1.0 ?.
    __declspec(nothrow) virtual ~NiDX9SourceTextureData();
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 F0x007616D0 XB1.2.1 ? PC1.2 F0x008FB380 PC1.1 F0x00499B30 PC1.0 F0x004CD130 XB1.0 ?.
    virtual NiDX9SourceTextureData* GetAsSourceTexture() { return this; }
    // Name & args src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x007609C0 XB1.2.1 ? PC1.2 0x00899880 PC1.1 0x006C5410 PC1.0 0x006C52F0 XB1.0 ?.
    virtual bool InitializeFromD3DTexture(D3DBaseTexturePtr pkD3DTexture);
    // Name & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (NiPixelDataPtr -> NiPointer<NiPixelData>).
    // FUNCTION PC1.2.1 0x007615F0 XB1.2.1 0x825D1058 PC1.2 0x0089A4C0 PC1.1 0x006C60A0 PC1.0 0x006C5F80 XB1.0 ?.
    virtual void Update();
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x00760C50 XB1.2.1 ? PC1.2 0x00899B20 PC1.1 0x006C56C0 PC1.0 0x006C55A0 XB1.0 ?.
    virtual NiPalette* GetPalette() const;

    // Name src: inferred.
    // FUNCTION PC1.2.1 0x00760DA0 XB1.2.1 0x825D1D08 PC1.2 0x00899C70 PC1.1 0x006C5810 PC1.0 0x006C56F0 XB1.0 ?.
    bool LoadTextureFile(const char* path, NiDX9Renderer* renderer,
        const UInt32* formatPrefs);

protected:
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (restructured).
    // FUNCTION PC1.2.1 0x00760D70 XB1.2.1 ? PC1.2 0x00899C40 PC1.1 0x006C57E0 PC1.0 0x006C56C0 XB1.0 ?.
    bool UpdatePalette(NiPalette* pkNewPalette);
    // Name src: EXE. Args src: Gamebryo 1.2.2.6. Locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (m_usLevels -> m_uiLevels; -(unsigned short); NIASSERT -> assert; m_usLevels -> m_uiLevels).
    // FUNCTION PC1.2.1 0x00760CC0 XB1.2.1 0x825D0F78 PC1.2 0x00899B90 PC1.1 0x006C5730 PC1.0 0x006C5610 XB1.0 ?.
    void CopyDataToSurface(const NiPixelData& kPixels);
    // Name src: Gamebryo 1.2.2.6. Args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (restructured).
    // FUNCTION PC1.2.1 0x00760860 XB1.2.1 ? PC1.2 0x00899720 PC1.1 0x006C5290 PC1.0 0x006C5170 XB1.0 ?.
    static void CopyDataToSurfaceLevel(const NiPixelData& kPixels,
        UInt32 uiLevel, D3DSurfacePtr pkMipLevel, UInt32 uiFace = 0);

public:

    UInt32 m_uiMemorySize;                 // 60. Name src: inferred
    UInt8 m_bReplacementData;              // 64. Name src: Gamebryo 1.2.2.6
    bool m_bMipmap;                        // 65. Name src: Gamebryo 1.2.2.6
    UInt32 m_uiFormattedSize;              // 68. Name src: Gamebryo 1.2.2.6
    NiPointer<NiPalette> m_spPalette;      // 6C. Name src: Gamebryo 1.2.2.6
    UInt32 m_uiLevelsSkipped;              // 70. Name src: Gamebryo 1.2.2.6
    UInt32 m_uiSourceRevID;                // 74. Name src: Gamebryo 1.2.2.6
    UInt32 m_uiPalRevID;               // 78. Name src: Gamebryo 1.2.2.6

public:
    // Donor API declarations (NiDX9SourceTextureData; Gamebryo 2.3.0.1 / 1.2.2.6).
    // Name & args src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x00761270 XB1.2.1 0x825D1EC8 PC1.2 0x0089A140 PC1.1 0x006C5D10 PC1.0 0x006C5BF0 XB1.0 ?.
    static NiDX9SourceTextureData* Create(NiSourceTexture* pkTexture, NiDX9Renderer* pkRenderer);
    static bool SetMipmapSkipLevel(unsigned int uiSkip);
    static unsigned int GetMipmapSkipLevel();
    // Name src: EXE. Args src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x00760700 XB1.2.1 0x825D06F0 PC1.2 0x008995C0 PC1.1 0x006C5120 PC1.0 0x006C5000 XB1.0 ?.
    bool CreateSurf(const NiPixelData& kPixels);
    static unsigned int ms_uiSkipLevels;
    bool LoadTextureFile(const char* pcFilename, NiDX9Renderer* pkRenderer, const NiTexture::FormatPrefs& kPrefs);
};

// Type location src: inferred.
// CLASS NiDX9SourceCubeMapData. Name src: EXE
class NiDX9SourceCubeMapData : public NiDX9SourceTextureData
{
public:
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    __declspec(nothrow) NiDX9SourceCubeMapData(NiTexture* owner, NiDX9Renderer* renderer)
        : NiDX9SourceTextureData(owner, renderer)
    {
        m_uiSourceRevID = 0;
        m_uiMemorySize = 0;
    }
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    __declspec(nothrow) inline virtual ~NiDX9SourceCubeMapData()
    {
        g_sourceCubeMapMemory -= m_uiMemorySize;
        UInt32 rounded = m_uiMemorySize & 0xFFFFF000;
        UInt32 waste = 0;
        if (rounded != m_uiMemorySize)
            waste = rounded - m_uiMemorySize + 0x1000;
        g_sourceCubeMapPageWaste -= waste;
    }

    // Name src: Gamebryo 1.2.2.6. Locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (NIASSERT -> assert; NiPixelDataPtr -> NiPointer<NiPixelData>).
    // FUNCTION PC1.2.1 0x007748F0 XB1.2.1 0x825D5DB0 PC1.2 0x008B5B10 PC1.1 0x006D96E0 PC1.0 0x006D9730 XB1.0 ?.
    virtual void Update();

    friend NiDX9TextureData* NiDX9SourceCubeMapData_Create(NiTexture* texture,
        NiDX9Renderer* renderer);

protected:
    // Name src: EXE.
    // FUNCTION PC1.2.1 0x00774420 XB1.2.1 0x825D5620 PC1.2 0x008B5640 PC1.1 0x006D9200 PC1.0 0x006D9250 XB1.0 ?.
    bool CreateCubeMap();
    // Name src: Gamebryo 1.2.2.6. Locals src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 0x007744D0 XB1.2.1 0x825D5718 PC1.2 0x008B56F0 PC1.1 0x006D92C0 PC1.0 0x006D9310 XB1.0 ?.
    void CopyDataToCubeMapFace(const NiPixelData& kPixels, UInt32 uiFace);

public:
    UInt32 m_uiSourceRevID;                 // 7C. Name src: Gamebryo 2.3.0.1

public:
    // Donor API declarations (NiDX9SourceCubeMapData; Gamebryo 2.3.0.1 / 1.2.2.6).
};

extern SInt32 g_iTexMipMapSkip;

extern SInt32 g_iTexMipMapMinimum;

#endif
