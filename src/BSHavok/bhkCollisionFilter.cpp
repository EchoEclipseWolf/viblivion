// File src: OR PDB (W:/Altar/Oblivion/Sources/BSHavok/bhkCollisionFilter.cpp).
#include "BSHavok/bhkCollisionFilter.h"
#include <hkcollide/shape/collection/hkShapeCollection.h>
#include <hkcollide/shape/hkShapeRayCastInput.h>
#include <intrin.h>
#include "Oblivion/AI/MobileObject.h"
#include <string.h>
#include "BSHavok/bhkShape.h"
#include "BSHavok/bhkWorldObject.h"
#include "BSHavok/bhkPhantom.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiColor.h"
#include <hkbase/memory/hkMemory.h>
#include <hkbase/memory/hkThreadMemory.h>
#include <hkcollide/agent/hkCollidable.h>
#include <hkcollide/shape/hkShape.h>
#include <hkdynamics/common/hkProperty.h>
#include <hkdynamics/entity/hkRigidBody.h>
#include <hkdynamics/phantom/hkShapePhantom.h>
#include <hkdynamics/world/hkWorldObject.h>
#include "BSHavok/bhkConstraint.h"
#include "BSHavok/bhkSerializable.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiViewerStrings.h"
#include "Types.h"
#include <xmmintrin.h>

// GLOBAL PC1.2.1 0x00B2EB3C XB1.2.1 0x82A50F78 PC1.2 0x00B24954 PC1.1 0x00AE6488 PC1.0 0x00AD0E78 XB1.0 ?. Name src: OR PDB
UInt32 bhkCollisionFilter::iNextGroup = 10;

// Collision layer names.
// GLOBAL PC1.2.1 0x00B2EB40 XB1.2.1 ? PC1.2 0x00B24958 PC1.1 0x00AE6490 PC1.0 0x00AD0E80 XB1.0 ?. Name src: OR PDB
char* bhkCollisionFilter::pLayerNameA[64] = { "UNIDENTIFIED", "STATIC", "ANIMSTATIC", "TRANSPARENT", "CLUTTER", "WEAPON", "PROJECTILE", "SPELL", "BIPED", "TREES", "PROPS", "WATER", "TRIGGER", "TERRAIN", "TRAP", "NONCOLLIDABLE", "CLOUDTRAP", "GROUND", "PORTAL", "STAIRS", "CHARCONTROLLER", "AVOIDBOX", "?", "?", "CAMERAPICK", "ITEMPICK", "LINEOFSIGHT", "PATHPICK", "CUSTOMPICK1", "CUSTOMPICK2", "SPELLEXPLOSION", "DROPPINGPICK", "OTHER", "HEAD", "BODY", "SPINE1", "SPINE2", "LUPPERARM", "LFOREARM", "LHAND", "LTHIGH", "LCALF", "LFOOT", "RUPPERARM", "RFOREARM", "RHAND", "RTHIGH", "RCALF", "RFOOT", "TAIL", "SIDEWEAPON", "SHIELD", "QUIVER", "BACKWEAPON", "WEAPON", "PONYTAIL", "WING", 0, 0, 0, 0, 0, 0, 0 };

// Biped part names.
// GLOBAL PC1.2.1 0x00B2EBC0 XB1.2.1 ? PC1.2 0x00B249D8 PC1.1 0x00AE6510 PC1.0 0x00AD0F00 XB1.0 ?. Name src: OR PDB
char* bhkCollisionFilter::pBipPartNameA[32] = { "OTHER", "HEAD", "BODY", "SPINE1", "SPINE2", "LUPPERARM", "LFOREARM", "LHAND", "LTHIGH", "LCALF", "LFOOT", "RUPPERARM", "RFOREARM", "RHAND", "RTHIGH", "RCALF", "RFOOT", "TAIL", "SIDEWEAPON", "SHIELD", "QUIVER", "BACKWEAPON", "WEAPON", "PONYTAIL", "WING", 0, 0, 0, 0, 0, 0, 0 };

// FUNCTION PC1.2.1 0x0088A5E0 XB1.2.1 ? PC1.2 0x006E2A30 PC1.1 0x006F52E0 PC1.0 F0x008144E0 XB1.0 ?.
// FUNCTION PC1.2.1 0x0088A5C0 XB1.2.1 ? PC1.2 0x006E2A10 PC1.1 0x006F52D0 PC1.0 F0x006F54B0 XB1.0 ?.
// FUNCTION PC1.2.1 0x0088A5D0 XB1.2.1 ? PC1.2 0x006E2A20 PC1.1 0x006F52C0 PC1.0 F0x006F54A0 XB1.0 ?.

// FUNCTION PC1.2.1 0x0088A570 XB1.2.1 ? PC1.2 0x006E29C0 PC1.1 0x006F5270 PC1.0 0x006F5450 XB1.0 ?.
bhkCollisionFilter::bhkCollisionFilter()
{
}

// Collision masks per layer, one bit per other layer.
// GLOBAL PC1.2.1 0x00BA7DB0 XB1.2.1 ? PC1.2 0x00B9C7B0 PC1.1 0x00B63288 PC1.0 0x00B49608 XB1.0 ?. Name src: OR PDB
UInt32 bhkCollisionFilter::iLayerFlagA[32];
// Collision masks per sub-layer for ragdoll bones.
// GLOBAL PC1.2.1 0x00BA7E30 XB1.2.1 ? PC1.2 0x00B9C830 PC1.1 0x00B63308 PC1.0 0x00B49688 XB1.0 ?. Name src: OR PDB
UInt32 bhkCollisionFilter::iPartFlagA[32];

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void bhkCollisionFilter::SetPartCollision(BIPED_PART aeA, BIPED_PART aeB, bool abSet)
{
    if (abSet)
    {
        bhkCollisionFilter::iPartFlagA[aeA] |= 1 << aeB;
        bhkCollisionFilter::iPartFlagA[aeB] |= 1 << aeA;
    }
    else
    {
        bhkCollisionFilter::iPartFlagA[aeA] &= ~(1 << aeB);
        bhkCollisionFilter::iPartFlagA[aeB] &= ~(1 << aeA);
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x008A7F20 XB1.2.1 0x827B1CF0 PC1.2 0x007002B0 PC1.1 0x0074A1B0 PC1.0 0x0074A250 XB1.0 ?.
void bhkCollisionFilter::SetLayerCollision(COL_LAYER aeA, COL_LAYER aeB, bool abSet)
{
    if (abSet)
    {
        bhkCollisionFilter::iLayerFlagA[aeA] |= 1 << aeB;
        bhkCollisionFilter::iLayerFlagA[aeB] |= 1 << aeA;
    }
    else
    {
        bhkCollisionFilter::iLayerFlagA[aeA] &= ~(1 << aeB);
        bhkCollisionFilter::iLayerFlagA[aeB] &= ~(1 << aeA);
    }
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x008A7F70 XB1.2.1 ? PC1.2 0x00700300 PC1.1 0x0074A220 PC1.0 0x0074A2C0 XB1.0 ?.
bool bhkCollisionFilter::IsCollisionEnabled(CFilter aInfoA, CFilter aInfoB)
{
    UInt32 ilayerA = aInfoA.GetLayer();
    if (ilayerA != 0x1D)
    {
        if (aInfoB.QNoCollision() || aInfoA.QNoCollision())
            return false;
    }
    if (!aInfoB.GetGroup() || !aInfoA.GetGroup())
        return true;
    UInt32 isystemGroup = (aInfoA.iFilter ^ aInfoB.iFilter) & 0xFFFF0000;
    UInt32 ilayerB = aInfoB.GetLayer();
    if (ilayerA == 8 && ilayerB == 8)
    {
        if (isystemGroup)
            return true;
    }
    else if (isystemGroup)
        return (bhkCollisionFilter::iLayerFlagA[ilayerA] & (1 << ilayerB)) != 0;
    else if (aInfoA.iFilter & aInfoB.iFilter & 0x8000)
    {
        if (!(bhkCollisionFilter::iLayerFlagA[ilayerA] & (1 << ilayerB)))
            return false;
        UInt32 ipartA = aInfoA.GetPart();
        UInt32 ipartB = aInfoB.GetPart();
        return abs((int)(ipartA - ipartB)) != 1;
    }
    if (ilayerA == 8 && ilayerB == 8)
        return (bhkCollisionFilter::iPartFlagA[aInfoA.GetPart()] & (1 << aInfoB.GetPart())) != 0;
    return false;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008A8060 XB1.2.1 ? PC1.2 0x007003F0 PC1.1 0x0074A320 PC1.0 0x0074A3C0 XB1.0 ?.
hkBool bhkCollisionFilter::isCollisionEnabled(const hkCollidable& arA, const hkCollidable& arB) const
{
    CFilter kA(arA.getCollisionFilterInfo());
    UInt32 uiB = arB.getCollisionFilterInfo();
    CFilter kCopy;
    kCopy = kA;
    return IsCollisionEnabled(kCopy, CFilter(uiB));
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x008A8090 XB1.2.1 ? PC1.2 0x00700420 PC1.1 0x0074A350 PC1.0 0x0074A3F0 XB1.0 ?.
hkBool bhkCollisionFilter::isCollisionEnabled(const hkCollisionInput& arInput, const hkCdBody& arBodyA, const hkCdBody& arBodyB, const hkShapeCollection& arCollection, unsigned int aKey) const
{
    return IsCollisionEnabled(CFilter(arBodyA.getRootCollidable()->getCollisionFilterInfo()), CFilter(arBodyB.getRootCollidable()->getCollisionFilterInfo()));
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008A8110 XB1.2.1 ? PC1.2 0x007004A0 PC1.1 0x0074A3D0 PC1.0 0x0074A470 XB1.0 ?.
hkBool bhkCollisionFilter::isCollisionEnabled(const hkWorldRayCastInput& arInput, const hkCollidable& arCollidable) const
{
    return IsCollisionEnabled(CFilter(arInput.m_filterInfo), CFilter(arCollidable.getCollisionFilterInfo()));
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x008A80E0 XB1.2.1 ? PC1.2 0x00700470 PC1.1 0x0074A3A0 PC1.0 0x0074A440 XB1.0 ?.
hkBool bhkCollisionFilter::isCollisionEnabled(const hkShapeRayCastInput& arInput, const hkShapeCollection& arCollection, UInt32 aKey) const
{
    return IsCollisionEnabled(CFilter(arInput.m_filterInfo), CFilter(arCollection.getCollisionFilterInfo(aKey)));
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x008A8140 XB1.2.1 0x827B27E8 PC1.2 0x007004D0 PC1.1 0x0074A400 PC1.0 0x0074A4A0 XB1.0 ?.
void bhkCollisionFilter::GetDebugColor(CFilter aiFilter, NiColor& arColor)
{
    switch (aiFilter.iFilter & 0x3F)
    {
    case 1:
        arColor = NiColor(1.0f, 0.0f, 0.0f);
        break;
    case 2:
    case 10:
        arColor = NiColor(0.9f, 0.24f, 0.92f);
        break;
    case 3:
        arColor = NiColor(0.96f, 0.8f, 0.8f);
        break;
    case 4:
        arColor = NiColor(0.27f, 0.41f, 0.94f);
        break;
    case 5:
        arColor = NiColor(0.85f, 0.61f, 0.16f);
        break;
    case 6:
        arColor = NiColor(0.9f, 0.73f, 0.42f);
        break;
    case 7:
        arColor = NiColor(0.23f, 0.97f, 0.9f);
        break;
    case 8:
        arColor = NiColor(0.0f, 1.0f, 0.0f);
        break;
    case 9:
        arColor = NiColor(0.8f, 0.62f, 0.45f);
        break;
    case 11:
        arColor = NiColor(0.51f, 0.98f, 0.98f);
        break;
    case 12:
    case 14:
        arColor = NiColor(0.73f, 0.76f, 0.75f);
        break;
    case 16:
        arColor = NiColor(0.73f, 0.78f, 0.7f);
        break;
    case 13:
    case 17:
        arColor = NiColor(0.96f, 0.97f, 0.52f);
        break;
    case 18:
        arColor = NiColor(0.0f, 0.7f, 0.0f);
        break;
    case 20:
        arColor = NiColor(1.0f, 1.0f, 0.0f);
        break;
    case 21:
        arColor = NiColor(1.0f, 0.8f, 0.0f);
        break;
    default:
        arColor = NiColor::WHITE;
        break;
    }
}

// Layer groups used by the ragdoll pose code.
// GLOBAL PC1.2.1 0x00BA7EB0 XB1.2.1 ? PC1.2 0x00B9C8B0 PC1.1 0x00B63388 PC1.0 0x00B49708 XB1.0 ?. Name src: OR PDB
UInt32 bhkCollisionFilter::iLayerGroupA[32];

// Builds the default layer tables: every layer pair collides except the listed ones, the listed ragdoll part pairs collide, and the biped, character
// controller and body part layers get their groups.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008A83C0 XB1.2.1 ? PC1.2 0x00700750 PC1.1 0x0074A670 PC1.0 0x0074A710 XB1.0 ?.
void bhkCollisionFilter::InitFlags()
{
    memset(bhkCollisionFilter::iPartFlagA, 0, sizeof(bhkCollisionFilter::iPartFlagA));
    memset(bhkCollisionFilter::iLayerFlagA, 0xFF, sizeof(bhkCollisionFilter::iLayerFlagA));
    memset(iLayerGroupA, 0, sizeof(iLayerGroupA));
    SetPartCollision(P_HEAD, P_LFOREARM, true);
    SetPartCollision(P_HEAD, P_RFOREARM, true);
    SetPartCollision(P_HEAD, P_LHAND, true);
    SetPartCollision(P_HEAD, P_RHAND, true);
    SetPartCollision(P_HEAD, P_TAIL, true);
    SetPartCollision(P_BODY, P_LFOREARM, true);
    SetPartCollision(P_BODY, P_RFOREARM, true);
    SetPartCollision(P_BODY, P_LHAND, true);
    SetPartCollision(P_BODY, P_RHAND, true);
    SetPartCollision(P_SPINE1, P_LFOREARM, true);
    SetPartCollision(P_SPINE1, P_RFOREARM, true);
    SetPartCollision(P_SPINE1, P_LHAND, true);
    SetPartCollision(P_SPINE1, P_RHAND, true);
    SetPartCollision(P_SPINE2, P_LFOREARM, true);
    SetPartCollision(P_SPINE2, P_RFOREARM, true);
    SetPartCollision(P_SPINE2, P_LHAND, true);
    SetPartCollision(P_SPINE2, P_RHAND, true);
    SetPartCollision(P_SPINE2, P_TAIL, true);
    SetPartCollision(P_LUPPERARM, P_RFOREARM, true);
    SetPartCollision(P_LFOREARM, P_RFOREARM, true);
    SetPartCollision(P_RHAND, P_LUPPERARM, true);
    SetPartCollision(P_LFOREARM, P_RHAND, true);
    SetPartCollision(P_LFOREARM, P_TAIL, true);
    SetPartCollision(P_LFOREARM, P_LTHIGH, true);
    SetPartCollision(P_RTHIGH, P_LFOREARM, true);
    SetPartCollision(P_LHAND, P_RHAND, true);
    SetPartCollision(P_SHIELD, P_RHAND, true);
    SetPartCollision(P_LHAND, P_LTHIGH, true);
    SetPartCollision(P_LTHIGH, P_SHIELD, true);
    SetPartCollision(P_RTHIGH, P_LHAND, true);
    SetPartCollision(P_LCALF, P_LHAND, true);
    SetPartCollision(P_RCALF, P_LHAND, true);
    SetPartCollision(P_LFOOT, P_LHAND, true);
    SetPartCollision(P_RFOOT, P_LHAND, true);
    SetPartCollision(P_SHIELD, P_RTHIGH, true);
    SetPartCollision(P_LCALF, P_SHIELD, true);
    SetPartCollision(P_RCALF, P_SHIELD, true);
    SetPartCollision(P_LFOOT, P_SHIELD, true);
    SetPartCollision(P_LCALF, P_RCALF, true);
    SetPartCollision(P_RFOOT, P_SHIELD, true);
    SetPartCollision(P_SHIELD, P_WEAPON, true);
    SetPartCollision(P_RTHIGH, P_LTHIGH, true);
    SetPartCollision(P_LCALF, P_RTHIGH, true);
    SetPartCollision(P_LFOOT, P_RTHIGH, true);
    SetPartCollision(P_RCALF, P_LFOOT, true);
    SetPartCollision(P_RUPPERARM, P_LFOREARM, true);
    SetPartCollision(P_RUPPERARM, P_LHAND, true);
    SetPartCollision(P_RFOREARM, P_LFOREARM, true);
    SetPartCollision(P_RFOREARM, P_LHAND, true);
    SetPartCollision(P_TAIL, P_RFOREARM, true);
    SetPartCollision(P_RTHIGH, P_RFOREARM, true);
    SetPartCollision(P_LTHIGH, P_RFOREARM, true);
    SetPartCollision(P_RHAND, P_LTHIGH, true);
    SetPartCollision(P_RHAND, P_RTHIGH, true);
    SetPartCollision(P_LCALF, P_RHAND, true);
    SetPartCollision(P_RCALF, P_RHAND, true);
    SetPartCollision(P_LFOOT, P_RHAND, true);
    SetPartCollision(P_RFOOT, P_RHAND, true);
    SetPartCollision(P_WEAPON, P_LFOREARM, true);
    SetPartCollision(P_LUPPERARM, P_WEAPON, true);
    SetPartCollision(P_SPINE2, P_WEAPON, true);
    SetPartCollision(P_SPINE1, P_WEAPON, true);
    SetPartCollision(P_BODY, P_WEAPON, true);
    SetPartCollision(P_LHAND, P_WEAPON, true);
    SetPartCollision(P_WING, P_LHAND, true);
    SetPartCollision(P_WING, P_LUPPERARM, true);
    SetPartCollision(P_WING, P_LFOREARM, true);
    SetPartCollision(P_WING, P_RHAND, true);
    SetPartCollision(P_WING, P_RUPPERARM, true);
    SetPartCollision(P_WING, P_RFOREARM, true);
    SetPartCollision(P_WING, P_HEAD, true);
    SetPartCollision(P_WING, P_SPINE2, true);
    SetPartCollision(P_WING, P_SPINE1, true);
    SetPartCollision(P_WING, P_BODY, true);
    SetPartCollision(P_WEAPON, P_LTHIGH, true);
    SetPartCollision(P_RTHIGH, P_WEAPON, true);
    SetPartCollision(P_LCALF, P_WEAPON, true);
    SetPartCollision(P_RCALF, P_WEAPON, true);
    SetPartCollision(P_LFOOT, P_WEAPON, true);
    SetPartCollision(P_RFOOT, P_WEAPON, true);
    SetPartCollision(P_RCALF, P_LTHIGH, true);
    SetPartCollision(P_RFOOT, P_LTHIGH, true);
    SetPartCollision(P_RFOOT, P_LCALF, true);
    SetPartCollision(P_LTHIGH, P_SIDEWEAPON, true);
    SetPartCollision(P_SIDEWEAPON, P_LCALF, true);
    SetPartCollision(P_SIDEWEAPON, P_LFOOT, true);
    SetPartCollision(P_WING, P_LTHIGH, true);
    SetPartCollision(P_WING, P_LCALF, true);
    SetPartCollision(P_WING, P_LFOOT, true);
    SetPartCollision(P_WING, P_RTHIGH, true);
    SetPartCollision(P_WING, P_RCALF, true);
    SetPartCollision(P_WING, P_RFOOT, true);
    SetPartCollision(P_WING, P_SIDEWEAPON, true);
    SetPartCollision(P_WING, P_SHIELD, true);
    SetPartCollision(P_WEAPON, P_WING, true);
    SetPartCollision(P_PONYTAIL, P_WING, true);
    SetPartCollision(P_TAIL, P_WING, true);
    SetLayerCollision(L_PORTAL, L_STATIC, false);
    SetLayerCollision(L_PORTAL, L_STAIRS, false);
    SetLayerCollision(L_PORTAL, L_ANIMSTATIC, false);
    SetLayerCollision(L_PORTAL, L_TRANSPARENT, false);
    SetLayerCollision(L_PORTAL, L_CLUTTER, false);
    SetLayerCollision(L_PORTAL, L_WEAPON, false);
    SetLayerCollision(L_PORTAL, L_PROJECTILE, false);
    SetLayerCollision(L_PORTAL, L_SPELL, false);
    SetLayerCollision(L_BIPED, L_CHARCONTROLLER, false);
    SetLayerCollision(L_BIPED, L_PORTAL, false);
    SetLayerCollision(L_PORTAL, L_TREES, false);
    SetLayerCollision(L_PORTAL, L_PROPS, false);
    SetLayerCollision(L_PORTAL, L_WATER, false);
    SetLayerCollision(L_PORTAL, L_TRIGGER, false);
    SetLayerCollision(L_PORTAL, L_TERRAIN, false);
    SetLayerCollision(L_PORTAL, L_TRAP, false);
    SetLayerCollision(L_PORTAL, L_NONCOLLIDABLE, false);
    SetLayerCollision(L_PORTAL, L_GROUND, false);
    SetLayerCollision(L_CLOUDTRAP, L_PORTAL, false);
    SetLayerCollision(L_STATIC, L_NONCOLLIDABLE, false);
    SetLayerCollision(L_STAIRS, L_NONCOLLIDABLE, false);
    SetLayerCollision(L_PORTAL, L_PORTAL, false);
    SetLayerCollision(L_PORTAL, L_CHARCONTROLLER, false);
    SetLayerCollision(L_PORTAL, L_AVOIDBOX, false);
    SetLayerCollision(L_CAMERA, L_PORTAL, false);
    SetLayerCollision(L_PORTAL, L_LOS, false);
    SetLayerCollision(L_PORTAL, L_PATHINGPICK, false);
    SetLayerCollision(L_CUSTOMPICK1, L_PORTAL, false);
    SetLayerCollision(L_CUSTOMPICK2, L_PORTAL, false);
    SetLayerCollision(L_PORTAL, L_SPELLEXPLOSION, false);
    SetLayerCollision(L_NONCOLLIDABLE, L_ANIMSTATIC, false);
    SetLayerCollision(L_NONCOLLIDABLE, L_TRANSPARENT, false);
    SetLayerCollision(L_NONCOLLIDABLE, L_CLUTTER, false);
    SetLayerCollision(L_NONCOLLIDABLE, L_WEAPON, false);
    SetLayerCollision(L_NONCOLLIDABLE, L_PROJECTILE, false);
    SetLayerCollision(L_NONCOLLIDABLE, L_SPELL, false);
    SetLayerCollision(L_NONCOLLIDABLE, L_BIPED, false);
    SetLayerCollision(L_NONCOLLIDABLE, L_TREES, false);
    SetLayerCollision(L_NONCOLLIDABLE, L_PROPS, false);
    SetLayerCollision(L_NONCOLLIDABLE, L_WATER, false);
    SetLayerCollision(L_NONCOLLIDABLE, L_TRIGGER, false);
    SetLayerCollision(L_NONCOLLIDABLE, L_TERRAIN, false);
    SetLayerCollision(L_TRAP, L_NONCOLLIDABLE, false);
    SetLayerCollision(L_NONCOLLIDABLE, L_NONCOLLIDABLE, false);
    SetLayerCollision(L_GROUND, L_NONCOLLIDABLE, false);
    SetLayerCollision(L_CLOUDTRAP, L_NONCOLLIDABLE, false);
    SetLayerCollision(L_CHARCONTROLLER, L_NONCOLLIDABLE, false);
    SetLayerCollision(L_NONCOLLIDABLE, L_AVOIDBOX, false);
    SetLayerCollision(L_CAMERA, L_NONCOLLIDABLE, false);
    SetLayerCollision(L_CAMERA, L_SPELL, false);
    SetLayerCollision(L_ITEMPICKER, L_SPELL, false);
    SetLayerCollision(L_LOS, L_NONCOLLIDABLE, false);
    SetLayerCollision(L_TRANSPARENT, L_LOS, false);
    SetLayerCollision(L_SPELL, L_LOS, false);
    SetLayerCollision(L_PATHINGPICK, L_NONCOLLIDABLE, false);
    SetLayerCollision(L_CUSTOMPICK1, L_NONCOLLIDABLE, false);
    SetLayerCollision(L_CUSTOMPICK2, L_NONCOLLIDABLE, false);
    SetLayerCollision(L_PATHINGPICK, L_AVOIDBOX, false);
    SetLayerCollision(L_CLUTTER, L_PATHINGPICK, false);
    SetLayerCollision(L_WEAPON, L_PATHINGPICK, false);
    SetLayerCollision(L_PROJECTILE, L_PATHINGPICK, false);
    SetLayerCollision(L_SPELL, L_PATHINGPICK, false);
    SetLayerCollision(L_CAMERA, L_TRIGGER, false);
    SetLayerCollision(L_CAMERA, L_CAMERA, false);
    SetLayerCollision(L_ITEMPICKER, L_TRIGGER, false);
    SetLayerCollision(L_WATER, L_ITEMPICKER, false);
    SetLayerCollision(L_WATER, L_LOS, false);
    SetLayerCollision(L_LOS, L_TRIGGER, false);
    SetLayerCollision(L_CHARCONTROLLER, L_LOS, false);
    SetLayerCollision(L_NONCOLLIDABLE, L_SPELLEXPLOSION, false);
    SetLayerCollision(L_PATHINGPICK, L_BIPED, false);
    SetLayerCollision(L_AVOIDBOX, L_STATIC, false);
    SetLayerCollision(L_AVOIDBOX, L_AVOIDBOX, false);
    SetLayerCollision(L_AVOIDBOX, L_CLUTTER, false);
    SetLayerCollision(L_AVOIDBOX, L_WEAPON, false);
    SetLayerCollision(L_AVOIDBOX, L_PROJECTILE, false);
    SetLayerCollision(L_AVOIDBOX, L_SPELL, false);
    SetLayerCollision(L_AVOIDBOX, L_BIPED, false);
    SetLayerCollision(L_TREES, L_AVOIDBOX, false);
    SetLayerCollision(L_CHARCONTROLLER, L_PATHINGPICK, false);
    SetLayerCollision(L_PATHINGPICK, L_PROPS, false);
    SetLayerCollision(L_CAMERA, L_PATHINGPICK, false);
    SetLayerCollision(L_PROPS, L_AVOIDBOX, false);
    SetLayerCollision(L_WATER, L_AVOIDBOX, false);
    SetLayerCollision(L_TERRAIN, L_AVOIDBOX, false);
    SetLayerCollision(L_AVOIDBOX, L_NONCOLLIDABLE, false);
    SetLayerCollision(L_GROUND, L_AVOIDBOX, false);
    SetLayerCollision(L_PATHINGPICK, L_TRIGGER, false);
    SetLayerCollision(L_TRAP, L_PATHINGPICK, false);
    SetLayerCollision(L_CLOUDTRAP, L_PATHINGPICK, false);
    SetLayerCollision(L_SPELLEXPLOSION, L_PATHINGPICK, false);
    SetLayerCollision(L_ITEMPICKER, L_PATHINGPICK, false);
    SetLayerCollision(L_AVOIDBOX, L_STAIRS, false);
    SetLayerCollision(L_CAMERA, L_AVOIDBOX, false);
    SetLayerCollision(L_SPELLEXPLOSION, L_AVOIDBOX, false);
    SetLayerCollision(L_ITEMPICKER, L_AVOIDBOX, false);
    SetLayerCollision(L_SPELLEXPLOSION, L_STATIC, false);
    SetLayerCollision(L_SPELLEXPLOSION, L_STAIRS, false);
    SetLayerCollision(L_TRANSPARENT, L_SPELLEXPLOSION, false);
    SetLayerCollision(L_SPELLEXPLOSION, L_PROJECTILE, false);
    SetLayerCollision(L_SPELL, L_SPELLEXPLOSION, false);
    SetLayerCollision(L_TREES, L_SPELLEXPLOSION, false);
    SetLayerCollision(L_WATER, L_SPELLEXPLOSION, false);
    SetLayerCollision(L_TERRAIN, L_SPELLEXPLOSION, false);
    SetLayerCollision(L_GROUND, L_SPELLEXPLOSION, false);
    SetLayerCollision(L_CAMERA, L_SPELLEXPLOSION, false);
    SetLayerCollision(L_ITEMPICKER, L_SPELLEXPLOSION, false);
    SetLayerCollision(L_LOS, L_PATHINGPICK, false);
    SetLayerCollision(L_AVOIDBOX, L_LOS, false);
    SetLayerCollision(L_SPELLEXPLOSION, L_LOS, false);
    SetLayerCollision(L_SPELLEXPLOSION, L_CUSTOMPICK1, false);
    SetLayerCollision(L_TRIGGER, L_STATIC, false);
    SetLayerCollision(L_TRIGGER, L_STAIRS, false);
    SetLayerCollision(L_TRIGGER, L_ANIMSTATIC, false);
    SetLayerCollision(L_CUSTOMPICK2, L_SPELLEXPLOSION, false);
    SetLayerCollision(L_PATHINGPICK, L_SPELLEXPLOSION, false);
    SetLayerCollision(L_PROJECTILE, L_PROJECTILE, false);
    SetLayerCollision(L_SPELL, L_PROJECTILE, false);
    SetLayerCollision(L_PROJECTILE, L_CLOUDTRAP, false);
    SetLayerCollision(L_TRANSPARENT, L_PROJECTILE, false);
    SetLayerCollision(L_TRIGGER, L_TRANSPARENT, false);
    SetLayerCollision(L_TRIGGER, L_TREES, false);
    SetLayerCollision(L_TRIGGER, L_PROPS, false);
    SetLayerCollision(L_WATER, L_TRIGGER, false);
    SetLayerCollision(L_TRIGGER, L_TERRAIN, false);
    SetLayerCollision(L_CLOUDTRAP, L_TRIGGER, false);
    SetLayerCollision(L_SPELL, L_SPELL, false);
    SetLayerCollision(L_SPELL, L_CLOUDTRAP, false);
    SetLayerCollision(L_GROUND, L_TRIGGER, false);
    SetLayerCollision(L_SPELL, L_TRANSPARENT, false);
    SetLayerCollision(L_TRIGGER, L_PATHINGPICK, false);
    SetLayerCollision(L_DROPPINGPICK, L_TRIGGER, false);
    SetLayerCollision(L_DROPPINGPICK, L_CLUTTER, false);
    SetLayerCollision(L_DROPPINGPICK, L_PROJECTILE, false);
    SetLayerCollision(L_DROPPINGPICK, L_WEAPON, false);
    SetLayerCollision(L_TRIGGER, L_LOS, false);
    SetLayerCollision(L_ITEMPICKER, L_TRIGGER, false);
    SetLayerCollision(L_DROPPINGPICK, L_WATER, false);
    SetLayerCollision(L_DROPPINGPICK, L_AVOIDBOX, false);
    SetLayerCollision(L_PATHINGPICK, L_DROPPINGPICK, false);
    SetLayerCollision(L_CAMERA, L_DROPPINGPICK, false);
    SetLayerCollision(L_SPELLEXPLOSION, L_SPELLEXPLOSION, false);
    SetLayerCollision(L_SPELLEXPLOSION, L_DROPPINGPICK, false);
    SetLayerCollision(L_LOS, L_DROPPINGPICK, false);
    iLayerGroupA[13] = 2;
    iLayerGroupA[9] = 3;
    iLayerGroupA[11] = 4;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x008A9100 XB1.2.1 0x827B2C58 PC1.2 0x00701490 PC1.1 0x0074B600 PC1.0 0x0074B6A0 XB1.0 ?.
void CFilter::GetViewerStrings(NiViewerStringsArray* apStrings)
{
    char pstr[128];
    sprintf(pstr, "0x%08X", iFilter);
    apStrings->Add(NiGetViewerString("COLFILTER", pstr));
    sprintf(pstr, "0x%X", (UInt16)(GetGroup()));
    apStrings->Add(NiGetViewerString("-GROUP", pstr));
    const char* pszLayer = bhkCollisionFilter::GetLayerName(GetLayer());
    apStrings->Add(NiGetViewerString("-LAYER", pszLayer));
    apStrings->Add(NiGetViewerString("-LINK", QLinkedGroup()));
    if ((iFilter & 0x3F) == 8)
    {
        const char* pszPart = bhkCollisionFilter::pBipPartNameA[GetBipedPart()];
        apStrings->Add(NiGetViewerString("-PART", pszPart));
    }
    else if (QLinkedGroup())
        apStrings->Add(NiGetViewerString("-PART", GetPart()));
    apStrings->Add(NiGetViewerString("-NOCOL", QNoCollision()));
    apStrings->Add(NiGetViewerString("-SCALED", QMoppScaled()));
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
const char* bhkCollisionFilter::GetLayerName(COL_LAYER aeLayer)
{
    return pLayerNameA[aeLayer];
}
