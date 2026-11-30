// File src: OR PDB (W:/Altar/Oblivion/Sources/Oblivion/Magic/MagicLight.cpp).
#include "TESShared/MessageHandler.h"
#include "TESShared/Renderer.h"
#include "BSShader/BSShaderManager.h"
#include "BSShader/ShadowSceneNode.h"
#include <float.h>
#include "Gamebryo2.0/CORELIBS/NiMain/NiLight.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPointLight.h"
#include <intrin.h>
#include "Oblivion/AI/Actor.h"
#include "Oblivion/Magic/MagicCaster.h"
#include "Oblivion/Magic/MagicLight.h"
#include "Oblivion/Magic/MagicTarget.h"
#include "Oblivion/Magic/NonActorMagicCaster.h"
#include <stdlib.h>
#include "TESShared/Magic/EffectSetting.h"
#include "TESShared/Magic/SpellItem.h"
#include "TESShared/ModelLoader.h"
#include "TESShared/TESLight.h"
#include <time.h>

// Args src: OR PDB.
// FUNCTION PC1.2.1 0x0069E250 XB1.2.1 0x82459900 PC1.2 0x0069DE30 PC1.1 0x00686860 PC1.0 0x00686BA0 XB1.0 ?.
MagicLight::MagicLight(UInt32 aiLightID, NiAVObject* apObj)
{
    pLightObject = 0;
    LightData.spLight = 0;
    this->LightData.fWantDimmer = 1.0f;
    bFadeIn = false;
    fFadeTimer = 0.0f;
    fFadeTargetTime = 0.0f;
    Init(aiLightID, apObj);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0069DED0 XB1.2.1 0x82459978 PC1.2 0x0069DAB0 PC1.1 0x00686390 PC1.0 0x006866D0 XB1.0 ?.
void MagicLight::Init(UInt32 aiLightID, NiAVObject* apObj)
{
    TESForm* plightForm = TESForm::GetFormByNumericID(aiLightID);
    pLightObject = dynamic_cast<TESObjectLIGH*>(plightForm);
    if (!pLightObject)
        return;
    LightData.spLight = new NiPointLight;
    this->LightData.fWantDimmer = 1.0f;
    UInt32 ucolor = pLightObject->data.color;
    NiColor color;
    color.r = GetRValue(ucolor);
    color.g = GetGValue(ucolor);
    color.b = GetBValue(ucolor);
    color.r /= 255.0f;
    color.g /= 255.0f;
    color.b /= 255.0f;
    LightData.spLight->SetDiffuseColor(color);
    LightData.spLight->SetSpecularColor(NiColor(500.0f, 0.0f, 0.0f));
    LightData.spLight->SetDimmer(pLightObject->GetFade());
    ShadowSceneNode* pScene = BSShaderManager::GetShadowSceneNode(0);
    if (pScene)
        pScene->AddLight(LightData.spLight, true);
    pParent = (NiNode*)apObj;
    pParent->AttachChild(LightData.spLight, true);
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0069DDA0 XB1.2.1 0x82459CE0 PC1.2 0x0069D980 PC1.1 0x006866F0 PC1.0 0x00686A30 XB1.0 ?.
void MagicLight::Update(float afDelta)
{
    if (!pLightObject)
        return;
    if (fFadeTargetTime > 0.0f)
    {
        afDelta += fFadeTimer;
        fFadeTimer = afDelta;
        UInt32 ucolor = pLightObject->data.color;
        NiColor color((float)(UInt8)ucolor, (float)(UInt8)((UInt16)ucolor >> 8), (float)(UInt8)(ucolor >> 16));
#if OBLIVION_VERSION >= OBLIVION_1_2_0214
        float flightScale = bFadeIn ? afDelta / fFadeTargetTime : 1.0f - afDelta / fFadeTargetTime;
#else
        // 1.0/1.1 divide once and fade out against a double 1.0 (fsubr qword).
        float flightScale = afDelta / fFadeTargetTime;
        if (!bFadeIn)
            flightScale = 1.0 - flightScale;
#endif
        if (flightScale > 1.0f)
        {
            fFadeTargetTime = 0.0f;
            flightScale = 1.0f;
        }
        else if (flightScale < 0.0f)
        {
            fFadeTargetTime = 0.0f;
            flightScale = 0.0f;
        }
        color *= flightScale / 255.0f;
        LightData.spLight->SetDiffuseColor(color);
    }
    pLightObject->Update(&this->LightData, 0);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0069DD50 XB1.2.1 ? PC1.2 0x0069D930 PC1.1 0x00686370 PC1.0 0x006866B0 XB1.0 ?.
void MagicLight::Fade(bool abIn, float afTime)
{
    bFadeIn = abIn;
    fFadeTargetTime = afTime;
    fFadeTimer = 0.0f;
}

// Reparents the light under a new node.
// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 0x00686800 PC1.0 0x00686B40 XB1.0 ?.
void MagicLight::Transfer(NiAVObject* apNode)
{
    if (pLightObject)
    {
        pParent = (NiNode*)apNode;
        pParent->AttachChild(LightData.spLight, true);
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0069E200 XB1.2.1 0x82459E28 PC1.2 0x0069DDE0 PC1.1 0x006868F0 PC1.0 0x00686C30 XB1.0 ?.
void MagicLight::Transfer(TESObjectREFR* apRef)
{
    if (apRef->Get3D())
        Transfer(apRef->Get3D());
}

// FUNCTION PC1.2.1 0x0069E0B0 XB1.2.1 0x82459B70 PC1.2 0x0069DC90 PC1.1 0x006865B0 PC1.0 0x006868F0 XB1.0 ?.
MagicLight::~MagicLight()
{
    SetDeviceThreadMode(3);
    if (pParent)
        pParent->DetachChild(LightData.spLight);
    pParent = 0;
    ShadowSceneNode* pnode = BSShaderManager::GetShadowSceneNode(0);
    if (pnode)
        pnode->RemoveLight(this->LightData.spLight);
    LightData.spLight = 0;
    pLightObject = 0;
    SetDeviceThreadMode(2);
}
