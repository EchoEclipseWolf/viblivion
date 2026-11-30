// File src: FNV PDB (d:/_fallout3/platforms/common/code/bsshader/bsrenderedtexture.cpp).
#include "BSShader/ImageSpaceManager.h"
#include "BSShader/BSRenderedTexture.h"
#include "BSShader/BSShaderAccumulator.h"
#include "BSShader/BSShaderManager.h"
#include "BSShader/BSShaderProperty.h"
#include "BSShader/TallGrassGroup.h"
#include "BSShader/DistantLODGroup.h"
#include "BSShader/BSTextureManager.h"
#include "BSShader/BSBatchRenderer.h"
#include "BSShader/BSShaderManager.h"
#include "BSShader/ShaderBuffer.h"
#include "BSShader/ShadowSceneLight.h"
#include "BSShader/SpeedTreeBranchShader.h"
#include "BSShader/TallGrassTriShape.h"
#include "BSShader/TallGrassTriStrips.h"
#include "BSShared/BSArchive.h"
#include "BSShared/BSCullingProcess.h"
#include "BSShared/BSStream.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DDefines.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DPass.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DTextureStage.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiDX9PixelFormat.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAdditionalGeometryData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAlphaProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAVObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiBillboardNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCamera.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiDepthStencilBuffer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiDynamicEffectState.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiFrustumPlanes.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPixelData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPixelFormat.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPropertyState.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRefObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRenderer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRenderTargetGroup.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSmartPointer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSourceCubeMap.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSourceTexture.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTexture.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTexturingProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTList.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTPointerAllocator.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriShapeData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriShapeDynamicData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriStrips.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriStripsData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriStripsDynamicData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTStringMap.h"
#include "Gamebryo2.0/CORELIBS/NiSystem/NiBinaryStream.h"
#include "Gamebryo2.0/CORELIBS/NiSystem/NiCriticalSection.h"
#include "Gamebryo2.0/CORELIBS/NiSystem/NiFile.h"
#include <math.h>
#include <new>
#include "Oblivion/Magic/MagicShaderHitEffect.h"
#include "SDK/BSMemory/MemoryHeap.h"
#include <stdio.h>
#include <stdlib.h>
#include "TESShared/FileIO/BSFile.h"
#include "TESShared/IOManager.h"
#include "TESShared/TESObjectREFR.h"
#include "TESShared/TESObjectTREE.h"
#include "Types.h"
#include <windows.h>

extern void NiDX9Warning(const char* format, ...);

// GLOBAL PC1.2.1 0x00B45D74 XB1.2.1 ? PC1.2 0x00BA18F4 PC1.1 0x00B6BD80 PC1.0 0x00B52100 XB1.0 ?. Name src: inferred
UInt32 g_uiRenderTargetGroupStackCount;
// INIT PC1.2.1 0x00A11520 XB1.2.1 ? PC1.2 0x00A04AF0 PC1.1 0x009EE430 PC1.0 0x009DCDE0 XB1.0 ?.
// DEST PC1.2.1 0x00A276E0 XB1.2.1 ? PC1.2 0x00A26D80 PC1.1 0x009FB170 PC1.0 0x009E9B00 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B45D78 XB1.2.1 ? PC1.2 0x00BA18F8 PC1.1 0x00B6BD84 PC1.0 0x00B52104 XB1.0 ?. Name src: inferred
NiPointer<NiRenderTargetGroup> g_aspRenderTargetGroupStack[10];

#ifdef XENON
// Name src: Skyrim map.
// FUNCTION PC1.2.1 - XB1.2.1 0x826DCED8 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
bool NiXenonRenderer::BeginUsingRenderTargetGroup(NiRenderTargetGroup* pkTarget, UInt32 uiClearMode)
#else
// Name src: Skyrim map.
// FUNCTION PC1.2.1 0x007D6A80 XB1.2.1 - PC1.2 0x007E5AB0 PC1.1 0x0087AB30 PC1.0 0x0087A960 XB1.0 -.
bool NiDX9Renderer::BeginUsingRenderTargetGroup(NiRenderTargetGroup* pkTarget, UInt32 uiClearMode)
#endif
{
    if (!Check_RenderTargetGroupNotActive())
        return false;
    if (!pkTarget)
    {
        NiDX9Warning("NiRenderer::BeginUsingRenderTargetGroup> Failed - NULL pointer for render target. Call BeginUsingDefaultRenderTargetGroup if you intended to use the backbuffer instead.");
        return false;
    }
    LockCriticalSection();
    bool bSuccess = Do_BeginUsingRenderTargetGroup(pkTarget, uiClearMode);
    if (bSuccess)
        m_bRenderTargetGroupActive = true;
    else
        UnlockCriticalSection();
    return bSuccess;
}

#ifdef XENON
// Name src: Skyrim map.
// FUNCTION PC1.2.1 - XB1.2.1 0x826DCFA0 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
bool NiXenonRenderer::EndUsingRenderTargetGroup()
#else
// Name src: Skyrim map.
// FUNCTION PC1.2.1 0x007D6B00 XB1.2.1 - PC1.2 0x007E5B30 PC1.1 0x0087ABC0 PC1.0 0x0087A9F0 XB1.0 -.
bool NiDX9Renderer::EndUsingRenderTargetGroup()
#endif
{
    if (!Check_RenderTargetGroupActive())
        return false;
    if (!Do_EndUsingRenderTargetGroup())
        return false;
    if (m_kRendererLock.GetCurrentLockCount() == 1)
        Do_UnlockRenderer();
    m_kRendererLock.Unlock();
    m_bRenderTargetGroupActive = false;
    return true;
}

// Pops every stacked render target group and ends the active one.
// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x007D7150 XB1.2.1 0x826DD848 PC1.2 0x007E6180 PC1.1 0x0087B290 PC1.0 0x0087B0C0 XB1.0 ?.
void BSRenderedTexture::EndAll()
{
    while (g_uiRenderTargetGroupStackCount)
    {
        --g_uiRenderTargetGroupStackCount;
        g_aspRenderTargetGroupStack[g_uiRenderTargetGroupStackCount] = 0;
    }
    if (((NiD3DRenderer*)NiRenderer::GetRenderer())->IsRenderTargetGroupActive())
        ((NiD3DRenderer*)NiRenderer::GetRenderer())->EndUsingRenderTargetGroup();
}

#if OBLIVION_VERSION < OBLIVION_1_2_0214
// Adds the group to the render-target stack.
// Name src: inferred.
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x0087B120 PC1.0 0x0087AF50 XB1.0 ?.
void AddRenderTargetGroupToStack(NiRenderTargetGroup* apGroup)
{
    if (g_uiRenderTargetGroupStackCount < 10)
    {
        g_aspRenderTargetGroupStack[g_uiRenderTargetGroupStackCount] = apGroup;
        g_uiRenderTargetGroupStackCount++;
    }
}
#endif

// Name src: inferred.
// FUNCTION PC1.2.1 0x007D70A0 XB1.2.1 0x826DD6E0 PC1.2 0x007E60D0 PC1.1 0x0087B1F0 PC1.0 0x0087B020 XB1.0 ?.
void PushRenderTargetGroup(NiRenderTargetGroup* apGroup, UInt32 auiClearMode)
{
    NiRenderTargetGroup* pGroup = apGroup;
    NiD3DRenderer* pRenderer = (NiD3DRenderer*)NiRenderer::GetRenderer();
    if (!pGroup)
        pGroup = pRenderer->GetDefaultRenderTargetGroup();
    if (pRenderer->IsRenderTargetGroupActive())
        ((NiD3DRenderer*)pRenderer)->EndUsingRenderTargetGroup();
    NiRenderTargetGroup* pBegin = pGroup;
    if (!pBegin)
        pBegin = ((NiD3DRenderer*)NiRenderer::GetRenderer())->GetDefaultRenderTargetGroup();
    ((NiD3DRenderer*)NiRenderer::GetRenderer())->BeginUsingRenderTargetGroup(pBegin, auiClearMode);
#if OBLIVION_VERSION < OBLIVION_1_2_0214
    AddRenderTargetGroupToStack(pGroup);
#else
    if (g_uiRenderTargetGroupStackCount < 10)
    {
        g_aspRenderTargetGroupStack[g_uiRenderTargetGroupStackCount] = pGroup;
        g_uiRenderTargetGroupStackCount++;
    }
#endif
}

// Name src: inferred.
// FUNCTION PC1.2.1 0x007D7030 XB1.2.1 ? PC1.2 0x007E6060 PC1.1 0x0087B180 PC1.0 0x0087AFB0 XB1.0 ?.
void PopRenderTargetGroup()
{
    if (g_uiRenderTargetGroupStackCount)
    {
        g_uiRenderTargetGroupStackCount--;
        g_aspRenderTargetGroupStack[g_uiRenderTargetGroupStackCount] = 0;
    }
}

// Name src: inferred.
// FUNCTION PC1.2.1 0x007D6B70 XB1.2.1 0x826DD050 PC1.2 0x007E5BA0 PC1.1 0x0087AC30 PC1.0 0x0087AA60 XB1.0 ?.
NiRenderTargetGroup* GetTopRenderTargetGroup()
{
    return g_uiRenderTargetGroupStackCount ?
        g_aspRenderTargetGroupStack[g_uiRenderTargetGroupStackCount - 1] : NiPointer<NiRenderTargetGroup>((NiRenderTargetGroup*)0);
}

// Name src: inferred.
// FUNCTION PC1.2.1 0x007D7110 XB1.2.1 0x826DD7A0 PC1.2 0x007E6140 PC1.1 0x0087B250 PC1.0 0x0087B080 XB1.0 ?.
void PopRenderTargetGroups()
{
    if (g_uiRenderTargetGroupStackCount)
    {
        ((NiD3DRenderer*)NiRenderer::GetRenderer())->EndUsingRenderTargetGroup();
        PopRenderTargetGroup();
        NiRenderTargetGroup* pGroup = GetTopRenderTargetGroup();
        if (!pGroup)
            pGroup = ((NiD3DRenderer*)NiRenderer::GetRenderer())->GetDefaultRenderTargetGroup();
        ((NiD3DRenderer*)NiRenderer::GetRenderer())->BeginUsingRenderTargetGroup(pGroup, 0);
    }
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x007D71C0 XB1.2.1 0x826DD900 PC1.2 0x007E61F0 PC1.1 0x0087B300 PC1.0 0x0087B130 XB1.0 ?.
void BSRenderedTexture::Start(UInt32 aiClearMode,
    NiRenderTargetGroup* apTarget)
{
    NiRenderer::GetRenderer()->BeginFrame();
    PushRenderTargetGroup(apTarget, aiClearMode);
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x007D7280 XB1.2.1 0x826DD990 PC1.2 0x007E62B0 PC1.1 0x0087B3D0 PC1.0 0x0087B200 XB1.0 ?.
void BSRenderedTexture::StartOffscreen(UInt32 aiClearMode,
    NiRenderTargetGroup* apTarget)
{
    NiRenderer::GetRenderer()->BeginOffScreenFrame();
    PushRenderTargetGroup(apTarget, aiClearMode);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x007D72D0 XB1.2.1 0x826DD9E0 PC1.2 0x007E6300 PC1.1 0x0087B420 PC1.0 0x0087B250 XB1.0 ?.
void BSRenderedTexture::StopOffscreen()
{
    NiD3DRenderer* renderer =
        static_cast<NiD3DRenderer*>(NiRenderer::GetRenderer());
    BSRenderedTexture::EndAll();
    if (renderer->GetOffScreenFrameState() == NiRenderer::FRAMESTATE_INSIDE_FRAME && renderer->GetFrameState() == NiRenderer::FRAMESTATE_OUTSIDE_FRAME
        && renderer->Do_EndFrame())
        renderer->m_eOffScreenFrameState = NiRenderer::FRAMESTATE_OUTSIDE_FRAME;
}

// Args src: FNV PDB.
// FUNCTION PC1.2.1 0x007D6BD0 XB1.2.1 0x826DD118 PC1.2 0x007E5C00 PC1.1 0x0087AC90 PC1.0 0x0087AAC0 XB1.0 ?.
BSRenderedTexture::BSRenderedTexture(NiRenderedTexture* apTexture, bool abDepthBuffer, NiDepthStencilBuffer* apSharedDepthBuffer)
{
    m_spRenderedTexture = apTexture;
    NiDepthStencilBuffer* depth;
    if (abDepthBuffer)
    {
        if (NiIsKindOf(NiRenderedCubeMap, apTexture))
        {
            Ni2DBuffer* pFace = ((NiRenderedCubeMap*)apTexture)->m_aspFaceBuffers[0];
            if (apSharedDepthBuffer && apSharedDepthBuffer->GetWidth() >= pFace->GetWidth() && apSharedDepthBuffer->GetHeight() >= pFace->GetHeight())
                depth = apSharedDepthBuffer;
            else
                depth = NiDepthStencilBuffer::CreateCompatible(pFace, BSShaderManager::pRenderer);
        }
        else
        {
            if (apSharedDepthBuffer && apSharedDepthBuffer->GetWidth() >= apTexture->GetWidth()
                && apSharedDepthBuffer->GetHeight() >= apTexture->GetHeight())
                depth = apSharedDepthBuffer;
            else
                depth = NiDepthStencilBuffer::CreateCompatible(apTexture->GetBuffer(), BSShaderManager::pRenderer);
        }
    }
    else
        depth = 0;
    bool bCube = NiIsKindOf(NiRenderedCubeMap, apTexture);
    if (!bCube)
    {
        aspRenderTargetGroups[0] = NiRenderTargetGroup::Create(apTexture->GetBuffer(), NiRenderer::GetRenderer(), depth);
        for (UInt32 i = 1; i < 6; ++i)
            aspRenderTargetGroups[i] = 0;
    }
    else
    {
        NiRenderedCubeMap* pCube = (NiRenderedCubeMap*)apTexture;
        for (UInt32 i = 0; i < 6; ++i)
            aspRenderTargetGroups[i] = NiRenderTargetGroup::Create(pCube->m_aspFaceBuffers[i], NiRenderer::GetRenderer(), depth);
    }
}

// FUNCTION PC1.2.1 0x007D6E40 XB1.2.1 0x826DD3B8 PC1.2 0x007E5E70 PC1.1 0x0087AF50 PC1.0 0x0087AD80 XB1.0 ?.
BSRenderedTexture::~BSRenderedTexture()
{
    for (UInt32 i = 0; i < 6; ++i)
        aspRenderTargetGroups[i] = 0;
    m_spRenderedTexture = 0;
}

// FUNCTION PC1.2.1 0x007D7080 XB1.2.1 0x826DD690 PC1.2 0x007E60B0 PC1.1 0x0087B1D0 PC1.0 0x0087B000 XB1.0 ?.

// Name src: inferred.
// FUNCTION PC1.2.1 0x007D6FE0 XB1.2.1 0x826DD5F0 PC1.2 0x007E6010 PC1.1 0x0087B0D0 PC1.0 0x0087AF00 XB1.0 ?.
NiRenderTargetGroup* BSRenderedTexture::GetRenderTargetGroup()
{
    if (!this)
        return 0;
    if (NiIsKindOf(NiRenderedCubeMap, m_spRenderedTexture))
    {
        NiRenderedCubeMap* pCubeMap = static_cast<NiRenderedCubeMap*>(
            NiObject::DynamicCast(&NiRenderedCubeMap::ms_RTTI, m_spRenderedTexture));
        return aspRenderTargetGroups[pCubeMap->GetCurrentCubeFace()];
    }
    return aspRenderTargetGroups[0];
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00405A30 XB1.2.1 0x8211B598 PC1.2 0x004059E0 PC1.1 0x00405390 PC1.0 0x004053A0 XB1.0 ?.
NiRenderedTexture* BSRenderedTexture::GetTexture()
{
    return this ? m_spRenderedTexture : NiPointer<NiRenderedTexture>(0);
}


// Name & args src: FNV PDB.
// FUNCTION PC1.2.1 0x007D6F40 XB1.2.1 0x826DD588 PC1.2 0x007E5F70 PC1.1 0x0087B040 PC1.0 0x0087AE70 XB1.0 ?.
BSRenderedTexture* BSRenderedTexture::Create(UInt32 aiWidth, UInt32 aiHeight, NiTexture::FormatPrefs& arPrefs, bool abDepthBuffer, NiDepthStencilBuffer* apSharedDepthBuffer)
{
    NiRenderedTexture* pSource = NiRenderedTexture::Create(aiWidth, aiHeight, ((NiD3DRenderer*)BSShaderManager::pRenderer), arPrefs);
    if (!pSource)
        return 0;
    // The record is the BSRenderedTexture wrapper.
    return new BSRenderedTexture(pSource, abDepthBuffer, apSharedDepthBuffer);
}

// Ends and displays the frame of the render target renderer.
// Name src: inferred.
// FUNCTION PC1.2.1 0x007D7210 XB1.2.1 0x826DD950 PC1.2 0x007E6240 PC1.1 0x0087B350 PC1.0 0x0087B180 XB1.0 ?.
void EndAndDisplayFrame()
{
    NiRenderer* pRenderer = NiRenderer::GetRenderer();
    BSRenderedTexture::EndAll();
    if (pRenderer->GetFrameState() == NiRenderer::FRAMESTATE_INSIDE_FRAME && pRenderer->GetOffScreenFrameState() == NiRenderer::FRAMESTATE_OUTSIDE_FRAME && pRenderer->Do_EndFrame())
        pRenderer->m_eFrameState = NiRenderer::FRAMESTATE_WAITING_FOR_DISPLAY;
    if (pRenderer->GetFrameState() == NiRenderer::FRAMESTATE_WAITING_FOR_DISPLAY && pRenderer->GetOffScreenFrameState() == NiRenderer::FRAMESTATE_OUTSIDE_FRAME && pRenderer->Do_DisplayFrame())
    {
        pRenderer->m_eFrameState = NiRenderer::FRAMESTATE_OUTSIDE_FRAME;
        pRenderer->m_uiFrameID++;
    }
}



template <>
NiPointer<NiRefObject>& NiPointer<NiRefObject>::operator=(const NiPointer<NiRefObject>& other);
// Instantiated in NiAVObject.cpp.
extern template NiPointer<NiRefObject> NiTPointerListBase<NiTPointerAllocator<UInt32>, NiPointer<NiRefObject> >::RemoveHead();

