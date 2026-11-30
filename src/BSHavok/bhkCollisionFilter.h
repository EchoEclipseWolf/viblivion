// File src: OR PDB (W:/Altar/Oblivion/Sources/BSHavok/bhkCollisionFilter.h).
#ifndef BSHAVOK_BHKCOLLISIONFILTER_H
#define BSHAVOK_BHKCOLLISIONFILTER_H

#include "Gamebryo2.0/CORELIBS/NiMain/NiViewerStrings.h"
#include <hkcollide/agent/hkCollidable.h>
#include <hkcollide/castutil/hkWorldRayCastInput.h>
#include <hkcollide/filter/hkCollisionFilter.h>
#include "TESShared/Havok/HavokError.h"
#include "Types.h"

// Enum src: OR PDB
// Type location src: inferred.
enum BIPED_PART
{
    P_OTHER = 0,
    P_HEAD = 1,
    P_BODY = 2,
    P_SPINE1 = 3,
    P_SPINE2 = 4,
    P_LUPPERARM = 5,
    P_LFOREARM = 6,
    P_LHAND = 7,
    P_LTHIGH = 8,
    P_LCALF = 9,
    P_LFOOT = 10,
    P_RUPPERARM = 11,
    P_RFOREARM = 12,
    P_RHAND = 13,
    P_RTHIGH = 14,
    P_RCALF = 15,
    P_RFOOT = 16,
    P_TAIL = 17,
    P_SIDEWEAPON = 18,
    P_SHIELD = 19,
    P_QUIVER = 20,
    P_BACKWEAPON = 21,
    P_WEAPON = 22,
    P_PONYTAIL = 23,
    P_WING = 24,
    NUMFILTERPARTS = 32,
};

// Enum src: OR PDB
// Type location src: inferred.
enum COL_LAYER
{
    L_UNIDENTIFIED = 0,
    L_STATIC = 1,
    L_ANIMSTATIC = 2,
    L_TRANSPARENT = 3,
    L_CLUTTER = 4,
    L_WEAPON = 5,
    L_PROJECTILE = 6,
    L_SPELL = 7,
    L_BIPED = 8,
    L_TREES = 9,
    L_PROPS = 10,
    L_WATER = 11,
    L_TRIGGER = 12,
    L_TERRAIN = 13,
    L_TRAP = 14,
    L_NONCOLLIDABLE = 15,
    L_CLOUDTRAP = 16,
    L_GROUND = 17,
    L_PORTAL = 18,
    L_STAIRS = 19,
    L_CHARCONTROLLER = 20,
    L_AVOIDBOX = 21,
    L_CAMERA = 24,
    L_ITEMPICKER = 25,
    L_LOS = 26,
    L_PATHINGPICK = 27,
    L_CUSTOMPICK1 = 28,
    L_CUSTOMPICK2 = 29,
    L_SPELLEXPLOSION = 30,
    L_DROPPINGPICK = 31,
    NUMFILTERLAYERS = 32,
};

// Havok collision filter info: layer in the low bits, system group in the high word.
// Type location src: OR PDB.
// CLASS CFilter. Name src: OR PDB
class CFilter
{
public:
    UInt32 iFilter;    // 00. Name src: OR PDB
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    CFilter() {}
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    explicit CFilter(UInt32 auiFilter) : iFilter(auiFilter) {}
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    CFilter& operator=(const CFilter& arOther)
    {
        iFilter = arOther.iFilter;
        return *this;
    }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    CFilter(COL_LAYER aeLayer, UInt32 auiGroup, BIPED_PART aePart) { Init(aeLayer, auiGroup, aePart); }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void Init(COL_LAYER aeLayer, UInt32 auiGroup, BIPED_PART aePart) { iFilter = (auiGroup << 16) | ((aePart & 0x1F) << 8) | (aeLayer & 0x3F); }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool QLinkedGroup() const { return ((iFilter >> 15) & 1) != 0; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool QNoCollision() const { return ((iFilter >> 14) & 1) != 0; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetNoCollision(bool abSet) { if (abSet) iFilter |= 0x4000; else iFilter &= ~0x4000; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool QMoppScaled() const { return ((iFilter >> 13) & 1) != 0; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    COL_LAYER GetLayer() const { return (COL_LAYER)(iFilter & 0x3F); }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetLayer(COL_LAYER aeLayer) { iFilter &= ~0x3F; iFilter |= aeLayer; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool QBip() const { return GetLayer() == L_BIPED; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    BIPED_PART GetBipedPart() const { return (BIPED_PART)((iFilter >> 8) & 0x1F); }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    UInt32 GetPart() const { return (iFilter >> 8) & 0x1F; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetPart(UInt32 auiPart) { iFilter = (iFilter & ~0x1F00) | ((auiPart & 0x1F) << 8); }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    UInt32 GetGroup() const { return (iFilter >> 16) & 0xFFFF; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetGroup(UInt32 auiGroup) { iFilter &= 0xFFFF; iFilter |= auiGroup << 16; }
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x008A9100 XB1.2.1 0x827B2C58 PC1.2 0x00701490 PC1.1 0x0074B600 PC1.0 0x0074B6A0 XB1.0 ?.
    void GetViewerStrings(NiViewerStringsArray* apStrings);
};

// CLASS bhkCollisionFilter. Name src: EXE
class NiColor;
// Type location src: OR PDB.
class bhkCollisionFilter : public hkCollisionFilter
{
	friend class CFilter;
public:
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x008A8140 XB1.2.1 0x827B27E8 PC1.2 0x007004D0 PC1.1 0x0074A400 PC1.0 0x0074A4A0 XB1.0 ?.
    static void GetDebugColor(CFilter filter, NiColor& out);
protected:
    // GLOBAL PC1.2.1 0x00BA7E30 XB1.2.1 ? PC1.2 0x00B9C830 PC1.1 0x00B63308 PC1.0 0x00B49688 XB1.0 ?. Name src: OR PDB
    static UInt32 iPartFlagA[32];
    // GLOBAL PC1.2.1 0x00B2EBC0 XB1.2.1 ? PC1.2 0x00B249D8 PC1.1 0x00AE6510 PC1.0 0x00AD0F00 XB1.0 ?. Name src: OR PDB
    static char* pBipPartNameA[32];
    // GLOBAL PC1.2.1 0x00B2EB40 XB1.2.1 ? PC1.2 0x00B24958 PC1.1 0x00AE6490 PC1.0 0x00AD0E80 XB1.0 ?. Name src: OR PDB
    static char* pLayerNameA[64];
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static const char* GetLayerName(COL_LAYER aeLayer);
protected:
    // GLOBAL PC1.2.1 0x00BA7DB0 XB1.2.1 ? PC1.2 0x00B9C7B0 PC1.1 0x00B63288 PC1.0 0x00B49608 XB1.0 ?. Name src: OR PDB
    static UInt32 iLayerFlagA[32];
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static void SetCollisionFlags(COL_LAYER aeLayer, UInt32 auiFlags);
protected:
    // GLOBAL PC1.2.1 0x00B2EB3C XB1.2.1 0x82A50F78 PC1.2 0x00B24954 PC1.1 0x00AE6488 PC1.0 0x00AD0E78 XB1.0 ?. Name src: OR PDB
    static UInt32 iNextGroup;
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static inline UInt32 GetNewSystemGroup()
    {
        iNextGroup = (iNextGroup + 1) & 0xFFFF;
        if (!iNextGroup)
            iNextGroup = 10;
        return iNextGroup;
    }
    // FUNCTION PC1.2.1 0x0088A570 XB1.2.1 ? PC1.2 0x006E29C0 PC1.1 0x006F5270 PC1.0 0x006F5450 XB1.0 ?.
    bhkCollisionFilter();
    // Enables or disables collisions between two layers.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x008A7F20 XB1.2.1 0x827B1CF0 PC1.2 0x007002B0 PC1.1 0x0074A1B0 PC1.0 0x0074A250 XB1.0 ?.
    static void SetLayerCollision(COL_LAYER aeA, COL_LAYER aeB, bool abSet);
    // Whether objects with the two collision filter infos collide.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x008A7F70 XB1.2.1 ? PC1.2 0x00700300 PC1.1 0x0074A220 PC1.0 0x0074A2C0 XB1.0 ?.
    static bool IsCollisionEnabled(CFilter aInfoA, CFilter aInfoB);
    // Enables or disables collisions between two ragdoll parts. Name src: OR PDB
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static void SetPartCollision(BIPED_PART aeA, BIPED_PART aeB, bool abSet);
    // Fills the default layer, part and group tables.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008A83C0 XB1.2.1 ? PC1.2 0x00700750 PC1.1 0x0074A670 PC1.0 0x0074A710 XB1.0 ?.
    static void InitFlags();

protected:
    // GLOBAL PC1.2.1 0x00BA7EB0 XB1.2.1 ? PC1.2 0x00B9C8B0 PC1.1 0x00B63388 PC1.0 0x00B49708 XB1.0 ?. Name src: OR PDB
    static UInt32 iLayerGroupA[32];
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static UInt32 GetLayerGroup(COL_LAYER auiLayer);

    // Whether two collidables collide, from their broad phase filter infos.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008A8060 XB1.2.1 ? PC1.2 0x007003F0 PC1.1 0x0074A320 PC1.0 0x0074A3C0 XB1.0 ?.
    virtual hkBool isCollisionEnabled(const hkCollidable& arA, const hkCollidable& arB) const;
    // Whether two bodies collide, from the filter infos of their root collidables.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x008A8090 XB1.2.1 ? PC1.2 0x00700420 PC1.1 0x0074A350 PC1.0 0x0074A3F0 XB1.0 ?.
    virtual hkBool isCollisionEnabled(const hkCollisionInput& arInput, const hkCdBody& arA, const hkCdBody& arB, const hkShapeCollection& arCollection, unsigned int auiKey) const;
    // Whether a world ray hits a collidable, from their filter infos.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008A8110 XB1.2.1 ? PC1.2 0x007004A0 PC1.1 0x0074A3D0 PC1.0 0x0074A470 XB1.0 ?.
    virtual hkBool isCollisionEnabled(const hkWorldRayCastInput& arInput, const hkCollidable& arCollidable) const;
    // Ray cast filter for shape collection children (hkRayShapeCollectionFilter).
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x008A80E0 XB1.2.1 ? PC1.2 0x00700470 PC1.1 0x0074A3A0 PC1.0 0x0074A440 XB1.0 ?.
    hkBool isCollisionEnabled(const hkShapeRayCastInput& arInput, const hkShapeCollection& arCollection, UInt32 auiKey) const;
};

#endif
