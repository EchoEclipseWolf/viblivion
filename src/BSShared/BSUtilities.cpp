// File src: OR PDB (W:/Altar/Oblivion/Sources/BSShared/BSUtilities.cpp).
#include "BSHavok/bhkCharacterController.h"
#include "BSHavok/bhkNiCollisionObject.h"
#include "BSHavok/bhkRigidBody.h"
#include "BSShader/ShadowSceneNode.h"
#include "BSShared/BSXFlags.h"
#include <ctype.h>
#include <float.h>
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiControllerManager.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiControllerSequence.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAVObjectPalette.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint3.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiQuaternion.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRefObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSmartPointer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSourceTexture.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTArray.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTMapBase.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTPointerAllocator.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTPointerMap.h"
#include <malloc.h>
#include <math.h>
#include "Oblivion/AI/Actor.h"
#include "Oblivion/AI/BaseProcess.h"
#include "Oblivion/AI/Creature.h"
#include "Oblivion/AI/HighProcess.h"
#include "Oblivion/AI/MiddleHighProcess.h"
#include "Oblivion/AI/MobileObject.h"
#include "Oblivion/AI/PlayerCharacter.h"
#include "Oblivion/Dialogue/DialogueItem.h"
#include "Oblivion/Dialogue/DialogueResponse.h"
#include "Oblivion/Interface/InterfaceManager.h"
#include "Oblivion/Magic/NonActorMagicCaster.h"
#include "Oblivion/Magic/NonActorMagicTarget.h"
#include "Oblivion/AI/ProcessLists.h"
#include "TESShared/MessageHandler.h"
#include "SDK/BSMemory/MemoryHeap.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "TESShared/Animation.h"
#include "Oblivion/Pathfinding/AStarWorld.h"
#include "TESShared/BSAnimGroupSequence.h"
#include "TESShared/BSFadeNode.h"
#include "TESShared/BSString.h"
#include "TESShared/ExtraDataList.h"
#include "TESShared/ExtraDataObjects.h"
#include "TESShared/FaceGen/BSFaceGenAnimationData.h"
#include "TESShared/FaceGen/BSFaceGenNiNode.h"
#include "TESShared/ModelLoader.h"
#include "TESShared/RagDollData.h"
#include "TESShared/RegionSystem/TESRegionData.h"
#include "TESShared/SpeedTree/BSTreeNode.h"
#include "TESShared/TeleportData.h"
#include "TESShared/TES.h"
#include "TESShared/TESActorBase.h"
#include "TESShared/TESActorBaseData.h"
#include "TESShared/TESContainer.h"
#include "TESShared/TESCreature.h"
#include "TESShared/TESDataHandler.h"
#include "TESShared/TESDescription.h"
#include "TESShared/TESFaction.h"
#include "TESShared/TESFile.h"
#include "TESShared/TESFullName.h"
#include "TESShared/TESGlobal.h"
#include "TESShared/TESHealthForm.h"
#include "TESShared/TESLight.h"
#include "TESShared/TESMagicTargetForm.h"
#include "TESShared/TESNPC.h"
#include "TESShared/TESObject.h"
#include "TESShared/TESObjectCELL.h"
#include "TESShared/TESObjectCONT.h"
#include "TESShared/TESObjectREFR.h"
#include "TESShared/TESObjectSTAT.h"
#include "TESShared/TESObjectTREE.h"
#include "TESShared/TESRace.h"
#include "TESShared/TESSaveLoadGame.h"
#include "TESShared/TESScript.h"
#include "TESShared/TESScriptableForm.h"
#include "TESShared/TESTopic.h"
#include "TESShared/TESTopicInfo.h"
#include "TESShared/TESWorldSpace.h"
#include <time.h>
#include "Oblivion/Magic/MagicModelHitEffect.h"

namespace BSUtilities
{
// GLOBAL PC1.2.1 0x00B3F178 XB1.2.1 ? PC1.2 0x00B9E468 PC1.1 0x00B017A0 PC1.0 0x00AE7B20 XB1.0 ?. Name src: OR PDB
char pLocalAppDataPath[260];
// GLOBAL PC1.2.1 0x00B3F280 XB1.2.1 ? PC1.2 0x00B9E570 PC1.1 0x00B018A8 PC1.0 0x00AE7C28 XB1.0 ?. Name src: OR PDB
char pPersonalPath[260];
}


// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x006F94A0 XB1.2.1 0x825A6CB8 PC1.2 0x007B2130 PC1.1 0x006F0D10 PC1.0 0x006F0E90 XB1.0 ?.
NiAVObject* BSUtilities::GetObjectByName(NiAVObject* apScene, const char* apName)
{
    if (!apScene)
        return 0;
#if OBLIVION_VERSION >= OBLIVION_1_2_0214
    NiControllerManager* pcontrollerManager = (NiControllerManager*)apScene->GetController(&NiControllerManager::ms_RTTI);
    if (pcontrollerManager)
    {
        NiAVObject* object = pcontrollerManager->GetObjectPalette()->GetAVObject(apName);
#else
    // 1.0 and 1.1 look the manager up twice.
    if (apScene->GetController(&NiControllerManager::ms_RTTI))
    {
        NiAVObject* object = ((NiControllerManager*)apScene->GetController(&NiControllerManager::ms_RTTI))->GetObjectPalette()->GetAVObject(apName);
#endif
        if (object)
            return object;
    }
    return apScene->GetObjectByName(apName);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x006F9290 XB1.2.1 ? PC1.2 0x007B1F20 PC1.1 0x006F0AD0 PC1.0 0x006F0C50 XB1.0 ?.
NiMatrix3 BSUtilities::GetRotationZToVector(NiPoint3 apVector)
{
    NiMatrix3 krot;
    NiPoint3 R = apVector;
    R.Unitize();
    NiPoint3 S;
    S.x = NiAbs(R.x);
    S.y = NiAbs(R.y);
    S.z = NiAbs(R.z);
    NiPoint3 T;
    if (S.x <= S.y && S.x <= S.z)
        T = NiPoint3(0.0f, -R.z, R.y);
    else if (S.y <= S.x && S.y <= S.z)
        T = NiPoint3(-R.z, 0.0f, R.x);
    else
        T = NiPoint3(-R.y, R.x, 0.0f);
    T.Unitize();
    NiPoint3 U;
    U = T.Cross(R);
    U.Unitize();
    T = U.Cross(R);
    T.Unitize();
    krot.SetEntry(0, 0, T.x);
    krot.SetEntry(0, 1, T.y);
    krot.SetEntry(0, 2, T.z);
    krot.SetEntry(1, 0, U.x);
    krot.SetEntry(1, 1, U.y);
    krot.SetEntry(1, 2, U.z);
    krot.SetEntry(2, 0, R.x);
    krot.SetEntry(2, 1, R.y);
    krot.SetEntry(2, 2, R.z);
    return krot;
}

// Gets the platform file name of a source texture, or null.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x006F9540 XB1.2.1 0x825A7060 PC1.2 0x007B21D0 PC1.1 0x006F0DD0 PC1.0 0x006F0F50 XB1.0 ?.
const char* BSUtilities::GetTextureName(NiTexture* apTexture)
{
    const char* pcName = 0;
    NiObject* pkObject = apTexture;
    if (pkObject)
    {
        NiSourceTexture* psrctexture = (NiSourceTexture*)(pkObject->IsKindOf(&NiSourceTexture::ms_RTTI) ? pkObject : 0);
        if (psrctexture)
            pcName = psrctexture->GetPlatformSpecificFilename();
    }
    return pcName;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
const char* BSUtilities::GetSequenceFileName(NiControllerSequence* apSequence)
{
    const char* pname = apSequence->GetName();
    if (pname)
        strstr(pname, "_:");
    return 0;
}

namespace BSUtilities { void ProcessSelectiveUpdate(NiAVObject* apObject); }

// Prepares a cloned model for display.
// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x006F94E0 XB1.2.1 0x825A6D48 PC1.2 0x007B2170 PC1.1 0x006F0D60 PC1.0 0x006F0EE0 XB1.0 ?.
void BSUtilities::ProcessSelectiveUpdate(NiAVObject* apObject)
{
    if (!apObject)
        return;
    apObject->SetSelectiveUpdate(true);
    apObject->SetSelectiveUpdateTransforms(true);
    apObject->SetSelectiveUpdateRigid(false);
    NiNode* pnode = apObject->IsNode();
    if (pnode)
    {
        for (UInt32 I = 0; I < pnode->GetArrayCount(); I++)
            BSUtilities::ProcessSelectiveUpdate(pnode->GetAt(I));
    }
}
