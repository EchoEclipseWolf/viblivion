// File src: FNV PDB (d:/_fallout3/platforms/common/code/bsshader/bscubemapcamera.cpp).
#include "BSShader/ImageSpaceManager.h"
#include "BSShader/BSRenderedTexture.h"
#include "BSShader/BSShaderAccumulator.h"
#include "BSShader/BSShaderManager.h"
#include "BSShader/TallGrassGroup.h"
#include "BSShader/DistantLODGroup.h"
#include "BSShader/BSTextureManager.h"
#include "BSShader/BSBatchRenderer.h"
#include "BSShader/BSShaderManager.h"
#include "BSShader/ShaderBuffer.h"
#include "BSShader/ShadowSceneLight.h"
#include "BSShared/BSCullingProcess.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCamera.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCullingProcess.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiGeometry.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiScreenElements.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiScreenElementsData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTexture.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTList.h"
#include "Gamebryo2.0/CORELIBS/NiSystem/NiSystem.h"
#include <math.h>
#include "BSShader/BSShaderProperty.h"

// INIT PC1.2.1 0x00A11F40 XB1.2.1 ? PC1.2 0x00A05510 PC1.1 0x009EEB80 PC1.0 0x009DD530 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B47820 XB1.2.1 ? PC1.2 0x00BA33A0 PC1.1 0x00B6D808 PC1.0 0x00B53B80 XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(BSCubeMapCamera, NiNode);


// Args src: FNV PDB.
// FUNCTION PC1.2.1 0x00814160 XB1.2.1 0x8272FF68 PC1.2 0x00823590 PC1.1 0x008BE570 PC1.0 0x008BE350 XB1.0 ?.
BSCubeMapCamera::BSCubeMapCamera(UInt32 aecubemaptype) : spRenderedCubeMap(0), spCubeMapScene(0)
{
    eCubeMapType = aecubemaptype;
    for (UInt32 i = 0; i < 6; ++i)
        spRenderedTexture[i] = 0;
    spRenderedCubeMap = 0;
    spCubeMapScene = 0;
    NiFrustum kfrustum(false);
    kfrustum.m_bOrtho = false;
    float fTan = (float)tan(0.7853975);
    float fNeg = -fTan;
    kfrustum.m_fLeft = fNeg;
    kfrustum.m_fRight = fTan;
    kfrustum.m_fBottom = fNeg;
    kfrustum.m_fTop = fTan;
    kfrustum.m_fNear = 1.0f;
    kfrustum.m_fFar = 2048.0f;
    m_kViewFrustum = kfrustum;
    BSImageSpaceRenderer* pData = new BSImageSpaceRenderer();
    m_pData = pData;
    pData->Clear();
}

// FUNCTION PC1.2.1 0x00813190 XB1.2.1 0x8272EB60 PC1.2 0x008225C0 PC1.1 0x008BD5A0 PC1.0 0x008BD390 XB1.0 ?.
BSCubeMapCamera::~BSCubeMapCamera()
{
    for (UInt32 i = 0; i < 6; ++i)
        spRenderedTexture[i] = 0;
    spRenderedCubeMap = 0;
    if (m_pData)
    {
        BSImageSpaceRenderer::Delete(m_pData);
        m_pData = 0;
    }
}

// Name & args src: FNV PDB.
// FUNCTION PC1.2.1 0x00812EF0 XB1.2.1 0x8272ED90 PC1.2 0x00822320 PC1.1 0x008BD300 PC1.0 0x008BD0F0 XB1.0 ?.
void BSCubeMapCamera::SetupTransformation(NiRenderedCubeMap::FaceID aeFace)
{
    switch (aeFace)
    {
    case 0:
        LookAtWorldPoint(GetWorldLocation() - NiPoint3::UNIT_X, -NiPoint3::UNIT_Y);
        break;
    case 1:
        LookAtWorldPoint(GetWorldLocation() + NiPoint3::UNIT_X, -NiPoint3::UNIT_Y);
        break;
    case 2:
        LookAtWorldPoint(GetWorldLocation() - NiPoint3::UNIT_Y, NiPoint3::UNIT_Z);
        break;
    case 3:
        LookAtWorldPoint(NiPoint3::UNIT_Y + GetWorldLocation(), -NiPoint3::UNIT_Z);
        break;
    case 4:
        LookAtWorldPoint(GetWorldLocation() - NiPoint3::UNIT_Z, -NiPoint3::UNIT_Y);
        break;
    case 5:
        LookAtWorldPoint(GetWorldLocation() + NiPoint3::UNIT_Z, -NiPoint3::UNIT_Y);
        break;
    }
}

void NiDrawScene(NiCamera* pkCamera, NiAVObject* pkScene, NiCullingProcess& kCuller, NiVisibleArray* pkVisibleSet);
class ShadowSceneLight;

// Culls a scene into a fresh accumulator and hands it to the renderer for this camera.
// Name & args src: FNV PDB.
// FUNCTION PC1.2.1 0x00813300 XB1.2.1 0x8272F100 PC1.2 0x00822730 PC1.1 0x008BD700 PC1.0 0x008BD4F0 XB1.0 ?.
void BSCubeMapCamera::RenderGeomForLight(NiAVObject* apLight)
{
    if (!apLight)
        return;
    NiRenderer* pRenderer = BSShaderManager::pRenderer;
    pRenderer->SetCameraData(GetWorldLocation(), GetWorldDirection(), GetWorldUpVector(), GetWorldRightVector(), GetViewFrustum(),
        *reinterpret_cast<const NiRect<float>*>(&GetViewPort()));
    BSShaderAccumulator* pAccum = BSShaderManager::GetAccumulator();
    NiPointer<NiAccumulator> spAccum = pAccum;
    NiPointer<NiAccumulator> spOld = pRenderer->GetSorter();
    pRenderer->SetSorter(spAccum);
    pAccum->StartAccumulating(this);
    pAccum->m_bClearZEnabled = true;
    NiCullingProcess kcullingProc;
    Update(0.0f, true);
    kcullingProc.SetCamera(this);
    kcullingProc.SetFrustum(m_kViewFrustum);
    ((ShadowSceneLight*)apLight)->Display(&kcullingProc);
    pAccum->bDrawOnFinish = true;
    spAccum->FinishAccumulating();
    pRenderer->SetSorter(spOld);
    if (pAccum->GetRefCount() < 2)
        pAccum->IncRefCount();
}

// Renders the six faces of the cube map.
// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x00813510 XB1.2.1 0x8272F388 PC1.2 0x00822940 PC1.1 0x008BD990 PC1.0 0x008BD780 XB1.0 ?.
void BSCubeMapCamera::ClickCubeMap()
{
    UInt16 uiMask = 0;
    NiColorA kSaved = NiColorA::BLACK;
    BSShaderManager::pRenderer->GetBackgroundColor(kSaved);
    if ((UInt16)BSShaderManager::usRenderMode == 5)
    {
        uiMask = pShadowLight->usFrustumCull;
        NiColorA kColor(4096.0f, 4096.0f, 4096.0f, 1.0f);
        BSShaderManager::pRenderer->SetBackgroundColor(kColor);
    }
    for (SInt32 i = 0; i < 6; i++)
    {
        SetupTransformation((NiRenderedCubeMap::FaceID)i);
        BSRenderedTexture* pTexture = spRenderedCubeMap;
        NiRenderedCubeMap* pCube = (NiRenderedCubeMap*)(NiRenderedTexture*)(pTexture ? pTexture->m_spRenderedTexture : NiPointer<NiRenderedTexture>(0));
        pCube->m_eFace = (NiRenderedCubeMap::FaceID)i;
        pCube->m_spBuffer = pCube->m_aspFaceBuffers[i];
        BSRenderedTexture::StartOffscreen(7, spRenderedCubeMap->GetRenderTargetGroup());
        UInt16 uiFaceMask = 0;
        switch (i)
        {
        case 1:
            uiFaceMask = 2;
            break;
        case 0:
            uiFaceMask = 1;
            break;
        case 3:
            uiFaceMask = 8;
            break;
        case 2:
            uiFaceMask = 4;
            break;
        case 5:
            uiFaceMask = 0x20;
            break;
        case 4:
            uiFaceMask = 0x10;
            break;
        }
        if (!(uiFaceMask & uiMask))
        {
            Update(0.0f, true);
            if ((UInt16)BSShaderManager::usRenderMode != 5)
            {
                if (spCubeMapScene)
                {
                    BSShaderAccumulator* pAccum = BSShaderManager::GetAccumulator();
                    NiPointer<NiAccumulator> spAccum = pAccum;
                    if (pAccum->GetRefCount() == 1)
                        pAccum->IncRefCount();
                    NiPointer<NiAccumulator> spOld = NiRenderer::GetRenderer()->GetSorter();
                    NiRenderer::GetRenderer()->SetSorter(spAccum);
                    pAccum->StartAccumulating(this);
                    pAccum->m_bClearZEnabled = true;
                    NiCullingProcess kCulling;
                    kCulling.SetCamera(this);
                    kCulling.SetFrustum(m_kViewFrustum);
                    NiDrawScene(this, spCubeMapScene, kCulling, 0);
                    pAccum->bDrawOnFinish = true;
                    spAccum->FinishAccumulating();
                    NiRenderer::GetRenderer()->SetSorter(spOld);
                }
            }
            else
            {
                if (pShadowLight)
                {
                    SetSceneLight(0, pShadowLight, 1.0f);
                    spRenderedCubeMap = pShadowLight->GetDynamicShadowMap();
                    RenderGeomForLight((NiAVObject*)pShadowLight);
                }
            }
        }
        BSRenderedTexture::StopOffscreen();
    }
    BSShaderManager::pRenderer->SetBackgroundColor(kSaved);
}

// GLOBAL PC1.2.1 0x00B474CC XB1.2.1 ? PC1.2 0x00BA304C PC1.1 0x00B6D458 PC1.0 0x00B537D0 XB1.0 ?. Name src: inferred
float g_afCopyRowOne[4];
// GLOBAL PC1.2.1 0x00B474DC XB1.2.1 ? PC1.2 0x00BA305C PC1.1 0x00B6D45C PC1.0 0x00B537D4 XB1.0 ?. Name src: inferred
extern float g_afCopyRowTwo[4];

// Renders one cube face (or all of them for -1), then applies the image space shaders to it.
// Name & args src: FNV PDB.
// FUNCTION PC1.2.1 0x00813960 XB1.2.1 0x8272F750 PC1.2 0x00822D90 PC1.1 0x008BDDD0 PC1.0 0x008BDBC0 XB1.0 ?.
void BSCubeMapCamera::ClickCubeMapWithMask(SInt32 aiFace)
{
    NiColorA kSaved = NiColorA::BLACK;
    BSShaderManager::pRenderer->GetBackgroundColor(kSaved);
    UInt32 uiMask = 0;
    if ((UInt16)BSShaderManager::usRenderMode == 5)
    {
        uiMask = pShadowLight->usFrustumCull;
        NiColorA kColor(4096.0f, 4096.0f, 4096.0f, 1.0f);
        BSShaderManager::pRenderer->SetBackgroundColor(kColor);
    }
    for (SInt32 i = 0; i < 6; i++)
    {
        if (aiFace != -1 && aiFace != i)
            continue;
        SetupTransformation((NiRenderedCubeMap::FaceID)i);
        NiRenderedCubeMap* pCube = (NiRenderedCubeMap*)(NiRenderedTexture*)(spRenderedCubeMap ? spRenderedCubeMap->m_spRenderedTexture : NiPointer<NiRenderedTexture>(0));
        pCube->m_eFace = (NiRenderedCubeMap::FaceID)i;
        pCube->m_spBuffer = pCube->m_aspFaceBuffers[i];
        BSRenderedTexture::StartOffscreen(7, spRenderedCubeMap->GetRenderTargetGroup());
        UInt32 uiFaceMask = 0;
        switch (i)
        {
        case 0:
            g_spCopyOverlayTexture = (NiTexture*)g_spCubeTargetA;
            uiFaceMask = 2;
            break;
        case 1:
            g_spCopyOverlayTexture = (NiTexture*)g_spCubeTargetA;
            uiFaceMask = 1;
            break;
        case 2:
            g_spCopyOverlayTexture = (NiTexture*)g_spCubeTargetA;
            uiFaceMask = 8;
            break;
        case 3:
            g_spCopyOverlayTexture = (NiTexture*)g_spCubeTargetA;
            uiFaceMask = 4;
            break;
        case 4:
            uiFaceMask = 0x20;
            break;
        case 5:
            g_spCopyOverlayTexture = (NiTexture*)g_spCubeTargetB;
            uiFaceMask = 0x10;
            break;
        }
        if (!(UInt16)(uiMask & uiFaceMask))
        {
            Update(0.0f, true);
            if ((UInt16)BSShaderManager::usRenderMode != 5)
            {
                if (spCubeMapScene)
                {
                    BSShaderAccumulator* pAccum = BSShaderManager::GetAccumulator();
                    NiPointer<NiAccumulator> spAccum = pAccum;
                    if (pAccum->GetRefCount() == 1)
                        pAccum->IncRefCount();
                    NiPointer<NiAccumulator> spOld = NiRenderer::GetRenderer()->GetSorter();
                    NiRenderer::GetRenderer()->SetSorter(spAccum);
                    pAccum->StartAccumulating(this);
                    pAccum->m_bClearZEnabled = true;
                    NiCullingProcess kCulling;
                    kCulling.SetCamera(this);
                    kCulling.SetFrustum(m_kViewFrustum);
                    NiDrawScene(this, spCubeMapScene, kCulling, 0);
                    pAccum->bDrawOnFinish = true;
                    spAccum->FinishAccumulating();
                    NiRenderer::GetRenderer()->SetSorter(spOld);
                }
            }
            else if (pShadowLight)
            {
                SetSceneLight(0, pShadowLight, 1.0f);
                spRenderedCubeMap = pShadowLight->GetDynamicShadowMap();
                RenderGeomForLight((NiAVObject*)pShadowLight);
            }
        }
        {
            m_pData->Clear();
            BSShaderManager::SDInfo* pEntry = BSShaderManager::GetSDInfo(0xC);
            if (pEntry && pEntry->spShader)
                m_pData->AddShader((BSImageSpaceShader*)(NiD3DShader*)pEntry->spShader);
            switch (i)
            {
            case 0:
                {
                    float fAngle = (float)((double)NI_PI * 90.0 / 180.0);
                    float fCos = (float)cos(fAngle);
                    fAngle = (float)sin(fAngle);
                    *(NiColorA*)g_afCopyRowOne = NiColorA(fCos, fAngle, 0.0f, 0.0f);
                    *(NiColorA*)g_afCopyRowTwo = NiColorA(-fAngle, fCos, 0.0f, 0.0f);
                }
                m_pData->RenderEffects(BSShaderManager::pRenderer, spRenderedCubeMap, spRenderedCubeMap);
                break;
            case 1:
                {
                    float fAngle = (float)((double)NI_PI * 270.0 / 180.0);
                    float fCos = (float)cos(fAngle);
                    fAngle = (float)sin(fAngle);
                    *(NiColorA*)g_afCopyRowOne = NiColorA(fCos, fAngle, 0.0f, 0.0f);
                    *(NiColorA*)g_afCopyRowTwo = NiColorA(-fAngle, fCos, 0.0f, 0.0f);
                }
                m_pData->RenderEffects(BSShaderManager::pRenderer, spRenderedCubeMap, spRenderedCubeMap);
                break;
            case 2:
                {
                    float fAngle = (float)((double)NI_PI * 180.0 / 180.0);
                    float fCos = (float)cos(fAngle);
                    fAngle = (float)sin(fAngle);
                    *(NiColorA*)g_afCopyRowOne = NiColorA(fCos, fAngle, 0.0f, 0.0f);
                    *(NiColorA*)g_afCopyRowTwo = NiColorA(-fAngle, fCos, 0.0f, 0.0f);
                }
                m_pData->RenderEffects(BSShaderManager::pRenderer, spRenderedCubeMap, spRenderedCubeMap);
                break;
            case 3:
                {
                    float fAngle = 0.0f;
                    float fCos = (float)cos(fAngle);
                    fAngle = (float)sin(fAngle);
                    *(NiColorA*)g_afCopyRowOne = NiColorA(fCos, fAngle, 0.0f, 0.0f);
                    *(NiColorA*)g_afCopyRowTwo = NiColorA(-fAngle, fCos, 0.0f, 0.0f);
                }
                m_pData->RenderEffects(BSShaderManager::pRenderer, spRenderedCubeMap, spRenderedCubeMap);
                break;
            case 5:
                m_pData->RenderEffects(BSShaderManager::pRenderer, spRenderedCubeMap, spRenderedCubeMap);
                break;
            }
        }
        BSRenderedTexture::StopOffscreen();
    }
    BSShaderManager::pRenderer->SetBackgroundColor(kSaved);
    g_spCopyOverlayTexture = 0;
}

// Face update modes without work in this build.
// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
static inline void CubeMapNoOp() {}

// Name src: Gamebryo 1.2.2.6. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x00814340 XB1.2.1 0x82730188 PC1.2 0x00823770 PC1.1 0x008BE730 PC1.0 0x008BE510 XB1.0 ?.
void BSCubeMapCamera::Click(UInt32 aiFace)
{
    g_spShadowSceneCamera = this;
    switch (eCubeMapType)
    {
    case 0:
        ClickCubeMap();
        break;
    case 1:
        CubeMapNoOp();
        break;
    case 2:
        CubeMapNoOp();
        break;
    case 3:
        ClickCubeMapWithMask(aiFace);
        break;
    }
    spRenderedCubeMap = 0;
    for (UInt32 i = 0; i < 6; i++)
        spRenderedTexture[i] = 0;
}
