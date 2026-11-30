// File src: OR PDB (W:/Altar/Oblivion/Sources/VtsNullRenderer/NiD3DShader.h).
#ifndef GAMEBRYO_NID3DSHADER_H
#define GAMEBRYO_NID3DSHADER_H

#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DDefines.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DPass.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DRenderState.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DRenderStateGroup.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DSCM_Pixel.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DSCM_Vertex.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DShaderProgram.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DTextureStage.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiDX9SourceTextureData.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiDX9TextureData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiBound.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiGeometryData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPropertyState.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRefObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSkinInstance.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSkinPartition.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTArray.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTexturingProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTransform.h"
#include "Gamebryo2.0/CORELIBS/NiMain/Win32/NiShader.h"
#include "SDK/DirectX9/D3D9Device.h"

// Out of line in NiD3DShader.cpp.
template <> void NiTArray<NiD3DPassPtr>::SetSize(unsigned int maxSize);
// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x0076CE40 XB1.2.1 0x825C34A0 PC1.2 0x007BE2E0 PC1.1 0x006D1A00 PC1.0 0x006D1A00 XB1.0 ?.
template <> void NiTArray<NiD3DPassPtr>::SetAt(unsigned int index,
    const NiD3DPassPtr& element);
template <> void NiTArray<NiD3DPassPtr>::RemoveAll();
template <> NiTArray<NiD3DPassPtr>::~NiTArray();

class NiDynamicEffectState;
class NiD3DShaderProgramCreator;
class NiD3DShaderConstantMap;
class NiD3DPass;
class NiD3DShaderDeclaration;
class NiVBChip;
class NiDX9VertexBufferManager;

// Type location src: inferred.
// CLASS NiD3DShaderInterface. Name src: EXE
class NiD3DShaderInterface : public NiShader
{
public:
    // FUNCTION PC1.2.1 0x00779070 XB1.2.1 0x825D8310 PC1.2 0x008AD380 PC1.1 0x006DDD00 PC1.0 0x006DDD50 XB1.0 ?.
    NiD3DShaderInterface();
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x007790A0 XB1.2.1 ? PC1.2 0x008AD3B0 PC1.1 0x006DDD30 PC1.0 0x006DDD80 XB1.0 ?.
    NiDeclareRTTI;
    // Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00779160 XB1.2.1 0x825D8570 PC1.2 0x008AD470 PC1.1 0x006DDDE0 PC1.0 0x006DDE20 XB1.0 ?.
    __declspec(nothrow) virtual ~NiD3DShaderInterface();
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x007790B0 XB1.2.1 0x825C1E38 PC1.2 0x007BDA20 PC1.1 0x0061B920 PC1.0 0x0061BBA0 XB1.0 ?.
    virtual bool IsInitialized();
    // Name & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (pkRenderer -> renderer; m_bInitialized -> m_bIsRenderSet).
    // FUNCTION PC1.2.1 0x007791A0 XB1.2.1 ? PC1.2 0x008AD4B0 PC1.1 0x006DDE20 PC1.0 0x006DDE60 XB1.0 ?.
    virtual bool Initialize(NiD3DRenderer* renderer);
    // Slots 0xA-0x1F. Name src: Gamebryo 1.2.2.6;
    // the base class bodies are the exe's no-op stubs.
    // Name src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x007790D0 XB1.2.1 ? PC1.2 F0x008AD3D0 PC1.1 F0x006DDD50 PC1.0 F0x006DDD90 XB1.0 ?.
    virtual UInt32 PreProcessPipeline(NiGeometry*, const NiSkinInstance*, NiGeometryData::RendererData*, const NiPropertyState*, const NiDynamicEffectState*, const NiTransform&, const NiBound&)
    { return 0; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    virtual UInt32 UpdatePipeline(NiGeometry*, const NiSkinInstance*, NiGeometryData::RendererData*, const NiPropertyState*, const NiDynamicEffectState*, const NiTransform&, const NiBound&)
    { return 0; }
    // Name src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x007790D0 XB1.2.1 ? PC1.2 F0x008AD3D0 PC1.1 F0x006DDD50 PC1.0 F0x006DDD90 XB1.0 ?.
    virtual UInt32 SetupRenderingPass(NiGeometry*, const NiSkinInstance*, NiGeometryData::RendererData*, const NiPropertyState*, const NiDynamicEffectState*, const NiTransform&, const NiBound&)
    { return 0; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    virtual UInt32 SetupTransformations(NiGeometry* geometry,
        const NiSkinInstance* skin,
        const NiSkinPartition::Partition* partition,
        NiGeometryData::RendererData* rendererData,
        const NiPropertyState* state, const NiDynamicEffectState* effects,
        const NiTransform& world, const NiBound& worldBound)
    { return 0; }
    // Name src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x007790E0 XB1.2.1 ? PC1.2 F0x008AD3E0 PC1.1 F0x006DDD60 PC1.0 F0x006DDDA0 XB1.0 ?.
    virtual UInt32 SetupShaderPrograms(NiGeometry*, const NiSkinInstance*, const NiSkinPartition::Partition*, NiGeometryData::RendererData*, const NiPropertyState*, const NiDynamicEffectState*, const NiTransform&, const NiBound&)
    { return 0; }
    // Name src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x0060D010 XB1.2.1 ? PC1.2 F0x008AD3F0 PC1.1 F0x006DDD70 PC1.0 F0x006DDDB0 XB1.0 ?.
    virtual NiGeometryData::RendererData* PrepareGeometryForRendering(
        NiGeometry*, const NiSkinPartition::Partition*,
        NiGeometryData::RendererData*, const NiPropertyState*)
    { return 0; }
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x007790E0 XB1.2.1 ? PC1.2 0x008AD3E0 PC1.1 F0x006DDD60 PC1.0 F0x006DDDA0 XB1.0 ?.
    virtual UInt32 PostRender(NiGeometry*, const NiSkinInstance*, const NiSkinPartition::Partition*, NiGeometryData::RendererData*, const NiPropertyState*, const NiDynamicEffectState*, const NiTransform&, const NiBound&);
    // Name src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x007790D0 XB1.2.1 ? PC1.2 F0x008AD3D0 PC1.1 F0x006DDD50 PC1.0 F0x006DDD90 XB1.0 ?.
    virtual UInt32 PostProcessPipeline(NiGeometry*, const NiSkinInstance*, NiGeometryData::RendererData*, const NiPropertyState*, const NiDynamicEffectState*, const NiTransform&, const NiBound&)
    { return 0; }
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x006F7070 XB1.2.1 ? PC1.2 F0x009567E0 PC1.1 F0x008868F0 PC1.0 F0x00818730 XB1.0 ?.
    virtual UInt32 FirstPass() { return 0; }
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x006F7070 XB1.2.1 ? PC1.2 F0x009567E0 PC1.1 F0x008868F0 PC1.0 F0x00818730 XB1.0 ?.
    virtual UInt32 NextPass() { return 0; }
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x006F7070 XB1.2.1 ? PC1.2 F0x009567E0 PC1.1 F0x008868F0 PC1.0 F0x00818730 XB1.0 ?.
    virtual NiD3DShaderDeclaration* GetShaderDecl() { return 0; }
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x0068F970 XB1.2.1 ? PC1.2 F0x0060CEB0 PC1.1 F0x004C06E0 PC1.0 F0x00465800 XB1.0 ?.
    virtual void SetShaderDecl(NiD3DShaderDeclaration* pkShaderDecl) {}
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x0060D0A0 XB1.2.1 ? PC1.2 F0x009569D0 PC1.1 F0x005287E0 PC1.0 F0x00463110 XB1.0 ?.
    virtual void HandleLostDevice() {}
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x0060D0A0 XB1.2.1 ? PC1.2 F0x009569D0 PC1.1 F0x005287E0 PC1.0 F0x00463110 XB1.0 ?.
    virtual void HandleResetDevice() {}
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x0060D0A0 XB1.2.1 ? PC1.2 F0x009569D0 PC1.1 F0x005287E0 PC1.0 F0x00463110 XB1.0 ?.
    virtual void DestroyRendererData() {}
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x0060D0A0 XB1.2.1 ? PC1.2 F0x009569D0 PC1.1 F0x005287E0 PC1.0 F0x00463110 XB1.0 ?.
    virtual void RecreateRendererData() {}
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x0069D990 XB1.2.1 ? PC1.2 F0x004D9B30 PC1.1 F0x0055F310 PC1.0 F0x006E2710 XB1.0 ?.
    virtual bool GetVSPresentAllPasses() const { return false; }
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x0069D990 XB1.2.1 ? PC1.2 F0x004D9B30 PC1.1 F0x0055F310 PC1.0 F0x006E2710 XB1.0 ?.
    virtual bool GetVSPresentAnyPass() const { return false; }
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x0069D990 XB1.2.1 ? PC1.2 F0x004D9B30 PC1.1 F0x0055F310 PC1.0 F0x006E2710 XB1.0 ?.
    virtual bool GetPSPresentAllPasses() const { return false; }
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x0069D990 XB1.2.1 ? PC1.2 F0x004D9B30 PC1.1 F0x0055F310 PC1.0 F0x006E2710 XB1.0 ?.
    virtual bool GetPSPresentAnyPass() const { return false; }
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0076C780 XB1.2.1 0x825C1E40 PC1.2 0x008AD3C0 PC1.1 0x0061B870 PC1.0 0x0061BAD0 XB1.0 ?.
    virtual bool GetIsBestImplementation() const;
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x007790C0 XB1.2.1 0x825C1E48 PC1.2 0x00628FF0 PC1.1 0x006DDD40 PC1.0 0x0061BAC0 XB1.0 ?.
    virtual void SetIsBestImplementation(bool bIsBest);

protected:
    D3DDevicePtr m_pkD3DDevice;                 // 10. Name src: Gamebryo 1.2.2.6
    NiD3DRenderer* m_pkD3DRenderer;      // 14. Name src: Gamebryo 1.2.2.6
    NiD3DRenderState* m_pkD3DRenderState;// 18. Name src: Gamebryo 1.2.2.6
    bool m_bIsRenderSet;                // 1C. Name src: inferred
    bool m_bIsBestImplementation;                     // 1D. Name src: Gamebryo 1.2.2.6

public:
    // Donor API declarations (NiD3DShaderInterface; Gamebryo 2.3.0.1 / 1.2.2.6).
    void SetD3DDevice(D3DDevicePtr pkD3DDevice);
    // Name & args src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x007790F0 XB1.2.1 0x825D8378 PC1.2 0x008AD400 PC1.1 0x006DDD80 PC1.0 0x006DDDC0 XB1.0 ?.
    void SetD3DRenderer(NiD3DRenderer* pkD3DRenderer);
};

// Type location src: FNV PDB.
// CLASS NiD3DShader. Name src: EXE
class NiD3DShader : public NiD3DShaderInterface
{
public:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool GetUsesNiRenderState() const { return m_bUsesNiRenderState; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetUsesNiRenderState(bool bUses) { m_bUsesNiRenderState = bUses; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool GetUsesNiLightState() const { return m_bUsesNiLightState; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetUsesNiLightState(bool bUses) { m_bUsesNiLightState = bUses; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x0076D010 XB1.2.1 ? PC1.2 0x008A5D00 PC1.1 0x006D1C50 PC1.0 0x006D1C50 XB1.0 ?.
    NiDeclareRTTI;
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0077AA60 XB1.2.1 0x825DBC18 PC1.2 0x008AD0E0 PC1.1 0x006DF860 PC1.0 0x006DF8A0 XB1.0 ?.
    virtual bool SetupGeometry(NiGeometry* pkGeometry);
    // Name src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 F0x0077A3F0 XB1.2.1 ? PC1.2 F0x008ACA70 PC1.1 F0x006DF200 PC1.0 F0x006DF240 XB1.0 ?.
    NiD3DShaderDeclaration* GetDeclaration() const;
    // Name & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (pkRenderer -> renderer; pkRenderer -> renderer; m_bInitialized -> m_bIsRenderSet).
    // FUNCTION PC1.2.1 0x007796F0 XB1.2.1 0x825D9FA8 PC1.2 0x008ABD70 PC1.1 0x006DE510 PC1.0 0x006DE550 XB1.0 ?.
    virtual bool Initialize(NiD3DRenderer* renderer);
    // Name & locals src: Gamebryo 1.2.2.6. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x0077A150 XB1.2.1 ? PC1.2 0x008AC7D0 PC1.1 0x006DEF80 PC1.0 0x006DEFC0 XB1.0 ?.
    virtual UInt32 PreProcessPipeline(NiGeometry* pkGeometry, const NiSkinInstance* pkSkin, NiGeometryData::RendererData* pkRendererData, const NiPropertyState* pkState, const NiDynamicEffectState* pkEffects, const NiTransform& kWorld, const NiBound& kWorldBound);
    // Name & locals src: Gamebryo 1.2.2.6. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x0077A1B0 XB1.2.1 0x825DA100 PC1.2 0x008AC830 PC1.1 0x006DEFF0 PC1.0 0x006DF030 XB1.0 ?.
    virtual UInt32 SetupRenderingPass(NiGeometry* pkGeometry, const NiSkinInstance* pkSkin, NiGeometryData::RendererData* pkRendererData, const NiPropertyState* pkState, const NiDynamicEffectState* pkEffects, const NiTransform& kWorld, const NiBound& kWorldBound);
    // Name & args src: Gamebryo 2.3.0.1. Body src: Gamebryo 1.2.2.6 (restructured).
    // FUNCTION PC1.2.1 0x00779710 XB1.2.1 0x825DA138 PC1.2 0x008ABD90 PC1.1 0x006DE540 PC1.0 0x006DE580 XB1.0 ?.
    virtual UInt32 SetupTransformations(NiGeometry* pkGeometry,
        const NiSkinInstance* pkSkin,
        const NiSkinPartition::Partition* pkPartition,
        NiGeometryData::RendererData* pkRendererData,
        const NiPropertyState* pkState, const NiDynamicEffectState* pkEffects,
        const NiTransform& kWorld, const NiBound& kWorldBound);
    // Name src: Gamebryo 1.2.2.6. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x0077A1F0 XB1.2.1 0x825DADB0 PC1.2 0x008AC870 PC1.1 0x006DF020 PC1.0 0x006DF060 XB1.0 ?.
    virtual UInt32 SetupShaderPrograms(NiGeometry* pkGeometry, const NiSkinInstance* pkSkin, const NiSkinPartition::Partition* pkPartition, NiGeometryData::RendererData* pkRendererData, const NiPropertyState* pkState, const NiDynamicEffectState* pkEffects, const NiTransform& kWorld, const NiBound& kWorldBound);
    // Name src: Gamebryo 1.2.2.6. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x0077A310 XB1.2.1 0x825DAFA8 PC1.2 0x008AC990 PC1.1 0x006DF130 PC1.0 0x006DF170 XB1.0 ?.
    virtual NiGeometryData::RendererData* PrepareGeometryForRendering(NiGeometry* pkGeometry,
        const NiSkinPartition::Partition* pkPartition, NiGeometryData::RendererData* pkRendererData,
        const NiPropertyState* pkState);
    // Name & locals src: Gamebryo 1.2.2.6. Args src: FNV PDB. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00779790 XB1.2.1 ? PC1.2 0x008ABE10 PC1.1 0x006DE5C0 PC1.0 0x006DE600 XB1.0 ?.
    virtual UInt32 PostProcessPipeline(NiGeometry* pkGeometry, const NiSkinInstance* pkSkin, NiGeometryData::RendererData* pkRendererData, const NiPropertyState* pkState, const NiDynamicEffectState* pkEffects, const NiTransform& kWorld, const NiBound& kWorldBound);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0077A0B0 XB1.2.1 0x825DACD0 PC1.2 0x008AC730 PC1.1 0x006DEEE0 PC1.0 0x006DEF20 XB1.0 ?.
    virtual UInt32 FirstPass();
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0077A0F0 XB1.2.1 0x825DAD10 PC1.2 0x008AC770 PC1.1 0x006DEF20 PC1.0 0x006DEF60 XB1.0 ?.
    virtual UInt32 NextPass();
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x0077A3F0 XB1.2.1 0x825DA1C8 PC1.2 0x008ACA70 PC1.1 0x006DF200 PC1.0 0x006DF240 XB1.0 ?.
    virtual NiD3DShaderDeclaration* GetShaderDecl();
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0077A400 XB1.2.1 ? PC1.2 0x008ACA80 PC1.1 0x006DF210 PC1.0 0x006DF250 XB1.0 ?.
    virtual void SetShaderDecl(NiD3DShaderDeclaration* pkShaderDecl);
    // Name & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (m_bInitialized -> m_bIsRenderSet).
    // FUNCTION PC1.2.1 0x0077A450 XB1.2.1 0x825DB0E8 PC1.2 0x008ACAD0 PC1.1 0x006DF260 PC1.0 0x006DF2A0 XB1.0 ?.
    virtual void DestroyRendererData();
    // Name & locals src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x0077A4A0 XB1.2.1 0x825DB178 PC1.2 0x008ACB20 PC1.1 0x006DF2B0 PC1.0 0x006DF2F0 XB1.0 ?.
    virtual void RecreateRendererData();
    // Sets the FVF on the render state of every pass.
    // Name src: inferred.
    // FUNCTION PC1.2.1 0x0077A9B0 XB1.2.1 ? PC1.2 0x008AD030 PC1.1 0x006DF7A0 PC1.0 0x006DF7E0 XB1.0 ?.
    void SetPassFVF(UInt32 auiFVF);
#ifdef XENON
    // Xenon-only virtual: every Xbox shader vtable has a getter of m_spCurrentPass (lwz r3, 0x3C(r3)) in the slot
    // before ResetPasses.
    // Name src: inferred.
    // FUNCTION PC1.2.1 - XB1.2.1 ? PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    virtual NiD3DPass* GetCurrentPass() const { return m_spCurrentPass; }
#endif
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0077AA10 XB1.2.1 0x825DBB98 PC1.2 0x008AD090 PC1.1 0x006DF800 PC1.0 0x006DF840 XB1.0 ?.
    virtual void ResetPasses();
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0077A4F0 XB1.2.1 0x825DB218 PC1.2 0x008ACB70 PC1.1 0x006DF300 PC1.0 0x006DF340 XB1.0 ?.
    virtual bool GetVSPresentAllPasses() const;
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0077A520 XB1.2.1 0x825DB260 PC1.2 0x008ACBA0 PC1.1 0x006DF330 PC1.0 0x006DF370 XB1.0 ?.
    virtual bool GetVSPresentAnyPass() const;
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0077A550 XB1.2.1 0x825DB2A8 PC1.2 0x008ACBD0 PC1.1 0x006DF360 PC1.0 0x006DF3A0 XB1.0 ?.
    virtual bool GetPSPresentAllPasses() const;
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0077A580 XB1.2.1 0x825DB2F0 PC1.2 0x008ACC00 PC1.1 0x006DF390 PC1.0 0x006DF3D0 XB1.0 ?.
    virtual bool GetPSPresentAnyPass() const;
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiD3DShader() :
        m_bUsesNiRenderState(false),
        m_bUsesNiLightState(false),
        m_spShaderDecl(0),
        m_pkRenderStateGroup(0),
        m_spPixelConstantMap(0),
        m_spVertexConstantMap(0),
        m_uiCurrentPass(0),
        m_uiPassCount(0),
        m_spCurrentPass(0),
        m_kPasses(2, 2)
    {
        m_kPasses.RemoveAll();
    }
    // Locals src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x0077AA80 XB1.2.1 0x825DB900 PC1.2 0x008AD100 PC1.1 0x006DF880 PC1.0 0x006DF8C0 XB1.0 ?.
    virtual ~NiD3DShader();

    bool m_bUsesNiRenderState;                     // 20. Name src: Gamebryo 1.2.2.6
    bool m_bUsesNiLightState;                // 21. Name src: Gamebryo 1.2.2.6
    NiPointer<NiD3DShaderDeclaration> m_spShaderDecl; // 24. Name src: Gamebryo 1.2.2.6
    NiD3DRenderStateGroup* m_pkRenderStateGroup; // 28. Name src: Gamebryo 1.2.2.6
    NiPointer<NiD3DShaderConstantMap> m_spPixelConstantMap; // 2C. Name src: Gamebryo 1.2.2.6
    NiPointer<NiD3DShaderConstantMap> m_spVertexConstantMap;// 30. Name src: Gamebryo 1.2.2.6
    UInt32 m_uiCurrentPass;                   // 34. Name src: Gamebryo 1.2.2.6
    UInt32 m_uiPassCount;                     // 38. Name src: Gamebryo 1.2.2.6
    NiPointer<NiD3DPass> m_spCurrentPass;     // 3C. Name src: Gamebryo 1.2.2.6
    NiTArray<NiD3DPassPtr> m_kPasses;         // 40. Name src: Gamebryo 1.2.2.6

    // Donor API declarations (NiD3DShader; Gamebryo 2.3.0.1 / 1.2.2.6).
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x007797B0 XB1.2.1 0x825DA0B0 PC1.2 0x008ABE30 PC1.1 0x006DE5E0 PC1.0 0x006DE620 XB1.0 ?.
    static void InitializePools();
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x007797C0 XB1.2.1 0x825DA0D8 PC1.2 0x008ABE40 PC1.1 0x006DE5F0 PC1.0 0x006DE630 XB1.0 ?.
    static void ShutdownPools();
    // Name & args & locals src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 0x0077A5B0 XB1.2.1 0x825DB338 PC1.2 0x008ACC30 PC1.1 0x006DF3C0 PC1.0 0x006DF400 XB1.0 ?.
    static void SetupSCMExtraData(NiD3DShader* pkD3DShader, NiGeometry* pkGeometry);
    void ResetSCMExtraData(NiGeometry* pkGeometry);
    void UseWorldSpaceSphereMaps(bool bWorldSpace);
    // Name src: Gamebryo 2.2.
    // FUNCTION PC1.2.1 0x0077A070 XB1.2.1 ? PC1.2 0x008AC6F0 PC1.1 0x006DEEA0 PC1.0 0x006DEEE0 XB1.0 ?.
    static void _SDMInit();
    static void _SDMShutdown();
    typedef void (*DynamicEffectPacker)( const NiMatrix3& kWorldMat, const NiPoint3& kWorldTrans, NiD3DTextureStage* pkStage, bool bSave, NiD3DRenderer* pkD3DRenderer);
    static void PackWorldParallelEffect(const NiMatrix3& kWorldMat, const NiPoint3& kWorldTrans, NiD3DTextureStage* pkStage, bool bSave, NiD3DRenderer* pkD3DRenderer);
    static void PackWorldPerspectiveEffect(const NiMatrix3& kWorldMat, const NiPoint3& kWorldTrans, NiD3DTextureStage* pkStage, bool bSave, NiD3DRenderer* pkD3DRenderer);
    static void PackWorldSphereEffect(const NiMatrix3& kWorldMat, const NiPoint3& kWorldTrans, NiD3DTextureStage* pkStage, bool bSave, NiD3DRenderer* pkD3DRenderer);
    static void PackCameraSphereEffect(const NiMatrix3& kWorldMat, const NiPoint3& kWorldTrans, NiD3DTextureStage* pkStage, bool bSave, NiD3DRenderer* pkD3DRenderer);
    static void PackSpecularCubeEffect(const NiMatrix3& kWorldMat, const NiPoint3& kWorldTrans, NiD3DTextureStage* pkStage, bool bSave, NiD3DRenderer* pkD3DRenderer);
    static void PackDiffuseCubeEffect(const NiMatrix3& kWorldMat, const NiPoint3& kWorldTrans, NiD3DTextureStage* pkStage, bool bSave, NiD3DRenderer* pkD3DRenderer);
    // GLOBAL PC1.2.1 0x00B29F84 XB1.2.1 0x82A4ECC0 PC1.2 0x00B29EF4 PC1.1 0x00AE4480 PC1.0 0x00ACEE70 XB1.0 ?. Name src: inferred
    static const char* m_pcNDLShaderMapName;
};

// Type location src: inferred.
// CLASS NiD3DDefaultShader. Name src: EXE
class NiD3DDefaultShader : public NiD3DShader
{
public:
    // FUNCTION PC1.2.1 0x0076D040 XB1.2.1 0x829D7A30 PC1.2 0x008A5D30 PC1.1 0x006D1C80 PC1.0 0x006D1C80 XB1.0 ?.
    NiD3DDefaultShader();
    // Name src: EXE.
    // FUNCTION PC1.2.1 0x0076C960 XB1.2.1 0x829D7538 PC1.2 0x008A58A0 PC1.1 0x006D15F0 PC1.0 0x006D15F0 XB1.0 ?.
    virtual ~NiD3DDefaultShader();
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x0076C790 XB1.2.1 0x826C7780 PC1.2 0x007BDA30 PC1.1 0x006D1430 PC1.0 0x006D1400 XB1.0 ?.
    NiDeclareRTTI;
    // Name & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (m_bInitialized -> m_bIsRenderSet; true -> 1; pkRenderer -> renderer; pkRenderer -> renderer).
    // FUNCTION PC1.2.1 0x0076C7A0 XB1.2.1 0x829D7450 PC1.2 0x008A5760 PC1.1 0x006D1440 PC1.0 0x006D1410 XB1.0 ?.
    virtual bool Initialize(NiD3DRenderer* renderer);
    // Name & args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x0076C9A0 XB1.2.1 ? PC1.2 0x008A58E0 PC1.1 0x006D1630 PC1.0 0x006D1630 XB1.0 ?.
    virtual UInt32 PreProcessPipeline(NiGeometry* pkGeometry, const NiSkinInstance* pkSkin, NiGeometryData::RendererData* pkRendererData, const NiPropertyState* pkState, const NiDynamicEffectState* pkEffects, const NiTransform& kWorld, const NiBound& kWorldBound);
    // Name src: Gamebryo 1.2.2.6. Args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x0076D360 XB1.2.1 0x829D7E78 PC1.2 0x008A6050 PC1.1 0x006D1F90 PC1.0 0x006D1F90 XB1.0 ?.
    virtual UInt32 UpdatePipeline(NiGeometry* pkGeometry, const NiSkinInstance* pkSkin, NiGeometryData::RendererData* pkRendererData, const NiPropertyState* pkState, const NiDynamicEffectState* pkEffects, const NiTransform& kWorld, const NiBound& kWorldBound);
    // Name src: Gamebryo 1.2.2.6. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x0076C7D0 XB1.2.1 ? PC1.2 0x008A5790 PC1.1 0x006D1470 PC1.0 0x006D1440 XB1.0 ?.
    virtual UInt32 PostProcessPipeline(NiGeometry* pkGeometry, const NiSkinInstance* pkSkin, NiGeometryData::RendererData* pkRendererData, const NiPropertyState* pkState, const NiDynamicEffectState* pkEffects, const NiTransform& kWorld, const NiBound& kWorldBound);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 F0x0060D0A0 XB1.2.1 ? PC1.2 F0x009569D0 PC1.1 F0x005287E0 PC1.0 F0x00463110 XB1.0 ?.
    void InitializeDeviceCaps();
    // Name src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 0x0076D200 XB1.2.1 0x829D7C70 PC1.2 0x008A5EF0 PC1.1 0x006D1E10 PC1.0 0x006D1E10 XB1.0 ?.
    UInt32 ConstructPipeline(NiGeometry* pkGeometry, const NiSkinInstance* pkSkin, NiGeometryData::RendererData* pkBuffData, const NiPropertyState* pkState, const NiDynamicEffectState* pkEffects, const NiTransform& kWorld, const NiBound& kWorldBound);

    // Offsets confirmed from the ctor (0x76D040) and the pipeline code.
    bool m_bBaseTextureAlphaNeeded;          // 50. Name src: Gamebryo 1.2.2.6
    bool m_bVertexColorAlphaNeeded;          // 51. Name src: Gamebryo 1.2.2.6
    UInt32 m_uiMaxTextureIndex;              // 54. Name src: Gamebryo 1.2.2.6
    UInt32 m_uiRemainingStages;              // 58. Name src: Gamebryo 1.2.2.6
    UInt32 m_uiRemainingTextures;            // 5C. Name src: Gamebryo 1.2.2.6
    UInt32 m_uiOldLightingValue;             // 60. Name src: Gamebryo 1.2.2.6
    UInt32* m_peFogPassArray;                // 64, freed by the dtor. Name src: Gamebryo 1.2.2.6
    UInt32 m_uiFogPassArraySize;             // 68. Name src: Gamebryo 1.2.2.6
    const NiDynamicEffectState* m_pkLastState; // 6C, zeroed by the ctor. Name src: Gamebryo 1.2.2.6

    // Donor API declarations (NiD3DDefaultShader; Gamebryo 2.3.0.1 / 1.2.2.6).
    // Type location src: Gamebryo 2.3.0.1.
    enum PassFogStatus { NO_FOG, BLACK_FOG, STANDARD_FOG };
    // Name & args src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 F0x0068F970 XB1.2.1 ? PC1.2 F0x0060CEB0 PC1.1 F0x004C06E0 PC1.0 F0x00465800 XB1.0 ?.
    void UseQuickDecals(bool bQuickDecals);
    // Name src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 F0x0060D0A0 XB1.2.1 ? PC1.2 F0x009569D0 PC1.1 F0x005287E0 PC1.0 F0x00463110 XB1.0 ?.
    void NextFrame();
    void ClearProjectedTextures();
    void UpdateProjectedTextures(const NiDynamicEffectState* pkEffects);
    unsigned int GetClippedProjectedLightCount() const;
    unsigned int GetProjectedLightCount() const;
    unsigned int GetClippedProjectedShadowCount() const;
    unsigned int GetProjectedShadowCount() const;
    unsigned int GetEnvironmentMapCount() const;
    unsigned int GetFogMapCount() const;
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (restructured).
    // FUNCTION PC1.2.1 0x0076D0A0 XB1.2.1 0x829D7A80 PC1.2 0x008A5D90 PC1.1 0x006D1CA0 PC1.0 0x006D1CA0 XB1.0 ?.
    void OpenNewPass(D3DBLEND eSrcBlend = D3DBLEND_ONE, D3DBLEND eDestBlend = D3DBLEND_ZERO, bool bReturnBaseTextureAlpha = false, bool bReturnVertexColorAlpha = false);
    bool IsCurrentCombineMode(D3DBLEND eSrcBlend, D3DBLEND eDestBlend);
    void UseWorldSpaceSphereMaps(bool bWorldSpace);
    void PackWorldPerspectiveEffect(const NiMatrix3& kWorldMat, const NiPoint3& kWorldTrans, NiD3DTextureStage* pkStage);
    void PackWorldSphereEffect(const NiMatrix3& kWorldMat, const NiPoint3& kWorldTrans, NiD3DTextureStage* pkStage);
    void PackCameraSphereEffect(const NiMatrix3& kWorldMat, const NiPoint3& kWorldTrans, NiD3DTextureStage* pkStage);
    void PackSpecularCubeEffect(const NiMatrix3& kWorldMat, const NiPoint3& kWorldTrans, NiD3DTextureStage* pkStage);
    void PackDiffuseCubeEffect(const NiMatrix3& kWorldMat, const NiPoint3& kWorldTrans, NiD3DTextureStage* pkStage);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (restructured).
    // FUNCTION PC1.2.1 0x0076C820 XB1.2.1 0x829D75A0 PC1.2 0x008A57E0 PC1.1 0x006D14C0 PC1.0 0x006D1490 XB1.0 ?.
    void PackTextureTransform(const NiMatrix3& kTexMatrix, NiD3DTextureStage* pkStage);
    // Name & args & locals src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x0076CA10 XB1.2.1 0x829D7650 PC1.2 0x008A5950 PC1.1 0x006D16A0 PC1.0 0x006D16A0 XB1.0 ?.
    NiD3DTextureStage* AddTextureStage(const NiTexturingProperty::Map* pkMap, unsigned int uiIndex);
    // Name & args & locals src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x0076CEF0 XB1.2.1 0x829D7918 PC1.2 0x008A5BE0 PC1.1 0x006D1AB0 PC1.0 0x006D1AB0 XB1.0 ?.
    void ClosePass(const NiTexturingProperty::Map* pkBaseMap);
};

// Type location src: inferred.
// CLASS NiD3DShaderDeclaration. Name src: EXE
class NiD3DShaderDeclaration : public NiObject
{
public:
    // Type location src: inferred.
    struct PackingParameters
    {
        SInt32 m_ePackType;             // 00. Name src: Gamebryo 1.2.2.6
        UInt32 m_uiDataType;            // 04. Name src: Gamebryo 1.2.2.6
        UInt16 m_usCount;               // 08. Name src: Gamebryo 1.2.2.6
        UInt16* m_pusVertexMap;         // 0C. Name src: Gamebryo 1.2.2.6
        void* m_pvInData;               // 10. Name src: Gamebryo 1.2.2.6
        UInt32 m_uiInSize;              // 14. Name src: Gamebryo 1.2.2.6
        UInt32 m_uiInStride;            // 18. Name src: Gamebryo 1.2.2.6
        UInt32 m_uiOutSize;             // 1C. Name src: Gamebryo 1.2.2.6
        UInt32 m_uiOutStride;           // 20. Name src: Gamebryo 1.2.2.6
        void* m_pvOutData;              // 24. Name src: Gamebryo 1.2.2.6
    };
    typedef UInt32 (*Packer)(PackingParameters& params);
    // Type location src: Gamebryo 2.3.0.1.
    enum ShaderParameterType
    {
        SPTYPE_FLOAT1 = 0,
        SPTYPE_FLOAT2,
        SPTYPE_FLOAT3,
        SPTYPE_FLOAT4,
        SPTYPE_UBYTECOLOR,
        SPTYPE_UBYTE4,
        SPTYPE_SHORT2,
        SPTYPE_SHORT4,
        SPTYPE_NORMUBYTE4,
        SPTYPE_NORMSHORT2,
        SPTYPE_NORMSHORT4,
        SPTYPE_NORMUSHORT2,
        SPTYPE_NORMUSHORT4,
        SPTYPE_UDEC3,
        SPTYPE_NORMDEC3,
        SPTYPE_FLOAT16_2,
        SPTYPE_FLOAT16_4,
        SPTYPE_NONE,
        SPTYPE_COUNT,
    };
    // Type location src: inferred.
    class NiPackerEntry
    {
    public:
        UInt32 m_uiShaderParameterType;     // 00. Name src: Gamebryo 1.2.2.6
        NiTArray<Packer> m_kPackFunctions;  // 04. Name src: Gamebryo 1.2.2.6
        // FUNCTION PC1.2.1 0x0076F520 XB1.2.1 ? PC1.2 0x008A8300 PC1.1 0x006D4120 PC1.0 0x006D41D0 XB1.0 ?.
        NiPackerEntry();
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        ~NiPackerEntry() { m_kPackFunctions.RemoveAll(); }
    
public:
    // Donor API declarations (NiPackerEntry; Gamebryo 2.3.0.1 / 1.2.2.6).
};
    static NiTArray<NiPackerEntry*>* ms_pkPackFunctions;
    // Name & args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (NIASSERT -> assert).
    // FUNCTION PC1.2.1 0x00771300 XB1.2.1 ? PC1.2 0x008AA0E0 PC1.1 0x006D5FE0 PC1.0 0x006D6090 XB1.0 ?.
    static void SetDefaultPackingFunction(ShaderParameterType eType, UInt32 uiREDType);
    // Name & args src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 F0x006F7070 XB1.2.1 ? PC1.2 F0x009567E0 PC1.1 F0x008868F0 PC1.0 F0x00818730 XB1.0 ?.
    static UInt32 Pack_IllegalCombination(PackingParameters& kParams);
    // Packing functions (cdecl); one per input/output type pair.
    // Name & args src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 0x007701E0 XB1.2.1 ? PC1.2 0x008A8FC0 PC1.1 0x006D4DC0 PC1.0 0x006D4E70 XB1.0 ?.
    static UInt32 Pack_FloatToShort(PackingParameters& kParams);
    // Name & args src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 0x00770300 XB1.2.1 ? PC1.2 0x008A90E0 PC1.1 0x006D4F00 PC1.0 0x006D4FB0 XB1.0 ?.
    static UInt32 Pack_LongToShort(PackingParameters& kParams);
    // Name & args src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 0x00770420 XB1.2.1 ? PC1.2 0x008A9200 PC1.1 0x006D5020 PC1.0 0x006D50D0 XB1.0 ?.
    static UInt32 Pack_UnsignedLongToShort(PackingParameters& kParams);
    // Name & args src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 0x00770540 XB1.2.1 ? PC1.2 0x008A9320 PC1.1 0x006D5140 PC1.0 0x006D51F0 XB1.0 ?.
    static UInt32 Pack_ShortToShort(PackingParameters& kParams);
    // Name & args src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 0x00770640 XB1.2.1 ? PC1.2 0x008A9420 PC1.1 0x006D5260 PC1.0 0x006D5310 XB1.0 ?.
    static UInt32 Pack_UnsignedShortToShort(PackingParameters& kParams);
    // Name & args src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 0x00770740 XB1.2.1 ? PC1.2 0x008A9520 PC1.1 0x006D5380 PC1.0 0x006D5430 XB1.0 ?.
    static UInt32 Pack_ByteToShort(PackingParameters& kParams);
    // Name & args src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 0x00770860 XB1.2.1 ? PC1.2 0x008A9640 PC1.1 0x006D54A0 PC1.0 0x006D5550 XB1.0 ?.
    static UInt32 Pack_UnsignedByteToShort(PackingParameters& kParams);
    // Name & args src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 0x00770980 XB1.2.1 ? PC1.2 0x008A9760 PC1.1 0x006D55C0 PC1.0 0x006D5670 XB1.0 ?.
    static UInt32 Pack_FloatToUnsignedByte(PackingParameters& kParams);
    // Name & args src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 0x00770AB0 XB1.2.1 ? PC1.2 0x008A9890 PC1.1 0x006D56F0 PC1.0 0x006D57A0 XB1.0 ?.
    static UInt32 Pack_LongToUnsignedByte(PackingParameters& kParams);
    // Name & args src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 0x00770BB0 XB1.2.1 ? PC1.2 0x008A9990 PC1.1 0x006D5800 PC1.0 0x006D58B0 XB1.0 ?.
    static UInt32 Pack_UnsignedLongToUnsignedByte(PackingParameters& kParams);
    // Name & args src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 0x00770CB0 XB1.2.1 ? PC1.2 0x008A9A90 PC1.1 0x006D5910 PC1.0 0x006D59C0 XB1.0 ?.
    static UInt32 Pack_ShortToUnsignedByte(PackingParameters& kParams);
    // Name & args src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 0x00770DB0 XB1.2.1 ? PC1.2 0x008A9B90 PC1.1 0x006D5A20 PC1.0 0x006D5AD0 XB1.0 ?.
    static UInt32 Pack_UnsignedShortToUnsignedByte(PackingParameters& kParams);
    // Name & args src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 0x00770EB0 XB1.2.1 ? PC1.2 0x008A9C90 PC1.1 0x006D5B30 PC1.0 0x006D5BE0 XB1.0 ?.
    static UInt32 Pack_ByteToUnsignedByte(PackingParameters& kParams);
    // Name & args src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 0x00770FA0 XB1.2.1 ? PC1.2 0x008A9D80 PC1.1 0x006D5C40 PC1.0 0x006D5CF0 XB1.0 ?.
    static UInt32 Pack_UnsignedByteToUnsignedByte(PackingParameters& kParams);
    // Name & args src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 0x0076E800 XB1.2.1 ? PC1.2 0x008A74F0 PC1.1 0x006D3460 PC1.0 0x006D3510 XB1.0 ?.
    static UInt32 Pack_LongToFloat(PackingParameters& kParams);
    // Name & args src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 0x0076E910 XB1.2.1 ? PC1.2 0x008A7600 PC1.1 0x006D3570 PC1.0 0x006D3620 XB1.0 ?.
    static UInt32 Pack_UnsignedLongToFloat(PackingParameters& kParams);
    // Name & args src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 0x0076EA10 XB1.2.1 ? PC1.2 0x008A7700 PC1.1 0x006D3670 PC1.0 0x006D3720 XB1.0 ?.
    static UInt32 Pack_ShortToFloat(PackingParameters& kParams);
    // Name & args src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 0x0076EB40 XB1.2.1 ? PC1.2 0x008A7830 PC1.1 0x006D3790 PC1.0 0x006D3840 XB1.0 ?.
    static UInt32 Pack_UnsignedShortToFloat(PackingParameters& kParams);
    // Name & args src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 0x0076EC60 XB1.2.1 ? PC1.2 0x008A7950 PC1.1 0x006D38B0 PC1.0 0x006D3960 XB1.0 ?.
    static UInt32 Pack_ByteToFloat(PackingParameters& kParams);
    // Name & args src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 0x0076ED90 XB1.2.1 ? PC1.2 0x008A7A80 PC1.1 0x006D39D0 PC1.0 0x006D3A80 XB1.0 ?.
    static UInt32 Pack_UnsignedByteToFloat(PackingParameters& kParams);
    // Name & args & locals src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 0x0076F0D0 XB1.2.1 ? PC1.2 0x008A7DC0 PC1.1 0x006D3CD0 PC1.0 0x006D3D80 XB1.0 ?.
    static UInt32 Pack_LongToUByteColor(PackingParameters& kParams);
    // Name src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 F0x0076F0D0 XB1.2.1 ? PC1.2 F0x008A7DC0 PC1.1 F0x006D3CD0 PC1.0 F0x006D3D80 XB1.0 ?.
    static UInt32 Pack_UnsignedLongToUByteColor(PackingParameters& kParams);
    // Name & args src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 0x0076EEB0 XB1.2.1 ? PC1.2 0x008A7BA0 PC1.1 0x006D3AF0 PC1.0 0x006D3BA0 XB1.0 ?.
    static UInt32 Pack_FloatToUByteColor(PackingParameters& kParams);
    // Name & args src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 0x0076F1C0 XB1.2.1 ? PC1.2 0x008A7EB0 PC1.1 0x006D3DC0 PC1.0 0x006D3E70 XB1.0 ?.
    static UInt32 Pack_UnsignedShortToUByteColor(PackingParameters& kParams);
    // Name & args src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 0x0076F2A0 XB1.2.1 ? PC1.2 0x008A7F90 PC1.1 0x006D3EA0 PC1.0 0x006D3F50 XB1.0 ?.
    static UInt32 Pack_ByteToUByteColor(PackingParameters& kParams);
    // Name & args src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 0x0076F3B0 XB1.2.1 ? PC1.2 0x008A80A0 PC1.1 0x006D3FB0 PC1.0 0x006D4060 XB1.0 ?.
    static UInt32 Pack_UnsignedByteToUByteColor(PackingParameters& kParams);
    // Name & args & locals src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 0x0076E4B0 XB1.2.1 ? PC1.2 0x008A71A0 PC1.1 0x006D30D0 PC1.0 0x006D3180 XB1.0 ?.
    static UInt32 Pack_Float_ExtraOutsToZero(PackingParameters& kParams);
    static UInt32 Pack_Float_ExtraOutsToOne(PackingParameters& kParams);
    // Name & args src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 0x0076F110 XB1.2.1 ? PC1.2 0x008A7E00 PC1.1 0x006D3D10 PC1.0 0x006D3DC0 XB1.0 ?.
    static UInt32 Pack_ShortToUByteColor(PackingParameters& kParams);
    // Type location src: inferred.
    // CLASS Entry. Name src: Gamebryo 2.6.0.0
    struct Entry
    {
        // FUNCTION PC1.2.1 0x0076FB00 XB1.2.1 ? PC1.2 0x008A88E0 PC1.1 0x006D4700 PC1.0 0x006D47B0 XB1.0 ?.
        __declspec(nothrow) Entry();
        UInt32 m_uiRegister;  // Name src: Gamebryo 1.2.2.6
        UInt32 m_uiPackingOffset;  // Name src: Gamebryo 1.2.2.6
        SInt32 m_eInput;  // Name src: Gamebryo 1.2.2.6
        SInt32 m_eType;  // Name src: Gamebryo 1.2.2.6
        SInt32 m_eTesselator;  // Name src: Gamebryo 1.2.2.6
        SInt32 m_eUsage;  // Name src: Gamebryo 1.2.2.6
        UInt32 m_uiUsageIndex;  // Name src: Gamebryo 1.2.2.6
    };
    // Type location src: inferred.
    // CLASS Stream. Name src: inferred
    struct Stream
    {
        // FUNCTION PC1.2.1 0x0076E260 XB1.2.1 ? PC1.2 0x008A6F50 PC1.1 - PC1.0 - XB1.0 ?.
        __declspec(nothrow) Stream();
        bool m_bActive;  // Name src: inferred
        UInt32 m_uiEntryCount;  // Name src: Gamebryo 1.2.2.6
        Entry* m_pkEntries;  // Name src: Gamebryo 1.2.2.6
        UInt32 m_uiStride;  // Name src: Gamebryo 1.2.2.6
    };

    // FUNCTION PC1.2.1 0x0076E270 XB1.2.1 0x825C6B58 PC1.2 0x008A6F60 PC1.1 0x006D2E70 PC1.0 0x006D2F20 XB1.0 ?.
    __declspec(nothrow) NiD3DShaderDeclaration();
    // FUNCTION PC1.2.1 0x0076E2A0 XB1.2.1 0x825C7B28 PC1.2 0x008A6FA0 PC1.1 0x006D2EB0 PC1.0 0x006D2F60 XB1.0 ?.
    virtual ~NiD3DShaderDeclaration() throw();
    // Name & args & locals src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 0x0076E320 XB1.2.1 ? PC1.2 0x008A7020 PC1.1 0x006D2F30 PC1.0 0x006D2FE0 XB1.0 ?.
    bool Initialize(NiD3DRenderer* pkRenderer, UInt32 uiMaxStreamEntryCount, UInt32 uiStreamCount);

    // Names and order follow Gamebryo 1.2 NiD3DShaderDeclaration.h.
    virtual bool SetEntry(UInt32 uiEntry, UInt32 uiRegister, UInt32 eInput, UInt32 eType, UInt32 uiStream = 0) = 0;
    virtual bool SetEntry(UInt32 stream, UInt32 entry, UInt32 unused,
        UInt32 type, UInt32 method, UInt32 unknown14, UInt32 unknown18,
        UInt32 usageIndex) = 0;
    virtual bool RemoveEntry(UInt32 entry, UInt32 stream = 0) = 0;
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0076E420 XB1.2.1 ? PC1.2 0x00900AE0 PC1.1 0x006D3010 PC1.0 0x006D30C0 XB1.0 ?.
    virtual bool SetConstantData(UInt32, UInt32, UInt32) { return true; }
    virtual bool ClearAllEntries(UInt32 stream = 0) = 0;
    virtual UInt32 GetVertexStride(UInt32 uiStream) = 0;
    // Name src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x0068F970 XB1.2.1 ? PC1.2 F0x0060CEB0 PC1.1 F0x004C06E0 PC1.0 F0x00465800 XB1.0 ?.
    virtual void SetSoftwareVertexProcessing(bool value) {}
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x0069D990 XB1.2.1 ? PC1.2 F0x004D9B30 PC1.1 F0x0055F310 PC1.0 F0x006E2710 XB1.0 ?.
    virtual bool GetSoftwareVertexProcessing() { return false; }
    virtual NiVBChip* PackUntransformedVB(NiGeometryData* pkData, NiSkinInstance* pkSkin, NiSkinPartition::Partition* pkPartition, UInt16 usDirtyFlags, NiVBChip* pkOldVBChip, UInt32 uiStream, void* pvLockedBuff = 0) = 0;
    virtual bool GenerateVertexParameters(NiD3DVertexDeclaration& kDeclaration, unsigned int& uiNumStreams) = 0;
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x006F7070 XB1.2.1 ? PC1.2 F0x009567E0 PC1.1 F0x008868F0 PC1.0 F0x00818730 XB1.0 ?.
    virtual NiD3DVertexDeclaration GetD3DDeclaration() { return 0; }

    NiD3DRenderer* m_pkRenderer;            // 08. Name src: Gamebryo 1.2.2.6
    NiDX9VertexBufferManager* m_pkVBManager;// 0C. Name src: Gamebryo 1.2.2.6
    D3DDevicePtr m_pkD3DDevice;                   // 10. Name src: Gamebryo 1.2.2.6
    UInt32 m_uiDeclSize;        // 14. Name src: FNV PDB
    UInt32 m_uiCurrDeclIndex;           // 18. Name src: FNV PDB
    UInt32 m_uiEntryCount;                 // 1C. Name src: Gamebryo 1.2.2.6
    UInt32 m_uiStreamCount;                // 20. Name src: Gamebryo 1.2.2.6
    Stream* m_pkStreamEntries;                   // 24. Name src: FNV PDB
    bool m_bModified;              // 28. Name src: FNV PDB
    D3DVERTEXELEMENT9* m_pkElements;       // 2C. Name src: inferred
    LPDIRECT3DVERTEXDECLARATION9 m_pkD3DDeclaration;              // 30. Name src: inferred
    bool m_bSoftwareVertexProcessing;       // 34. Name src: inferred

    // Donor API declarations (NiD3DShaderDeclaration; Gamebryo 2.3.0.1 / 1.2.2.6).
    // Type location src: Gamebryo 2.3.0.1.
    enum ShaderParameterTesselator { SPTESS_DEFAULT, SPTESS_PARTIALU, SPTESS_PARTIALV, SPTESS_CROSSUV, SPTESS_UV, SPTESS_LOOKUP, SPTESS_LOOKUPPRESAMPLED, SPTESS_COUNT };
    typedef unsigned int (*Packer)(PackingParameters& kParams);
    static Packer RegisterPackingFunction(ShaderParameterType eType, unsigned int uiREDType, Packer pfnPack);
    bool ClearAllStreams();
    static unsigned int Pack_DirectMapping(PackingParameters& kParams);
    // Name & args & locals src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x0076E430 XB1.2.1 ? PC1.2 0x008A7120 PC1.1 0x006D3020 PC1.0 0x006D30D0 XB1.0 ?.
    static unsigned int Pack_Float_DropIns(PackingParameters& kParams);
    // Name & args src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 0x0076E610 XB1.2.1 0x825C8008 PC1.2 0x008A7300 PC1.1 0x006D3250 PC1.0 0x006D3300 XB1.0 ?.
    static unsigned int Pack_FloatToFloat(PackingParameters& kParams);
    static unsigned int Pack_FloatToNormalizeShort( PackingParameters& kParams);
    static unsigned int Pack_LongToNormalizeShort(PackingParameters& kParams);
    static unsigned int Pack_UnsignedLongToNormalizeShort( PackingParameters& kParams);
    static unsigned int Pack_ShortToNormalizeShort(PackingParameters& kParams);
    static unsigned int Pack_UnsignedShortToNormalizeShort( PackingParameters& kParams);
    static unsigned int Pack_ByteToNormalizeShort(PackingParameters& kParams);
    static unsigned int Pack_UnsignedByteToNormalizeShort( PackingParameters& kParams);
    static unsigned int Pack_FloatToNormalizedPacked( PackingParameters& kParams);
    static unsigned int Pack_FloatToPackedByte(PackingParameters& kParams);
    static unsigned int Pack_LongToPackedByte(PackingParameters& kParams);
    static unsigned int Pack_UnsignedLongToPackedByte( PackingParameters& kParams);
    static unsigned int Pack_ShortToPackedByte(PackingParameters& kParams);
    static unsigned int Pack_UnsignedShortToPackedByte( PackingParameters& kParams);
    static unsigned int Pack_ByteToPackedByte(PackingParameters& kParams);
    static unsigned int Pack_UnsignedByteToPackedByte( PackingParameters& kParams);
    static unsigned int Pack_FloatTo2DHomogenous(PackingParameters& kParams);
    // Name src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 0x0076F9B0 XB1.2.1 0x825C8470 PC1.2 0x008A8790 PC1.1 0x006D45B0 PC1.0 0x006D4660 XB1.0 ?.
    static bool InitializePackingFunctions();
    // Name src: Gamebryo 2.3.0.1. Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0076FAC0 XB1.2.1 0x825C89D0 PC1.2 0x008A88A0 PC1.1 0x006D46C0 PC1.0 0x006D4770 XB1.0 ?.
    static void _SDMInit();
    // Name src: Gamebryo 2.3.0.1. Args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0076F900 XB1.2.1 ? PC1.2 0x008A86E0 PC1.1 0x006D4500 PC1.0 0x006D45B0 XB1.0 ?.
    static void _SDMShutdown();
    static void SetDefaultPackingFunctions();
    // Type location src: Gamebryo 2.3.0.1.
    enum ShaderParameter { SHADERPARAM_INVALID = -1, SHADERPARAM_NI_POSITION = 0, SHADERPARAM_NI_BLENDWEIGHT, SHADERPARAM_NI_BLENDINDICES, SHADERPARAM_NI_NORMAL, SHADERPARAM_NI_COLOR, SHADERPARAM_NI_TEXCOORD0, SHADERPARAM_NI_TEXCOORD1, SHADERPARAM_NI_TEXCOORD2, SHADERPARAM_NI_TEXCOORD3, SHADERPARAM_NI_TEXCOORD4, SHADERPARAM_NI_TEXCOORD5, SHADERPARAM_NI_TEXCOORD6, SHADERPARAM_NI_TEXCOORD7, SHADERPARAM_NI_TANGENT, SHADERPARAM_NI_BINORMAL, SHADERPARAM_DATA_ZERO, SHADERPARAM_DATA_ONE, SHADERPARAM_SKIP_COUNT_MASK = 0x40000000, SHADERPARAM_EXTRA_DATA_MASK = 0x80000000, };
    // Type location src: Gamebryo 2.3.0.1.
    enum ShaderParameterUsage { SPUSAGE_POSITION, SPUSAGE_BLENDWEIGHT, SPUSAGE_BLENDINDICES, SPUSAGE_NORMAL, SPUSAGE_PSIZE, SPUSAGE_TEXCOORD, SPUSAGE_TANGENT, SPUSAGE_BINORMAL, SPUSAGE_TESSFACTOR, SPUSAGE_POSITIONT, SPUSAGE_COLOR, SPUSAGE_FOG, SPUSAGE_DEPTH, SPUSAGE_SAMPLE, SPUSAGE_COUNT };
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    unsigned int GetStreamCount() const { return m_uiStreamCount; }
    static unsigned int Pack_Float4ToFloat(PackingParameters& kParams);
    static unsigned int Pack_Float3ToFloat(PackingParameters& kParams);
    static unsigned int Pack_Float2ToFloat(PackingParameters& kParams);
    static unsigned int Pack_Float1ToFloat(PackingParameters& kParams);
};

// Type location src: inferred.
// CLASS NiDX9ShaderDeclaration. Name src: EXE
class NiDX9ShaderDeclaration : public NiD3DShaderDeclaration
{
public:
    static NiDX9ShaderDeclaration* Create(NiD3DRenderer* renderer, UInt32 maxStreamEntryCount, UInt32 streamCount = 1);
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    __declspec(nothrow) NiDX9ShaderDeclaration()
    {
        m_pkElements = 0;
        m_pkD3DDeclaration = 0;
        m_bSoftwareVertexProcessing = false;
    }
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    __declspec(nothrow) inline virtual ~NiDX9ShaderDeclaration()
    {
        delete m_pkElements;
        if (m_pkD3DDeclaration)
        {
            static_cast<IDirect3DVertexDeclaration9*>(m_pkD3DDeclaration)->Release();
            m_pkD3DDeclaration = 0;
        }
    }
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0076FB30 XB1.2.1 ? PC1.2 0x008A8910 PC1.1 0x006D4730 PC1.0 0x006D47E0 XB1.0 ?.
    virtual bool SetEntry(UInt32 uiEntry, UInt32 uiRegister, UInt32 eInput,
        UInt32 eType, UInt32 uiStream);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x0076FC40 XB1.2.1 ? PC1.2 0x008A8A20 PC1.1 0x006D4840 PC1.0 0x006D48F0 XB1.0 ?.
    virtual bool SetEntry(UInt32 stream, UInt32 entry, UInt32 unused,
        UInt32 type, UInt32 method, UInt32 unknown14, UInt32 unknown18,
        UInt32 usageIndex);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x0076FCF0 XB1.2.1 ? PC1.2 0x008A8AD0 PC1.1 0x006D48E0 PC1.0 0x006D4990 XB1.0 ?.
    virtual bool RemoveEntry(UInt32 entry, UInt32 stream);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x0076FD60 XB1.2.1 ? PC1.2 0x008A8B40 PC1.1 0x006D4940 PC1.0 0x006D49F0 XB1.0 ?.
    virtual bool ClearAllEntries(UInt32 stream);
    // Name & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (uiStream -> stream; uiStream -> stream).
    // FUNCTION PC1.2.1 0x0076FDD0 XB1.2.1 ? PC1.2 0x008A8BB0 PC1.1 0x006D49B0 PC1.0 0x006D4A60 XB1.0 ?.
    virtual UInt32 GetVertexStride(UInt32 uiStream);
    // Name & args src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x0076FE00 XB1.2.1 ? PC1.2 0x008A8BE0 PC1.1 0x006D49E0 PC1.0 F0x006D4A90 XB1.0 ?.
    virtual void SetSoftwareVertexProcessing(bool bSoftwareVB);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x0076FE10 XB1.2.1 ? PC1.2 0x008A8BF0 PC1.1 0x006D49F0 PC1.0 F0x006D4AA0 XB1.0 ?.
    virtual bool GetSoftwareVertexProcessing();
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x0076FE20 XB1.2.1 0x825D4170 PC1.2 0x008A8C00 PC1.1 0x006D4A00 PC1.0 0x006D4AB0 XB1.0 ?.
    virtual NiVBChip* PackUntransformedVB(NiGeometryData* pkData, NiSkinInstance* pkSkin,
        NiSkinPartition::Partition* pkPartition, UInt16 usDirtyFlags,
        NiVBChip* pkOldVBChip, UInt32 uiStream, void* pvLockedBuff);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00770120 XB1.2.1 ? PC1.2 0x008A8F00 PC1.1 0x006D4D00 PC1.0 0x006D4DB0 XB1.0 ?.
    virtual bool GenerateVertexParameters(NiD3DVertexDeclaration& pkDeclaration, unsigned int& uiNumStreams);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x00771150 XB1.2.1 ? PC1.2 0x008A9F30 PC1.1 0x006D5E20 PC1.0 0x006D5ED0 XB1.0 ?.
    virtual NiD3DVertexDeclaration GetD3DDeclaration();

    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x00770150 XB1.2.1 ? PC1.2 0x008A8F30 PC1.1 0x006D4D30 PC1.0 0x006D4DE0 XB1.0 ?.
    UInt32 PackEntry(const Entry* entry, UInt16 stream);
    // Name src: inferred.
    // FUNCTION PC1.2.1 0x0076F590 XB1.2.1 ? PC1.2 0x008A8370 PC1.1 0x006D4190 PC1.0 0x006D4240 XB1.0 ?.
    UInt32 PackGeometryEntry(UInt16 count, NiGeometryData* data,
        NiSkinInstance* skin, NiSkinPartition::Partition* partition,
        Entry* entry, UInt32 stride, UInt8* output);

    // Donor API declarations (NiDX9ShaderDeclaration; Gamebryo 2.3.0.1 / 1.2.2.6).
    static bool GetShaderParameterValues(D3DDECLUSAGE eD3DUsage, unsigned int uiUsageIndex, ShaderParameter& eInput, ShaderParameterType& eType, ShaderParameterUsage& eUsage, ShaderParameterTesselator& eTess);
    static D3DDECLMETHOD ms_aeMethods[SPTESS_COUNT];
    static D3DDECLUSAGE ms_aeUsage[SPUSAGE_COUNT];
};

#endif
