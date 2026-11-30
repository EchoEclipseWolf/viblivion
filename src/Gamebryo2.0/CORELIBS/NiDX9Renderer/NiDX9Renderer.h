// File src: OR PDB (W:/Altar/Oblivion/Sources/VtsNullRenderer/NiDX9Renderer.h).
#ifndef GAMEBRYO_NIDX9RENDERER_H
#define GAMEBRYO_NIDX9RENDERER_H

#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiDX9SystemDesc.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRenderer.h"

// CLASS NiDX9Renderer. Name src: EXE
// GLOBAL PC1.2.1 0x00B4215C XB1.2.1 ? PC1.2 0x00BA355C PC1.1 0x00B007B8 PC1.0 0x00AE6B00 XB1.0 ?. Name src: Gamebryo 2.3.0.1
extern UInt32 g_uiProjectedTextureFlags;

// Type location src: OR PDB.
class NiDX9Renderer : public NiRenderer
{
    friend int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpCmdLine, int nShowCmd);
    friend class Main;
    friend class BSRenderedTexture;
    friend class InterfaceManager; friend class Movie; friend class MoviePlayer;
public:
    // Name src: Skyrim map.
    // FUNCTION PC1.2.1 0x007D6A80 XB1.2.1 - PC1.2 0x007E5AB0 PC1.1 0x0087AB30 PC1.0 0x0087A960 XB1.0 -.
    bool BeginUsingRenderTargetGroup(NiRenderTargetGroup* apGroup, UInt32 auiClearMode);
    // Name src: Skyrim map.
    // FUNCTION PC1.2.1 0x007D6B00 XB1.2.1 - PC1.2 0x007E5B30 PC1.1 0x0087ABC0 PC1.0 0x0087A9F0 XB1.0 -.
    bool EndUsingRenderTargetGroup();
    // Name src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 0x007645C0 XB1.2.1 ? PC1.2 0x0089D510 PC1.1 0x006C92F0 PC1.0 0x006C91F0 XB1.0 ?.
    static void _SDMShutdown();
    // Map NiTexturingProperty clamp and filter modes to D3D sampler states (Gamebryo 2.3.0.1).
    // Type location src: inferred.
    class AddressSettings
    {
    public:
        D3DTEXTUREADDRESS m_eU;  // Name src: Gamebryo 1.2.2.6
        D3DTEXTUREADDRESS m_eV;  // Name src: Gamebryo 1.2.2.6
    };

    // Type location src: inferred.
    class FilterSettings
    {
    public:
        D3DTEXTUREFILTERTYPE m_eMin;  // Name src: Gamebryo 1.2.2.6
        D3DTEXTUREFILTERTYPE m_eMag;  // Name src: Gamebryo 1.2.2.6
        D3DTEXTUREFILTERTYPE m_eMip;  // Name src: Gamebryo 1.2.2.6
    };

    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static AddressSettings GetD3DClampMode(NiTexturingProperty::ClampMode eClamp)
    {
        return ms_akD3DAddressMapping[eClamp];
    }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static FilterSettings GetD3DFilterMode(NiTexturingProperty::FilterMode eFilter)
    {
        return ms_akD3DFilterMapping[eFilter];
    }

    // GLOBAL PC1.2.1 0x00B42130 XB1.2.1 ? PC1.2 0x00BA3530 PC1.1 0x00B00784 PC1.0 0x00AE6ACC XB1.0 ?. Name src: Gamebryo 2.3.0.1
    static AddressSettings ms_akD3DAddressMapping[NiTexturingProperty::CLAMP_MAX_MODES];
    // GLOBAL PC1.2.1 0x00B420E8 XB1.2.1 ? PC1.2 0x00BA34E8 PC1.1 0x00000004 PC1.0 0x00000004 XB1.0 ?. Name src: Gamebryo 2.3.0.1
    static FilterSettings ms_akD3DFilterMapping[NiTexturingProperty::FILTER_MAX_MODES];

    // Present parameters of the current onscreen target.
    // Name src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 0x00497E10 XB1.2.1 ? PC1.2 0x00497CD0 PC1.1 0x004903E0 PC1.0 0x00490740 XB1.0 ?.
    const D3DPRESENT_PARAMETERS* GetPresentParams() const;

    // Nested enums: Gamebryo 2.3.0.1 (TEX_NUM 22 matches m_aapkTextureFormats).
    // Type location src: Gamebryo 2.3.0.1.
    enum CapsFlags
    {
        CAPS_HARDWARESKINNING           = 0x00000002,
        CAPS_NONPOW2_CONDITIONAL_TEXT   = 0x00000004,
        CAPS_NONPOW2_TEXT               = 0x00000008
    };
    // Type location src: Gamebryo 2.3.0.1.
    enum FlagType
    {
        USE_NOFLAGS                      = 0x00000000,
        USE_MANUALDEPTHSTENCIL           = 0x00000001,
        USE_FULLSCREEN                   = 0x00000004,
        USE_STENCIL                      = 0x00000008,
        USE_16BITBUFFERS                 = 0x00000010,
        USE_MULTITHREADED                = 0x00000020,
        USE_FPU_PRESERVE                 = 0x00000040
    };
    // Type location src: Gamebryo 2.3.0.1.
    enum DeviceDesc
    {
        DEVDESC_PURE,
        DEVDESC_HAL_HWVERTEX,
        DEVDESC_HAL_MIXEDVERTEX,
        DEVDESC_HAL_SWVERTEX,
        DEVDESC_REF,
        DEVDESC_REF_HWVERTEX,
        DEVDESC_REF_MIXEDVERTEX,
        DEVDESC_NUM
    };
    // Type location src: Gamebryo 2.3.0.1.
    enum FrameBufferFormat
    {
        FBFMT_UNKNOWN = 0,
        FBFMT_R8G8B8,
        FBFMT_A8R8G8B8,
        FBFMT_X8R8G8B8,
        FBFMT_R5G6B5,
        FBFMT_X1R5G5B5,
        FBFMT_A1R5G5B5,
        FBFMT_A4R4G4B4,
        FBFMT_R3G3B2,
        FBFMT_A8,
        FBFMT_A8R3G3B2,
        FBFMT_X4R4G4B4,
        FBFMT_R16F,
        FBFMT_G16R16F,
        FBFMT_A16B16G16R16F,
        FBFMT_R32F,
        FBFMT_G32R32F,
        FBFMT_A32B32G32R32F,
        FBFMT_NUM
    };
    // Type location src: Gamebryo 2.3.0.1.
    enum DepthStencilFormat
    {
        DSFMT_UNKNOWN      =   0,
        DSFMT_D16_LOCKABLE =  70,
        DSFMT_D32          =  71,
        DSFMT_D15S1        =  73,
        DSFMT_D24S8        =  75,
        DSFMT_D16          =  80,
        DSFMT_D24X8        =  77,
        DSFMT_D24X4S4      =  79,
    };
    // Type location src: Gamebryo 2.3.0.1.
    enum PresentationInterval
    {
        PRESENT_INTERVAL_IMMEDIATE = 0,
        PRESENT_INTERVAL_ONE = 1,
        PRESENT_INTERVAL_TWO = 2,
        PRESENT_INTERVAL_THREE = 3,
        PRESENT_INTERVAL_FOUR = 4,
        PRESENT_INTERVAL_NUM
    };
    // Type location src: Gamebryo 2.3.0.1.
    enum SwapEffect
    {
        SWAPEFFECT_DEFAULT,
        SWAPEFFECT_DISCARD,
        SWAPEFFECT_FLIP,
        SWAPEFFECT_COPY,
        SWAPEFFECT_NUM
    };
    // Type location src: Gamebryo 2.3.0.1.
    enum FramebufferMode
    {
        FBMODE_DEFAULT,
        FBMODE_LOCKABLE,
        FBMODE_MULTISAMPLES_2,
        FBMODE_MULTISAMPLES_3,
        FBMODE_MULTISAMPLES_4,
        FBMODE_MULTISAMPLES_5,
        FBMODE_MULTISAMPLES_6,
        FBMODE_MULTISAMPLES_7,
        FBMODE_MULTISAMPLES_8,
        FBMODE_MULTISAMPLES_9,
        FBMODE_MULTISAMPLES_10,
        FBMODE_MULTISAMPLES_11,
        FBMODE_MULTISAMPLES_12,
        FBMODE_MULTISAMPLES_13,
        FBMODE_MULTISAMPLES_14,
        FBMODE_MULTISAMPLES_15,
        FBMODE_MULTISAMPLES_16,
        FBMODE_MULTISAMPLES_NONMASKABLE = 0x80000000,
        FBMODE_QUALITY_MASK             = 0x0000FFFF,
        FBMODE_NUM = 18
    };
    // Type location src: Gamebryo 2.3.0.1.
    enum RefreshRate
    {
        REFRESHRATE_DEFAULT   = 0
    };
    // Type location src: Gamebryo 2.3.0.1.
    enum TexFormat
    {
        TEX_RGB555,
        TEX_RGB565,
        TEX_RGB888,
        TEX_RGBA5551,
        TEX_RGBA4444,
        TEX_RGBA8888,
        TEX_PAL8,
        TEX_PALA8,
        TEX_DXT1,
        TEX_DXT3,
        TEX_DXT5,
        TEX_BUMP88,
        TEX_BUMPLUMA556,
        TEX_BUMPLUMA888,
        TEX_L8,
        TEX_A8,
        TEX_R16F,
        TEX_RG32F,
        TEX_RGBA64F,
        TEX_R32F,
        TEX_RG64F,
        TEX_RGBA128F,
        TEX_DEFAULT,
        TEX_NUM         = TEX_DEFAULT
    };
    // Type location src: Gamebryo 2.3.0.1.
    enum TexUsage
    {
        TEXUSE_TEX,
        TEXUSE_RENDERED_TEX,
        TEXUSE_CUBE,
        TEXUSE_RENDERED_CUBE,
        TEXUSE_NUM
    };
    // Type location src: Gamebryo 2.3.0.1.
    enum FramebufferStatus
    {
        FBSTATUS_OK,
        FBSTATUS_NOT_FOUND,
        FBSTATUS_NEEDS_RESET
    };
    // Type location src: Gamebryo 2.3.0.1.
    enum RecreateStatus
    {
        RECREATESTATUS_FAILED,
        RECREATESTATUS_RESTORED,
        RECREATESTATUS_OK,
    };
    enum
    {
        HW_BONE_LIMIT = 4
    };
    enum
    {
        VERTEX_FLAG_DX_TEXTUREMASK              = 0xFF000000,
        VERTEX_FLAG_DX_TEXTURESHIFT             = 24,
        VERTEX_FLAG_DX_HASNORMALS               = 0x00800000,
        VERTEX_FLAG_DX_HASCOLORS                = 0x00400000,
        VERTEX_FLAG_DX_HASBINORMALSTANGENTS     = 0x00200000
    };

    // Gamebryo 2.3.0.1 NiDX9Renderer.inl.
    // Name src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static unsigned int CreateVertexFlags(bool bHasColors, bool bHasNormals,
        bool bHasBinormalsTangents, unsigned int uiUVCount)
    {
        unsigned int uiFlags = 0;

        if (bHasColors)
            uiFlags |= VERTEX_FLAG_DX_HASCOLORS;

        if (bHasNormals)
            uiFlags |= VERTEX_FLAG_DX_HASNORMALS;

        if (bHasBinormalsTangents)
            uiFlags |= VERTEX_FLAG_DX_HASBINORMALSTANGENTS;

        uiFlags |= uiUVCount << VERTEX_FLAG_DX_TEXTURESHIFT;

        return uiFlags;
    }

    // Donor accessors (Gamebryo 1.2.2.6 NiDX9Renderer.inl).
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    LPDIRECT3DDEVICE9 GetD3DDevice() const { return m_pkD3DDevice9; }
    // Resets the FVF of the cached render passes.
    // Name src: inferred.
    // FUNCTION PC1.2.1 0x00768960 XB1.2.1 ? PC1.2 0x008A18B0 PC1.1 0x006CD470 PC1.0 0x006CD370 XB1.0 ?.
    void SetVertexFormat(UInt32 auiFVF);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    LPDIRECT3DDEVICE9 GetD3DDevice9() const { return m_pkD3DDevice9; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiDX9RenderState* GetRenderState() const { return reinterpret_cast<NiDX9RenderState*>(m_pkD3DRenderState); }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    const D3DMATRIX& GetD3DMat() const { return *reinterpret_cast<const D3DMATRIX*>(m_afD3DWorld); }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    const D3DMATRIX& GetInvView() const { return *reinterpret_cast<const D3DMATRIX*>(m_afInvView); }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiDX9TextureManager* GetTextureManager() const { return m_pkTextureManager; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiDX9VertexBufferManager* GetVBManager() const { return m_pkVBManager; }
    // Name src: inferred.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiDX9IndexBufferManager* GetIBManager() const { return m_pkIBManager; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    const NiDX9DeviceDesc* GetDeviceDesc() const { return m_pkDeviceDesc; }
    // Name src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static void ReleaseResource(LPDIRECT3DRESOURCE9 p) { p->Release(); }
    // Name src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static void ReleaseVBResource(LPDIRECT3DVERTEXBUFFER9 p) { p->Release(); }
    // Name src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static void ReleaseIBResource(LPDIRECT3DINDEXBUFFER9 p) { p->Release(); }
    // Name src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static void ReleaseTextureResource(LPDIRECT3DTEXTURE9 p) { p->Release(); }
    // Name src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static void ReleaseSwapChain(LPDIRECT3DSWAPCHAIN9 p) { p->Release(); }
    // Name src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static void ReleaseDevice(LPDIRECT3DDEVICE9 p) { p->Release(); }
    // Name src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static void ReleaseVertexDecl(LPDIRECT3DVERTEXDECLARATION9 p) { p->Release(); }
    typedef NiDX9ResetNotifyFunc RESETNOTIFYFUNC;
    typedef NiDX9LostDeviceNotifyFunc LOSTDEVICENOTIFYFUNC;
    static void (Warning)(const char* format, ...);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 F0x0060D0A0 XB1.2.1 ? PC1.2 F0x009569D0 PC1.1 F0x005287E0 PC1.0 F0x00463110 XB1.0 ?.
    static void Message(const char* format, ...);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 F0x0060D0A0 XB1.2.1 ? PC1.2 F0x009569D0 PC1.1 F0x005287E0 PC1.0 F0x00463110 XB1.0 ?.
    static void (Error)(const char* format, ...);
    // Name src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static void SetLastErrorString(const char* pcStr);
    // Name src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static D3DSWAPEFFECT GetSwapEffect(UInt32 eMode, UInt32 uiFBMode);

    // Type location src: inferred.
    // CLASS PrePackObject. Name src: Gamebryo 2.3.0.1
    struct PrePackObject
    {
        NiGeometryData* m_pkData;                      // 00. Name src: Gamebryo 1.2.2.6
        NiSkinInstance* m_pkSkin;                      // 04. Name src: Gamebryo 1.2.2.6
        NiSkinPartition::Partition* m_pkPartition;     // 08. Name src: Gamebryo 1.2.2.6
        NiD3DShaderDeclaration* m_pkShaderDecl;        // 0C. Name src: Gamebryo 1.2.2.6
        UInt32 m_uiBonesPerPartition;                  // 10. Name src: Gamebryo 1.2.2.6
        UInt32 m_uiBonesPerVertex;                     // 14. Name src: Gamebryo 1.2.2.6
        NiGeometryBufferData* m_pkBuffData;            // 18. Name src: Gamebryo 1.2.2.6
        UInt32 m_uiStream;                             // 1C. Name src: Gamebryo 1.2.2.6
        PrePackObject* m_pkNext;                       // 20. Name src: Gamebryo 1.2.2.6
    };
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x00769F00 XB1.2.1 0x825BC9C8 PC1.2 0x008A2E20 PC1.1 0x006CEC30 PC1.0 0x006CEC00 XB1.0 ?.
    NiDeclareRTTI;
    // Name & args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x00762550 XB1.2.1 0x825B3768 PC1.2 0x0089B450 PC1.1 0x006C7190 PC1.0 0x006C7070 XB1.0 ?.
    virtual const NiPixelFormat* FindClosestPixelFormat(
        NiTexture::FormatPrefs& kFmtPrefs) const;
    // Name & args src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 0x00764770 XB1.2.1 0x825B7710 PC1.2 0x0089D6C0 PC1.1 0x006C94A0 PC1.0 0x006C93A0 XB1.0 ?.
    virtual const NiPixelFormat* FindClosestDepthStencilFormat(
        const NiPixelFormat* pkFrontBufferFormat, UInt32 uiDepthBPP,
        UInt32 uiStencilBPP) const;
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00769F20 XB1.2.1 ? PC1.2 0x008A2E40 PC1.1 0x006CEC50 PC1.0 0x006CEC20 XB1.0 ?.
    virtual UInt32 GetFlags() const;
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00769F70 XB1.2.1 ? PC1.2 0x008A2E90 PC1.1 0x006CECA0 PC1.0 0x006CEC70 XB1.0 ?.
    virtual void SetDepthClear(float value);
    // Name & args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x00769F80 XB1.2.1 ? PC1.2 0x008A2EA0 PC1.1 0x006CECB0 PC1.0 0x006CEC80 XB1.0 ?.
    virtual float GetDepthClear() const;
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0076A170 XB1.2.1 ? PC1.2 0x008A3090 PC1.1 0x006CEE10 PC1.0 0x006CEDE0 XB1.0 ?.
    virtual void SetStencilClear(UInt32 uiClear);
    // Name & args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x0076A180 XB1.2.1 ? PC1.2 0x008A30A0 PC1.1 0x006CEE20 PC1.0 0x006CEDF0 XB1.0 ?.
    virtual UInt32 GetStencilClear() const;
    // Name & args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x00762590 XB1.2.1 ? PC1.2 0x0089B490 PC1.1 0x006C71D0 PC1.0 0x006C70B0 XB1.0 ?.
    virtual NiRenderTargetGroup* GetDefaultRenderTargetGroup() const;
    // Name & args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x00769F60 XB1.2.1 ? PC1.2 0x008A2E80 PC1.1 0x006CEC90 PC1.0 0x006CEC60 XB1.0 ?.
    virtual NiRenderTargetGroup* GetCurrentRenderTargetGroup();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00769F10 XB1.2.1 ? PC1.2 0x008A2E30 PC1.1 0x006CEC40 PC1.0 0x006CEC10 XB1.0 ?.
    virtual bool GetWidescreen();
    // Name & args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x00762570 XB1.2.1 ? PC1.2 0x0089B470 PC1.1 0x006C71B0 PC1.0 0x006C7090 XB1.0 ?.
    virtual UInt32 GetMaxBuffersPerRenderTargetGroup() const;
    // Name & args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x00762580 XB1.2.1 ? PC1.2 0x0089B480 PC1.1 0x006C71C0 PC1.0 0x006C70A0 XB1.0 ?.
    virtual bool GetIndependentBufferBitDepths() const;
    // Name src: Gamebryo 2.3.0.1. Args src: OR PDB. Body src: Gamebryo 1.2.2.6 (pkIm -> pkTexture).
    // FUNCTION PC1.2.1 0x007625C0 XB1.2.1 0x825B37C0 PC1.2 0x0089B4C0 PC1.1 0x006C7200 PC1.0 0x006C70E0 XB1.0 ?.
    virtual bool PrecacheTexture(NiTexture* pkTexture, bool bForceLoad = false, bool bLocked = false);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x007625D0 XB1.2.1 0x825B37D8 PC1.2 0x0089B4D0 PC1.1 0x006C7210 PC1.0 0x006C70F0 XB1.0 ?.
    virtual bool PurgeAllTextures(bool bPurgeLocked);
    // Name src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (m_spDefaultRenderTargetGroup -> m_pkCurrOnscreenRenderTargetGroup).
    // FUNCTION PC1.2.1 0x007625A0 XB1.2.1 0x825BCB60 PC1.2 0x0089B4A0 PC1.1 0x006C71E0 PC1.0 0x006C70C0 XB1.0 ?.
    virtual NiDepthStencilBuffer* GetDefaultDepthStencilBuffer() const;
    // Name src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (m_spDefaultRenderTargetGroup -> m_pkCurrOnscreenRenderTargetGroup).
    // FUNCTION PC1.2.1 0x007625B0 XB1.2.1 0x825BCB78 PC1.2 0x0089B4B0 PC1.1 0x006C71F0 PC1.0 0x006C70D0 XB1.0 ?.
    virtual Ni2DBuffer* GetDefaultBackBuffer() const;
    // Name & args src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 0x007625E0 XB1.2.1 0x825B52A8 PC1.2 0x0089B4E0 PC1.1 0x006C7220 PC1.0 0x006C7100 XB1.0 ?.
    virtual bool SetMipmapSkipLevel(UInt32 uiSkip);
    // Name src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 0x007625F0 XB1.2.1 0x825B52B8 PC1.2 0x0089B4F0 PC1.1 0x006C7230 PC1.0 0x006C7110 XB1.0 ?.
    virtual UInt32 GetMipmapSkipLevel() const;
    // Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
    // FUNCTION PC1.2.1 0x00767810 XB1.2.1 ? PC1.2 0x008A0760 PC1.1 0x006CC3B0 PC1.0 0x006CC2B0 XB1.0 ?.
    virtual void PurgeEffect(NiDynamicEffect* pLight);
    // Name & args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x00763020 XB1.2.1 0x825B5BC0 PC1.2 0x0089BF20 PC1.1 0x006C7CD0 PC1.0 0x006C7BB0 XB1.0 ?.
    virtual void PurgeScreenTextureRendererData(
        NiScreenTexture* pkScreenTexture);
    // Name & args src: Gamebryo 1.2.2.6. Locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 1.2.2.6 (pfS2WW2S -> pkS2WW2S; pfS2WW2S -> pkS2WW2S).
    // FUNCTION PC1.2.1 0x00763050 XB1.2.1 0x825B5BF0 PC1.2 0x0089BF50 PC1.1 0x006C7D00 PC1.0 0x006C7BE0 XB1.0 ?.
    virtual void PurgeSkinInstance(NiSkinInstance* pkSkinInstance);
    // Name src: Gamebryo 2.3.0.1. Args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00769F90 XB1.2.1 0x825BC9F0 PC1.2 0x008A2EB0 PC1.1 0x006CECC0 PC1.0 0x006CEC90 XB1.0 ?.
    virtual void SetBackgroundColor(const NiColor& kColor);
    // Name src: Gamebryo 2.3.0.1. Args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0076A040 XB1.2.1 0x825BCA50 PC1.2 0x008A2F60 PC1.1 0x006CED20 PC1.0 0x006CECF0 XB1.0 ?.
    virtual void SetBackgroundColor(const NiColorA& kColor);
    // Name src: Gamebryo 2.3.0.1. Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0076A110 XB1.2.1 0x825BCAC8 PC1.2 0x008A3030 PC1.1 0x006CED90 PC1.0 0x006CED60 XB1.0 ?.
    virtual void GetBackgroundColor(NiColorA& kColor) const;
    // Name & args src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 0x00764A20 XB1.2.1 ? PC1.2 0x0089D970 PC1.1 0x006C9740 PC1.0 0x006C9640 XB1.0 ?.
    virtual bool ValidateRenderTargetGroup(NiRenderTargetGroup* pkTarget);
    // Name & args src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 0x00764BB0 XB1.2.1 0x825B7DD8 PC1.2 0x0089DB00 PC1.1 0x006C98B0 PC1.0 0x006C97B0 XB1.0 ?.
    virtual bool IsDepthBufferCompatible(Ni2DBuffer* pkBuffer,
        NiDepthStencilBuffer* pkDSBuffer);
    // Name & args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x00763560 XB1.2.1 0x825BC280 PC1.2 0x0089C460 PC1.1 0x006C8200 PC1.0 0x006C80E0 XB1.0 ?.
    virtual bool CreateSourceTextureRendererData(NiSourceTexture* pkTexture);
    // Name & args src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 0x007635C0 XB1.2.1 0x825B6038 PC1.2 0x0089C4C0 PC1.1 0x006C8260 PC1.0 0x006C8140 XB1.0 ?.
    virtual bool CreateSourceCubeMapRendererData(NiSourceCubeMap* pkCubeMap);
    // Name src: Gamebryo 2.3.0.1. Args src: OR PDB.
    // FUNCTION PC1.2.1 0x007687D0 XB1.2.1 ? PC1.2 0x008A1720 PC1.1 0x006CD2F0 PC1.0 0x006CD1F0 XB1.0 ?.
    virtual bool Create2DBufferRendererData(Ni2DBuffer* pkBuffer,
        const NiPixelFormat* pkFormat);
    // Name & args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x00763620 XB1.2.1 0x825BC488 PC1.2 0x0089C520 PC1.1 0x006C82D0 PC1.0 0x006C81B0 XB1.0 ?.
    virtual void* LockDynamicTexture(const NiTexture::RendererData* pkRData, SInt32& iPitch);
    // Name src: EXE. Args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x007636F0 XB1.2.1 0x825BC578 PC1.2 0x0089C5F0 PC1.1 0x006C8390 PC1.0 0x006C8270 XB1.0 ?.
    virtual bool UnLockDynamicTexture(const NiTexture::RendererData* pkRData);
    // Name src: Gamebryo 2.3.0.1. Args src: OR PDB.
    // FUNCTION PC1.2.1 0x00764E50 XB1.2.1 ? PC1.2 0x0089DDA0 PC1.1 0x006C9B20 PC1.0 0x006C9A20 XB1.0 ?.
    virtual NiPixelData* TakeScreenShot(const NiRect<UInt32>* pkScreenRect);
    // Name src: EXE. Args src: OR PDB.
    // FUNCTION PC1.2.1 0x00764FE0 XB1.2.1 ? PC1.2 0x0089DF30 PC1.1 0x006C9CB0 PC1.0 0x006C9BB0 XB1.0 ?.
    virtual bool FastCopy(const Ni2DBuffer* pkSrc, Ni2DBuffer* pkDest, const NiRect<UInt32>* pkSrcRect = 0, UInt32 uiDestX = 0, UInt32 uiDestY = 0) const;
    // Name src: EXE. Args src: OR PDB. Locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (NIASSERT -> assert; NIASSERT -> assert; NIASSERT -> assert).
    // FUNCTION PC1.2.1 0x00765120 XB1.2.1 ? PC1.2 0x0089E070 PC1.1 0x006C9DF0 PC1.0 0x006C9CF0 XB1.0 ?.
    virtual bool Copy(const Ni2DBuffer* source, Ni2DBuffer* destination,
        const NiRect<UInt32>* sourceRect, const NiRect<UInt32>* destinationRect,
        Ni2DBuffer::CopyFilterPreference preference) const;
    // Name src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 0x00762480 XB1.2.1 0x825B4D10 PC1.2 0x0089B380 PC1.1 0x006C70F0 PC1.0 0x006C6FD0 XB1.0 ?.
    virtual const char* GetDriverInfo() const;
    // Name & args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x00761C50 XB1.2.1 0x8255FF38 PC1.2 0x0089AB50 PC1.1 0x006C6840 PC1.0 0x006C6720 XB1.0 ?.
    const char* GetBehaviorString() const;
    // Name src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 0x00763F60 XB1.2.1 ? PC1.2 0x007E5A30 PC1.1 0x006C8C80 PC1.0 0x006C8B50 XB1.0 ?.
    void LockCriticalSection();
    // Name src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 0x00763FA0 XB1.2.1 0x8211D910 PC1.2 0x007E5A70 PC1.1 0x006C8CC0 PC1.0 0x006C8B90 XB1.0 ?.
    void UnlockCriticalSection();
    // Name src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 0x00763FE0 XB1.2.1 0x825B6CE8 PC1.2 0x0089CF50 PC1.1 0x006C8D00 PC1.0 0x006C8BD0 XB1.0 ?.
    void LockPrecacheCriticalSection();
    // Name src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 0x00764040 XB1.2.1 0x825B6D38 PC1.2 0x0089CFB0 PC1.1 0x006C8D60 PC1.0 0x006C8C30 XB1.0 ?.
    void UnlockPrecacheCriticalSection();
    // Name & args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (NiDelete -> delete).
    // FUNCTION PC1.2.1 0x00767860 XB1.2.1 0x825BE598 PC1.2 0x008A07B0 PC1.1 0x006CC400 PC1.0 0x006CC300 XB1.0 ?.
    virtual void PurgeGeometryData(NiGeometryData* pkData);
    // Name & args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (NiDelete -> delete).
    // FUNCTION PC1.2.1 0x00767990 XB1.2.1 0x825BE710 PC1.2 0x008A08E0 PC1.1 0x006CC530 PC1.0 0x006CC430 XB1.0 ?.
    virtual void PurgeSkinPartitionRendererData(NiSkinPartition* pkSkinPartition);
    // Name src: Gamebryo 2.3.0.1. Args src: OR PDB.
    // FUNCTION PC1.2.1 0x00765290 XB1.2.1 0x825B5258 PC1.2 0x0089E1E0 PC1.1 0x006C9F60 PC1.0 0x006C9E60 XB1.0 ?.
    virtual bool PurgeTexture(NiTexture* pkTexture);
protected:
    // Name & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (NiDX92DBufferDataPtr -> NiPointer<NiDX92DBufferData>; -NIMETRICS_DX9RENDERER_RECORDMETRICS; +(void)0).
    // FUNCTION PC1.2.1 0x00769340 XB1.2.1 ? PC1.2 0x008A2250 PC1.1 0x006CDEF0 PC1.0 0x006CDEC0 XB1.0 ?.
    virtual bool Do_DisplayFrame();
    // Name & args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x0076BE00 XB1.2.1 ? PC1.2 0x008A4D20 PC1.1 0x006D09F0 PC1.0 0x006D09C0 XB1.0 ?.
    virtual bool Do_BeginFrame();
    // Name & args src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 0x007647E0 XB1.2.1 ? PC1.2 0x0089D730 PC1.1 0x006C9510 PC1.0 0x006C9410 XB1.0 ?.
    virtual bool Do_BeginUsingRenderTargetGroup(NiRenderTargetGroup* pkTarget,
        UInt32 uiClearMode);
    // Name & locals src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 0x00768D60 XB1.2.1 0x825B77B8 PC1.2 0x008A1C70 PC1.1 0x006CD8E0 PC1.0 0x006CD8B0 XB1.0 ?.
    virtual bool Do_EndUsingRenderTargetGroup();
public:
    // Name src: Gamebryo 2.3.0.1. Args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0040C1B0 XB1.2.1 ? PC1.2 0x0040C180 PC1.1 0x004084F0 PC1.0 0x00408620 XB1.0 ?.
    UInt32 AddResetNotificationFunc(RESETNOTIFYFUNC pfnNotify, void* pvData);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0040C280 XB1.2.1 ? PC1.2 0x0040C250 PC1.1 0x00408560 PC1.0 0x00408690 XB1.0 ?.
    UInt32 AddLostDeviceNotificationFunc(NiDX9NotifyFunction function,
        void* data);
    // Name src: EXE. Args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0076B3F0 XB1.2.1 ? PC1.2 0x008A4310 PC1.1 0x006D0150 PC1.0 0x006D0120 XB1.0 ?.
    bool LostDeviceRestore();
    // Name src: EXE.
    // FUNCTION PC1.2.1 0x0076A970 XB1.2.1 ? PC1.2 0x008A3890 PC1.1 0x006CF630 PC1.0 0x006CF600 XB1.0 ?.
    bool Recreate();
    // Name src: EXE.
    // FUNCTION PC1.2.1 0x0076B090 XB1.2.1 ? PC1.2 0x008A3FB0 PC1.1 0x006CFDC0 PC1.0 0x006CFD90 XB1.0 ?.
    RecreateStatus Recreate(UInt32 uiWidth, UInt32 uiHeight);
    // FUNCTION PC1.2.1 0x00769BE0 XB1.2.1 ? PC1.2 0x008A2B00 PC1.1 0x006CE930 PC1.0 0x006CE900 XB1.0 ?.
    NiDX9Renderer() throw();
    // Name src: inferred.
    // FUNCTION PC1.2.1 0x007641A0 XB1.2.1 ? PC1.2 0x0089D0F0 PC1.1 0x006C8EC0 PC1.0 0x006C8DC0 XB1.0 ?.
    void InitializeMembers();
    // Name src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 0x00761DF0 XB1.2.1 0x825B6B18 PC1.2 0x0089ACF0 PC1.1 0x006C6A60 PC1.0 0x006C6940 XB1.0 ?.
    static SInt32 CreateDirect3D();
    // Name src: EXE. Args src: Gamebryo 2.3.0.1. Locals src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x0076BD40 XB1.2.1 ? PC1.2 0x008A4C60 PC1.1 0x006D0930 PC1.0 0x006D0900 XB1.0 ?.
    static NiDX9Renderer* Create(UInt32 uiWidth, UInt32 uiHeight, UInt32 uiUseFlags, HWND kWndDevice, HWND kWndFocus, UInt32 uiAdapter = D3DADAPTER_DEFAULT, DeviceDesc eDesc = DEVDESC_PURE, FrameBufferFormat eFBFormat = FBFMT_UNKNOWN, DepthStencilFormat eDSFormat = DSFMT_UNKNOWN, PresentationInterval ePresentationInterval = PRESENT_INTERVAL_ONE, SwapEffect eSwapEffect = SWAPEFFECT_DEFAULT, UInt32 uiFBMode = FBMODE_DEFAULT, UInt32 uiBackBufferCount = 1, UInt32 uiRefreshRate = REFRESHRATE_DEFAULT);
#ifdef XENON
    // Name src: inferred.
    // FUNCTION PC1.2.1 - XB1.2.1 0x825BCBB0 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    static NiDX9Renderer* Create(UInt32 uiWidth, UInt32 uiHeight, UInt32 uiUseFlags, UInt32 uiUnk3, D3DFORMAT eDSFormat,
        PresentationInterval ePresentationInterval, UInt32 uiFBMode);
#endif
    // Name & locals src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 0x00769030 XB1.2.1 0x825BD3A8 PC1.2 0x008A1F40 PC1.1 0x006CDBA0 PC1.0 0x006CDB70 XB1.0 ?.
    void PerformPrecache();
    // Frees the geometry arrays a precached static object no longer needs.
    // Name src: inferred. Args src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 0x00765370 XB1.2.1 0x825B7E58 PC1.2 0x0089E2C0 PC1.1 0x006CA040 PC1.0 0x006C9F40 XB1.0 ?.
    void FreeGeometricData(NiGeometryData* pkData, NiSkinInstance* pkSkin, NiSkinPartition::Partition* pkPartition);
protected:
    // Name & args src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 0x00764C70 XB1.2.1 0x825B7B38 PC1.2 0x0089DBC0 PC1.1 0x006C9960 PC1.0 0x006C9860 XB1.0 ?.
    virtual void Do_ClearBuffer(const NiRect<float>* pkR, UInt32 uiMode);
public:
    // Name src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 0x00768890 XB1.2.1 0x825BC6D0 PC1.2 0x008A17E0 PC1.1 0x006CD3B0 PC1.0 0x006CD2B0 XB1.0 ?.
    bool IsHardwareSkinned(const NiGeometry* pkGeometry, const NiD3DShaderInterface* pkShader = 0);
protected:
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x007694F0 XB1.2.1 0x825BD828 PC1.2 0x008A2400 PC1.1 0x006CE0C0 PC1.0 0x006CE090 XB1.0 ?.
    virtual void Do_OnlyRenderShape(NiTriShape* shape);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00769700 XB1.2.1 ? PC1.2 0x008A2610 PC1.1 0x006CE2D0 PC1.0 0x006CE2A0 XB1.0 ?.
    virtual void Do_OnlyRenderTristrips(NiTriStrips* strips);
public:
    // Name src: EXE. Args src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 0x0076A1C0 XB1.2.1 0x825BCBB0 PC1.2 0x008A30E0 PC1.1 0x006CEE50 PC1.0 0x006CEE20 XB1.0 ?.
    bool Initialize(UInt32 width, UInt32 height, UInt32 useFlags,
        HWND hWndDevice, HWND hWndFocus, UInt32 adapter, UInt32 deviceDesc,
        UInt32 fbFormat, UInt32 dsFormat, UInt32 presentInterval,
        UInt32 swapEffect, UInt32 fbMode, UInt32 backBufferCount,
        UInt32 refreshRate);
    // Name src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 0x00763DE0 XB1.2.1 0x825BC7D8 PC1.2 0x0089CCE0 PC1.1 0x006C8A70 PC1.0 0x006C8950 XB1.0 ?.
    static const NiDX9SystemDesc* GetSystemDesc();
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00761CE0 XB1.2.1 ? PC1.2 0x0089ABE0 PC1.1 0x006C6950 PC1.0 0x006C6830 XB1.0 ?.
    static D3DMULTISAMPLE_TYPE GetMultiSampleType(UInt32 uiMode);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00761DA0 XB1.2.1 ? PC1.2 0x0089ACA0 PC1.1 0x006C6A10 PC1.0 0x006C68F0 XB1.0 ?.
    static UInt32 GetPresentInterval(UInt32 presentationInterval);
    // Name & locals src: Gamebryo 1.2.2.6. Args src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 0x00761E60 XB1.2.1 0x825B4900 PC1.2 0x0089AD60 PC1.1 0x006C6AD0 PC1.0 0x006C69B0 XB1.0 ?.
    bool InitializePresentParams(void* kWndDevice, UInt32 uiWidth,
        UInt32 uiHeight, UInt32 uiUseFlags, UInt32 uiFBMode,
        UInt32 eFBFormat, UInt32 eDSFormat, UInt32 uiBackBufferCount,
        UInt32 eSwapEffect, UInt32 uiRefreshRate,
        UInt32 ePresentationInterval,
        D3DPRESENT_PARAMETERS& kD3DPresentParams);
    // Name src: Gamebryo 2.3.0.1. Args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x007623D0 XB1.2.1 0x825CF430 PC1.2 0x0089B2D0 PC1.1 0x006C7040 PC1.0 0x006C6F20 XB1.0 ?.
    static bool ExpandDeviceType(UInt32 eDesc, UInt32& eDevType,
        UInt32& uiBehaviorFlags);
    // Name src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 0x00762110 XB1.2.1 0x825B7450 PC1.2 0x0089B010 PC1.1 0x006C6D80 PC1.0 0x006C6C60 XB1.0 ?.
    bool QueryDeviceCaps(const D3DPRESENT_PARAMETERS& kD3DPresentParams);
    // Name src: inferred.
    // FUNCTION PC1.2.1 0x00768C10 XB1.2.1 ? PC1.2 0x008A1B20 PC1.1 0x006CD790 PC1.0 0x006CD760 XB1.0 ?.
    bool CreateTextureFormats();
    // Name & args & locals src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 0x007637D0 XB1.2.1 ? PC1.2 0x0089C6D0 PC1.1 0x006C8460 PC1.0 0x006C8340 XB1.0 ?.
    void CreatePixelFormatArray(NiPixelFormat** ppkFormatArray, UInt32 uiUsage, D3DRESOURCETYPE eType);
    // Name & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (NiNew -> new).
    // FUNCTION PC1.2.1 0x00764630 XB1.2.1 0x825B4BE8 PC1.2 0x0089D580 PC1.1 0x006C9360 PC1.0 0x006C9260 XB1.0 ?.
    bool GenerateDefaultTextureData();
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiPixelFormat** GetTextureFormatArray(TexUsage eUse) { return m_aapkTextureFormats[eUse]; }
protected:
    // Name src: Gamebryo 1.2.2.6. Args src: OR PDB. Locals src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 0x00765990 XB1.2.1 0x825B9278 PC1.2 0x0089E8E0 PC1.1 0x006CA630 PC1.0 0x006CA530 XB1.0 ?.
    virtual void Do_RenderPoints(NiParticles* pkParticles);
    // Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
    // FUNCTION PC1.2.1 0x00766880 XB1.2.1 0x825B97F0 PC1.2 0x0089F7D0 PC1.1 0x006CB450 PC1.0 0x006CB350 XB1.0 ?.
    virtual void Do_RenderLines(NiLines* pkLines);
    // Name & args & locals src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 0x0076B160 XB1.2.1 0x825BF818 PC1.2 0x008A4080 PC1.1 0x006CFE90 PC1.0 0x006CFE60 XB1.0 ?.
    virtual void Do_RenderScreenTexture(NiScreenTexture* pkScreenTexture);
public:
    // Name src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 0x00769B60 XB1.2.1 0x825BEA10 PC1.2 0x008A2A70 PC1.1 0x006CE770 PC1.0 0x006CE740 XB1.0 ?.
    void PackScreenTextureGeomBuffer(NiScreenTexture* screen);
    // Builds the quad vertex, color, UV and index data of a screen texture.
    // Name src: inferred.
    // FUNCTION PC1.2.1 0x00767EA0 XB1.2.1 0x825BBA38 PC1.2 0x008A0DF0 PC1.1 0x006CCA00 PC1.0 0x006CC900 XB1.0 ?.
    void PackScreenTextureBuffer(NiScreenTexture* screen, UInt16 dirtyFlags);
    // Name & args & locals src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 0x007672F0 XB1.2.1 0x825BA510 PC1.2 0x008A0240 PC1.1 0x006CBEC0 PC1.0 0x006CBDC0 XB1.0 ?.
    void DrawPrimitive(NiGeometry* pkGeometry, NiGeometryData* pkData,
        NiSkinInstance* pkSkinInstance, const NiTransform& kWorld,
        const NiBound& kWorldBound, NiGeometryBufferData* pkBuffData);
    // Name src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 0x00768E90 XB1.2.1 0x825BF4A8 PC1.2 0x008A1DA0 PC1.1 0x006CD9F0 PC1.0 0x006CD9C0 XB1.0 ?.
    virtual bool PrecacheGeometry(NiGeometry* geometry,
        UInt32 bonesPerPartition, UInt32 bonesPerVertex,
        NiD3DShaderDeclaration* declaration);
    // Name & args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (NIASSERT -> assert; NiNew -> new).
    // FUNCTION PC1.2.1 0x00768470 XB1.2.1 0x825BEAD0 PC1.2 0x008A13C0 PC1.1 0x006CCF90 PC1.0 0x006CCE90 XB1.0 ?.
    bool PrePackGeometryBuffer(NiGeometry* pkGeom, NiGeometryData* pkData, UInt16 usTriCount, UInt16 usMaxTriCount, const UInt16* pusIndexArray, const UInt16* pusArrayLengths, UInt16 usArrayCount, NiD3DShaderDeclaration* pkShaderDecl = 0);
    // Name & args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (NIASSERT -> assert; NIASSERT -> assert; NIASSERT -> assert; NiNew -> new).
    // FUNCTION PC1.2.1 0x00768580 XB1.2.1 0x825BC0B8 PC1.2 0x008A14D0 PC1.1 0x006CD0A0 PC1.0 0x006CCFA0 XB1.0 ?.
    bool PrePackSkinnedGeometryBuffer(NiGeometry* pkGeom, NiGeometryData* pkData, NiSkinInstance* pkSkin, NiD3DShaderDeclaration* pkShaderDecl = 0, UInt32 uiBonesPerPartition = 0, UInt32 uiBonesPerVertex = 0);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x007633D0 XB1.2.1 0x825B5DA8 PC1.2 0x0089C2D0 PC1.1 0x006C8070 PC1.0 0x006C7F50 XB1.0 ?.
    bool ReservePrepackedBufferSpace(NiGeometryBufferData* pkBuffData,
        NiGeometryData* pkData, NiSkinPartition::Partition* pkPartition,
        NiD3DShaderDeclaration* pkShaderDecl);
protected:
    // Name src: Gamebryo 2.3.0.1. Args src: OR PDB.
    // FUNCTION PC1.2.1 0x00762640 XB1.2.1 0x825B80B0 PC1.2 0x0089B540 PC1.1 0x006C72C0 PC1.0 0x006C71A0 XB1.0 ?.
    virtual void Do_SetCameraData(const NiPoint3& kWorldLoc, const NiPoint3& kWorldDir,
        const NiPoint3& kWorldUp, const NiPoint3& kWorldRight, const NiFrustum& kFrustum,
        const NiRect<float>& kPort);
    // Name & args & locals src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 0x00762BE0 XB1.2.1 ? PC1.2 0x0089BAE0 PC1.1 0x006C7940 PC1.0 0x006C7820 XB1.0 ?.
    virtual void Do_SetScreenSpaceCameraData(const NiRect<float>* pkPort = 0);
public:
    // Name & locals src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 0x00766F30 XB1.2.1 0x825BDE70 PC1.2 0x0089FE80 PC1.1 0x006CBAE0 PC1.0 0x006CB9E0 XB1.0 ?.
    virtual void Do_EndBatch();
    // Name src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 0x00762FD0 XB1.2.1 ? PC1.2 0x0089BED0 PC1.1 0x006C7C80 PC1.0 0x006C7B60 XB1.0 ?.
    void EmptyBatch();
protected:
    // Name & args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x00762600 XB1.2.1 ? PC1.2 0x0089B500 PC1.1 0x006C7240 PC1.0 0x006C7120 XB1.0 ?.
    virtual bool Do_EndFrame();
public:
    // Name src: Gamebryo 2.3.0.1. Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00763010 XB1.2.1 ? PC1.2 0x0089BF10 PC1.1 0x006C7CC0 PC1.0 0x006C7BA0 XB1.0 ?.
    virtual void PurgeMaterial(NiMaterialProperty* pkMaterial);
    // Name src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (NIASSERT -> assert).
    // FUNCTION PC1.2.1 0x00769F30 XB1.2.1 ? PC1.2 0x008A2E50 PC1.1 0x006CEC60 PC1.0 0x006CEC30 XB1.0 ?.
    virtual bool GetLeftRightSwap() const;
    // Name & args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (NIASSERT -> assert).
    // FUNCTION PC1.2.1 0x00769F40 XB1.2.1 ? PC1.2 0x008A2E60 PC1.1 0x006CEC70 PC1.0 0x006CEC40 XB1.0 ?.
    virtual bool SetLeftRightSwap(bool bSwap);
    // Name src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (NIASSERT -> assert).
    // FUNCTION PC1.2.1 0x0076A190 XB1.2.1 ? PC1.2 0x008A30B0 PC1.1 0x006CEE30 PC1.0 0x006CEE00 XB1.0 ?.
    virtual float GetMaxFogValue() const;
    // Name & args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (NIASSERT -> assert).
    // FUNCTION PC1.2.1 0x0076A1A0 XB1.2.1 ? PC1.2 0x008A30C0 PC1.1 0x006CEE40 PC1.0 0x006CEE10 XB1.0 ?.
    virtual void SetMaxFogValue(float fFogVal);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x00725FA0 XB1.2.1 ? PC1.2 F0x008F18D0 PC1.1 F0x00745490 PC1.0 F0x00745580 XB1.0 ?.
    virtual UInt8* AllocateVertexBufferMemory(UInt32 size)
    {
    if (size)
        return (UInt8*)operator new(size);
    return 0;
    }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x0060CF60 XB1.2.1 ? PC1.2 F0x005A4610 PC1.1 F0x005A7320 PC1.0 F0x00597010 XB1.0 ?.
    virtual void ProtectVertexBufferMemory(void *,unsigned int)
    {
    }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x0060CF60 XB1.2.1 ? PC1.2 F0x005A4610 PC1.1 F0x005A7320 PC1.0 F0x00597010 XB1.0 ?.
    virtual void UnprotectVertexBufferMemory(void *,unsigned int)
    {
    }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x007C3190 XB1.2.1 ? PC1.2 F0x006B90A0 PC1.1 F0x0086C870 PC1.0 F0x0086A430 XB1.0 ?.
    virtual void FreeVertexBufferMemory(void* memory) { operator delete(memory); }
    // Name src: Gamebryo 2.3.0.1. Args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00768700 XB1.2.1 0x825BC370 PC1.2 0x008A1650 PC1.1 0x006CD220 PC1.0 0x006CD120 XB1.0 ?.
    virtual bool CreateRenderedTextureRendererData(
        NiRenderedTexture* texture);
    // Name & args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x00768740 XB1.2.1 ? PC1.2 0x008A1690 PC1.1 0x006CD260 PC1.0 0x006CD160 XB1.0 ?.
    virtual bool CreateRenderedCubeMapRendererData(
        NiRenderedCubeMap* pkCubeMap);
    // Name & args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x00768780 XB1.2.1 0x825B60C0 PC1.2 0x008A16D0 PC1.1 0x006CD2A0 PC1.0 0x006CD1A0 XB1.0 ?.
    virtual bool CreateDynamicTextureRendererData(NiDynamicTexture* pkTexture);
    // Name src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x0068F970 XB1.2.1 ? PC1.2 F0x0060CEB0 PC1.1 F0x004C06E0 PC1.0 F0x00465800 XB1.0 ?.
    virtual void CreatePaletteRendererData(class NiPalette *)
    {
    }
    // Name & args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (NIASSERT -> assert).
    // FUNCTION PC1.2.1 0x00762FB0 XB1.2.1 ? PC1.2 0x0089BEB0 PC1.1 0x006C7C60 PC1.0 0x006C7B40 XB1.0 ?.
    virtual void Do_BeginBatch(NiPropertyState* pkPropertyState,
        NiDynamicEffectState* pkEffectState);
    // Name & args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x0076B310 XB1.2.1 ? PC1.2 0x008A4230 PC1.1 0x006D0060 PC1.0 0x006D0030 XB1.0 ?.
    virtual void Do_BatchRenderShape(NiTriShape* pkTriShape);
    // Name src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 F0x0076B310 XB1.2.1 ? PC1.2 F0x008A4230 PC1.1 F0x006D0060 PC1.0 F0x006D0030 XB1.0 ?.
    virtual void Do_BatchRenderStrips(NiTriStrips* pkTriStrips);
protected:
    // Name & args src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 0x007693E0 XB1.2.1 0x825BDB30 PC1.2 0x008A22F0 PC1.1 0x006CDFB0 PC1.0 0x006CDF80 XB1.0 ?.
    virtual void Do_RenderShape(NiTriShape* pkTriShape);
    // Name src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 F0x007693E0 XB1.2.1 ? PC1.2 F0x008A22F0 PC1.1 F0x006CDFB0 PC1.0 F0x006CDF80 XB1.0 ?.
    virtual void Do_RenderTristrips(NiTriStrips* pkTriShape) { Do_RenderShape(reinterpret_cast<NiTriShape*>(pkTriShape)); }
public:
    // Name src: Gamebryo 2.3.0.1. Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00768830 XB1.2.1 ? PC1.2 0x008A1780 PC1.1 0x006CD350 PC1.0 0x006CD250 XB1.0 ?.
    virtual void RemoveRenderedCubeMapData(NiRenderedCubeMap* pkCubeMap);
    // Name src: Gamebryo 2.3.0.1. Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00768850 XB1.2.1 0x825B6160 PC1.2 0x008A17A0 PC1.1 0x006CD370 PC1.0 0x006CD270 XB1.0 ?.
    virtual void RemoveRenderedTextureData(NiRenderedTexture* pkTexture);
    // Name & args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x00768870 XB1.2.1 ? PC1.2 0x008A17C0 PC1.1 0x006CD390 PC1.0 0x006CD290 XB1.0 ?.
    virtual void RemoveDynamicTextureData(NiDynamicTexture* pkTexture);
    // Name & args & locals src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 0x00769960 XB1.2.1 0x825BE380 PC1.2 0x008A2870 PC1.1 0x006CE530 PC1.0 0x006CE500 XB1.0 ?.
    void AddToBatch(NiGeometry* pkGeometry);
    // Name src: Gamebryo 2.3.0.1. Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0076B320 XB1.2.1 0x825BE8C0 PC1.2 0x008A4240 PC1.1 0x006D0070 PC1.0 0x006D0040 XB1.0 ?.
    void ReleaseD3DShader(NiD3DShaderInterface* pkD3DShader);
    // Name & locals src: Gamebryo 2.3.0.1. Args src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x00767520 XB1.2.1 0x825BA818 PC1.2 0x008A0470 PC1.1 0x006CC0E0 PC1.0 0x006CBFE0 XB1.0 ?.
    void DrawSkinnedPrimitive(NiGeometry* pkGeometry, NiGeometryData* pkData,
        NiSkinInstance* pkSkinInstance, const NiTransform& kWorld,
        const NiBound& kWorldBound);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (m_pkRenderState -> if(m_pkD3DRenderState)m_pkD3DRenderState; +,false; LPDIRECT3DPIXELSHADER9 -> NiD3DPixelShaderHandle).
    // FUNCTION PC1.2.1 0x007630E0 XB1.2.1 0x825B5CE0 PC1.2 0x0089BFE0 PC1.1 0x006C7D80 PC1.0 0x006C7C60 XB1.0 ?.
    void PurgePixelShader(NiD3DPixelShader* pkShader);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (m_pkRenderState -> if(m_pkD3DRenderState)m_pkD3DRenderState; +,false; LPDIRECT3DVERTEXSHADER9 -> NiD3DVertexShaderHandle).
    // FUNCTION PC1.2.1 0x00763090 XB1.2.1 0x825B5C48 PC1.2 0x0089BF90 PC1.1 0x006C7D40 PC1.0 0x006C7C20 XB1.0 ?.
    void PurgeVertexShader(NiD3DVertexShader* pkShader);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x00767B40 XB1.2.1 0x825BAFB8 PC1.2 0x008A0A90 PC1.1 0x006CC6A0 PC1.0 0x006CC5A0 XB1.0 ?.
    bool PackGeometryBuffer(NiGeometryBufferData* pkBuffData, NiGeometryData* pkData, NiSkinInstance* pkSkinInstance = 0, NiD3DShaderDeclaration* pkShaderDecl = 0, bool bForce = false);
    // Name src: Gamebryo 1.2.2.6. Args & locals src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 0x00763130 XB1.2.1 0x825BB5D0 PC1.2 0x0089C030 PC1.1 0x006C7DC0 PC1.0 0x006C7CA0 XB1.0 ?.
    bool PackSkinnedGeometryBuffer(NiGeometryBufferData* pkBuffData, NiGeometryData* pkData, const NiSkinInstance* pkSkin, NiSkinPartition::Partition* pkPartition, NiD3DShaderDeclaration* pkShaderDecl = 0, bool bForce = false);
    // Name src: Gamebryo 2.3.0.1. Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0076B380 XB1.2.1 ? PC1.2 0x008A42A0 PC1.1 0x006D00D0 PC1.0 0x006D00A0 XB1.0 ?.
    void PurgeAllD3DShaders();
    // Name src: Gamebryo 2.3.0.1. Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0076B350 XB1.2.1 0x825BE908 PC1.2 0x008A4270 PC1.1 0x006D00A0 PC1.0 0x006D0070 XB1.0 ?.
    void PurgeD3DShader(NiD3DShaderInterface* pkD3DShader);
    // Name src: Gamebryo 2.3.0.1. Locals src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x007655F0 XB1.2.1 0x825B8D08 PC1.2 0x0089E540 PC1.1 0x006CA2B0 PC1.0 0x006CA1B0 XB1.0 ?.
    void CalculateBoneMatrices(const NiSkinInstance* pkSkinInstance, const NiTransform& kWorld, bool bTranspose = false, UInt32 uiBoneMatrixRegisters = 4, bool bPalettizedBones = false);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 2.3.0.1 (NIASSERT -> assert).
    // FUNCTION PC1.2.1 0x00765560 XB1.2.1 ? PC1.2 0x0089E4B0 PC1.1 0x006CA230 PC1.0 0x006CA130 XB1.0 ?.
    void SetSkinnedModelTransforms(const NiSkinInstance* pkSkin,
        const NiSkinPartition::Partition* pkPartition,
        const NiTransform& kWorld);
    // Name src: Gamebryo 1.2.2.6. Args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x00765480 XB1.2.1 0x825B8CC0 PC1.2 0x0089E3D0 PC1.1 0x006CA160 PC1.0 0x006CA060 XB1.0 ?.
    void SetModelTransform(const NiTransform& kXform, bool bPushToDevice = true);
    // Inserts a shader at the head of the renderer shader list.
    // Name src: Gamebryo 2.3.0.1. Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00769B10 XB1.2.1 0x825BABA8 PC1.2 0x008A2A20 PC1.1 0x006CE720 PC1.0 0x006CE6F0 XB1.0 ?.
    void RegisterD3DShader(NiD3DShaderInterface* pkD3DShader);
    // FUNCTION PC1.2.1 0x0076B5D0 XB1.2.1 0x825BECC0 PC1.2 0x008A44F0 PC1.1 0x006D01F0 PC1.0 0x006D01C0 XB1.0 ?.
    virtual ~NiDX9Renderer() throw();
    // Name src: Gamebryo 2.3.0.1. Args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0040C220 XB1.2.1 ? PC1.2 0x0040C1F0 PC1.1 0x00406B70 PC1.0 0x00406CA0 XB1.0 ?.
    bool RemoveResetNotificationFunc(RESETNOTIFYFUNC pfnNotify);
    bool RemoveResetNotificationFunc(UInt32 uiIndex);
    // Name src: Gamebryo 2.3.0.1. Args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0040C2F0 XB1.2.1 ? PC1.2 0x0040C2C0 PC1.1 0x00406C40 PC1.0 0x00406D70 XB1.0 ?.
    bool RemoveLostDeviceNotificationFunc(LOSTDEVICENOTIFYFUNC pfnNotify);
    bool RemoveLostDeviceNotificationFunc(UInt32 uiIndex);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    unsigned int FindResetNotificationFunc(RESETNOTIFYFUNC pfnNotify)
    {
        for (unsigned int i = 0; i < m_kResetNotifyFuncs.GetSize(); i++)
        {
            if (m_kResetNotifyFuncs.GetAt(i) == pfnNotify)
                return i;
        }
        return UINT_MAX;
    }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    unsigned int FindLostDeviceNotificationFunc(LOSTDEVICENOTIFYFUNC pfnNotify)
    {
        for (unsigned int i = 0; i < m_kLostDeviceNotifyFuncs.GetSize(); i++)
        {
            if (m_kLostDeviceNotifyFuncs.GetAt(i) == pfnNotify)
                return i;
        }
        return UINT_MAX;
    }
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x007640C0 XB1.2.1 ? PC1.2 0x0089D010 PC1.1 0x006C8DE0 PC1.0 0x006C8CB0 XB1.0 ?.
    void RemoveAllResetNotificationFuncs();
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00764130 XB1.2.1 ? PC1.2 0x0089D080 PC1.1 0x006C8E50 PC1.0 0x006C8D20 XB1.0 ?.
    void RemoveAllLostDeviceNotificationFuncs();

    // Name src: inferred.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static UInt32 GetProjectedTextureFlags() { return g_uiProjectedTextureFlags; }
    // Name src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool IsDynamicTexturesCapable() const
    { return m_bDynamicTexturesCapable; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiDX9LightManager* GetLightManager() const { return m_pkLightManager; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    const float* GetD3DWorld() const { return m_afD3DWorld; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    const float* GetD3DView() const { return m_afD3DView; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    const float* GetD3DProj() const { return m_afD3DProj; }

    union { void* m_pkD3DDevice; LPDIRECT3DDEVICE9 m_pkD3DDevice9; }; // 280. Name src: inferred
    D3DCAPS9 m_kD3DCaps9;                     // 284. Name src: Gamebryo 1.2.2.6
    void* m_kWndDevice;                       // 3B4. Name src: Gamebryo 1.2.2.6
    void* m_kWndFocus;                        // 3B8. Name src: Gamebryo 1.2.2.6
    mutable char m_acDriverDesc[0x200];               // 3BC. Name src: Gamebryo 1.2.2.6
    UInt32 m_uiAdapter;                       // 5BC. Name src: Gamebryo 1.2.2.6
    union { UInt32 m_uiDevType; D3DDEVTYPE m_eDevType; }; // 5C0. Name src: inferred
    UInt32 m_uiBehaviorFlags;                 // 5C4. Name src: Gamebryo 1.2.2.6
    union { bool m_bSoftwareVertexProcessing; bool m_bSWVertexCapable; }; // 5C8. Name src: inferred
    union { bool m_bMixedVertexProcessing; bool m_bSWVertexSwitchable; }; // 5C9. Name src: inferred
    void* m_pkAdapterDesc;                    // 5CC. Name src: Gamebryo 1.2.2.6
    NiDX9DeviceDesc* m_pkDeviceDesc;           // 5D0. Name src: Gamebryo 1.2.2.6
    union { UInt32 m_uiBackgroundColor; UInt32 m_uiBackground; }; // 5D4. Name src: inferred
    float m_fZClear;                      // 5D8. Name src: Gamebryo 1.2.2.6
    UInt32 m_uiStencilClear;                    // 5DC. Name src: Gamebryo 1.2.2.6
    UInt32 m_uiRendFlags;                    // 5E0. Name src: Gamebryo 1.2.2.6
    mutable char m_acBehavior[0x20];          // 5E4. Name src: Gamebryo 1.2.2.6
    NiTPointerMap<NiVBBlock*, PrePackObject*> m_kPrePackObjects; // 604. Name src: Gamebryo 2.3.0.1
    BatchedObject* m_pkBatchHead;             // 614. Name src: Gamebryo 1.2.2.6
    BatchedObject* m_pkBatchTail;             // 618. Name src: Gamebryo 1.2.2.6
    NiPropertyState* m_pkBatchedPropertyState; // 61C. Name src: Gamebryo 1.2.2.6
    NiDynamicEffectState* m_pkBatchedEffectState; // 620. Name src: Gamebryo 1.2.2.6
    NiPointer<NiD3DShaderInterface> m_spBatchedShader; // 624. Name src: Gamebryo 1.2.2.6
    NiPoint3 m_kCamRight;                     // 628. Name src: Gamebryo 1.2.2.6
    NiPoint3 m_kCamUp;                        // 634. Name src: Gamebryo 1.2.2.6
    NiPoint3 m_kModelCamRight;                // 640. Name src: Gamebryo 1.2.2.6
    NiPoint3 m_kModelCamUp;                   // 64C. Name src: Gamebryo 1.2.2.6
    NiBound m_kWorldBound;                   // 658. Name src: Gamebryo 1.2.2.6
    // No code in 0x700000-0x770000 addresses 0x668..0x677 (scanned for disp32); only the renderer ctor can touch it.
    UInt8 m_aucOpaque668[0x10];               // 668. Name src: inferred
    float m_fNearDepth;                       // 678. Name src: Gamebryo 1.2.2.6
    float m_fDepthRange;                      // 67C. Name src: Gamebryo 1.2.2.6
    D3DMATRIX m_kD3DIdentity;                 // 680. Name src: Gamebryo 1.2.2.6
    D3DVIEWPORT9 m_kD3DPort;                  // 6C0. Name src: Gamebryo 2.3.0.1
    UInt32 m_uiHWBones;                       // 6D8. Name src: Gamebryo 1.2.2.6
    UInt32 m_uiMaxStreams;                    // 6DC. Name src: Gamebryo 1.2.2.6
    UInt32 m_uiMaxPixelShaderVersion;         // 6E0. Name src: Gamebryo 1.2.2.6
    union { UInt32 m_uiVertexShaderVersion; UInt32 m_uiMaxVertexShaderVersion; }; // 6E4. Name src: inferred
    bool m_bMipmapCubeMaps;                   // 6E8. Name src: Gamebryo 1.2.2.6
    bool m_bDynamicTexturesCapable;           // 6E9. Name src: Gamebryo 2.3.0.1
    UInt32 m_uiResetCounter;                  // 6EC. Name src: Gamebryo 1.2.2.6
    bool m_bDeviceLost;                       // 6F0. Name src: Gamebryo 1.2.2.6
    NiPixelFormat* m_aapkTextureFormats[4][22]; // 6F4 [TEXUSE_NUM][TEX_NUM]. Name src: Gamebryo 1.2.2.6
    NiPixelFormat* m_apkDefaultTextureFormat[4]; // 854. Name src: Gamebryo 1.2.2.6
    NiPointer<NiPixelData> m_aspDefaultTextureData[4]; // 864. Name src: Gamebryo 1.2.2.6
    UInt32 m_eReplacementDataFormat;          // 874. Name src: Gamebryo 1.2.2.6
    NiRenderTargetGroup* m_spDefaultRenderTargetGroup; // 878. Name src: Gamebryo 2.3.0.1
    NiRenderTargetGroup* m_pkCurrRenderTargetGroup; // 87C. Name src: Gamebryo 2.3.0.1
    NiRenderTargetGroup* m_pkCurrOnscreenRenderTargetGroup; // 880. Name src: Gamebryo 2.3.0.1
    NiTPointerMap<void*, NiRenderTargetGroup*>
        m_kOnscreenRenderTargetGroups;        // 884. Name src: Gamebryo 2.3.0.1
    UInt32 m_uiMaxNumRenderTargets;           // 894. Name src: Gamebryo 2.3.0.1
    bool m_bIndependentBitDepths;             // 898. Name src: Gamebryo 1.2.2.6
    bool m_bMRTPostPixelShaderBlending;      // 899. Name src: Gamebryo 1.2.2.6
    NiPointer<NiPropertyState> m_spScreenTexturePropertyState; // 89C. Name src: Gamebryo 1.2.2.6
    NiD3DGeometryGroupManager* m_pkGeometryGroupManager; // 8A0. Name src: Gamebryo 1.2.2.6
    NiUnsharedGeometryGroup* m_pkDefaultGroup; // 8A4. Name src: Gamebryo 1.2.2.6
    NiDynamicGeometryGroup* m_pkDynamicGroup;  // 8A8. Name src: Gamebryo 1.2.2.6
    union { NiD3DRenderState* m_pkD3DRenderState; NiDX9RenderState* m_pkRenderState; }; // 8AC. Name src: inferred
    NiDX9VertexBufferManager* m_pkVBManager;   // 8B0. Name src: Gamebryo 1.2.2.6
    NiDX9IndexBufferManager* m_pkIBManager;   // 8B4. Name src: Gamebryo 1.2.2.6
    NiDX9TextureManager* m_pkTextureManager;  // 8B8. Name src: Gamebryo 1.2.2.6
    NiDX9LightManager* m_pkLightManager;      // 8BC. Name src: Gamebryo 1.2.2.6
    NiTPointerMap<NiRenderedTexture*, NiDX9RenderedTextureData*>
        m_kRenderedTextures;                  // 8C0. Name src: Gamebryo 1.2.2.6
    NiTPointerMap<NiRenderedCubeMap*, NiDX9RenderedCubeMapData*>
        m_kRenderedCubeMaps;                  // 8D0. Name src: Gamebryo 1.2.2.6
    NiTPointerMap<NiDynamicTexture*, NiDX9DynamicTextureData*>
        m_kDynamicTextures;                   // 8E0. Name src: Gamebryo 2.3.0.1
    NiPointer<NiTexture> m_spClipperImage;    // 8F0. Name src: Gamebryo 1.2.2.6
    NiTPointerList<NiPointer<NiDX92DBufferData> > m_kBuffersToUseAtDisplayFrame; // 8F4. Name src: Gamebryo 2.3.0.1
    NiTPointerList<NiD3DShaderInterface*> m_kD3DShaders; // 904. Name src: Gamebryo 1.2.2.6
    NiD3DShaderLibraryVersion m_kShaderLibraryVersion; // 914. Name src: Gamebryo 1.2.2.6
    UInt32 m_uiShaderVersionTail;             // 93C (aligns the 16-byte matrix block). Name src: inferred
    union { float m_afD3DWorld[16]; D3DMATRIX m_kD3DMat; }; // 940. Name src: inferred
    union { float m_afD3DView[16]; D3DMATRIX m_kD3DView; }; // 980. Name src: inferred
    union { float m_afD3DProj[16]; D3DMATRIX m_kD3DProj; }; // 9C0. Name src: inferred
    union { float m_afInvView[16]; D3DMATRIX m_kInvView; }; // A00. Name src: inferred
    NiPoint2* m_pkScreenTextureVerts;         // A40. Name src: Gamebryo 1.2.2.6
    NiColorA* m_pkScreenTextureColors;        // A44. Name src: Gamebryo 1.2.2.6
    NiPoint2* m_pkScreenTextureTexCoords;     // A48. Name src: Gamebryo 1.2.2.6
    UInt16 m_usNumScreenTextureVerts;         // A4C. Name src: Gamebryo 1.2.2.6
    UInt16* m_pusScreenTextureIndices;        // A50. Name src: Gamebryo 1.2.2.6
    UInt32 m_uiNumScreenTextureIndices;       // A54. Name src: Gamebryo 1.2.2.6
    UInt32 m_uiCreationWidth;           // A58. Name src: Gamebryo 1.2.2.6
    UInt32 m_uiCreationHeight;          // A5C. Name src: Gamebryo 1.2.2.6
    UInt32 m_uiCreationUseFlags;        // A60. Name src: Gamebryo 2.3.0.1
    HWND m_kCreationWndDevice;          // A64. Name src: Gamebryo 1.2.2.6
    HWND m_kCreationWndFocus;           // A68. Name src: Gamebryo 1.2.2.6
    UInt32 m_uiCreationAdapter;         // A6C. Name src: Gamebryo 1.2.2.6
    UInt32 m_eCreationDesc;             // A70. Name src: Gamebryo 1.2.2.6
    UInt32 m_eCreationFBFormat;         // A74. Name src: Gamebryo 1.2.2.6
    UInt32 m_eCreationDSFormat;         // A78. Name src: Gamebryo 1.2.2.6
    UInt32 m_eCreationPresentationInterval; // A7C. Name src: Gamebryo 1.2.2.6
    UInt32 m_eCreationSwapEffect;       // A80. Name src: Gamebryo 1.2.2.6
    UInt32 m_uiCreationFBMode;          // A84. Name src: Gamebryo 1.2.2.6
    UInt32 m_uiCreationBackBufferCount; // A88. Name src: Gamebryo 1.2.2.6
    UInt32 m_uiCreationRefreshRate;     // A8C. Name src: Gamebryo 1.2.2.6
    bool m_bWidescreen;                       // A90. Name src: inferred
    NiPointer<NiD3DDefaultShader> m_spLegacyDefaultShader; // A94. Name src: Gamebryo 2.3.0.1
    NiDX9ResetNotifyArray m_kResetNotifyFuncs;       // A98. Name src: Gamebryo 1.2.2.6
    NiDX9NotifyDataArray m_kResetNotifyFuncData;    // AA8. Name src: Gamebryo 1.2.2.6
    NiDX9LostNotifyArray m_kLostDeviceNotifyFuncs;  // AB8. Name src: Gamebryo 1.2.2.6
    NiDX9NotifyDataArray m_kLostDeviceNotifyFuncData; // AC8. Name src: Gamebryo 1.2.2.6

    // Name src: OR PDB.
    // Name src: OR PDB. Body: Gamebryo 2.3 donor.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static NiDX9Renderer* GetRenderer() { return (NiDX9Renderer*)ms_pkRenderer; }

    // Name src: OR PDB. Body: Gamebryo 2.3 donor.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void UseQuickDecals(bool bQuickDecals);
};

extern IDirect3D9* g_pkD3D9;

#endif
