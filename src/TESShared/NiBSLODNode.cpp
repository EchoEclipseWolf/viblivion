// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/NiBSLODNode.cpp).
#include "BSShared/BSXFlags.h"
#include <float.h>
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiControllerManager.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAVObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCloningProcess.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSmartPointer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTArray.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiViewerStrings.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMatrix3.h"
#include <math.h>
#include "Oblivion/AI/PlayerCharacter.h"
#include "TESShared/MessageHandler.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "TESShared/BSFadeNode.h"
#include "TESShared/ModelLoader.h"
#include "TESShared/SpeedTree/BSTreeManager.h"
#include "TESShared/SpeedTree/BSTreeNode.h"
#include "TESShared/TES.h"
#include "TESShared/TESActorBase.h"
#include "TESShared/TESActorBaseData.h"
#include "TESShared/TESBipedModelForm.h"
#include "TESShared/TESModel.h"
#include "TESShared/TESNPC.h"
#include "TESShared/TESObject.h"
#include "TESShared/TESObjectARMO.h"
#include "TESShared/TESObjectREFR.h"
#include "TESShared/TESObjectWEAP.h"
#include "TESShared/TESSaveLoadGame.h"
#include <time.h>
#include "BSShader/BSShaderProperty.h"
#include <ctype.h>
#include "RHI/D3DXMath.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAlphaProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiGeometry.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMaterialProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTPointerAllocator.h"
#include <hkbase/memory/hkMemory.h>
#include <hkbase/memory/hkThreadMemory.h>
#include <hkcollide/castutil/hkLinearCastInput.h>
#include <hkcollide/collector/bodypaircollector/hkAllCdBodyPairCollector.h>
#include <hkcollide/collector/pointcollector/hkAllCdPointCollector.h>
#include <hkcollide/collector/raycollector/hkAllRayHitCollector.h>
#include <hkdynamics/action/hkUnaryAction.h>
#include <hkdynamics/entity/hkEntity.h>
#include <hkdynamics/entity/hkRigidBody.h>
#include <hkdynamics/motion/rigid/hkRigidMotion.h>
#include <hkdynamics/phantom/hkShapePhantom.h>
#include <hkmath/linear/hkVector4.h>
#include <hkutilities/charactercontrol/characterproxy/hkCharacterProxy.h>
#include <hkutilities/mousespring/hkMouseSpringAction.h>
#include <hkvisualize/hkDebugDisplay.h>
#include <hkvisualize/type/hkColor.h>
#include <intrin.h>
#include <io.h>
#include <malloc.h>
#include <mbstring.h>
#include <new>
#include "BSHavok/bhkRefObject.h"
#include <stdexcept>
#include <string>
#include "Gamebryo2.0/CORELIBS/NiMain/NiFloatExtraData.h"
#include "TESShared/RegionSystem/TESRegion.h"
#include "TESShared/Havok/XBlendSettings.h"
#include "TESShared/Settings/XRegSetting.h"
#include "TESShared/Settings/XINISetting.h"
#include <vector>
#include <windows.h>
#include "xmmintrin.h"
#include <hkcollide/agent/hkCollidable.h>
#include <hkcollide/util/hkAabbUtil.h>
#include <hkdynamics/common/hkProperty.h>
#include <hkdynamics/phantom/hkPhantom.h>
#include <hkdynamics/world/hkWorld.h>
#include <hkdynamics/world/hkWorldObject.h>
#include <hkinternal/collide/broadphase/hkBroadPhase.h>
#include <hkmath/hkMath.h>
#include <xmmintrin.h>
#if OBLIVION_VERSION < OBLIVION_1_2_0214
#include "BSShader/BSShaderManager.h"
#include "BSShader/ShadowSceneNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCamera.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCullingProcess.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRangeLODData.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiAlphaController.h"
#endif

// GLOBAL PC1.2.1 0x00B075E8 XB1.2.1 ? PC1.2 0x00B075E8 PC1.1 0x00AC8C88 PC1.0 0x00AB3688 XB1.0 ?. Name src: OR PDB
float NiBSLODNode::fLODFadeOutObjectMult = 1.0f;

// GLOBAL PC1.2.1 0x00B075EC XB1.2.1 ? PC1.2 0x00B075EC PC1.1 0x00AC8C8C PC1.0 0x00AB368C XB1.0 ?. Name src: OR PDB
float NiBSLODNode::fLODFadeOutItemMult = 1.0f;

// GLOBAL PC1.2.1 0x00B075F0 XB1.2.1 ? PC1.2 0x00B075F0 PC1.1 0x00AC8C90 PC1.0 0x00AB3690 XB1.0 ?. Name src: OR PDB
float NiBSLODNode::fLODFadeOutActorMult = 1.0f;

// Applies a fade alpha to a scene graph subtree.
// Shader property whose alpha follows the fade.
// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline BSShaderProperty* ShaderPropertyCast(NiProperty* property) { if (!property) return 0; return ((NiShadeProperty*)property)->GetShaderPropertyType() != 0xFFFFFFFF ? (BSShaderProperty*)property : 0; }

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004A2A90 XB1.2.1 0x821D0F70 PC1.2 0x004A28C0 PC1.1 0x0049AFB0 PC1.0 0x0049B0C0 XB1.0 ?.
void NiBSLODNode::RecursiveSetMaterialAlpha(NiNode* apNode, float afAlpha)
{
    NiNode* node = apNode;
    if (!node)
        return;
    for (UInt32 n = 0; n < node->GetArrayCount(); n++)
    {
        NiAVObject* pObj = node->GetAt(n);
        if (!pObj)
            continue;
        NiMaterialProperty* material = (NiMaterialProperty*)pObj->GetProperty(NiProperty::MATERIAL);
        if (material && material->GetAlpha() != afAlpha)
        {
            material->m_fAlpha = afAlpha;
            material->m_uiRevID++;
        }
        NiProperty* pProperty = pObj->GetProperty(NiProperty::SHADE);
        BSShaderProperty* shader = ShaderPropertyCast(pProperty);
        if (shader)
            shader->SetAlpha(afAlpha);
        NiAlphaProperty* alphaProperty = (NiAlphaProperty*)pObj->GetProperty(NiProperty::ALPHA);
        if (afAlpha < 1.0f)
        {
            if (alphaProperty)
                alphaProperty->SetAlphaBlending(true);
        }
        else if (shader && (shader->ulFlags & 0x40) <= 0 && alphaProperty)
        {
            alphaProperty->SetAlphaBlending(false);
        }
        NiBSLODNode::RecursiveSetMaterialAlpha(pObj->IsNode(), afAlpha);
    }
}

// Sums the vertex counts of the geometry below a node, skipping app-culled
// geometry unless abAll is set.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004A2BA0 XB1.2.1 0x821D10E0 PC1.2 0x004A29D0 PC1.1 0x0049B1A0 PC1.0 0x0049B2B0 XB1.0 ?.
UInt32 NiBSLODNode::RecursiveGetVertexCount(NiNode* apNode, bool abCountCulled)
{
    SInt32 iRetVal = 0;
    if (!apNode)
        return 0;
    for (UInt32 n = 0; n < apNode->GetArrayCount(); n++)
    {
        NiAVObject* pObj = apNode->GetAt(n);
        if (!pObj)
            continue;
        NiGeometry* pGeom = pObj->IsGeometry();
        if (pGeom)
        {
            if (abCountCulled || !pGeom->GetAppCulled())
                iRetVal += pGeom->GetModelData()->GetVertexCount();
        }
        else
            iRetVal += NiBSLODNode::RecursiveGetVertexCount(pObj->IsNode(), abCountCulled);
    }
    return iRetVal;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004A2A30 XB1.2.1 0x821D11C0 PC1.2 0x004A2860 PC1.1 0x0049AD80 PC1.0 0x0049AE90 XB1.0 ?.
NiBSLODNode::ENUM_LOD_MULT NiBSLODNode::GetLODMult(TESObject* apObj)
{
    switch (apObj->GetFormType())
    {
    case NPC__ID:
    case CREA_ID:
        return NiBSLODNode::LOD_MULT_ACTORS;
    case APPA_ID:
    case ARMO_ID:
    case BOOK_ID:
    case CLOT_ID:
    case INGR_ID:
    case MISC_ID:
    case WEAP_ID:
    case AMMO_ID:
    case SLGM_ID:
    case KEYM_ID:
    case ALCH_ID:
    case SGST_ID:
        return NiBSLODNode::LOD_MULT_ITEMS;
    }
    return NiBSLODNode::LOD_MULT_OBJECTS;
}

#if OBLIVION_VERSION < OBLIVION_1_2_0214
// 1.0/1.1 NiBSLODNode instances.
// GLOBAL PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x00AF0FD0 PC1.0 0x00AD9BA8 XB1.0 ?. Name src: inferred
NiPointer<NiAlphaProperty> NiBSLODNode::spAlphaProperty;

// Name src: OR PDB.
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x0049AD60 PC1.0 0x0049AE70 XB1.0 ?.
void NiBSLODNode::SetLODMultType(ENUM_LOD_MULT aeMultType)
{
    UInt8 ucType = cMultType;
    if (ucType != 1 && aeMultType != ucType)
        this->cMultType = (UInt8)aeMultType;
}

// Name src: inferred.
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x0049ADE0 PC1.0 0x0049AEF0 XB1.0 ?.
NiBSLODNode::NiBSLODNode(Model* apModel)
{
    if (!spAlphaProperty)
    {
        spAlphaProperty = new NiAlphaProperty;
        spAlphaProperty->SetAlphaBlending(true);
    }
    iLastOpaqueIndex = -1;
    iLastTransparentIndex = -1;
    pModel = apModel;
    cMultType = 0;
}

// Name src: inferred.
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x0049AEF0 PC1.0 0x0049B000 XB1.0 ?.
void NiBSLODNode::ReleaseLevelModels()
{
    char acPath[MAX_PATH];
    if (pModel->GetRefCount() < 1)
    {
        strcpy(acPath, pModel->GetFileName());
        char* pExt = strrchr(acPath, '.');
        for (UInt32 i = 1; i < GetArrayCount(); i++)
        {
            NiAVObject* pChild = GetAt(i);
            if (pChild && pChild->IsNode())
            {
                sprintf(pExt, ".%s.nif", pChild->GetName());
                pModelLoader->ReleaseModel(acPath);
            }
        }
    }
}

// Name src: inferred.
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x0049ACD0 PC1.0 0x0049ADE0 XB1.0 ?.
BSSimpleList<const char*>* NiBSLODNode::BuildLevelFileList(const char* apPath)
{
    char acSearch[MAX_PATH];
    sprintf(acSearch, "Data\\%s\\%s", "Meshes", apPath);
    char* pExt = strrchr(acSearch, '.');
    if (!pExt)
        return 0;
    strcpy(pExt, ".??.NIF");
    return pModelLoader->BuildFileList(acSearch, apPath, 0);
}

// Name src: inferred.
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x0049B0D0 PC1.0 0x0049B1E0 XB1.0 ?.
bool NiBSLODNode::HasMaterialAlpha(NiNode* apNode)
{
    bool bResult = false;
    if (!apNode)
        return bResult;
    for (UInt32 i = 0; i < apNode->GetArrayCount(); i++)
    {
        NiAVObject* pChild = apNode->GetAt(i);
        if (!pChild)
            continue;
        NiMaterialProperty* pMaterial = (NiMaterialProperty*)pChild->GetProperty(NiProperty::MATERIAL);
        if (pMaterial && pMaterial->GetAlpha() < 1.0f && !pMaterial->GetController(&NiAlphaController::ms_RTTI))
            return true;
        BSShaderProperty* pShader = ShaderPropertyCast(pChild->GetProperty(NiProperty::SHADE));
        if (pShader && pShader->GetAlpha() < 1.0f)
            return true;
        bResult = NiBSLODNode::HasMaterialAlpha(pChild->IsNode());
        if (bResult == true)
            return bResult;
    }
    return bResult;
}

// Name src: inferred.
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x0049B7B0 PC1.0 0x0049B8C0 XB1.0 ?.
// Name src: inferred.
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x0049B230 PC1.0 0x0049B340 XB1.0 ?.
NiBSLODNode::~NiBSLODNode()
{
    if (pModel)
        ReleaseLevelModels();
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x0049B290 PC1.0 0x0049B3A0 XB1.0 ?.
NiObject* NiBSLODNode::CreateClone(NiCloningProcess& kCloning)
{
    if (iLastTransparentIndex != -1)
    {
        NiAVObject* pChild = m_kChildren.GetAt(iLastTransparentIndex);
        pChild->RemoveProperty(NiProperty::ALPHA);
        pChild->UpdateProperties();
        NiBSLODNode::RecursiveSetMaterialAlpha(pChild->IsNode(), 1.0f);
        iLastTransparentIndex = -1;
    }
    NiBSLODNode* pClone = new NiBSLODNode(0);
    CopyMembers(pClone, kCloning);
    pClone->pModel = pModel;
    pClone->cMultType = cMultType;
    return pClone;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x0049B390 PC1.0 0x0049B4A0 XB1.0 ?.
void NiBSLODNode::OnVisible(NiCullingProcess& kCuller)
{
    const NiCamera* pCamera = kCuller.GetCamera();
    float fLOD = pCamera->GetLODAdjust();
    bool bPop;
    float fFadeMult;
    switch (cMultType)
    {
    case 2:
        fLOD /= fLODMultItems.uValue.f;
        bPop = bLODPopItems.uValue.b;
        fFadeMult = GetFadeOutMultItems();
        break;
    case 3:
        fLOD /= fLODMultActors.uValue.f;
        bPop = bLODPopActors.uValue.b;
        fFadeMult = GetFadeOutMultActors();
        break;
    default:
        fLOD /= fLODMultObjects.uValue.f;
        bPop = bLODPopObjects.uValue.b;
        fFadeMult = GetFadeOutMultObjects();
        break;
    }
    float fLODSqr = fLOD * fLOD;
    if (!m_spLODData)
        return;
    NiRangeLODData* pRange = (NiRangeLODData*)m_spLODData->DynamicCast(&NiRangeLODData::ms_RTTI);
    if (!pRange)
        return;
    NiPoint3 kDiff = pRange->GetWorldCenter() - pCamera->GetWorldLocation();
    int iLast = GetArrayCount() - 1;
    float fNearSqr = 0.0f;
    float fDistSqr = kDiff.SqrLength() * fLODSqr;
    float fFarSqr = 0.0f;
    for (m_iIndex = iLast; m_iIndex >= 0; m_iIndex--)
    {
        pRange->GetRangeSqr(m_iIndex, fNearSqr, fFarSqr);
        if (m_iIndex == iLast)
            fFarSqr *= fFadeMult;
        if (fNearSqr <= fDistSqr && fDistSqr < fFarSqr)
            break;
    }
    if (m_iIndex < 0)
        return;
    float fFadeRange = (fFarSqr - fNearSqr) * 0.1f;
    int iFadeIndex = -1;
    float fAlpha = 1.0f;
    if (fDistSqr < fNearSqr + fFadeRange || fFarSqr - fFadeRange < fDistSqr)
    {
        iFadeIndex = m_iIndex;
        float fFade;
        if (fDistSqr > fNearSqr + fFadeRange)
        {
            fFade = fFarSqr - fDistSqr;
            iFadeIndex++;
        }
        else
        {
            iFadeIndex--;
            fFade = fDistSqr - fNearSqr;
        }
        fFade /= fFadeRange;
        if (iFadeIndex >= 0)
        {
            if (iFadeIndex <= iLast)
                fAlpha = fFade;
            else
            {
                iFadeIndex = m_iIndex;
                fAlpha = 1.0f - fFade;
                m_iIndex = -1;
            }
        }
    }
    if (m_iIndex >= 0)
    {
        if (iLastOpaqueIndex != m_iIndex)
        {
            NiAVObject* pChild = m_kChildren.GetAt(m_iIndex);
            NiAVObject* pOld = m_kChildren.GetAt(iLastOpaqueIndex);
            if (iLastOpaqueIndex >= 0)
                BSShaderManager::GetShadowSceneNode(0)->RemoveObject(pOld);
            BSShaderManager::GetShadowSceneNode(0)->AddObject(pChild);
            pChild->RemoveProperty(NiProperty::ALPHA);
            UpdateProperties();
            NiBSLODNode::RecursiveSetMaterialAlpha(pChild->IsNode(), 1.0f);
            iLastOpaqueIndex = m_iIndex;
            if (m_iIndex == iLastTransparentIndex)
                iLastTransparentIndex = -1;
        }
        NiLODNode::OnVisible(kCuller);
    }
    if (bPop && m_iIndex != -1)
        return;
    if (iFadeIndex < 0)
        return;
    int iIndex = m_iIndex;
    m_iIndex = iFadeIndex;
    NiAVObject* pChild = m_kChildren.GetAt(iFadeIndex);
    NiBSLODNode::RecursiveSetMaterialAlpha(pChild->IsNode(), 1.0f - fAlpha);
    if (iLastTransparentIndex != m_iIndex)
    {
        pChild->RemoveProperty(NiProperty::ALPHA);
        pChild->AttachProperty(spAlphaProperty);
        pChild->UpdateProperties();
        if (iLastTransparentIndex >= 0)
            BSShaderManager::GetShadowSceneNode(0)->RemoveObject(m_kChildren.GetAt(iLastTransparentIndex));
        iLastTransparentIndex = m_iIndex;
        if (m_iIndex == iLastOpaqueIndex)
            iLastOpaqueIndex = -1;
        BSShaderManager::GetShadowSceneNode(0)->AddObject(pChild);
    }
    NiLODNode::OnVisible(kCuller);
    m_iIndex = iIndex;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x0049B7D0 PC1.0 0x0049B8E0 XB1.0 ?.
void NiBSLODNode::GetViewerStrings(NiViewerStringsArray* pkStrings)
{
    NiLODNode::GetViewerStrings(pkStrings);
    pkStrings->Add(NiGetViewerString(ms_RTTI.GetName()));
    char* message = new char[0x20];
    sprintf(message, "iLastOpaqueIndex = %d", iLastOpaqueIndex);
    pkStrings->Add(message);
    message = new char[0x20];
    sprintf(message, "iLastTransparentIndex = %d", iLastTransparentIndex);
    pkStrings->Add(message);
    message = new char[0x20];
    sprintf(message, "cMultType = %d", cMultType);
    pkStrings->Add(message);
}
#endif

// RTTI of NiBSLODNode, a NiLODNode subclass with no other trace in the executable.
// INIT PC1.2.1 0x009E01E0 XB1.2.1 ? PC1.2 0x009DFF00 PC1.1 0x009A6AA0 PC1.0 0x0099EFC0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B35408 XB1.2.1 0x82AF1F08 PC1.2 0x00B35408 PC1.1 0x00AF0FC4 PC1.0 0x00AD9BA0 XB1.0 ?. Name src: inferred
NiImplementRTTI(NiBSLODNode, NiLODNode);

// INIT PC1.2.1 0x009E0200 XB1.2.1 ? PC1.2 0x009DFF20 PC1.1 0x009A6AC0 PC1.0 0x0099EFE0 XB1.0 ?.
// DEST PC1.2.1 0x00A1A730 XB1.2.1 ? PC1.2 0x00A1A450 PC1.1 0x009F0FA0 PC1.0 0x009DF920 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B35410 XB1.2.1 ? PC1.2 0x00B35410 PC1.1 0x00AF0FD0 PC1.0 0x00AD9BA8 XB1.0 ?. Name src: inferred
NiPointer<NiRefObject> g_spUnusedRefObject;

// INIT PC1.2.1 0x009E0210 XB1.2.1 ? PC1.2 0x009DFF30 PC1.1 0x009A6AD0 PC1.0 0x0099EFF0 XB1.0 ?.
// DEST PC1.2.1 0x00A1A760 XB1.2.1 ? PC1.2 0x00A1A480 PC1.1 0x009F0FD0 PC1.0 0x009DF950 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B075F4 XB1.2.1 ? PC1.2 0x00B075F4 PC1.1 0x00AF102C PC1.0 0x00AD9BE4 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> NiBSLODNode::fLODMultObjects("fLODMultObjects:LOD", 1.0f);

// INIT PC1.2.1 0x009E0270 XB1.2.1 ? PC1.2 0x009DFF90 PC1.1 0x009A6AF0 PC1.0 0x0099F010 XB1.0 ?.
// DEST PC1.2.1 0x00A1A790 XB1.2.1 ? PC1.2 0x00A1A4B0 PC1.1 0x009F0FE0 PC1.0 0x009DF960 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B075FC XB1.2.1 ? PC1.2 0x00B075FC PC1.1 0x00AF0FBC PC1.0 0x00AD9B98 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> NiBSLODNode::fLODMultItems("fLODMultItems:LOD", 1.0f);

// INIT PC1.2.1 0x009E02D0 XB1.2.1 ? PC1.2 0x009DFFF0 PC1.1 0x009A6B10 PC1.0 0x0099F030 XB1.0 ?.
// DEST PC1.2.1 0x00A1A7C0 XB1.2.1 ? PC1.2 0x00A1A4E0 PC1.1 0x009F0FF0 PC1.0 0x009DF970 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B07604 XB1.2.1 ? PC1.2 0x00B07604 PC1.1 0x00AF0FA4 PC1.0 0x00AD9BEC XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> NiBSLODNode::fLODMultActors("fLODMultActors:LOD", 1.0f);

// INIT PC1.2.1 0x009E0330 XB1.2.1 ? PC1.2 0x009E0050 PC1.1 0x009A6B30 PC1.0 0x0099F050 XB1.0 ?.
// DEST PC1.2.1 0x00A1A7F0 XB1.2.1 ? PC1.2 0x00A1A510 PC1.1 0x009F1000 PC1.0 0x009DF980 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B0760C XB1.2.1 ? PC1.2 0x00B0760C PC1.1 0x00AF0F9C PC1.0 0x00AD9B90 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> NiBSLODNode::fLODMultTrees("fLODMultTrees:LOD", 1.2f);

// INIT PC1.2.1 0x009E0390 XB1.2.1 ? PC1.2 0x009E00B0 PC1.1 0x009A6B50 PC1.0 0x0099F070 XB1.0 ?.
// DEST PC1.2.1 0x00A1A820 XB1.2.1 ? PC1.2 0x00A1A540 PC1.1 0x009F1010 PC1.0 0x009DF990 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B07614 XB1.2.1 ? PC1.2 0x00B07614 PC1.1 0x00AF1020 PC1.0 0x00AD9BDC XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> NiBSLODNode::fLODMultLandscape("fLODMultLandscape:LOD", 1.0f);

// INIT PC1.2.1 0x009E03F0 XB1.2.1 ? PC1.2 0x009E0110 PC1.1 0x009A6B70 PC1.0 0x0099F090 XB1.0 ?.
// DEST PC1.2.1 0x00A1A850 XB1.2.1 ? PC1.2 0x00A1A570 PC1.1 0x009F1020 PC1.0 0x009DF9A0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B0761C XB1.2.1 ? PC1.2 0x00B0761C PC1.1 0x00AF0FF4 PC1.0 0x00AD9BCC XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> NiBSLODNode::fLODFadeOutMultObjects("fLODFadeOutMultObjects:LOD", 5.0f);

// INIT PC1.2.1 0x009E0450 XB1.2.1 ? PC1.2 0x009E0170 PC1.1 0x009A6B90 PC1.0 0x0099F0B0 XB1.0 ?.
// DEST PC1.2.1 0x00A1A880 XB1.2.1 ? PC1.2 0x00A1A5A0 PC1.1 0x009F1030 PC1.0 0x009DF9B0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B07624 XB1.2.1 ? PC1.2 0x00B07624 PC1.1 0x00AF0FD4 PC1.0 0x00AD9B88 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> NiBSLODNode::fLODFadeOutMultItems("fLODFadeOutMultItems:LOD", 2.0f);

// INIT PC1.2.1 0x009E04B0 XB1.2.1 ? PC1.2 0x009E01D0 PC1.1 0x009A6BB0 PC1.0 0x0099F0D0 XB1.0 ?.
// DEST PC1.2.1 0x00A1A8B0 XB1.2.1 ? PC1.2 0x00A1A5D0 PC1.1 0x009F1040 PC1.0 0x009DF9C0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B0762C XB1.2.1 ? PC1.2 0x00B0762C PC1.1 0x00AF1004 PC1.0 0x00AD9BBC XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> NiBSLODNode::fLODFadeOutMultActors("fLODFadeOutMultActors:LOD", 5.0f);

// INIT PC1.2.1 0x009E0510 XB1.2.1 ? PC1.2 0x009E0230 PC1.1 0x009A6BD0 PC1.0 0x0099F0F0 XB1.0 ?.
// DEST PC1.2.1 0x00A1A8E0 XB1.2.1 ? PC1.2 0x00A1A600 PC1.1 0x009F1050 PC1.0 0x009DF9D0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B07634 XB1.2.1 ? PC1.2 0x00B07634 PC1.1 0x00AF0FB0 PC1.0 0x00AD9BAC XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> NiBSLODNode::bLODPopObjects("bLODPopObjects:LOD", false);

// INIT PC1.2.1 0x009E0570 XB1.2.1 ? PC1.2 0x009E0290 PC1.1 0x009A6BF0 PC1.0 0x0099F110 XB1.0 ?.
// DEST PC1.2.1 0x00A1A910 XB1.2.1 ? PC1.2 0x00A1A630 PC1.1 0x009F1060 PC1.0 0x009DF9E0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B0763C XB1.2.1 ? PC1.2 0x00B0763C PC1.1 0x00AF1034 PC1.0 0x00AD9BC4 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> NiBSLODNode::bLODPopItems("bLODPopItems:LOD", false);

// INIT PC1.2.1 0x009E05D0 XB1.2.1 ? PC1.2 0x009E02F0 PC1.1 0x009A6C10 PC1.0 0x0099F130 XB1.0 ?.
// DEST PC1.2.1 0x00A1A940 XB1.2.1 ? PC1.2 0x00A1A660 PC1.1 0x009F1070 PC1.0 0x009DF9F0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B07644 XB1.2.1 ? PC1.2 0x00B07644 PC1.1 0x00AF0FEC PC1.0 0x00AD9BB4 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> NiBSLODNode::bLODPopActors("bLODPopActors:LOD", false);

// INIT PC1.2.1 0x009E0630 XB1.2.1 ? PC1.2 0x009E0350 PC1.1 0x009A6C30 PC1.0 0x0099F150 XB1.0 ?.
// DEST PC1.2.1 0x00A1A970 XB1.2.1 ? PC1.2 0x00A1A690 PC1.1 0x009F1080 PC1.0 0x009DFA00 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B0764C XB1.2.1 ? PC1.2 0x00B0764C PC1.1 0x00AF0FFC PC1.0 0x00AD9BD4 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> NiBSLODNode::bLODPopTrees("bLODPopTrees:LOD", false);
