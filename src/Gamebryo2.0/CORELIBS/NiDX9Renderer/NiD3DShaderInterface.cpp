// File src: Gamebryo 1.2.2.6 (CoreLibs/NiDX9Renderer/NiD3DShaderInterface.cpp).
#include "BSShader/BSShader.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DShaderInterface.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiBoneLODController.h"
#include "Gamebryo2.0/CORELIBS/NiCollision/NiBoundingVolume.h"
#include "Gamebryo2.0/CORELIBS/NiCollision/NiPick.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DPass.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DRendererPCH.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DRenderStateGroup.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DShader.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DShaderConstantMap.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DShaderProgramCreator.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DShaderProgramFactory.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DTextureStage.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DTextureStageGroup.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiDX9LightManager.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiDX9Renderer.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiGeometryBufferData.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiVBBlock.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiVBChip.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiVBDynamicSet.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAVObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiGeometry.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiObjectGroup.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRenderer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSCMExtraData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/Win32/NiShaderFactory.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSkinInstance.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSkinPartition.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSmartPointer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTArray.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTArrayImpl.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTList.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTMapBase.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTPointerAllocator.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTPointerMap.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTStringMap.h"
#include "Oblivion/Interface/Tile.h"
#include "SDK/BSMemory/MemoryHeap.h"
#include "SDK/DirectX9/D3D9Device.h"
#include <string.h>
#include "TESShared/RegionSystem/TESRegion.h"
#include "TESShared/TESModel.h"
#include "TESShared/TESObjectREFR.h"
#include "TESShared/TESTexture.h"

// INIT PC1.2.1 0x00A10BA0 XB1.2.1 ? PC1.2 0x00A05800 PC1.1 0x009D97C0 PC1.0 0x009C8170 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B42858 XB1.2.1 0x82A847D4 PC1.2 0x00BA3B4C PC1.1 0x00B00E78 PC1.0 0x00AE71F8 XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(NiD3DShaderInterface, NiShader);

// Hands the renderer to the D3D shader system singletons and creates the shader program factory.
void NiTransformDataKeyCountWarning(const char*);

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x00778F60 XB1.2.1 0x825D8408 PC1.2 0x008AD270 PC1.1 0x006DDBF0 PC1.0 0x006DDC40 XB1.0 ?.
int InitializeShaderSystem(NiD3DRenderer* renderer)
{
    NiD3DRenderState* renderState = renderer->m_pkD3DRenderState;
    NiD3DPass::SetD3DRenderer((NiD3DRenderer*)renderer);
    NiD3DTextureStage::SetD3DRenderer(renderer);
    NiD3DTextureStageGroup::ms_pkD3DRenderState = renderState;
    NiD3DShaderProgramFactory::SetD3DRenderer(renderer);
    NiD3DShaderProgramCreator::SetD3DRenderer(renderer);
    NiD3DRenderStateGroup::SetD3DRenderer(renderer);
    renderState->InitRenderModes();
    NiD3DShaderFactory* factory = NiD3DShaderFactory::GetD3DShaderFactory();
    if (factory)
        factory->SetRenderer(renderer);
    if (!NiD3DShaderProgramFactory::ms_pkFactory)
    {
        NiD3DShaderProgramFactory::ms_pkFactory = new NiD3DShaderProgramFactory;
        if (!NiD3DShaderProgramFactory::ms_pkFactory)
        {
            NiTransformDataKeyCountWarning("Failed to create shader program factory!");
            return 0;
        }
    }
    return 0;
}

// Releases the renderer-wide singletons held by the D3D shader system.
// Name src: inferred.
// FUNCTION PC1.2.1 0x00779010 XB1.2.1 0x825D84E0 PC1.2 0x008AD320 PC1.1 0x006DDCA0 PC1.0 0x006DDCF0 XB1.0 ?.
int NiD3DShaderSystemShutdown()
{
    NiD3DShaderFactory* factory = NiD3DShaderFactory::GetD3DShaderFactory();
    if (factory)
    {
        NiShaderFactory::ReleaseAllShaders();
        factory->SetRenderer(0);
    }
    NiD3DPass::SetD3DRenderer(0);
    NiD3DTextureStage::SetD3DRenderer(0);
    NiD3DTextureStageGroup::ms_pkD3DRenderState = 0;
    NiD3DShaderProgramFactory::Destroy();
    NiD3DShaderProgramFactory::SetD3DRenderer(0);
    NiD3DShaderProgramCreator::SetD3DRenderer(0);
    NiD3DRenderStateGroup::SetD3DRenderer(0);
    return 0;
}

// FUNCTION PC1.2.1 0x00779070 XB1.2.1 0x825D8310 PC1.2 0x008AD380 PC1.1 0x006DDD00 PC1.0 0x006DDD50 XB1.0 ?.
NiD3DShaderInterface::NiD3DShaderInterface() :
    m_pkD3DDevice(0),
    m_pkD3DRenderer(0),
    m_pkD3DRenderState(0),
    m_bIsRenderSet(false),
    m_bIsBestImplementation(false)
{
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x007790B0 XB1.2.1 0x825C1E38 PC1.2 0x007BDA20 PC1.1 0x0061B920 PC1.0 0x0061BBA0 XB1.0 ?.
bool NiD3DShaderInterface::IsInitialized()
{
    return m_bIsRenderSet;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x007790C0 XB1.2.1 0x825C1E48 PC1.2 0x00628FF0 PC1.1 0x006DDD40 PC1.0 0x0061BAC0 XB1.0 ?.
void NiD3DShaderInterface::SetIsBestImplementation(bool bIsBest)
{
    m_bIsBestImplementation = bIsBest;
}

// Name & args src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x007790F0 XB1.2.1 0x825D8378 PC1.2 0x008AD400 PC1.1 0x006DDD80 PC1.0 0x006DDDC0 XB1.0 ?.
void NiD3DShaderInterface::SetD3DRenderer(NiD3DRenderer* pkD3DRenderer)
{
    m_pkD3DRenderer = pkD3DRenderer;
    if (m_pkD3DRenderer)
    {
        D3DDevicePtr device = pkD3DRenderer->m_pkD3DDevice9;
        if (m_pkD3DDevice)
        {
            m_pkD3DDevice->Release();
        }
        m_pkD3DDevice = device;
        if (device)
        {
            device->AddRef();
        }
        m_pkD3DRenderState = m_pkD3DRenderer->m_pkD3DRenderState;
    }
    else
    {
        m_pkD3DRenderState = 0;
        if (m_pkD3DDevice)
        {
            m_pkD3DDevice->Release();
        }
        m_pkD3DDevice = 0;
    }
}

// Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00779160 XB1.2.1 0x825D8570 PC1.2 0x008AD470 PC1.1 0x006DDDE0 PC1.0 0x006DDE20 XB1.0 ?.
NiD3DShaderInterface::~NiD3DShaderInterface()
{
    SetD3DRenderer(0);
}

// Name & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (pkRenderer -> renderer; m_bInitialized -> m_bIsRenderSet).
// FUNCTION PC1.2.1 0x007791A0 XB1.2.1 ? PC1.2 0x008AD4B0 PC1.1 0x006DDE20 PC1.0 0x006DDE60 XB1.0 ?.
bool NiD3DShaderInterface::Initialize(NiD3DRenderer* renderer)
{
    SetD3DRenderer(renderer);
    m_bIsRenderSet = true;
    return true;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x007790E0 XB1.2.1 ? PC1.2 0x008AD3E0 PC1.1 0x006DDD60 PC1.0 0x006DDDA0 XB1.0 ?.
UInt32 NiD3DShaderInterface::PostRender(NiGeometry* pkGeometry, const NiSkinInstance* pkSkin, const NiSkinPartition::Partition* pkPartition, NiGeometryData::RendererData* pkBuffData, const NiPropertyState* pkState, const NiDynamicEffectState* pkEffects, const NiTransform& kWorld, const NiBound& kWorldBound)
{
    return 0;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x007790D0 XB1.2.1 ? PC1.2 0x008AD3D0 PC1.1 0x006DDD50 PC1.0 0x006DDD90 XB1.0 ?.

// FUNCTION PC1.2.1 0x007791C0 XB1.2.1 0x825D8610 PC1.2 0x008AD4D0 PC1.1 0x006DDE40 PC1.0 0x006DDE80 XB1.0 ?.
