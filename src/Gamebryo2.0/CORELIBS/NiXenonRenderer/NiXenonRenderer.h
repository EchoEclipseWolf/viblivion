// File src: FNV PDB (d:/_fallout3/platforms/common/code/gamebryo2.2/corelibs/nixenonrenderer/nixenonrenderer.h).
// Annotations in this library hold Xbox 360 addresses.
#ifndef GAMEBRYO_NIXENONRENDERER_H
#define GAMEBRYO_NIXENONRENDERER_H

#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DDefines.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DShaderLibraryVersion.h"
#include "Gamebryo2.0/CORELIBS/NiMain/Ni2DBuffer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRenderer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRenderTargetGroup.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTask.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTexture.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTList.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTPointerMap.h"

class NiXenonRenderer;
class NiXenonRenderedTextureData;
class NiXenonRenderedCubeMapData;
class NiXenonSourceTextureData;
class NiXenonDynamicTextureData;
class NiD3DVertexShader;
class NiD3DPixelShader;
class NiSourceCubeMap;
class NiSourceTexture;
class NiXenonTextureManager;
class NiXenonShaderDeclaration;
class NiXenon2DBufferData;
class NiDX9AdapterDesc;
class NiPropertyState;
class NiD3DShaderDeclaration;

// Type location src: inferred.
// CLASS NiXenon2DBufferData. Name src: FNV PDB
class NiXenon2DBufferData : public Ni2DBuffer::RendererData
{
public:
    // Virtual order: FNV PDB (its NiObject Is* run cut to the four Oblivion slots, as NiDX92DBufferData).
    // FUNCTION PC1.2.1 - XB1.2.1 ? PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    NiDeclareRootRTTI(NiXenon2DBufferData);
    // FUNCTION PC1.2.1 - XB1.2.1 ? PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    virtual NiNode* IsNode() { return 0; }
    // FUNCTION PC1.2.1 - XB1.2.1 ? PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    virtual NiGeometry* IsGeometry() { return 0; }
    // FUNCTION PC1.2.1 - XB1.2.1 ? PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    virtual NiTriBasedGeom* IsTriBasedGeom() { return 0; }
    // FUNCTION PC1.2.1 - XB1.2.1 ? PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    virtual NiParticles* IsParticlesGeom() { return 0; }
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 - XB1.2.1 ? PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    virtual D3DTexturePtr GetResolveDestination();
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 - XB1.2.1 ? PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    virtual bool CanDisplayFrame();
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 - XB1.2.1 ? PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    virtual bool DisplayFrame();
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 - XB1.2.1 ? PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    virtual D3DMULTISAMPLE_TYPE GetMSAAType();
    Ni2DBuffer* m_pkBuffer;                 // 08. Name src: FNV PDB
    const NiPixelFormat* m_pkPixelFormat;   // 0C. Name src: FNV PDB
    UInt32 m_eMSAAPref;                     // 10. Name src: FNV PDB
    D3DTexturePtr m_pkTexture;              // 14. Name src: inferred
};

// Type location src: inferred.
// CLASS NiXenonAdditionalDepthStencilBufferData. Name src: FNV PDB
class NiXenonAdditionalDepthStencilBufferData : public NiXenon2DBufferData
{
public:
    // Name src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 - XB1.2.1 ? PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    static NiXenonAdditionalDepthStencilBufferData* Create(LPDIRECT3DDEVICE9 pkD3DDevice9, NiDepthStencilBuffer*& pkBuffer,
        const NiPixelFormat* pkFormat);
};

// Type location src: inferred.
// CLASS NiXenonTextureData. Name src: EXE; virtual order as NiDX9TextureData
class NiXenonTextureData : public NiTexture::RendererData
{
public:
    static void ClearTextureData(NiXenonRenderer* pkRenderer);

    virtual ~NiXenonTextureData();
    virtual UInt32 GetWidth() const;
    virtual UInt32 GetHeight() const;
    virtual const NiPixelFormat* GetPixelFormat() const;
    virtual UInt32 GetLevels();
    virtual D3DBaseTexturePtr GetD3DTexture();
    virtual NiXenonRenderedTextureData* GetAsRenderedTexture();
    virtual NiXenonSourceTextureData* GetAsSourceTexture();
    virtual NiXenonDynamicTextureData* GetAsDynamicTexture();
    virtual bool InitializeFromD3DTexture(D3DBaseTexturePtr pkD3DTexture);
};

// Type location src: inferred.
// CLASS NiXenonSourceCubeMapData. Name src: EXE
class NiXenonSourceCubeMapData : public NiXenonTextureData
{
public:
    static NiXenonSourceCubeMapData* Create(NiSourceCubeMap* pkTexture, NiXenonRenderer* pkRenderer);
};

// Type location src: inferred.
// CLASS NiXenonSourceTextureData. Name src: EXE
class NiXenonSourceTextureData : public NiXenonTextureData
{
public:
    static NiXenonSourceTextureData* Create(NiSourceTexture* pkTexture, NiXenonRenderer* pkRenderer);
};

// Type location src: inferred.
// CLASS NiXenonRenderedTextureData. Name src: EXE
class NiXenonRenderedTextureData : public NiXenonTextureData
{
public:
    static NiXenonRenderedTextureData* Create(NiRenderedTexture* pkTexture, NiXenonRenderer* pkRenderer);
};

// Type location src: inferred.
// CLASS NiXenonRenderedCubeMapData. Name src: FNV PDB
class NiXenonRenderedCubeMapData : public NiXenonRenderedTextureData
{
public:
    static NiXenonRenderedCubeMapData* Create(NiRenderedCubeMap* pkCubeMap, NiXenonRenderer* pkRenderer);
};

// Type location src: inferred.
// CLASS NiXenonDynamicTextureData. Name src: EXE
class NiXenonDynamicTextureData : public NiXenonTextureData
{
public:
    static NiXenonDynamicTextureData* Create(NiDynamicTexture* pkTexture);
    // Xenon keeps no system-memory copy (no GetSysMemTexture slot): IsLocked is slot 10.
    virtual bool IsLocked();
    virtual void SetLocked(bool bLocked);
};

// Type location src: inferred.
// CLASS NiXenonRendererTask. Name src: EXE
class NiXenonRendererTask : public NiTask
{
};

// Type location src: inferred.
// CLASS NiXenonVertexShaderReleaseTask. Name src: EXE
class NiXenonVertexShaderReleaseTask : public NiXenonRendererTask
{
public:
    NiXenonVertexShaderReleaseTask(NiD3DVertexShaderHandle hShader);
    virtual ~NiXenonVertexShaderReleaseTask();
    virtual void DoTask();
    NiD3DVertexShaderHandle m_hShader;  // Name src: inferred
};

// Type location src: inferred.
// CLASS NiXenonPixelShaderReleaseTask. Name src: EXE
class NiXenonPixelShaderReleaseTask : public NiXenonRendererTask
{
public:
    NiXenonPixelShaderReleaseTask(NiD3DPixelShaderHandle hShader);
    virtual ~NiXenonPixelShaderReleaseTask();
    virtual void DoTask();
    NiD3DPixelShaderHandle m_hShader;  // Name src: inferred
};

// Type location src: inferred.
// CLASS NiXenonDeviceReleaseTask. Name src: EXE
class NiXenonDeviceReleaseTask : public NiXenonRendererTask
{
public:
    NiXenonDeviceReleaseTask(D3DDevicePtr pkDevice);
    virtual ~NiXenonDeviceReleaseTask();
    virtual void DoTask();
    D3DDevicePtr m_pkDevice;  // Name src: inferred
};

// Type location src: inferred.
// CLASS NiXenonVertexDeclReleaseTask. Name src: EXE
class NiXenonVertexDeclReleaseTask : public NiXenonRendererTask
{
public:
    NiXenonVertexDeclReleaseTask(NiD3DVertexDeclaration hDecl);
    virtual ~NiXenonVertexDeclReleaseTask();
    virtual void DoTask();
    NiD3DVertexDeclaration m_hDecl;  // Name src: inferred
};

// CLASS NiXenonTextureManager. Name src: Gamebryo 2.2
// Virtuals mirror NiDX9TextureManager until the Xbox vtable is read.
// Type location src: inferred.
class NiXenonTextureManager : public NiRefObject
{
public:
    virtual ~NiXenonTextureManager();
    virtual UInt32 GetTexture(UInt32 width, UInt32 height, UInt32 levels,
        UInt32 usage, UInt32 format, UInt32 pool);
    virtual D3DBaseTexturePtr PrepareTextureForRendering(NiTexture* pkTexture,
        bool* pbChanged, bool* pbMipmap, bool* pbNonPow2);
    virtual bool PrecacheTexture(NiTexture* pkTexture, bool bForceLoad, bool bLocked);
};

// Per-group EDRAM targets for a render target group.
// Type location src: inferred.
// CLASS NiXenonRenderTargetGroupData. Name src: FNV PDB
class NiXenonRenderTargetGroupData : public NiRenderTargetGroup::RendererData
{
public:
    // Name & args src: FNV PDB.
    // FUNCTION PC1.2.1 - XB1.2.1 0x825C07A8 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    static NiXenonRenderTargetGroupData* Create(const NiRenderTargetGroup* pkRenderTargetGroup);
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 - XB1.2.1 0x825C0128 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    bool ValidateRenderTargetGroupData();
};

// Type location src: inferred.
// CLASS NiXenonRendererTaskManager. Name src: EXE
class NiXenonRendererTaskManager : public NiTaskManager
{
};

// Vertex declaration cache (owned by the renderer).
// Type location src: inferred.
// CLASS NiVertexDeclCache. Name src: FNV PDB
class NiVertexDeclCache
{
public:
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 - XB1.2.1 0x825CCD70 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    ~NiVertexDeclCache();
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 - XB1.2.1 0x825CCDE0 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    void GrowHash();
    // Hashes the elements and returns the cached declaration, creating it on a miss.
    // Name & args src: FNV PDB.
    // FUNCTION PC1.2.1 - XB1.2.1 0x825CD0C0 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    NiD3DVertexDeclaration CreateVertexDecl(const _D3DVERTEXELEMENT9* pakVertexElements,
        LPDIRECT3DDEVICE9 pkDevice);
    // Name & args src: FNV PDB.
    // FUNCTION PC1.2.1 - XB1.2.1 0x825CCD00 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    UInt32 HashVertexElements(const _D3DVERTEXELEMENT9* pakVertexElements);
    // Name & args src: FNV PDB.
    // FUNCTION PC1.2.1 - XB1.2.1 0x825CCF58 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    NiD3DVertexDeclaration RetrieveVertexDecl(const _D3DVERTEXELEMENT9* pakVertexElements,
        UInt32 uiHashValue, LPDIRECT3DDEVICE9 pkDevice);

    // Type location src: FNV PDB.
    struct Entry
    {
        // Name src: FNV PDB.
        // FUNCTION PC1.2.1 - XB1.2.1 INLINEE PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
        Entry() : m_pakVertexElements(NULL), m_pkDecl(NULL) {}
        // Name src: FNV PDB.
        // FUNCTION PC1.2.1 - XB1.2.1 INLINEE PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
        ~Entry()
        {
            delete[] m_pakVertexElements;
            if (m_pkDecl)
                m_pkDecl->Release();
        }

        _D3DVERTEXELEMENT9* m_pakVertexElements;    // 00. Name src: FNV PDB
        NiD3DVertexDeclaration m_pkDecl;            // 04. Name src: FNV PDB

        // True when both element lists are identical up to their D3DDECL_END.
        // Name & args src: FNV PDB.
        // FUNCTION PC1.2.1 - XB1.2.1 0x825CCB58 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
        bool Matches(const _D3DVERTEXELEMENT9* pakVertexElements);
    };

    Entry* m_pakBuckets;                            // 00. Name src: FNV PDB
    UInt32 m_uiNumBuckets;                          // 04. Name src: FNV PDB
    UInt32 m_uiEntriesPerBucket;                    // 08. Name src: FNV PDB
    UInt32 m_uiGrowBy;                              // 0C. Name src: FNV PDB
    UInt32 m_uiNumDecls;                            // 10. Name src: FNV PDB
};

// Type location src: FNV PDB.
// CLASS NiXenonRenderer. Name src: EXE
class NiXenonRenderer : public NiRenderer
{
public:
    NiDeclareRTTI;

    // Type location src: FNV PDB. Oblivion has one entry fewer than FNV (TEX_NUM 21, from the
    // m_aapkTextureFormats stride); FNV's TEX_RGBA1010102F is left out.
    // Type location src: inferred.
    enum TexFormat
    {
        TEX_RGB565,
        TEX_RGB888,
        TEX_RGBA5551,
        TEX_RGBA4444,
        TEX_RGBA8888,
        TEX_PAL8,
        TEX_PALA8,
        TEX_COMPRESS1,
        TEX_COMPRESS3,
        TEX_COMPRESS5,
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
        TEX_NUM = TEX_DEFAULT
    };
    // Type location src: FNV PDB.
    enum TexUsage
    {
        TEXUSE_TEX,
        TEXUSE_RENDERED_TEX,
        TEXUSE_CUBE,
        TEXUSE_RENDERED_CUBE,
        TEXUSE_DYNAMIC_TEX,
        TEXUSE_NUM
    };

    // Most bones a partition may use for hardware skinning (vertex shader constants). Name src: Gamebryo 1.2.2.6
    enum
    {
        HW_BONE_LIMIT = 30
    };

    // Release switches (Gamebryo 2.2 NiXenonRenderer.h): when clear, D3D objects are released by a
    // renderer task instead of at the call.
    static bool bInstantResourceRelease;
    static bool bInstantDeviceRelease;
    static bool bInstantVertexDeclRelease;
    static bool bInstantTextureRelease;
    // GLOBAL PC1.2.1 ? XB1.2.1 0x82A84188 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?. Name src: FNV PDB
    static NiPointer<NiXenonShaderDeclaration> ms_aspDeclarations[256];

    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 - XB1.2.1 0x825BECC0 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    virtual ~NiXenonRenderer();

    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static NiXenonRenderer* GetRenderer() { return (NiXenonRenderer*)NiRenderer::ms_pkRenderer; }

    static void ReleaseResource(D3DResourcePtr pkResource);
    static void ReleaseVBResource(D3DVertexBufferPtr pkVB);
    static void ReleaseIBResource(D3DIndexBufferPtr pkIB);
    // Name src: Gamebryo 2.2.
    // FUNCTION PC1.2.1 - XB1.2.1 0x825B24C8 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    static void ReleaseDevice(D3DDevicePtr pkDevice)
    {
        if (bInstantDeviceRelease)
            pkDevice->Release();
        else
            GetRenderer()->AddTask(new NiXenonDeviceReleaseTask(pkDevice), NiTaskManager::MEDIUM);
    }
    // Name src: Gamebryo 2.2.
    // FUNCTION PC1.2.1 - XB1.2.1 0x825B4590 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    static void ReleaseVertexDecl(NiD3DVertexDeclaration hDecl);

    // Name & args src: FNV PDB.
    // FUNCTION PC1.2.1 - XB1.2.1 INLINEE PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    D3DVertexDeclaration* CreateVertexDecl(_D3DVERTEXELEMENT9* pkVertexElements)
    {
        return m_pkDeclCache->CreateVertexDecl(pkVertexElements, m_pkD3DDevice9);
    }
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 - XB1.2.1 0x825B3958 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    D3DVertexDeclaration* GetDecl_Pos();
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 - XB1.2.1 0x825B39E8 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    D3DVertexDeclaration* GetDecl_PosNorm();
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 - XB1.2.1 0x825B3A98 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    D3DVertexDeclaration* GetDecl_PosNormUV0();
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 - XB1.2.1 0x825B3B70 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    D3DVertexDeclaration* GetDecl_PosNormColor();
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 - XB1.2.1 0x825B3C48 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    D3DVertexDeclaration* GetDecl_PosColor();
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 - XB1.2.1 0x825B3D00 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    D3DVertexDeclaration* GetDecl_PosUV0();
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 - XB1.2.1 0x825B3DB8 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    D3DVertexDeclaration* GetDecl_PosColorUV0();
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 - XB1.2.1 0x825B3E98 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    D3DVertexDeclaration* GetDecl_PosNormColorUV0();
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 - XB1.2.1 0x825B3F98 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    D3DVertexDeclaration* GetDecl_SourceNormalVertex();
    // Name & args src: FNV PDB.
    // FUNCTION PC1.2.1 - XB1.2.1 0x825B40A0 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    D3DVertexDeclaration* GetDecl_FromFVF(UInt32 uiVertexFVF);
    // Name & args src: FNV PDB.
    // FUNCTION PC1.2.1 - XB1.2.1 0x825B42A8 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    NiXenonRenderTargetGroupData* GetRenderTargetGroupData(NiRenderTargetGroup* pkTarget);
    // Name & args src: FNV PDB.
    // FUNCTION PC1.2.1 - XB1.2.1 0x825B7D38 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    virtual bool ValidateRenderTargetGroup(NiRenderTargetGroup* pkTarget);
    // Name & args src: FNV PDB.
    // FUNCTION PC1.2.1 - XB1.2.1 0x825B6170 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    void CreatePixelFormatArray(NiPixelFormat** ppkFormatArray, UInt32 uiUsage, D3DRESOURCETYPE eType);
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 - XB1.2.1 0x825B4BE8 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    bool GenerateDefaultTextureData();
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 - XB1.2.1 0x825B73A8 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    bool InitializeTextureDefaults();
    // Name & args src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 - XB1.2.1 0x825B7DD8 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    virtual bool IsDepthBufferCompatible(Ni2DBuffer* pkBuffer, NiDepthStencilBuffer* pkDSBuffer);
    // Name src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 - XB1.2.1 0x825B4D10 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    virtual const char* GetDriverInfo() const;
    // Name src: Gamebryo 2.3.0.1. Args src: FNV PDB.
    // FUNCTION PC1.2.1 - XB1.2.1 0x825B7B38 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    virtual void Do_ClearBuffer(const NiRect<float>* pkR, UInt32 uiMode);
    // Name src: Gamebryo 2.3.0.1. Args src: FNV PDB.
    // FUNCTION PC1.2.1 - XB1.2.1 0x825BE380 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    void AddToBatch(NiGeometry* geometry);
    // Name src: Gamebryo 2.3.0.1. Args src: FNV PDB.
    // FUNCTION PC1.2.1 - XB1.2.1 0x825BE598 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    virtual void PurgeGeometryData(NiGeometryData* pkData);
    // Name src: Gamebryo 2.3.0.1. Args src: FNV PDB.
    // FUNCTION PC1.2.1 - XB1.2.1 0x825BEA10 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    void PackScreenTextureGeomBuffer(NiScreenTexture* pkScreenTexture);
    // Name src: Gamebryo 2.3.0.1. Args src: FNV PDB.
    // FUNCTION PC1.2.1 - XB1.2.1 0x825BEAD0 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    bool PrePackGeometryBuffer(NiGeometry* pkGeom, NiGeometryData* pkData, UInt16 usTriCount,
        UInt16 usMaxTriCount, const UInt16* pusIndexArray, const UInt16* pusArrayLengths,
        UInt16 usArrayCount, NiD3DShaderDeclaration* pkShaderDecl = 0);
    // Name src: Gamebryo 2.3.0.1. Args src: FNV PDB.
    // FUNCTION PC1.2.1 - XB1.2.1 0x825BC0B8 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    bool PrePackSkinnedGeometryBuffer(NiGeometry* pkGeom, NiGeometryData* pkData, NiSkinInstance* pkSkin,
        NiD3DShaderDeclaration* pkShaderDecl = 0, UInt32 uiBonesPerPartition = 0, UInt32 uiBonesPerVertex = 0);
    // Name src: Gamebryo 2.3.0.1. Args src: FNV PDB.
    // FUNCTION PC1.2.1 - XB1.2.1 0x825B5DA8 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    bool ReservePrepackedBufferSpace(NiGeometryBufferData* pkBuffData, NiGeometryData* pkData,
        NiSkinPartition::Partition* pkPartition, NiD3DShaderDeclaration* pkShaderDecl);
    void PackScreenTextureBuffer(NiScreenTexture* screen, UInt16 dirty);
    // Name src: Gamebryo 2.3.0.1. Args src: FNV PDB.
    // FUNCTION PC1.2.1 - XB1.2.1 0x825BE710 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    virtual void PurgeSkinPartitionRendererData(NiSkinPartition* pkSkinPartition);
    // Name src: Gamebryo 2.3.0.1. Args src: FNV PDB.
    // FUNCTION PC1.2.1 - XB1.2.1 0x825BC488 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    virtual void* LockDynamicTexture(const NiTexture::RendererData* pkRData, SInt32& iPitch);
    // Name src: Gamebryo 2.3.0.1. Args src: FNV PDB.
    // FUNCTION PC1.2.1 - XB1.2.1 0x825BC578 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    virtual bool UnLockDynamicTexture(const NiTexture::RendererData* pkRData);
    // Name src: inferred.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    const char* GetDevTypeString() const;
    // Name src: inferred.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    const char* GetBehaviorString() const;
    // Name src: inferred.
    // FUNCTION PC1.2.1 - XB1.2.1 0x825B3948 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    static UInt32 GetProjectedTextureFlags();
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool IsDynamicTexturesCapable() const { return m_bDynamicTexturesCapable; }
    // Name src: EXE.
    // FUNCTION PC1.2.1 - XB1.2.1 0x825B3790 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    virtual NiPixelData* TakeScreenShot(const NiRect<UInt32>* screenRect);
    // Name src: EXE. Args src: FNV PDB.
    // FUNCTION PC1.2.1 - XB1.2.1 0x825D86D0 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    virtual bool FastCopy(const Ni2DBuffer* pkSrc, Ni2DBuffer* pkDest,
        const NiRect<UInt32>* pkSrcRect = 0, UInt32 uiDestX = 0, UInt32 uiDestY = 0) const;

    // Name src: inferred. Args src: FNV PDB.
    // FUNCTION PC1.2.1 - XB1.2.1 0x825B37D8 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    virtual bool PurgeAllTextures(bool bPurgeLocked);
    // Name src: inferred. Args src: FNV PDB.
    // FUNCTION PC1.2.1 - XB1.2.1 0x825B5258 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    virtual bool PurgeTexture(NiTexture* pkIm);
    // Name src: inferred. Args src: FNV PDB.
    // FUNCTION PC1.2.1 - XB1.2.1 0x825B5BF0 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    virtual void PurgeSkinInstance(NiSkinInstance* pkSkinInstance);
    // Name src: inferred. Args src: FNV PDB.
    // FUNCTION PC1.2.1 - XB1.2.1 0x825B6038 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    virtual bool CreateSourceCubeMapRendererData(NiSourceCubeMap* pkCubeMap);
    // Name src: inferred. Args src: FNV PDB.
    // FUNCTION PC1.2.1 - XB1.2.1 0x825B60C0 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    virtual bool CreateDynamicTextureRendererData(NiDynamicTexture* pkTexture);
    // Name src: inferred. Args src: FNV PDB.
    // FUNCTION PC1.2.1 - XB1.2.1 0x825BC280 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    virtual bool CreateSourceTextureRendererData(NiSourceTexture* pkTexture);
    // Name src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 - XB1.2.1 0x825BC6D0 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    bool IsHardwareSkinned(const NiGeometry* pkGeometry, const NiD3DShaderInterface* pkShader = NULL);
    // Name src: inferred. Args src: FNV PDB.
    // FUNCTION PC1.2.1 - XB1.2.1 0x825BC370 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    virtual bool CreateRenderedTextureRendererData(NiRenderedTexture* pkTexture);

    // Name src: Gamebryo 2.2. Args src: FNV PDB.
    // FUNCTION PC1.2.1 - XB1.2.1 0x825BC3D8 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    virtual bool CreateRenderedCubeMapRendererData(NiRenderedCubeMap* pkCubeMap);

    // Name src: Gamebryo 2.2. Args src: FNV PDB.
    // FUNCTION PC1.2.1 - XB1.2.1 0x825B8008 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    // Name src: Gamebryo 2.2. Args src: FNV PDB.
    // FUNCTION PC1.2.1 - XB1.2.1 0x825BD7E0 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    virtual bool Do_BeginFrame();
    // Name & locals src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 - XB1.2.1 0x825BD3A8 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    void PerformPrecache();
    // Name src: Gamebryo 2.2. Args src: FNV PDB.
    // FUNCTION PC1.2.1 - XB1.2.1 0x825B7FB0 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    virtual bool Do_EndFrame();
    virtual bool Do_DisplayFrame();

    // Name & args src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 - XB1.2.1 0x825BC658 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    virtual bool Create2DBufferRendererData(Ni2DBuffer* pkBuffer, const NiPixelFormat* pkFormat);

    // Set when the D3D device was handed to another thread; that thread takes it back on its next lock.
    // Name src: inferred.
    static bool ms_bOwnershipHandedOff;
    // Name src: inferred.
    static UInt32 ms_uiHandOffThread;

protected:
    // Takes the D3D device back when it was handed off to this thread.
    // Name src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 - XB1.2.1 0x825B6B98 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    virtual void Do_LockRenderer();

public:

    // Name src: Gamebryo 2.2. Args src: FNV PDB.
    // FUNCTION PC1.2.1 - XB1.2.1 0x825B4388 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    bool WaitRenderFinished(UInt32 aiMaxLoops);

    // UnlockPrecacheCriticalSection, as in NiDX9Renderer.
    // Name src: inferred.
    // FUNCTION PC1.2.1 - XB1.2.1 0x8211D978 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    void LockCriticalSection()
    {
        m_kRendererLock.Lock();
        if (m_kRendererLock.GetCurrentLockCount() == 1)
            Do_LockRenderer();
    }
    // Name src: inferred.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void UnlockCriticalSection()
    {
        if (m_kRendererLock.GetCurrentLockCount() == 1)
            Do_UnlockRenderer();
        m_kRendererLock.Unlock();
    }
    // Adds one pending render fence (iRenderFence).
    // Name src: inferred.
    // FUNCTION PC1.2.1 - XB1.2.1 0x825B4360 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    void AddRenderFence();
    // Queues a callback that retires the pending render fence (iRenderFence).
    // Name src: inferred.
    // FUNCTION PC1.2.1 - XB1.2.1 0x825BC780 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    void RetireRenderFence();
    // Defined in BSShader/BSRenderedTexture.cpp (NiDX9Renderer::BeginUsingRenderTargetGroup on PC). Name src: Skyrim map
    // Name src: Skyrim map.
    // FUNCTION PC1.2.1 - XB1.2.1 0x826DCED8 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    bool BeginUsingRenderTargetGroup(NiRenderTargetGroup* apGroup, UInt32 auiClearMode);
    // Defined in BSShader/BSRenderedTexture.cpp. Name src: Skyrim map
    // Name src: Skyrim map.
    // FUNCTION PC1.2.1 - XB1.2.1 0x826DCFA0 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    bool EndUsingRenderTargetGroup();
    // Name src: inferred.
    // FUNCTION PC1.2.1 - XB1.2.1 0x825B6CE8 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    void LockPrecacheCriticalSection();
    // Name src: inferred.
    // FUNCTION PC1.2.1 - XB1.2.1 0x825B6D38 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    void UnlockPrecacheCriticalSection();

    // Shared NiD3D* code reaches the renderer through these (NiD3DRenderer).
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    LPDIRECT3DDEVICE9 GetD3DDevice() const { return m_pkD3DDevice9; }
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiD3DRenderState* GetRenderState() const { return m_pkD3DRenderState; }
    // Name src: inferred.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiXenonTextureManager* GetTextureManager() const { return m_pkTextureManager; }
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiD3DVBManager* GetVBManager() const { return m_pkVBManager; }
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    const float* GetD3DWorld() const { return m_afD3DWorld; }
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    const float* GetD3DView() const { return m_afD3DView; }
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    const float* GetD3DProj() const { return m_afD3DProj; }
    // Name src: inferred.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    const D3DMATRIX& GetD3DMat() const { return m_kD3DMat; }
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    const D3DMATRIX& GetInvView() const { return m_kInvView; }
    virtual UInt32 GetFlags() const;

    // Type location src: inferred.
    class AddressSettings
    {
    public:
        D3DTEXTUREADDRESS m_eU;  // Name src: Gamebryo 2.3.0.1
        D3DTEXTUREADDRESS m_eV;  // Name src: Gamebryo 2.3.0.1
    };

    // Type location src: inferred.
    class FilterSettings
    {
    public:
        D3DTEXTUREFILTERTYPE m_eMin;  // Name src: Gamebryo 1.2.2.6
        D3DTEXTUREFILTERTYPE m_eMag;  // Name src: Gamebryo 1.2.2.6
        D3DTEXTUREFILTERTYPE m_eMip;  // Name src: Gamebryo 1.2.2.6
    };

    // Name src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 - XB1.2.1 0x825B38F8 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    static AddressSettings GetD3DClampMode(NiTexturingProperty::ClampMode eClamp);
    // Name src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 - XB1.2.1 0x825B3910 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    static FilterSettings GetD3DFilterMode(NiTexturingProperty::FilterMode eFilter);
    static FilterSettings ms_akD3DFilterMapping[NiTexturingProperty::FILTER_MAX_MODES];
    static AddressSettings ms_akD3DAddressMapping[NiTexturingProperty::CLAMP_MAX_MODES];

    // Batches (Gamebryo 2.2 NiXenonRenderer::BatchedObject; members as NiDX9Renderer's).
    // Type location src: FNV PDB.
    class BatchedObject
    {
    public:
        static BatchedObject* GetNextAvailable();
        void Release();
        // Name src: Gamebryo 2.3.0.1.
        // FUNCTION PC1.2.1 - XB1.2.1 0x825B3880 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
        static void Purge();

        NiGeometry* m_pkGeometry;                      // 00. Name src: Gamebryo 1.2.2.6
        NiSkinPartition::Partition* m_pkCurrPartition; // 04. Name src: Gamebryo 1.2.2.6
        NiGeometryBufferData* m_pkBuffData;            // 08. Name src: Gamebryo 1.2.2.6
        BatchedObject* m_pkNext;                       // 0C. Name src: Gamebryo 1.2.2.6

        static BatchedObject* ms_pkFreeList;
    };

    // Gamebryo 2.2 NiXenonRenderer::PrePackObject; members as NiDX9Renderer's, except that the Xenon
    // destructor releases the geometry data and skin instance (smart pointers).
    // Type location src: inferred.
    struct PrePackObject
    {
        NiPointer<NiGeometryData> m_spData;            // 00. Name src: FNV PDB
        NiPointer<NiSkinInstance> m_spSkin;            // 04. Name src: FNV PDB
        NiSkinPartition::Partition* m_pkPartition;     // 08. Name src: Gamebryo 1.2.2.6
        NiD3DShaderDeclaration* m_pkShaderDecl;        // 0C. Name src: Gamebryo 1.2.2.6
        UInt32 m_uiBonesPerPartition;                  // 10. Name src: Gamebryo 1.2.2.6
        UInt32 m_uiBonesPerVertex;                     // 14. Name src: Gamebryo 1.2.2.6
        NiGeometryBufferData* m_pkBuffData;            // 18. Name src: Gamebryo 1.2.2.6
        UInt32 m_uiStream;                             // 1C. Name src: Gamebryo 1.2.2.6
        PrePackObject* m_pkNext;                       // 20. Name src: Gamebryo 1.2.2.6
    };

    void CalculateBoneMatrices(const NiSkinInstance* pkSkin, const NiTransform& kWorld,
        bool bTranspose = false, UInt32 uiBoneMatrixRegisters = 4, bool bWorldSpaceBones = false);
    void SetSkinnedModelTransforms(const NiSkinInstance* pkSkin,
        const NiSkinPartition::Partition* pkPartition, const NiTransform& kWorld);
    void SetModelTransform(const NiTransform& kWorld, bool bUpdateRenderState = true);
    // Name src: FNV PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 - XB1.2.1 0x825B7E58 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    void FreeGeometricData(NiGeometryData* pkData, NiSkinInstance* pkSkin,
        NiSkinPartition::Partition* pkPartition);
    bool PackGeometryBuffer(NiGeometryBufferData* pkBuffData, NiGeometryData* pkData,
        NiSkinInstance* pkSkin = 0, NiD3DShaderDeclaration* pkDecl = 0, bool bForce = false);
    bool PackSkinnedGeometryBuffer(NiGeometryBufferData* pkBuffData, NiGeometryData* pkData,
        const NiSkinInstance* pkSkin, NiSkinPartition::Partition* pkPartition,
        NiD3DShaderDeclaration* pkDecl = 0, bool bForce = false);
    // Name src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 - XB1.2.1 0x825BE9B0 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    void PurgeAllD3DShaders();
    // Unbinds every vertex stream and the index buffer. Name src: FNV PDB
    // FUNCTION PC1.2.1 - XB1.2.1 0x825B4628 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    void ClearStreams();
    // Unbinds every texture stage. Name src: FNV PDB
    void ClearTextures();
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void EmptyBatch()
    {
        BatchedObject* object = m_pkBatchHead;
        while (object)
        {
            BatchedObject* pkNextBatch = object->m_pkNext;
            BatchedObject* freeList = BatchedObject::ms_pkFreeList;
            BatchedObject::ms_pkFreeList = object;
            object->m_pkNext = freeList;
            object = pkNextBatch;
        }
        m_pkBatchHead = 0;
        m_pkBatchTail = 0;
    }
    // Name src: Gamebryo 2.3.0.1. Args src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 - XB1.2.1 0x825BE908 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    void PurgeD3DShader(NiD3DShaderInterface* pkD3DShader);

    // Name src: Gamebryo 2.2. Args src: FNV PDB.
    // FUNCTION PC1.2.1 - XB1.2.1 0x825B5C48 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    void PurgeVertexShader(NiD3DVertexShader* pkShader);
    // Name src: Gamebryo 2.2. Args src: FNV PDB.
    // FUNCTION PC1.2.1 - XB1.2.1 0x825B5CE0 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    void PurgePixelShader(NiD3DPixelShader* pkShader);
    // Name src: inferred. Args src: FNV PDB.
    // FUNCTION PC1.2.1 - XB1.2.1 0x825BABA8 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    void RegisterD3DShader(NiD3DShaderInterface* pkD3DShader);
    // Name src: inferred. Args src: FNV PDB.
    // FUNCTION PC1.2.1 - XB1.2.1 0x825BE8C0 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    void ReleaseD3DShader(NiD3DShaderInterface* pkD3DShader);

    // Name src: Gamebryo 2.2. Args src: FNV PDB.
    // FUNCTION PC1.2.1 - XB1.2.1 0x825B4290 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    bool AddTask(NiXenonRendererTask* pkTask, NiTaskManager::TaskPriority ePriority);

    // Members are recovered as the Xbox functions that use them are written. Names and order
    // follow the 2.2 header, whose block from m_uiHWBones to the shader list sits 0xF0 higher in
    // 2.0; 2.0 has the PC renderer's four matrices (no view-projection) and no light manager.
    volatile UInt32 iRenderFence;                                                      // 280. Name src: FNV PDB
    UInt32 iOwningThread;                                                              // 284. Name src: FNV PDB
    bool m_bWidescreen;                                                                // 288. Name src: FNV PDB
    union { void* m_pkD3DDevice; LPDIRECT3DDEVICE9 m_pkD3DDevice9; };                  // 28C. Name src: inferred
    UInt8 pad290[0x2B8 - 0x290];                                              // 290. Name src: inferred
    // Driver block in the PC renderer's order (GetDriverInfo); the XDK passes the adapter to the static
    // Direct3D_GetAdapterIdentifier, so there is no IDirect3D9 pointer here.
    mutable char m_acDriverDesc[0x200];                                                // 2B8. Name src: Gamebryo 1.2.2.6
    UInt32 m_uiAdapter;                                                                // 4B8. Name src: inferred
    D3DDEVTYPE m_eDevType;                                                             // 4BC. Name src: inferred
    UInt32 m_uiBehaviorFlags;                                                          // 4C0. Name src: FNV PDB
    bool m_bSWVertexCapable;                                                           // 4C4. Name src: inferred
    UInt8 pad4C5[0x4C8 - 0x4C5];                                              // 4C5. Name src: inferred
    NiDX9AdapterDesc* m_pkAdapterDesc;                                                 // 4C8. Name src: Gamebryo 1.2.2.6
    UInt32 pad4CC;                                                             // 4CC. Name src: inferred
    NiDX9DeviceDesc* m_pkDeviceDesc;                                                   // 4D0. Name src: inferred
    UInt32 m_uiBackground;                                                             // 4D4. Name src: FNV PDB
    float m_fZClear;                                                                   // 4D8. Name src: FNV PDB
    UInt32 m_uiStencilClear;                                                           // 4DC. Name src: FNV PDB
    UInt8 pad4E0[0x4F4 - 0x4E0];                                              // 4E0. Name src: inferred
    mutable char m_acBehavior[0x20];                                                         // 4F4. Name src: FNV PDB
    // 2.2 names and order from here on, 0xF0 higher than in the 2.2 header.
    NiTPointerMap<NiVBBlock*, PrePackObject*> m_kPrePackObjects;                       // 514. Name src: FNV PDB
    BatchedObject* m_pkBatchHead;                                                      // 524. Name src: FNV PDB
    BatchedObject* m_pkBatchTail;                                                      // 528. Name src: FNV PDB
    NiPropertyState* m_pkBatchedPropertyState;                                         // 52C. Name src: FNV PDB
    NiDynamicEffectState* m_pkBatchedEffectState;                                      // 530. Name src: FNV PDB
    NiPointer<NiD3DShaderInterface> m_spBatchedShader;                                 // 534. Name src: FNV PDB
    NiPoint3 m_kCamRight;                                                              // 538. Name src: FNV PDB
    NiPoint3 m_kCamUp;                                                                 // 544. Name src: FNV PDB
    NiPoint3 m_kModelCamRight;                                                         // 550. Name src: FNV PDB
    NiPoint3 m_kModelCamUp;                                                            // 55C. Name src: FNV PDB
    NiBound m_kWorldBound;                                                             // 568. Name src: FNV PDB
    NiBound m_kDefaultBound;                                                           // 578. Name src: FNV PDB
    float m_fNearDepth;                                                                // 588. Name src: FNV PDB
    float m_fDepthRange;                                                               // 58C. Name src: FNV PDB
    D3DMATRIX m_kD3DIdentity;                                                          // 590. Name src: FNV PDB
    D3DVIEWPORT9 m_kD3DPort;                                                           // 5D0. Name src: FNV PDB
    UInt32 m_uiHWBones;                                                                // 5E8. Name src: FNV PDB
    UInt32 m_uiMaxStreams;                                                             // 5EC. Name src: FNV PDB
    UInt32 m_uiMaxPixelShaderVersion;                                                  // 5F0. Name src: FNV PDB
    UInt32 m_uiMaxVertexShaderVersion;                                                 // 5F4. Name src: FNV PDB
    bool m_bMipmapCubeMaps;                                                            // 5F8. Name src: FNV PDB
    bool m_bDynamicTexturesCapable;                                                    // 5F9. Name src: FNV PDB
    UInt32 m_uiResetCounter;                                                           // 5FC. Name src: FNV PDB
    // TEXUSE_NUM x TEX_NUM is 5 x 21 here: it puts the default render target group at 0x7D0
    // (FindClosestDepthStencilFormat).
    NiPixelFormat* m_aapkTextureFormats[TEXUSE_NUM][TEX_NUM];                                      // 600. Name src: FNV PDB
    NiPixelFormat* m_apkDefaultTextureFormat[TEXUSE_NUM];                                    // 7A4. Name src: FNV PDB
    NiPointer<NiPixelData> m_aspDefaultTextureData[TEXUSE_NUM];                              // 7B8. Name src: FNV PDB
    UInt32 m_eReplacementDataFormat;                                                   // 7CC. Name src: FNV PDB
    // A plain pointer here: the destructor releases no smart pointer at 7D0.
    NiRenderTargetGroup* m_spDefaultRenderTargetGroup;                                 // 7D0. Name src: FNV PDB
    NiRenderTargetGroup* m_pkCurrRenderTargetGroup;                                    // 7D4. Name src: FNV PDB
    UInt32 m_uiMaxNumRenderTargets;                                                    // 7D8. Name src: FNV PDB
    NiTPointerMap<UInt32, UInt32> m_kRenderTargetMap;  // 7DC. Name src: inferred
    UInt32 pad7EC;                                                             // 7EC. Name src: inferred
    bool m_bIndependentBitDepths;                                                      // 7F0. Name src: FNV PDB
    bool m_bMRTPostPixelShaderBlending;                                                // 7F1. Name src: FNV PDB
    float m_fTilingSplitAspectRatio;                                                   // 7F4. Name src: FNV PDB
    NiPointer<NiPropertyState> m_spScreenTexturePropertyState;                         // 7F8. Name src: FNV PDB
    NiD3DGeometryGroupManager* m_pkGeometryGroupManager;                               // 7FC. Name src: FNV PDB
    NiUnsharedGeometryGroup* m_pkDefaultGroup;                                         // 800. Name src: FNV PDB
    NiDynamicGeometryGroup* m_pkDynamicGroup;                                          // 804. Name src: FNV PDB
    NiD3DRenderState* m_pkD3DRenderState;                                              // 808. Name src: inferred
    NiD3DVBManager* m_pkVBManager;                                                     // 80C. Name src: FNV PDB
    NiDX9IndexBufferManager* m_pkIBManager;                                            // 810. Name src: FNV PDB
    NiXenonTextureManager* m_pkTextureManager;                                         // 814. Name src: FNV PDB
    NiTPointerMap<NiRenderedTexture*, NiXenonRenderedTextureData*> m_kRenderedTextures; // 818. Name src: FNV PDB
    NiTPointerMap<NiRenderedCubeMap*, NiXenonRenderedCubeMapData*> m_kRenderedCubeMaps; // 828. Name src: FNV PDB
    NiTPointerMap<NiDynamicTexture*, NiXenonDynamicTextureData*> m_kDynamicTextures;    // 838. Name src: FNV PDB
    NiTPointerList<NiD3DShaderInterface*> m_kD3DShaders;                                // 848. Name src: FNV PDB
    NiD3DShaderLibraryVersion m_kShaderLibraryVersion;                                 // 858. Name src: FNV PDB
    NiPointer<NiXenon2DBufferData> m_spBufferToUseAtDisplayFrame;                      // 880. Name src: FNV PDB
    UInt8 pad884[0x890 - 0x884];                                              // 884. Name src: inferred
    union { float m_afD3DWorld[16]; D3DMATRIX m_kD3DMat; };                            // 890. Name src: inferred
    union { float m_afD3DView[16]; D3DMATRIX m_kD3DView; };                            // 8D0. Name src: inferred
    union { float m_afD3DProj[16]; D3DMATRIX m_kD3DProj; };                            // 910. Name src: inferred
    union { float m_afInvView[16]; D3DMATRIX m_kInvView; };                            // 950. Name src: inferred
    NiPoint2* m_pkScreenTextureVerts;                                                  // 990. Name src: FNV PDB
    NiColorA* m_pkScreenTextureColors;                                                 // 994. Name src: FNV PDB
    NiPoint2* m_pkScreenTextureTexCoords;                                              // 998. Name src: FNV PDB
    UInt16* m_pusScreenTextureIndices;                                                 // 99C. Name src: FNV PDB
    UInt16 m_usNumScreenTextureVerts;                                                  // 9A0. Name src: FNV PDB
    UInt32 m_uiNumScreenTextureIndices;                                                // 9A4. Name src: FNV PDB
    NiPointer<NiD3DDefaultShader> m_spLegacyDefaultShader;                             // 9A8. Name src: inferred
    NiXenonRendererTaskManager* m_pkRendererTaskManager;                               // 9AC. Name src: inferred
    NiVertexDeclCache* m_pkDeclCache;                                                  // 9B0. Name src: FNV PDB
    D3DVertexDeclaration* m_hDecl_Pos;                                                 // 9B4. Name src: FNV PDB
    D3DVertexDeclaration* m_hDecl_PosNorm;                                             // 9B8. Name src: FNV PDB
    D3DVertexDeclaration* m_hDecl_PosNormUV0;                                          // 9BC. Name src: FNV PDB
    D3DVertexDeclaration* m_hDecl_PosNormColor;                                        // 9C0. Name src: FNV PDB
    D3DVertexDeclaration* m_hDecl_PosColor;                                            // 9C4. Name src: FNV PDB
    D3DVertexDeclaration* m_hDecl_PosUV0;                                              // 9C8. Name src: FNV PDB
    D3DVertexDeclaration* m_hDecl_PosColorUV0;                                         // 9CC. Name src: FNV PDB
    D3DVertexDeclaration* m_hDecl_PosNormColorUV0;                                     // 9D0. Name src: FNV PDB
    D3DVertexDeclaration* m_hDecl_SourceNormalVertex;                                  // 9D4. Name src: FNV PDB
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    UInt32 QOwningThread() const { return iOwningThread; }
    // Name src: FNV PDB. Takes the D3D device for this thread
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void AcquireThreadOwnership()
    {
        m_pkD3DDevice9->AcquireThreadOwnership();
        if (!iOwningThread)
            iOwningThread = GetCurrentThreadId();
    }
};

#endif
