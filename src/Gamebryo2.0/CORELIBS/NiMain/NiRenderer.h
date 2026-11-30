// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiMain/NiRenderer.h).
#ifndef GAMEBRYO_NIRENDERER_H
#define GAMEBRYO_NIRENDERER_H

#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DShaderLibraryVersion.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiDX92DBufferData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAccumulator.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiColor.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiFrustum.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint2.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSkinInstance.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSkinPartition.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSmartPointer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTArray.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTexture.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTexturingProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTList.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTPointerMap.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTransform.h"
#include "Gamebryo2.0/CORELIBS/NiSystem/NiCriticalSection.h"
#include "SDK/DirectX9/D3D9Device.h"
#include <stddef.h>

class NiCamera;
class NiShader;
class NiMaterial;
class NiPropertyState;
class NiDynamicEffectState;
class NiD3DShaderInterface;
class NiD3DDefaultShader;
class NiDX92DBufferData;
class NiPoint3;
class NiGeometry;
class NiPixelData;
class NiSourceTexture;
class NiSourceCubeMap;
class NiColor;
class NiColorA;
class NiDepthStencilBuffer;
class NiDX9LightManager;
class NiD3DGeometryGroupManager;
class NiUnsharedGeometryGroup;
class NiDynamicGeometryGroup;
class NiDX9DeviceDesc;
class NiDX9RenderState;
class NiDX9TextureManager;
class NiDX9TextureData;
class NiDX9VertexBufferManager;
class NiDX9IndexBufferManager;
class NiDynamicEffect;
class NiD3DPixelShader;
class NiD3DRenderState;
class NiD3DVertexShader;
class NiGeometryData;
class NiGeometryBufferData;
class NiD3DShaderDeclaration;
class NiSkinInstance;
class NiSkinPartition;
class NiProperty;
class NiPalette;
class NiMaterialProperty;
class Ni2DBuffer;
class NiParticles;
class NiScreenTexture;
class NiTriShape;
class NiTriStrips;
class NiLines;
class NiDynamicTexture;
class NiRenderedTexture;
class NiRenderedCubeMap;
class NiRenderTargetGroup;
class NiDX9SystemDesc;
class NiDX9DynamicTextureData;
class NiDX9RenderedTextureData;
class NiDX9RenderedCubeMapData;
class NiPixelFormat;
class NiTriShape;
class NiTriStrips;
class NiLines;
template <class T> class NiRect;

class NiVBBlock;
class NiRefObject;

// Type location src: inferred.
// CLASS BatchedObject. Name src: Gamebryo 2.3.0.1
struct BatchedObject
{
    NiGeometry* m_pkGeometry;                      // 00. Name src: Gamebryo 1.2.2.6
    NiSkinPartition::Partition* m_pkCurrPartition; // 04. Name src: Gamebryo 1.2.2.6
    NiGeometryBufferData* m_pkBuffData;            // 08. Name src: Gamebryo 1.2.2.6
    BatchedObject* m_pkNext;                       // 0C. Name src: Gamebryo 1.2.2.6

    // GLOBAL PC1.2.1 0x00B42164 XB1.2.1 ? PC1.2 0x00BA3564 PC1.1 0x00B007C0 PC1.0 0x00AE6B08 XB1.0 ?. Name src: inferred
    static BatchedObject* ms_pkFreeList;

    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static BatchedObject* GetNextAvailable()
    {
        BatchedObject* pkBatch = ms_pkFreeList;
        if (pkBatch == 0)
        {
            pkBatch = new BatchedObject;
        }
        else
        {
            ms_pkFreeList = pkBatch->m_pkNext;
            pkBatch->m_pkNext = 0;
        }
        return pkBatch;
    }

    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static void Purge()
    {
        BatchedObject* pkBatch = ms_pkFreeList;
        while (pkBatch)
        {
            BatchedObject* pkNext = pkBatch->m_pkNext;
            delete pkBatch;
            pkBatch = pkNext;
        }
        ms_pkFreeList = 0;
    }
};

// Gamebryo 2.3.0.1 NiDX9Renderer::RESETNOTIFYFUNC / LOSTDEVICENOTIFYFUNC.
typedef bool (*NiDX9ResetNotifyFunc)(bool bBeforeReset, void* pvData);
typedef bool (*NiDX9LostDeviceNotifyFunc)(void* pvData);
typedef NiTArray<NiDX9ResetNotifyFunc> NiDX9ResetNotifyArray;
typedef NiTArray<NiDX9LostDeviceNotifyFunc> NiDX9LostNotifyArray;
typedef NiTArray<void*> NiDX9NotifyDataArray;

typedef bool (*NiDX9NotifyFunction)(void* data);

// Type location src: OR PDB.
// CLASS NiRenderer. Name src: EXE
class NiRenderer : public NiObject
{
    friend int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpCmdLine, int nShowCmd);
    friend void EndAndDisplayFrame();
    friend class BSBatchRenderer;
    friend class BSRenderedTexture;
    friend class BSShaderAccumulator;
    friend class InterfaceManager;
    friend class NiDX9Renderer;
    friend class NiDX9TextureManager;
    friend class NiXenonRenderer;
    friend class ModelLoader; friend class Movie; friend class MoviePlayer;
    friend class NiGeometry;
    friend class TESWaterSystem;
public:
    // Enum src: OR PDB.
    // Type location src: OR PDB.
    enum EFrameState
    {
        FRAMESTATE_OUTSIDE_FRAME = 0,
        FRAMESTATE_INSIDE_FRAME = 1,
        FRAMESTATE_WAITING_FOR_DISPLAY = 2,
    };
    // Gamebryo 2.3.0.1.
    // Type location src: OR PDB.
    enum ClearFlags
    {
        CLEAR_BACKBUFFER = 0x1,
        CLEAR_STENCIL = 0x2,
        CLEAR_ZBUFFER = 0x4,
        CLEAR_NONE = 0,
        CLEAR_ALL = CLEAR_BACKBUFFER | CLEAR_STENCIL | CLEAR_ZBUFFER
    };

    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x00701780 XB1.2.1 0x825FE338 PC1.2 0x008CCF70 PC1.1 0x006F2FE0 PC1.0 0x006F31C0 XB1.0 ?.
    NiDeclareRTTI;
protected:
    // GLOBAL PC1.2.1 0x00B3F928 XB1.2.1 0x82A85348 PC1.2 0x00BA4828 PC1.1 0x00B01C80 PC1.0 0x00AE8000 XB1.0 ?. Name src: Gamebryo 1.2.2.6
    static NiRenderer* ms_pkRenderer;
public:
    // Name src: FNV PDB
    static NiPoint3 PosAdjust;
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 - XB1.2.1 ? PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    static void (Error)(const char* format, ...); // parenthesized: not expanded by the XENON Error macro
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static NiRenderer* GetRenderer() { return ms_pkRenderer; }
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00701630 XB1.2.1 ? PC1.2 0x008CCE80 PC1.1 0x006F2EE0 PC1.0 0x006F30C0 XB1.0 ?.
    static void _SDMShutdown();
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x007014E0 XB1.2.1 ? PC1.2 0x008CCD30 PC1.1 0x006F2D90 PC1.0 0x006F2F70 XB1.0 ?.
    static void RemoveScreenTextureRendererData(NiScreenTexture* pkScreenTexture);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00701520 XB1.2.1 ? PC1.2 0x008CCD70 PC1.1 0x006F2DD0 PC1.0 0x006F2FB0 XB1.0 ?.
    static void RemoveSkinInstance(NiSkinInstance* pkSkinInstance);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00701500 XB1.2.1 ? PC1.2 0x008CCD50 PC1.1 0x006F2DB0 PC1.0 0x006F2F90 XB1.0 ?.
    static void RemoveSkinPartitionRendererData(NiSkinPartition* pkSkinPartition);
    // Name & args src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 0x00701970 XB1.2.1 0x825FE660 PC1.2 0x008CD170 PC1.1 0x006F3200 PC1.0 0x006F33E0 XB1.0 ?.
    void SetCameraData(const NiCamera* pkCamera);
    // Name & args src: Gamebryo 1.2.2.6. Locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00701540 XB1.2.1 0x825FE0B8 PC1.2 0x008CCD90 PC1.1 0x006F2DF0 PC1.0 0x006F2FD0 XB1.0 ?.
    bool MapWindowPointToBufferPoint(UInt32 x, UInt32 y, float& bufferX, float& bufferY);
    // Name src: EXE. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x00701A30 XB1.2.1 0x825FE778 PC1.2 0x008CD230 PC1.1 0x006F3320 PC1.0 0x006F3500 XB1.0 ?.
    virtual void GetViewerStrings(NiViewerStringsArray* pkStrings);

    // Slots 0x14-0x5E of the NiRenderer vtable. Name src: Gamebryo 2.3.0.1
    // (NiRenderer.h) where the slot exists there; slot order verified against
    // the NiDX9Renderer and NiRenderer vtables in the exe.
    // Slot 0x13: default implementation returns true (shared with
    // PreloadTexture at 0x006FDFF0).
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x006FDFF0 XB1.2.1 ? PC1.2 F0x00986350 PC1.1 F0x00905740 PC1.0 F0x00905580 XB1.0 ?.
    virtual bool WaitRenderFinished(UInt32 timeout) { return true; }
    virtual const char* GetDriverInfo() const = 0;
    virtual UInt32 GetFlags() const = 0;
    virtual void SetDepthClear(float depthClear) = 0;
    virtual float GetDepthClear() const = 0;
    virtual void SetBackgroundColor(const NiColor& kColor) = 0;
    virtual void SetBackgroundColor(const NiColorA& kColor) = 0;
    virtual void GetBackgroundColor(NiColorA& kColor) const = 0;
    virtual void SetStencilClear(UInt32 uiClear) = 0;
    virtual UInt32 GetStencilClear() const = 0;
    virtual bool ValidateRenderTargetGroup(NiRenderTargetGroup* pkTarget) = 0;
    virtual bool IsDepthBufferCompatible(Ni2DBuffer* pkBuffer,
        NiDepthStencilBuffer* pkDSBuffer) = 0;
    // Width and height of the default back buffer. Names unknown.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00701640 XB1.2.1 0x825FE1D0 PC1.2 0x008CCE90 PC1.1 0x006F2EF0 PC1.0 0x006F30D0 XB1.0 ?.
    UInt32 GetBackbufferWidth();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00701670 XB1.2.1 0x825FE238 PC1.2 0x008CCEC0 PC1.1 0x006F2F10 PC1.0 0x006F30F0 XB1.0 ?.
    UInt32 GetBackbufferHeight();
    virtual NiRenderTargetGroup* GetDefaultRenderTargetGroup() const = 0;
    virtual NiRenderTargetGroup* GetCurrentRenderTargetGroup() = 0;
    // Oblivion addition: backbuffer aspect ratio is not 4:3.
    // Name src: inferred
    virtual bool GetWidescreen() = 0;
    virtual NiDepthStencilBuffer* GetDefaultDepthStencilBuffer() const = 0;
    virtual Ni2DBuffer* GetDefaultBackBuffer() const = 0;
    // Name src: inferred
    virtual const NiPixelFormat* FindClosestPixelFormat(
        NiTexture::FormatPrefs& preferences) const = 0;
    // Name & args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x00701610 XB1.2.1 0x825FE090 PC1.2 0x008CCE60 PC1.1 0x006F2EC0 PC1.0 0x006F30A0 XB1.0 ?.
    virtual const NiPixelFormat* FindClosestDepthStencilFormat(
        const NiPixelFormat* pkFrontBufferFormat) const;
    virtual const NiPixelFormat* FindClosestDepthStencilFormat(
        const NiPixelFormat* pkFrontBufferFormat, UInt32 uiDepthBPP,
        UInt32 uiStencilBPP) const = 0;
    virtual UInt32 GetMaxBuffersPerRenderTargetGroup() const = 0;
    virtual bool GetIndependentBufferBitDepths() const = 0;
    virtual bool PrecacheTexture(NiTexture* pkTexture, bool bForceLoad = false, bool bLocked = false) = 0;
    virtual bool SetMipmapSkipLevel(UInt32 uiSkip) = 0;
    virtual UInt32 GetMipmapSkipLevel() const = 0;
    // Name src: Gamebryo 1.2.2.6. Args src: OR PDB. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x006A1DE0 XB1.2.1 ? PC1.2 0x008CCF80 PC1.1 0x006F2FF0 PC1.0 0x006F31D0 XB1.0 ?.
    virtual bool PrecacheGeometry(NiGeometry* geometry,
        UInt32 bonesPerPartition, UInt32 bonesPerVertex,
        NiD3DShaderDeclaration* declaration);
    virtual void PurgeGeometryData(NiGeometryData* pkData) = 0;
    virtual void PurgeMaterial(NiMaterialProperty* pkMaterial) = 0;
    virtual void PurgeEffect(NiDynamicEffect* pLight) = 0;
    virtual void PurgeScreenTextureRendererData(
        NiScreenTexture* pkScreenTexture) = 0;
    virtual void PurgeSkinPartitionRendererData(
        NiSkinPartition* pkSkinPartition) = 0;
    virtual void PurgeSkinInstance(NiSkinInstance* pkSkinInstance) = 0;
    virtual bool PurgeTexture(NiTexture* pkTexture) = 0;
    virtual bool PurgeAllTextures(bool bPurgeLocked) = 0;
    virtual NiPixelData* TakeScreenShot(const NiRect<UInt32>* screenRect) = 0;
    virtual bool FastCopy(const Ni2DBuffer* pkSrc, Ni2DBuffer* pkDest, const NiRect<UInt32>* pkSrcRect = 0, UInt32 uiDestX = 0, UInt32 uiDestY = 0) const = 0;
    virtual bool Copy(const Ni2DBuffer* source, Ni2DBuffer* destination,
        const NiRect<UInt32>* sourceRect, const NiRect<UInt32>* destinationRect,
        Ni2DBuffer::CopyFilterPreference preference) const = 0;
    virtual bool GetLeftRightSwap() const = 0;
    virtual bool SetLeftRightSwap(bool bSwap) = 0;
    virtual float GetMaxFogValue() const = 0;
    virtual void SetMaxFogValue(float fFogVal) = 0;
    // Slots 0x3C-0x3F. Name src: OR PDB. The NiDX9Renderer
    // overrides are the allocation stubs folded at
    // 0x00725FA0/0x0060CF60/0x004348A0.
    // Name src: inferred
    virtual UInt8* AllocateVertexBufferMemory(UInt32 size) = 0;
    // Name src: inferred
    virtual void ProtectVertexBufferMemory(void* memory, UInt32 size) = 0;
    // Name src: inferred
    virtual void UnprotectVertexBufferMemory(void* memory, UInt32 size) = 0;
    // Name src: inferred
    virtual void FreeVertexBufferMemory(void* memory) = 0;
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x006FDFF0 XB1.2.1 ? PC1.2 F0x00986350 PC1.1 F0x00905740 PC1.0 F0x00905580 XB1.0 ?.
    virtual bool PreloadTexture(NiTexture* pkTexture) { return true; }
    virtual bool CreateSourceTextureRendererData(NiSourceTexture* texture) = 0;
    virtual bool CreateRenderedTextureRendererData(
        NiRenderedTexture* texture) = 0;
    virtual bool CreateSourceCubeMapRendererData(NiSourceCubeMap* texture) = 0;
    virtual bool CreateRenderedCubeMapRendererData(
        NiRenderedCubeMap* pkCubeMap) = 0;
    virtual bool CreateDynamicTextureRendererData(
        NiDynamicTexture* pkTexture) = 0;
    virtual void CreatePaletteRendererData(NiPalette* pkPalette) = 0;
    virtual bool Create2DBufferRendererData(Ni2DBuffer* buffer,
        const NiPixelFormat* format) = 0;
    virtual void* LockDynamicTexture(const NiTexture::RendererData* pkRData,
        SInt32& iPitch) = 0;
    virtual bool UnLockDynamicTexture(const NiTexture::RendererData* pkRData) = 0;
protected:
    // Name src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 F0x0060D0A0 XB1.2.1 ? PC1.2 F0x009569D0 PC1.1 F0x005287E0 PC1.0 F0x00463110 XB1.0 ?.
    virtual void Do_LockRenderer(void)
    {
    }
    // Name src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 F0x0060D0A0 XB1.2.1 ? PC1.2 F0x009569D0 PC1.1 F0x005287E0 PC1.0 F0x00463110 XB1.0 ?.
    virtual void Do_UnlockRenderer(void)
    {
    }
    virtual bool Do_BeginFrame() = 0;
    virtual bool Do_EndFrame() = 0;
    virtual bool Do_DisplayFrame() = 0;
    virtual void Do_ClearBuffer(const NiRect<float>* pkR,
        UInt32 uiMode) = 0;
    virtual void Do_SetCameraData(const NiPoint3& kWorldLoc,
        const NiPoint3& kWorldDir, const NiPoint3& kWorldUp, const NiPoint3& kWorldRight,
        const NiFrustum& kFrustum, const NiRect<float>& kPort) = 0;
    virtual void Do_SetScreenSpaceCameraData(const NiRect<float>* pkPort = 0) = 0;
    virtual bool Do_BeginUsingRenderTargetGroup(NiRenderTargetGroup* pkTarget,
        UInt32 uiClearMode) = 0;
    virtual bool Do_EndUsingRenderTargetGroup() = 0;
    // Name & args src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 0x007015F0 XB1.2.1 0x825FE1C0 PC1.2 0x008CCE40 PC1.1 0x006F2EA0 PC1.0 0x006F3080 XB1.0 ?.
    virtual void Do_BeginBatch(NiPropertyState* pkPropertyState,
        NiDynamicEffectState* pkEffectState);
    // Name & args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 F0x0060D0A0 XB1.2.1 ? PC1.2 F0x009569D0 PC1.1 F0x005287E0 PC1.0 F0x00463110 XB1.0 ?.
    virtual void Do_EndBatch();
    // Name & args src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 0x00701840 XB1.2.1 0x825FE3E0 PC1.2 0x008CD040 PC1.1 0x006F30A0 PC1.0 0x006F3280 XB1.0 ?.
    virtual void Do_BatchRenderShape(NiTriShape* pkTriShape);
    // Name & args src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 0x007018F0 XB1.2.1 0x825FE558 PC1.2 0x008CD0F0 PC1.1 0x006F3150 PC1.0 0x006F3330 XB1.0 ?.
    virtual void Do_BatchRenderStrips(NiTriStrips* pkTriStrips);
    virtual void Do_RenderShape(NiTriShape* pkTriShape) = 0;
    virtual void Do_RenderTristrips(NiTriStrips* pkTriStrips) = 0;
    virtual void Do_OnlyRenderShape(NiTriShape* shape) = 0;
    virtual void Do_OnlyRenderTristrips(NiTriStrips* strips) = 0;
    virtual void Do_RenderPoints(NiParticles* pkParticles) = 0;
    virtual void Do_RenderLines(NiLines* pkLines) = 0;
    virtual void Do_RenderScreenTexture(NiScreenTexture* pkScreenTexture) = 0;

public:
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00701480 XB1.2.1 0x825FDF70 PC1.2 0x008CCCD0 PC1.1 0x006F2D30 PC1.0 0x006F2F10 XB1.0 ?.
    static void RemoveEffect(NiDynamicEffect* pkEffect);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x007014A0 XB1.2.1 ? PC1.2 0x008CCCF0 PC1.1 0x006F2D50 PC1.0 0x006F2F30 XB1.0 ?.
    static void RemoveGeometryData(NiGeometryData* pkData);
    // Name src: Gamebryo 2.3.0.1. Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x007014C0 XB1.2.1 ? PC1.2 0x008CCD10 PC1.1 0x006F2D70 PC1.0 0x006F2F50 XB1.0 ?.
    static void RemoveMaterial(NiMaterialProperty* pkMaterial);
    // Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00701790 XB1.2.1 0x825FE348 PC1.2 0x008CCF90 PC1.1 0x006F3000 PC1.0 0x006F31E0 XB1.0 ?.
    virtual ~NiRenderer();
    // FUNCTION PC1.2.1 0x00701700 XB1.2.1 0x825FE2A0 PC1.2 0x008CCEF0 PC1.1 0x006F2F60 PC1.0 0x006F3140 XB1.0 ?.
    __declspec(nothrow) NiRenderer();

    // Name src: inferred.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiAccumulator* GetAccumulator() const { return m_spAccum; }
    // Name src: inferred.
    // FUNCTION PC1.2.1 0x00405710 XB1.2.1 ? PC1.2 0x004056D0 PC1.1 0x00405090 PC1.0 0x004050E0 XB1.0 ?.
    void SetAccumulator(NiAccumulator* accumulator);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetSorter(NiAccumulator* apSorter) { m_spAccum = apSorter; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiAccumulator* GetSorter() const { return m_spAccum; }

protected:
    // Name src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool Check_RenderTargetGroupActive() const
    {
        return (m_eFrameState == FRAMESTATE_INSIDE_FRAME || m_eOffScreenFrameState == FRAMESTATE_INSIDE_FRAME) && m_bRenderTargetGroupActive == 1;
    }
    // Name src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool Check_RenderTargetGroupNotActive() const
    {
        return (m_eFrameState == FRAMESTATE_INSIDE_FRAME || m_eOffScreenFrameState == FRAMESTATE_INSIDE_FRAME) && m_bRenderTargetGroupActive == 0;
    }
public:
    // Draw wrappers that only reach the renderer inside a frame with a render target group.
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void RenderShape(NiTriShape* apShape) { if (Check_RenderTargetGroupActive()) Do_RenderShape(apShape); }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void RenderTristrips(NiTriStrips* apStrips) { if (Check_RenderTargetGroupActive()) Do_RenderTristrips(apStrips); }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void OnlyRenderTristrips(NiTriStrips* apStrips) { if (Check_RenderTargetGroupActive()) Do_OnlyRenderTristrips(apStrips); }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void OnlyRenderShape(NiTriShape* apShape) { if (Check_RenderTargetGroupActive()) Do_OnlyRenderShape(apShape); }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void RenderPoints(NiParticles* apParticles) { if (Check_RenderTargetGroupActive()) Do_RenderPoints(apParticles); }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void RenderLines(NiLines* apLines) { if (Check_RenderTargetGroupActive()) Do_RenderLines(apLines); }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void ClearBuffer(const NiRect<float>* pkR, UInt32 uiMode) { if (Check_RenderTargetGroupActive()) Do_ClearBuffer(pkR, uiMode); }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetCameraData(const NiPoint3& kWorldLoc, const NiPoint3& kWorldDir, const NiPoint3& kWorldUp,
        const NiPoint3& kWorldRight, const NiFrustum& kFrustum, const NiRect<float>& kPort)
    {
        if (Check_RenderTargetGroupActive())
            Do_SetCameraData(kWorldLoc, kWorldDir, kWorldUp, kWorldRight, kFrustum, kPort);
    }
    // Name src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetScreenSpaceCameraData(const NiRect<float>* pkPort = 0) { if (Check_RenderTargetGroupActive()) Do_SetScreenSpaceCameraData(pkPort); }

    // Gamebryo 2.0 frame-state entry points; on- and off-screen frames have separate states.
    // Name src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool BeginFrame()
    {
        if (m_eFrameState != FRAMESTATE_OUTSIDE_FRAME || m_eOffScreenFrameState != FRAMESTATE_OUTSIDE_FRAME || !Do_BeginFrame())
            return false;
        m_eFrameState = FRAMESTATE_INSIDE_FRAME;
        return true;
    }
    // Name src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool BeginOffScreenFrame()
    {
        if (m_eOffScreenFrameState != FRAMESTATE_OUTSIDE_FRAME || m_eFrameState != FRAMESTATE_OUTSIDE_FRAME || !Do_BeginFrame())
            return false;
        m_eOffScreenFrameState = FRAMESTATE_INSIDE_FRAME;
        return true;
    }
protected:
    NiPointer<NiAccumulator> m_spAccum; // 08. Name src: Gamebryo 1.2.2.6
    NiPropertyState* m_pkCurrProp;            // 0C. Name src: Gamebryo 1.2.2.6
    NiDynamicEffectState* m_pkCurrEffects;    // 10. Name src: Gamebryo 1.2.2.6
public:
    NiMaterial* m_spInitialDefaultMaterial;   // 14. Name src: Gamebryo 2.3.0.1
    NiMaterial* m_spCurrentDefaultMaterial;   // 18. Name src: Gamebryo 2.3.0.1
    NiShader* m_spErrorShader;                // 1C. Name src: Gamebryo 2.3.0.1
    float m_afDisplaySafeZone[4];  // 20. Name src: inferred
    NiCriticalSection m_kRendererLock;     // 80. Name src: FNV PDB
private:
    NiCriticalSection m_kPrecacheCriticalSection; // 100. Name src: Gamebryo 1.2.2.6
    NiCriticalSection m_kSourceDataCriticalSection;      // 180. Name src: Gamebryo 1.2.2.6
    EFrameState m_eFrameState;                     // 200. Name src: Gamebryo 2.3.0.1
    EFrameState m_eOffScreenFrameState;            // 204. Name src: OR PDB
    UInt32 m_uiFrameID;                       // 208. Name src: Gamebryo 2.3.0.1
    bool m_bRenderTargetGroupActive;          // 20C. Name src: Gamebryo 2.3.0.1
    bool m_bBatchRendering;                   // 20D. Name src: Gamebryo 1.2.2.6
public:
    // 20E..280: tail of the 128-aligned NiRenderer base (alignment gap).
    UInt8 m_aucRendererTail[0x72];            // 20E. Name src: inferred

    // Gamebryo 2.3.0.1 NiRenderer.inl lock helpers.
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void LockSourceDataCriticalSection() { m_kSourceDataCriticalSection.Lock(); }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void UnlockSourceDataCriticalSection() { m_kSourceDataCriticalSection.Unlock(); }
protected:
    // Name src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void LockPrecacheCriticalSection() { m_kPrecacheCriticalSection.Lock(); }
    // Name src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void UnlockPrecacheCriticalSection() { m_kPrecacheCriticalSection.Unlock(); }
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool IsRenderTargetGroupActive() const { return m_bRenderTargetGroupActive; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiRenderer::EFrameState GetFrameState() const { return m_eFrameState; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiRenderer::EFrameState GetOffScreenFrameState() const { return m_eOffScreenFrameState; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    UInt32 GetFrameID() const { return m_uiFrameID; }
public:
    enum
    {
        CAPS_PALETTIZED = 1,
        CAPS_HARDWARESKINNING = 2,
        CAPS_NONPOW2_CONDITIONAL_TEXT = 4,
        CAPS_NONPOW2_TEXT = 8,
        CAPS_MAX = 8,
    };
public:
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiPropertyState* GetPropertyState() const { return m_pkCurrProp; }
};

// Not in Gamebryo's NiRenderer.h; kept so includers of NiRenderer.h still see NiDX9Renderer.
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiDX9Renderer.h"

// The Xenon renderer stands where NiDX9Renderer does for the shared NiD3D* code (NiD3DRenderer).
#if defined(_XENON)
#include "Gamebryo2.0/CORELIBS/NiXenonRenderer/NiXenonRenderer.h"
#endif

#endif
