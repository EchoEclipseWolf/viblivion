// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/TESSound.cpp).
#include <malloc.h>
#include "TESShared/TESDataHandler.h"
#include "TESShared/TESFile.h"
#include "TESShared/TESForm.h"
#include "TESShared/TESSound.h"
#include <float.h>
#include "Oblivion/AI/CombatController.h"
#include "SDK/BSMemory/MemoryHeap.h"
#include <stdlib.h>
#include <string.h>
#include "TESShared/ModelLoader.h"
#include "TESShared/TESCreature.h"
#include <time.h>
#include "BSHavok/bhkBlendController.h"
#include "BSHavok/bhkRigidBody.h"
#include <ctype.h>
#include "RHI/D3DXMath.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAVObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTexture.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTPointerAllocator.h"
#include <hkbase/memory/hkThreadMemory.h>
#include <hkcollide/castutil/hkLinearCastInput.h>
#include <hkcollide/collector/pointcollector/hkAllCdPointCollector.h>
#include <hkdynamics/phantom/hkShapePhantom.h>
#include <hkmath/linear/hkVector4.h>
#include <hkvisualize/hkDebugDisplay.h>
#include <intrin.h>
#include <math.h>
#include <mbstring.h>
#include <new>
#include "BSHavok/bhkRefObject.h"
#include <stdexcept>
#include <stdio.h>
#include <string>
#include "TESShared/Animation.h"
#include "TESShared/BSSimpleList.h"
#include "TESShared/BSString.h"
#include "TESShared/BSTexturePalette.h"
#include "TESShared/DistantLODLoader.h"
#include "TESShared/GamePlayFormulas.h"
#include "TESShared/Magic/AlchemyItem.h"
#include "TESShared/TESContainer.h"
#include "TESShared/TESObjectREFR.h"
#include <vector>
#include <windows.h>
#include <xmmintrin.h>
#include "Oblivion/AI/BaseProcess.h"
#include "Oblivion/AI/Character.h"
#include "Oblivion/AI/Creature.h"
#include "Oblivion/AI/MiddleHighProcess.h"
#include "Oblivion/AI/MobileObject.h"
#include "Oblivion/AI/PlayerCharacter.h"
#include "TESShared/MessageHandler.h"
#include "TESShared/InventoryChanges.h"
#include "TESShared/Package.h"
#include "TESShared/Settings/Setting.h"
#include "TESShared/TESCombatStyle.h"
#include "TESShared/TESDescription.h"
#include "TESShared/TESNPC.h"
#include "TESShared/TESObjectARMO.h"
#include "TESShared/TESObjectWEAP.h"
#include "TESShared/TESScript.h"
#include "TESShared/TESSaveLoadGame.h" // 1.0/1.1: InitDefaultWorn reads the save manager flag
#include "BSHavok/bhkConvert.h"
#include "Gamebryo2.0/CORELIBS/NiSystem/NiCriticalSection.h"
#include "Oblivion/AI/Actor.h"
#include "Oblivion/AI/HighProcess.h"
#include "Oblivion/Magic/ActiveEffect.h"
#include "Oblivion/Magic/MagicProjectile.h"
#include "SDK/BSMemory/CriticalSection.h"
#include "TESShared/ActorValue.h"
#include "TESShared/ExtraDataList.h"
#include "TESShared/Havok/TESTrapListener.h"
#include "TESShared/TESActorBase.h"
#include "TESShared/TESAIForm.h"
#include "TESShared/TESFaction.h"
#include "TESShared/TESFullName.h"
#include "TESShared/TESModel.h"
#include "TESShared/TESObjectAPPA.h"
#include "TESShared/TESObjectTREE.h"
#include "TESShared/TESSaveLoadGame.h"
#include "Types.h"

// FUNCTION PC1.2.1 0x00517E00 XB1.2.1 ? PC1.2 0x00518060 PC1.1 0x0050D190 PC1.0 0x0050D650 XB1.0 ?.
TESSound::~TESSound()
{
    TESForm::ClearData();
}

// FUNCTION PC1.2.1 0x00517FE0 XB1.2.1 0x822659D8 PC1.2 0x00518240 PC1.1 0x0050D2E0 PC1.0 0x0050D7A0 XB1.0 ?.

// FUNCTION PC1.2.1 0x00517F40 XB1.2.1 0x82265928 PC1.2 0x005181A0 PC1.1 0x0050D250 PC1.0 0x0050D710 XB1.0 ?.
TESSound::TESSound()
{
    SetFormType(SOUN_ID);
    InitializeData();
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00517C60 XB1.2.1 0x82265A80 PC1.2 0x00517EC0 PC1.1 0x0050CEC0 PC1.0 0x0050D360 XB1.0 ?.
void TESSound::Copy(TESForm* apCopy)
{
    TESSound* pcopy = dynamic_cast<TESSound*>(apCopy);
    if (pcopy)
    {
        CopyAllComponents(apCopy);
        data = pcopy->data;
    }
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00517BA0 XB1.2.1 0x82265AF8 PC1.2 0x00517E00 PC1.1 0x0050CF10 PC1.0 0x0050D3B0 XB1.0 ?.
bool TESSound::Compare(TESForm* apCompare)
{
    TESSound* pComp = dynamic_cast<TESSound*>(apCompare);
    if (pComp && pComp->data.iFlags == data.iFlags
        && pComp->data.iMax == data.iMax
        && pComp->data.iMin == data.iMin
        && pComp->data.iPitch == data.iPitch
        && pComp->data.iAttenuation == data.iAttenuation
        && pComp->data.iTimeConstraints == data.iTimeConstraints)
        return CompareAllComponents(pComp) ? true : false;
    return true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00517C10 XB1.2.1 0x82265BE0 PC1.2 0x00517E70 PC1.1 0x0050CF80 PC1.0 0x0050D420 XB1.0 ?.
void TESSound::InitializeData()
{
    data.iFlags = 0;
    data.iMax = 0;
    data.iMin = 0;
    data.iPitch = 0;
    data.iAttenuation = 0;
    data.iPadding1 = 0;
    data.iTimeConstraints = 0;
    TESForm::InitializeData();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00517C30 XB1.2.1 0x82265C08 PC1.2 0x00517E90 PC1.1 0x0050CFA0 PC1.0 0x0050D440 XB1.0 ?.
void TESSound::Save()
{
    StartForm();
    TESSoundFile::Save();
    TESForm::AddChunk(SNDX_ID, &data, sizeof(data));
    CloseForm();
}

// Name src: EXE. Args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00517CB0 XB1.2.1 0x82265CE0 PC1.2 0x00517F10 PC1.1 0x0050CFD0 PC1.0 0x0050D470 XB1.0 ?.
bool TESSound::Load(TESFile* apFile)
{
    if (apFile->GetTESForm() != SOUN_ID)
        return false;
    LoadForm(apFile);
    for (SInt32 chunkid = apFile->GetTESChunk(); chunkid; chunkid = apFile->GetTESChunk())
    {
        switch (chunkid)
        {
        case 'DIDE':
            {
                char* pMessage = (char*)_alloca(apFile->GetChunkSize());
                apFile->GetChunkData(pMessage, 0x200);
                SetFormEditorID(pMessage);
            }
            break;
        case 'DDNS':
            {
                SOUND_DATA tmpData;
                LoadData(apFile, &tmpData, 8);
                data.iMin = tmpData.iMin;
                data.iMax = tmpData.iMax;
                data.iPitch = tmpData.iPitch;
                data.iFlags = tmpData.iFlags;
            }
            break;
        case 'MANF':
            {
                char* pmessage = (char*)_alloca(apFile->GetChunkSize());
                apFile->GetChunkData(pmessage, 0);
                SetSoundFile(pmessage);
            }
            break;
        case 'XDNS':
            LoadData(apFile, &data, 0xC);
            break;
        }
        if (!apFile->NextChunk())
            break;
    }
    return true;
}

// Footstep sounds, indexed by surface and movement.

// Looks up one built-in footstep sound and creates it when the loaded files lack it.
#define GENERATE_DEFAULT_SOUND(SOUND, FORMID, EDITORID)                      \
    {                                                                        \
        TESSound*& rpSound = SOUND;                                          \
        rpSound = dynamic_cast<TESSound*>(pDataHandler->LookupForm(FORMID)); \
        if (!rpSound)                                                        \
        {                                                                    \
            rpSound = new TESSound();                                        \
            rpSound->SetFormID(FORMID, true);                                \
            rpSound->SetFormEditorID(EDITORID);                              \
            rpSound->SetAltered(false);                                      \
            pDataHandler->GetSoundList()->AddHead(rpSound);                  \
            TESForm::allFormsByEditorID.SetAt(EDITORID, rpSound);            \
        }                                                                    \
    }

// GLOBAL PC1.2.1 0x00B36218 XB1.2.1 ? PC1.2 0x00B36218 PC1.1 0x00AF41B0 PC1.0 0x00ADBA70 XB1.0 ?. Name src: OR PDB
TESSound* TESSound::pFootSounds[25];

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00517ED0 XB1.2.1 ? PC1.2 0x00518130 PC1.1 0x0050D120 PC1.0 0x0050D5C0 XB1.0 ?.
TESSound* TESSound::FindSoundByFilename(const char* apFilename)
{
    TESSound* pResult = 0;
    if (apFilename)
    {
        BSSimpleList<TESSound*>* plist = (BSSimpleList<TESSound*>*)pDataHandler->GetSoundList();
        if (plist)
        {
            while ((void*)plist->m_pkNext != pResult || plist->m_item != pResult)
            {
                TESSound* psound = plist->m_item;
                if (!_stricmp(psound->GetSoundFile(), apFilename))
                {
                    pResult = psound;
                    break;
                }
                plist = plist->m_pkNext;
                if (!plist)
                    break;
            }
        }
    }
    return pResult;
}

// Creates the built-in footstep sounds that are missing from the loaded files.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00518000 XB1.2.1 0x82265EE8 PC1.2 0x00518260 PC1.1 0x0050D300 PC1.0 0x0050D7C0 XB1.0 ?.
void TESSound::GenerateDefaultObjects()
{
    GENERATE_DEFAULT_SOUND(TESSound::pFootSounds[0], 0x212, "FootSoundDirt");
    GENERATE_DEFAULT_SOUND(TESSound::pFootSounds[2], 0x22B, "FSTMetal");
    GENERATE_DEFAULT_SOUND(TESSound::pFootSounds[1], 0x213, "FootSoundGrass");
    GENERATE_DEFAULT_SOUND(TESSound::pFootSounds[3], 0x214, "FootSoundStone");
    GENERATE_DEFAULT_SOUND(TESSound::pFootSounds[4], 0x215, "FootSoundWater");
    GENERATE_DEFAULT_SOUND(TESSound::pFootSounds[5], 0x216, "FootSoundWood");
    GENERATE_DEFAULT_SOUND(TESSound::pFootSounds[6], 0x21F, "FSTSnow");
    GENERATE_DEFAULT_SOUND(TESSound::pFootSounds[7], 0x217, "FootSoundHeavyArmor");
    GENERATE_DEFAULT_SOUND(TESSound::pFootSounds[8], 0x218, "FootSoundLightArmor");
    GENERATE_DEFAULT_SOUND(TESSound::pFootSounds[23], 0x229, "FSTArmorHeavySneak");
    GENERATE_DEFAULT_SOUND(TESSound::pFootSounds[24], 0x228, "FSTArmorLightSneak");
    GENERATE_DEFAULT_SOUND(TESSound::pFootSounds[9], 0x219, "FootSoundEarthLand");
    GENERATE_DEFAULT_SOUND(TESSound::pFootSounds[10], 0x21A, "FootSoundGrassLand");
    GENERATE_DEFAULT_SOUND(TESSound::pFootSounds[11], 0x21B, "FootSoundMetalLand");
    GENERATE_DEFAULT_SOUND(TESSound::pFootSounds[12], 0x21C, "FootSoundStoneLand");
    GENERATE_DEFAULT_SOUND(TESSound::pFootSounds[13], 0x21D, "FootSoundWaterLand");
    GENERATE_DEFAULT_SOUND(TESSound::pFootSounds[14], 0x21E, "FootSoundWoodLand");
    GENERATE_DEFAULT_SOUND(TESSound::pFootSounds[15], 0x220, "FSTSnowLand");
    GENERATE_DEFAULT_SOUND(TESSound::pFootSounds[16], 0x221, "FSTEarthSneak");
    GENERATE_DEFAULT_SOUND(TESSound::pFootSounds[17], 0x222, "FSTGrassSneak");
    GENERATE_DEFAULT_SOUND(TESSound::pFootSounds[18], 0x223, "FSTMetalSneak");
    GENERATE_DEFAULT_SOUND(TESSound::pFootSounds[19], 0x225, "FSTStoneSneak");
    GENERATE_DEFAULT_SOUND(TESSound::pFootSounds[20], 0x226, "FSTWaterSneak");
    GENERATE_DEFAULT_SOUND(TESSound::pFootSounds[21], 0x227, "FSTWoodSneak");
    GENERATE_DEFAULT_SOUND(TESSound::pFootSounds[22], 0x224, "FSTSnowSneak");
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 F0x0068F970 XB1.2.1 ? PC1.2 F0x0060CEB0 PC1.1 F0x004C06E0 PC1.0 F0x00465800 XB1.0 ?.
void TESSound::UnClone3D(TESObjectREFR* pRequester)
{
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 F0x004943A0 XB1.2.1 ? PC1.2 F0x0060CE30 PC1.1 F0x007C4820 PC1.0 F0x007B5DF0 XB1.0 ?.
NiAVObject* TESSound::Clone3D(TESObjectREFR* apRequester)
{
    return 0;
}

// Game settings defined in this file.
// INIT PC1.2.1 0x009E3A80 XB1.2.1 0x829E5370 PC1.2 0x009E37A0 PC1.1 0x009AF9B0 PC1.0 0x009A3490 XB1.0 ?.
// DEST PC1.2.1 0x00A1C120 XB1.2.1 0x82A196D8 PC1.2 0x00A1BE40 PC1.1 0x009F2110 PC1.0 0x009E0A90 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3627C XB1.2.1 ? PC1.2 0x00B3627C PC1.1 0x00AF425C PC1.0 0x00ADBADC XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fCombatSoundWeaponPct("fCombatSoundWeaponPct", 0.85f);

// INIT PC1.2.1 0x009E3AB0 XB1.2.1 0x829E53B0 PC1.2 0x009E37D0 PC1.1 0x009AF9D0 PC1.0 0x009A34B0 XB1.0 ?.
// DEST PC1.2.1 0x00A1C130 XB1.2.1 0x82A196E8 PC1.2 0x00A1BE50 PC1.1 0x009F2120 PC1.0 0x009E0AA0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B36284 XB1.2.1 ? PC1.2 0x00B36284 PC1.1 0x00AF4244 PC1.0 0x00ADBAD4 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fCombatSoundArmorPct("fCombatSoundArmorPct", 0.9f);

// INIT PC1.2.1 0x009E3AE0 XB1.2.1 0x829E53F0 PC1.2 0x009E3800 PC1.1 0x009AF9F0 PC1.0 0x009A34D0 XB1.0 ?.
// DEST PC1.2.1 0x00A1C140 XB1.2.1 0x82A196F8 PC1.2 0x00A1BE60 PC1.1 0x009F2130 PC1.0 0x009E0AB0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3628C XB1.2.1 ? PC1.2 0x00B3628C PC1.1 0x00AF423C PC1.0 0x00ADBAE4 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fCombatSoundFleshPct("fCombatSoundFleshPct", 0.8f);

// Name src: inferred.
// FUNCTION PC1.2.1 0x00517DD0 XB1.2.1 ? PC1.2 0x00518030 PC1.1 0x0050D0F0 PC1.0 0x0050D590 XB1.0 ?.
float GetCombatSoundWeaponPct()
{
    return fCombatSoundWeaponPct.uValue.f;
}

// Name src: inferred.
// FUNCTION PC1.2.1 0x00517DE0 XB1.2.1 ? PC1.2 0x00518040 PC1.1 0x0050D100 PC1.0 0x0050D5A0 XB1.0 ?.
float GetCombatSoundArmorPct()
{
    return fCombatSoundArmorPct.uValue.f;
}

// Name src: inferred.
// FUNCTION PC1.2.1 0x00517DF0 XB1.2.1 ? PC1.2 0x00518050 PC1.1 0x0050D110 PC1.0 0x0050D5B0 XB1.0 ?.
float GetCombatSoundFleshPct()
{
    return fCombatSoundFleshPct.uValue.f;
}
