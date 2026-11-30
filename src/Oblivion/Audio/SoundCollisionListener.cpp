// File src: OR PDB (W:/Altar/Oblivion/Sources/Oblivion/Audio/SoundCollisionListener.cpp).
#include "BSHavok/bhkConvert.h"
#include "BSHavok/bhkCollisionFilter.h"
#include <hkcollide/agent/hkCollidable.h>
#include <hkdynamics/collide/hkCollisionListener.h>
#include <hkdynamics/world/hkWorldObject.h>
#include <hkdynamics/entity/hkRigidBody.h>
#include <hkmath/basetypes/hkContactPoint.h>
#include <hkmath/basetypes/hkContactPointMaterial.h>
#include "Oblivion/Audio/ImpactMixer.h"
#include "Oblivion/Audio/SoundCollisionListener.h"
#include "TESShared/Havok/XBlendSettings.h"
#include "TESShared/Settings/XRegSetting.h"
#include "TESShared/Settings/XINISetting.h"
#include "TESShared/Settings/Setting.h"
#include "TESShared/Havok/TEShavokUtilities.h"

// ---- settings this TU defines (OR PDB; initializer order) ----
// INIT PC1.2.1 0x009FFCF0 XB1.2.1 ? PC1.2 0x009FFA10 PC1.1 0x009D8270 PC1.0 0x009C71A0 XB1.0 ?.
// DEST PC1.2.1 0x00A26740 XB1.2.1 ? PC1.2 0x00A26460 PC1.1 0x009FA3F0 PC1.0 0x009E8D80 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B23C50 XB1.2.1 ? PC1.2 0x00B23C50 PC1.1 0x00B00220 PC1.0 0x00AE66C8 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> fMinSoundVel("fMinSoundVel:Audio", 1e+01f);

// FUNCTION PC1.2.1 0x00405AA0 XB1.2.1 0x8211B930 PC1.2 0x00405A50 PC1.1 0x00405410 PC1.0 0x004056B0 XB1.0 ?.

class TESObjectREFR;
class hkVector4;
class NiPoint3;

// GLOBAL PC1.2.1 0x00B23C50 XB1.2.1 ? PC1.2 0x00B23C50 PC1.1 0x00B00220 PC1.0 0x00AE66C8 XB1.0 ?. Name src: OR PDB
extern SettingT<INISettingCollection> fMinSoundVel;

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x006B4630 XB1.2.1 0x82470718 PC1.2 0x006B4010 PC1.1 0x0069B5B0 PC1.0 0x0069B520 XB1.0 ?.
void SoundCollisionListener::contactPointAddedCallback(hkContactPointAddedEvent& arEvent)
{
    bhkBackfaceCollisionListener::contactPointAddedCallback(arEvent);
    if (arEvent.m_status)
        return;
    ImpactMixer::COLLISION_SOUND soundInfo;
    soundInfo.fVelocity = arEvent.m_projectedVelocity * 6.999040126800537f;
#if OBLIVION_VERSION < OBLIVION_1_2_0214
    const hkCdBody& bodyA = arEvent.m_bodyA;
#endif
    const hkCollidable* rootA = arEvent.m_bodyA.getRootCollidable();
    const hkCollidable* rootB = arEvent.m_bodyB.getRootCollidable();
    if (!(soundInfo.fVelocity >= fMinSoundVel.uValue.f) || !(soundInfo.fVelocity >= 5.0f))
        return;
    UInt32 ifa = rootA->getCollisionFilterInfo();
    UInt32 ifb = rootB->getCollisionFilterInfo();
    if (!((ifb ^ ifa) & 0xFFFF0000))
    {
        if (CFilter(ifa).GetLayer() == L_BIPED)
            return;
    }
    else if (CFilter(ifa).GetLayer() == L_BIPED)
    {
        if ((ifa & 0x1F00) == 0x1100)
            return;
    }
    else if (CFilter(ifb).GetLayer() == L_BIPED && (ifb & 0x1F00) == 0x1100)
    {
        return;
    }
    HK2NI(&soundInfo.Location, (hkVector4*)&arEvent.m_contactPoint->getPosition());
    if (arEvent.m_contactPointMaterial)
        soundInfo.fFriction = (SInt32)arEvent.m_contactPointMaterial->m_friction * 0.00390625f;
    else
        soundInfo.fFriction = 0.3f;
#if OBLIVION_VERSION < OBLIVION_1_2_0214
    soundInfo.cMaterialType1 = (SInt8)TESHavokUtilities::GetMaterial(bodyA, soundInfo.Location);
#else
    soundInfo.cMaterialType1 = (SInt8)TESHavokUtilities::GetMaterial(arEvent.m_bodyA, soundInfo.Location);
#endif
    SInt8 layerB = (SInt8)TESHavokUtilities::GetMaterial(arEvent.m_bodyB, soundInfo.Location);
    soundInfo.cMaterialType2 = layerB;
    soundInfo.pBody1 = 0;
    soundInfo.pBody2 = 0;
    if (rootA->getType() == 1)
    {
        hkWorldObject* owner = hkGetRigidBody(rootA);
        if (owner)
            soundInfo.pBody1 = (bhkRigidBody*)owner->getUserData();
    }
    if (rootB->getType() == 1)
    {
        hkWorldObject* owner = hkGetRigidBody(rootB);
        if (owner)
            soundInfo.pBody2 = (bhkRigidBody*)owner->getUserData();
    }
    soundInfo.iID = (soundInfo.cMaterialType1 + 1) * (layerB + 1);
    ImpactMixer::PlayCollisionSound(soundInfo);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 F0x006E7260 XB1.2.1 ? PC1.2 F0x008FF610 PC1.1 F0x0079E6B0 PC1.0 F0x0068F0D0 XB1.0 ?.
void SoundCollisionListener::contactPointConfirmedCallback(hkContactPointConfirmedEvent& arEvent)
{
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 F0x0068F970 XB1.2.1 ? PC1.2 F0x0060CEB0 PC1.1 F0x004C06E0 PC1.0 F0x00465800 XB1.0 ?.
void SoundCollisionListener::contactPointRemovedCallback(hkContactPointRemovedEvent& arEvent)
{
}
