// File src: FNV PDB (d:/_fallout3/platforms/common/code/bsshader/hairshaderproperty.cpp).
#include "BSShader/BSShaderManager.h"
#include "BSShader/BSShaderProperty.h"
#include "BSShader/HairShaderProperty.h"
#include "BSShader/TallGrassGroup.h"
#include "BSShader/DistantLODGroup.h"
#include "BSShader/BSTextureManager.h"
#include "BSShader/BSBatchRenderer.h"
#include "BSShader/BSShaderManager.h"
#include "BSShader/ShaderBuffer.h"
#include "BSShader/ShadowSceneLight.h"
#include "BSShader/ShadowSceneNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAlphaProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiGeometry.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiLight.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMaterialProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPropertyState.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTList.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTPointerAllocator.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiViewerStrings.h"

// FUNCTION PC1.2.1 0x00882A40 XB1.2.1 0x8278A950 PC1.2 0x00891EA0 PC1.1 0x0092A210 PC1.0 0x00929D40 XB1.0 ?.

// FUNCTION PC1.2.1 0x008823F0 XB1.2.1 0x82789EB8 PC1.2 0x00891850 PC1.1 0x00929C50 PC1.0 0x00929780 XB1.0 ?.
HairShaderProperty::HairShaderProperty()
{
    spHeightMap = 0;
    spPrimaryLight = 0;
    spPreviousPrimaryLight = 0;
    for (int i = 0; i < 3; i++)
    {
        pHairLightPos[i] = NiPoint3::ZERO;
        fHairLightRadius[i] = 0.0f;
    }
}

// FUNCTION PC1.2.1 0x008825E0 XB1.2.1 0x82789FD0 PC1.2 0x00891A40 PC1.1 0x00929E00 PC1.0 0x00929930 XB1.0 ?.
HairShaderProperty::~HairShaderProperty()
{
    spHeightMap = 0;
    spPrimaryLight = 0;
    spPreviousPrimaryLight = 0;
    for (int i = 0; i < 3; i++)
    {
        pHairLightPos[i] = NiPoint3::ZERO;
        fHairLightRadius[i] = 0.0f;
    }
}

// INIT PC1.2.1 0x00A12000 XB1.2.1 ? PC1.2 0x00A055D0 PC1.1 0x009EEC40 PC1.0 0x009DD5B0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B478A0 XB1.2.1 0x82A8BD8C PC1.2 0x00BA3420 PC1.1 0x00B6D83C PC1.0 0x00B53BA4 XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(HairShaderProperty, BSShaderPPLightingProperty);

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008827E0 XB1.2.1 0x8278A1C0 PC1.2 0x00891C40 PC1.1 0x00929FD0 PC1.0 0x00929B00 XB1.0 ?.
void HairShaderProperty::CopyMembers(HairShaderProperty* pDest, NiCloningProcess& arCloneData)
{
    BSShaderPPLightingProperty::CopyMembers(pDest, arCloneData);
    pDest->spHeightMap = spHeightMap;
    pDest->pHairTintColor = pHairTintColor;
    pDest->spHairLayerMap = spHairLayerMap;
}

// Builds "<path><suffix><ext>" from a texture path.
// Loads a texture by path into the smart pointer and returns it.

// Name src: inferred.
// FUNCTION PC1.2.1 0x008828C0 XB1.2.1 0x8278A828 PC1.2 0x00891D20 PC1.1 0x0092A0A0 PC1.0 0x00929BD0 XB1.0 ?.
void HairShaderProperty::LoadTextures(const char* apDiffuse, bool abLoad, const char* apGlow)
{
    BSShaderPPLightingProperty::LoadTextures(apDiffuse, abLoad, apGlow);
    char szPath[0x104];
    BSShaderManager::GetModifiedTextureFilename(szPath, apDiffuse, "_hh");
    if (szPath[0])
    {
        spHeightMap = BSShaderManager::GetTexture(szPath, abLoad, 1);
    }
    if (BSShaderManager::eShaderLevel >= 2)
    {
        BSShaderManager::GetModifiedTextureFilename(szPath, apDiffuse, "_hl");
        if (szPath[0])
        {
            spHairLayerMap = BSShaderManager::GetTexture(szPath, abLoad, 1);
        }
    }
}

// Name src: Gamebryo 1.2.2.6. Args src: FNV PDB.
// FUNCTION PC1.2.1 F0x00864400 XB1.2.1 ? PC1.2 F0x00873840 PC1.1 F0x0092A980 PC1.0 F0x0090B780 XB1.0 ?.
bool HairShaderProperty::SetupGeometry(NiGeometry* apGeometry)
{
    bool bResult = BSShaderPPLightingProperty::SetupGeometry(apGeometry);
    NiProperty* pvcprop = apGeometry->GetProperty(NiProperty::VERTEX_COLOR);
    if (pvcprop)
        apGeometry->DetachProperty(pvcprop);
    return bResult;
}

// Name & args src: FNV PDB.
// FUNCTION PC1.2.1 F0x00863400 XB1.2.1 ? PC1.2 F0x00872830 PC1.1 F0x00929C20 PC1.0 F0x00929750 XB1.0 ?.
UInt16 HairShaderProperty::GetNumberofPasses(NiGeometry* apGeometry)
{
    UInt32 uiPassCount = 0;
    GetRenderPasses(apGeometry, 0x2F, &uiPassCount, 0);
    return (UInt16)uiPassCount;
}

// Name src: Gamebryo 1.2.2.6. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x00882A60 XB1.2.1 0x8278AB40 PC1.2 0x00891EC0 PC1.1 0x0092A230 PC1.0 0x00929D60 XB1.0 ?.
NiObject* HairShaderProperty::CreateClone(NiCloningProcess& arCloneData)
{
    HairShaderProperty* pClone = new HairShaderProperty;
    CopyMembers(pClone, arCloneData);
    return pClone;
}

// Name src: EXE. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x00882FC0 XB1.2.1 0x8278A9A0 PC1.2 0x00892420 PC1.1 0x0092A820 PC1.0 0x0092A350 XB1.0 ?.
void HairShaderProperty::GetViewerStrings(NiViewerStringsArray* apStrings)
{
    BSShaderPPLightingProperty::GetViewerStrings(apStrings);
    apStrings->Add(NiGetViewerString(ms_RTTI.GetName()));
    apStrings->Add(NiGetViewerString("height map", (const void*)spHeightMap));
    bool bPrimaryIsPoint = (ulFlags & 0x400) > 0;
    apStrings->Add(NiGetViewerString("primary light is point", bPrimaryIsPoint));
    bool bSecondLight = (ulFlags & 0x800) > 0;
    apStrings->Add(NiGetViewerString("second light", bSecondLight));
    bool bThirdLight = (ulFlags & 0x1000) > 0;
    apStrings->Add(NiGetViewerString("third light", bThirdLight));
}

// Name & args src: FNV PDB.
// FUNCTION PC1.2.1 0x00882AE0 XB1.2.1 0x8278A238 PC1.2 0x00891F40 PC1.1 0x0092A2A0 PC1.0 0x00929DD0 XB1.0 ?.
BSShaderProperty::RenderPassList* HairShaderProperty::GetRenderPasses(NiGeometry* apGeom, SInt32 aiEnabledPasses, UInt32* asCount, bool abUpdateList)
{
    if (BSShaderManager::bImageSpaceEffects && ((ulFlags & 0x8000) > 0 || (ulFlags & 0x10000) > 0))
        return BSShaderPPLightingProperty::GetRenderPasses(apGeom, aiEnabledPasses, asCount, abUpdateList);
    UInt16 usMode = (UInt16)BSShaderManager::usRenderMode;
    UInt32 uiState = (usMode << 8) | aiEnabledPasses;
    if (usMode == 5)
        return &pDepthMapRenderPassList;
    if (usMode == 6)
    {
        AddLocalMapPass_2x(apGeom, apGeom->GetSkinInstance() != 0, false);
        return &pLocalMapRenderPassList;
    }
    UInt16* pusCount = (UInt16*)asCount;
    bool bBuild = (iLastRenderPassState != uiState) || !abUpdateList;
    if (bBuild)
    {
        if (abUpdateList == 1)
        {
            ClearRenderPasses();
            iLastRenderPassState = uiState;
        }
        else
        {
            *pusCount = 0;
        }
        ShadowSceneLight* pSun = BSShaderManager::GetShadowSceneNode(ulFlags >> 28)->pSunLight;
        UInt16 usLights = GetNumberofActiveNonShadowLights();
        if (usLights == 0)
        {
            if (abUpdateList == 1)
            {
                RenderPass* pPass = new RenderPass(apGeom, BSSM_ADTS_ONELIGHT, 1, 1, pSun);
                pRenderPassList.AddTail(pPass);
                ulFlags &= 0xFFFFE3FF;
                iLastRenderPassState = 0;
            }
            else
            {
                ++*pusCount;
            }
        }
        else
        {
            ShadowSceneLight* pFirst = GetFirstActiveNonShadowLight();
            float fSunLum;
            {
                NiColor kSunColor = pSun->GetLight()->GetDiffuseColor();
                fSunLum = kSunColor.Luminance();
            }
            NiBound objbound = apGeom->GetWorldBound();
            NiLight* pLight = pFirst->GetLight();
            float fDist = (0.0f > (pLight->GetWorldTranslate() - objbound.m_kCenter).Length() - objbound.m_fRadius) ? 0.0f : (pLight->GetWorldTranslate() - objbound.m_kCenter).Length() - objbound.m_fRadius;
            float fAtten;
            {
                NiColor kColor = pLight->GetDiffuseColor();
                fAtten = kColor.Luminance() * (1.0f / fDist * fDist);
            }
            ShadowSceneLight* pSlot1;
            ShadowSceneLight* pSlot2;
            ShadowSceneLight* pSlot3;
            if (fSunLum > fAtten)
            {
                ulFlags &= 0xFFFFE3FF;
                pSlot3 = 0;
                pSlot1 = pSun;
                pSlot2 = 0;
                iLastRenderPassState = 0;
                if (pFirst)
                {
                    ulFlags |= 0x800;
                    pSlot2 = pFirst;
                    iLastRenderPassState = 0;
                }
                ShadowSceneLight* pNext = GetNextActiveNonShadowLight();
                if (pNext)
                {
                    ulFlags |= 0x1000;
                    pSlot3 = pNext;
                    iLastRenderPassState = 0;
                }
            }
            else
            {
                ulFlags |= 0x400;
                pSlot1 = pFirst;
                pFirst = 0;
                iLastRenderPassState = 0;
                if (fSunLum > 0.0f)
                {
                    pSlot2 = pSun;
                    ShadowSceneLight* pNext = GetNextActiveNonShadowLight();
                    iLastRenderPassState = 0;
                    if (pNext)
                    {
                        ulFlags |= 0x1800;
                        pSlot3 = pNext;
                    }
                    else
                    {
                        pSlot3 = 0;
                        ulFlags = (ulFlags & 0xFFFFEFFF) | 0x800;
                    }
                }
                else
                {
                    ShadowSceneLight* pNext = GetNextActiveNonShadowLight();
                    if (pNext)
                    {
                        pSlot2 = pNext;
                        pSlot3 = GetNextActiveNonShadowLight();
                        ulFlags |= 0x800;
                        iLastRenderPassState = 0;
                        SetFlag(0x1000, pSlot3 != 0);
                    }
                    else
                    {
                        pSlot2 = 0;
                        pSlot3 = 0;
                        ulFlags &= 0xFFFFE7FF;
                        iLastRenderPassState = 0;
                    }
                }
            }
            if (abUpdateList == 1)
            {
                RenderPass* pPass = new RenderPass(apGeom, BSSM_ADTS_DIRANDPT, 1, 3, pSlot1, pSlot2, pSlot3);
                pRenderPassList.AddTail(pPass);
            }
            else
            {
                ++*pusCount;
            }
        }
        if (BSShaderManager::GetShadows() && abUpdateList)
        {
            NiProperty* pProperty = apGeom->GetProperty(NiProperty::ALPHA);
            if (!pProperty)
                pProperty = (NiProperty*)((NiGeometry*)apGeom)->GetPropertyState()->GetAlpha();
            bool bAlpha = pProperty && ((NiAlphaProperty*)pProperty)->GetAlphaTesting();
            AddDepthMapPass_2x(apGeom, apGeom->GetSkinInstance() != 0, bAlpha);
        }
    }
    if (spTexEffectData)
    {
        bool bFlag = true;
        AddTextureEffectPass_1x(apGeom, pusCount, abUpdateList, (UInt8*)&bFlag, false);
    }
    return &pRenderPassList;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x007AFE90 XB1.2.1 ? PC1.2 F0x007BEA10 PC1.1 F0x00417FB0 PC1.0 F0x00803500 XB1.0 ?.
SInt32 HairShaderProperty::GetShaderPropertyType()
{
    return 6;
}
