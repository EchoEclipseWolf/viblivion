// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/Magic/MagicSystem.h).
#ifndef TESSHARED_MAGICSYSTEM_H
#define TESSHARED_MAGICSYSTEM_H

#include "TESShared/ActorValue.h"
#include "Types.h"
class TESSound;
class Setting;
template <class T> class SettingT;
class GameSettingCollection;
class EffectItem;
class SpellItem;
class TESEffectShader;

// Type location src: OR PDB.
// CLASS MagicSystem. Name src: OR PDB
class MagicSystem
{
    friend const char* CombatController_GetMagicTypeName(UInt32 aeType);
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static void SetShowMagicStats(bool a);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static bool GetShowMagicStats() { return bShowMagicStats; }
    // Effect codes are four-character tags (shown after each value).
    // Type location src: OR PDB.
    enum EffectID
    {
        NO_EFFECT                  = -1,
        WATER_BREATHING            = 0x52424157, // WABR
        WATER_WALKING              = 0x41574157, // WAWA
        SHIELD                     = 0x444C4853, // SHLD
        FIRE_SHIELD                = 0x48534946, // FISH
        LIGHTNING_SHIELD           = 0x4853494C, // LISH
        FROST_SHIELD               = 0x48535246, // FRSH
        BURDEN                     = 0x4E445242, // BRDN
        FEATHER                    = 0x52485446, // FTHR
        LOCK                       = 0x4B434F4C, // LOCK
        OPEN                       = 0x4E45504F, // OPEN
        FIRE_DAMAGE                = 0x47444946, // FIDG
        SHOCK_DAMAGE               = 0x47444853, // SHDG
        FROST_DAMAGE               = 0x47445246, // FRDG
        DAMAGE_ATTRIBUTE           = 0x54414744, // DGAT
        DAMAGE_SPELL_POINTS        = 0x50534744, // DGSP
        DAMAGE_FATIGUE             = 0x41464744, // DGFA
        DRAIN_ATTRIBUTE            = 0x54415244, // DRAT
        DRAIN_HEALTH               = 0x45485244, // DRHE
        DAMAGE_HEALTH              = 0x45484744, // DGHE
        DRAIN_SPELL_POINTS         = 0x50535244, // DRSP
        DRAIN_FATIGUE              = 0x41465244, // DRFA
        DRAIN_SKILL                = 0x4B535244, // DRSK
        POISON_INFO                = 0x4E534F50, // POSN
        DISEASE_INFO               = 0x45534944, // DISE
        WEAKNESS_TO_FIRE           = 0x49464B57, // WKFI
        WEAKNESS_TO_FROST          = 0x52464B57, // WKFR
        WEAKNESS_TO_SHOCK          = 0x48534B57, // WKSH
        WEAKNESS_TO_MAGIC          = 0x414D4B57, // WKMA
        WEAKNESS_TO_DISEASE        = 0x49444B57, // WKDI
        WEAKNESS_TO_POISON         = 0x4F504B57, // WKPO
        WEAKNESS_TO_NORMAL_WEAPONS = 0x574E4B57, // WKNW
        DISINTEGRATE_WEAPON        = 0x45574944, // DIWE
        DISINTEGRATE_ARMOR         = 0x52414944, // DIAR
        VAMPIRISM                  = 0x504D4156, // VAMP
        SUN_DAMAGE                 = 0x47445553, // SUDG
        STUNTED_MAGICKA            = 0x414D5453, // STMA
        MEHRUNES_DAGON_CUSTOM      = 0x594D5544, // DUMY
        INVISIBILITY               = 0x49564E49, // INVI
        CHAMELEON                  = 0x4C4D4843, // CHML
        PARALYZE                   = 0x41524150, // PARA
        SILENCE                    = 0x434E4C53, // SLNC
        CHARM                      = 0x4D524843, // CHRM
        DEMORALIZE                 = 0x4F4D4544, // DEMO
        RALLY                      = 0x594C4152, // RALY
        FRENZY                     = 0x5A4E5246, // FRNZ
        CALM                       = 0x4D4C4143, // CALM
        NIGHT_EYE                  = 0x4559454E, // NEYE
        LIGHT                      = 0x5448474C, // LGHT
        DARKNESS                   = 0x4B524144, // DARK
        CONFUSION                  = 0x55464E43, // CNFU
        DISPEL                     = 0x4C505344, // DSPL
        SOUL_TRAP                  = 0x50525453, // STRP
        TELEKINESIS                = 0x454C4554, // TELE
        SIGIL_STONE_ACTIVATION     = 0x43415353, // SSAC
        SIGIL_STONE_DEACTIVATION   = 0x45445353, // SSDE
        RECALL                     = 0x41434552, // RECA
        DETECT_LIFE                = 0x54435444, // DTCT
        SPELL_ABSORPTION           = 0x53424153, // SABS
        REFLECT                    = 0x434C4652, // RFLC
        INTERVENTION               = 0x56544E49, // INTV
        REFLECT_DAMAGE             = 0x47444552, // REDG
        MYSTIC_VISION              = 0x5349564D, // MVIS
        CLAIRVOYANCE               = 0x56524C43, // CLRV
        RESTORE_ATTRIBUTE          = 0x54414552, // REAT
        RESTORE_HEALTH             = 0x45484552, // REHE
        RESTORE_SPELL_POINTS       = 0x50534552, // RESP
        RESTORE_FATIGUE            = 0x41464552, // REFA
        FORTIFY_ATTRIBUTE          = 0x54414F46, // FOAT
        FORTIFY_HEALTH             = 0x45484F46, // FOHE
        FORTIFY_SPELL_POINTS       = 0x50534F46, // FOSP
        FORTIFY_FATIGUE            = 0x41464F46, // FOFA
        FORTIFY_SKILL              = 0x4B534F46, // FOSK
        FORTIFY_MAGICKA_MULTIPLIER = 0x4D4D4F46, // FOMM
        FORTIFY_ATTACK_BONUS       = 0x42414F46, // FOAB
        ABSORB_ATTRIBUTE           = 0x54414241, // ABAT
        ABSORB_HEALTH              = 0x45484241, // ABHE
        ABSORB_SPELL_POINTS        = 0x50534241, // ABSP
        ABSORB_FATIGUE             = 0x41464241, // ABFA
        ABSORB_SKILL               = 0x4B534241, // ABSK
        RESIST_FIRE                = 0x49465352, // RSFI
        RESIST_FROST               = 0x52465352, // RSFR
        RESIST_SHOCK               = 0x48535352, // RSSH
        RESIST_MAGIC               = 0x414D5352, // RSMA
        RESIST_DISEASE             = 0x49445352, // RSDI
        RESIST_POISON              = 0x4F505352, // RSPO
        RESIST_PARALYSIS           = 0x41505352, // RSPA
        RESIST_NORMAL_WEAPONS      = 0x574E5352, // RSNW
        CURE_DISEASE               = 0x49445543, // CUDI
        CURE_POISON                = 0x4F505543, // CUPO
        CURE_PARALYSIS             = 0x41505543, // CUPA
        RESIST_WATER_DAMAGE        = 0x44575352, // RSWD
        SUMMON_GHOST               = 0x4F48475A, // ZGHO
        SUMMON_LICH                = 0x43494C5A, // ZLIC
        SUMMON_SKELETON            = 0x454B535A, // ZSKE
        SUMMON_SKELETON_ARCHER     = 0x414B535A, // ZSKA
        SUMMON_SKELETON_CHAMPION   = 0x434B535A, // ZSKC
        SUMMON_SKELETON_HERO       = 0x484B535A, // ZSKH
        SUMMON_WRAITH              = 0x4152575A, // ZWRA
        SUMMON_WRAITH_LORD         = 0x4C52575A, // ZWRL
        SUMMON_ZOMBIE              = 0x4D4F5A5A, // ZZOM
        SUMMON_HEADLESS_ZOMBIE     = 0x5A44485A, // ZHDZ
        SUMMON_FIRE_ATRONACH       = 0x4149465A, // ZFIA
        SUMMON_FROST_ATRONACH      = 0x4152465A, // ZFRA
        SUMMON_STORM_ATRONACH      = 0x4154535A, // ZSTA
        SUMMON_DAEDROTH            = 0x4541445A, // ZDAE
        SUMMON_DREMORA             = 0x4552445A, // ZDRE
        SUMMON_SCAMP               = 0x4143535A, // ZSCA
        SUMMON_CLANNFEAR           = 0x414C435A, // ZCLA
        SUMMON_DREMORA_LORD        = 0x4C52445A, // ZDRL
        SUMMON_SPIDER_DAEDRA       = 0x4450535A, // ZSPD
        SUMMON_XIVILAI             = 0x5649585A, // ZXIV
        SUMMON_EXTRA_01            = 0x3130305A, // Z001
        SUMMON_EXTRA_02            = 0x3230305A, // Z002
        SUMMON_EXTRA_03            = 0x3330305A, // Z003
        SUMMON_EXTRA_04            = 0x3430305A, // Z004
        SUMMON_EXTRA_05            = 0x3530305A, // Z005
        SUMMON_EXTRA_06            = 0x3630305A, // Z006
        SUMMON_EXTRA_07            = 0x3730305A, // Z007
        SUMMON_EXTRA_08            = 0x3830305A, // Z008
        SUMMON_EXTRA_09            = 0x3930305A, // Z009
        SUMMON_EXTRA_10            = 0x3031305A, // Z010
        SUMMON_EXTRA_11            = 0x3131305A, // Z011
        SUMMON_EXTRA_12            = 0x3231305A, // Z012
        SUMMON_EXTRA_13            = 0x3331305A, // Z013
        SUMMON_EXTRA_14            = 0x3431305A, // Z014
        SUMMON_EXTRA_15            = 0x3531305A, // Z015
        SUMMON_EXTRA_16            = 0x3631305A, // Z016
        SUMMON_EXTRA_17            = 0x3731305A, // Z017
        SUMMON_EXTRA_18            = 0x3831305A, // Z018
        SUMMON_EXTRA_19            = 0x3931305A, // Z019
        SUMMON_EXTRA_20            = 0x3032305A, // Z020
        COMMAND_CREATURE           = 0x52434F43, // COCR
        COMMAND_HUMANOID           = 0x55484F43, // COHU
        BOUND_BOOTS                = 0x4F424142, // BABO
        BOUND_CUIRASS              = 0x55434142, // BACU
        BOUND_GAUNTLETS            = 0x41474142, // BAGA
        BOUND_GREAVES              = 0x52474142, // BAGR
        BOUND_HELMET               = 0x45484142, // BAHE
        BOUND_SHIELD               = 0x48534142, // BASH
        BOUND_AXE                  = 0x58415742, // BWAX
        BOUND_BOW                  = 0x4F425742, // BWBO
        BOUND_DAGGER               = 0x41445742, // BWDA
        BOUND_MACE                 = 0x414D5742, // BWMA
        BOUND_SWORD                = 0x57535742, // BWSW
        REANIMATE                  = 0x4E414552, // REAN
        TURN_UNDEAD                = 0x4E525554, // TURN
        MYTHIC_DAWN_ARMOR          = 0x4854594D, // MYTH
        MYTHIC_DAWN_HELM           = 0x4C48594D, // MYHL
        BOUNDA_EXTRA_01            = 0x31304142, // BA01
        BOUNDA_EXTRA_02            = 0x32304142, // BA02
        BOUNDA_EXTRA_03            = 0x33304142, // BA03
        BOUNDA_EXTRA_04            = 0x34304142, // BA04
        BOUNDA_EXTRA_05            = 0x35304142, // BA05
        BOUNDA_EXTRA_06            = 0x36304142, // BA06
        BOUNDA_EXTRA_07            = 0x37304142, // BA07
        BOUNDA_EXTRA_08            = 0x38304142, // BA08
        BOUNDA_EXTRA_09            = 0x39304142, // BA09
        BOUNDA_EXTRA_10            = 0x30314142, // BA10
        BOUNDW_EXTRA_01            = 0x31305742, // BW01
        BOUNDW_EXTRA_02            = 0x32305742, // BW02
        BOUNDW_EXTRA_03            = 0x33305742, // BW03
        BOUNDW_EXTRA_04            = 0x34305742, // BW04
        BOUNDW_EXTRA_05            = 0x35305742, // BW05
        BOUNDW_EXTRA_06            = 0x36305742, // BW06
        BOUNDW_EXTRA_07            = 0x37305742, // BW07
        BOUNDW_EXTRA_08            = 0x38305742, // BW08
        BOUNDW_EXTRA_09            = 0x39305742, // BW09
        BOUNDW_EXTRA_10            = 0x30315742, // BW10
        SCRIPT_EFFECT              = 0x46464553, // SEFF
    };

    // Enum src: OR PDB
    // Type location src: OR PDB.
    enum School
    {
        ALTERATION   = 0,
        CONJURATION  = 1,
        DESTRUCTION  = 2,
        ILLUSION     = 3,
        MYSTICISM    = 4,
        RESTORATION  = 5,
        SCHOOL_COUNT = 6,
    };

    // Type location src: OR PDB.
    enum Range
    {
        SELF        = 0,
        TOUCH       = 1,
        TARGET      = 2,
        RANGE_COUNT = 3,
    };

    // Type location src: OR PDB.
    enum CastingType
    {
        CAST_ONCE      = 0,
        WHEN_USED      = 1,
        WHEN_STRIKES   = 2,
        CONSTANT_EFFECT = 3,
        CASTING_COUNT  = 4,
    };

    // Type location src: OR PDB.
    enum ProjectileType
    {
        BALL                  = 0,
        BOLT                  = 1,
        SPRAY                 = 2,
        FOG                   = 3,
        PROJECTILE_TYPE_COUNT = 4,
    };

    // Type location src: OR PDB.
    enum FlareType
    {
        FLARE_NONE   = 0,
        FLARE_FIRE   = 1,
        FLARE_FROST  = 2,
        FLARE_SHOCK  = 4,
        FLARE_WEAPON = 8,
    };

    // Type location src: OR PDB.
    enum SpellType
    {
        SPELL            = 0,
        DISEASE          = 1,
        POWER            = 2,
        LESSER_POWER     = 3,
        ABILITY          = 4,
        POISON           = 5,
        ENCHANTMENT      = 6,
        POTION           = 7,
        WORTCRAFT        = 8,
        LEVELED_SPELL    = 9,
        SPELL_TYPE_COUNT = 10,
    };

    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0041B950 XB1.2.1 0x82131368 PC1.2 0x0041B710 PC1.1 0x0041A590 PC1.0 0x0041A6E0 XB1.0 ?.
    static MagicSystem::FlareType CheckEffectFlares(MagicSystem::EffectID effectCode);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static inline bool CheckFlareFlag(MagicSystem::FlareType aeFlareType, UInt32 auiFlags);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0041B9A0 XB1.2.1 ? PC1.2 0x0041B760 PC1.1 0x0041A5E0 PC1.0 0x0041A730 XB1.0 ?.
    static MagicSystem::FlareType CheckEffectTriggersFlare(MagicSystem::EffectID effectCode);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0041BB80 XB1.2.1 0x8212FF80 PC1.2 0x0041B940 PC1.1 0x0041AD00 PC1.0 0x0041AE50 XB1.0 ?.
    static void GenerateDefaultObjects();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0041B890 XB1.2.1 ? PC1.2 0x0041B650 PC1.1 0x0041A460 PC1.0 0x0041A5B0 XB1.0 ?.
    static TESEffectShader* GetAbsorbShaderEffect();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0041B8A0 XB1.2.1 ? PC1.2 0x0041B660 PC1.1 0x0041A470 PC1.0 0x0041A5C0 XB1.0 ?.
    static TESEffectShader* GetReflectShaderEffect();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0041B8B0 XB1.2.1 ? PC1.2 0x0041B670 PC1.1 0x0041A480 PC1.0 0x0041A5D0 XB1.0 ?.
    static TESEffectShader* GetDetectLifeShaderEffect();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0041B880 XB1.2.1 ? PC1.2 0x0041B640 PC1.1 0x0041A430 PC1.0 0x0041A580 XB1.0 ?.
    static SpellItem* GetDefaultMarksmanParalyzeSpell();
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0041B770 XB1.2.1 0x8212FDC8 PC1.2 0x0041B530 PC1.1 0x0041A2D0 PC1.0 0x0041A420 XB1.0 ?.
    static ActorValue::Index MagicSchoolToSkill(MagicSystem::School aeSchool);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0041CBB0 XB1.2.1 ? PC1.2 0x0041C970 PC1.1 0x0041A700 PC1.0 0x0041A850 XB1.0 ?.
    static void DisplayDebugText(class TESObjectREFR* apRef, SInt32 aiStep, SInt32* apY, SInt32* apX);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0041BA60 XB1.2.1 ? PC1.2 0x0041B820 PC1.1 0x0041A450 PC1.0 0x0041A590 XB1.0 ?.
    static float GetChameleonMinRefraction();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0041BA50 XB1.2.1 ? PC1.2 0x0041B810 PC1.1 0x0041A440 PC1.0 0x0041A5A0 XB1.0 ?.
    static float GetChameleonMaxRefraction();
private:
    // GLOBAL PC1.2.1 0x00B335B0 XB1.2.1 ? PC1.2 0x00B335B0 PC1.1 0x00AEB600 PC1.0 0x00AD5828 XB1.0 ?. Name src: OR PDB
    static TESEffectShader* pAbsorbShaderEffect;
    // GLOBAL PC1.2.1 0x00B335AC XB1.2.1 ? PC1.2 0x00B335AC PC1.1 0x00AEB5FC PC1.0 0x00AD5824 XB1.0 ?. Name src: OR PDB
    static SpellItem* pDefaultMarksmanParalyzeSpell;
    // GLOBAL PC1.2.1 0x00B335A8 XB1.2.1 ? PC1.2 0x00B335A8 PC1.1 0x00AEB5F8 PC1.0 0x00AD5820 XB1.0 ?. Name src: OR PDB
    static SpellItem* pDefaultPlayerSpell;
    // GLOBAL PC1.2.1 0x00B335A4 XB1.2.1 ? PC1.2 0x00B335A4 PC1.1 0x00AEB5F4 PC1.0 0x00AD581C XB1.0 ?. Name src: OR PDB
    static TESSound* pRestorationEnchantHitSound;
    // GLOBAL PC1.2.1 0x00B335A0 XB1.2.1 ? PC1.2 0x00B335A0 PC1.1 0x00AEB5F0 PC1.0 0x00AD5818 XB1.0 ?. Name src: OR PDB
    static TESSound* pMysticismEnchantHitSound;
    // GLOBAL PC1.2.1 0x00B3359C XB1.2.1 ? PC1.2 0x00B3359C PC1.1 0x00AEB5EC PC1.0 0x00AD5814 XB1.0 ?. Name src: OR PDB
    static TESSound* pIllusionEnchantHitSound;
    // GLOBAL PC1.2.1 0x00B33598 XB1.2.1 ? PC1.2 0x00B33598 PC1.1 0x00AEB5E8 PC1.0 0x00AD5810 XB1.0 ?. Name src: OR PDB
    static TESSound* pDestructionEnchantHitSound;
    // GLOBAL PC1.2.1 0x00B33594 XB1.2.1 ? PC1.2 0x00B33594 PC1.1 0x00AEB5E4 PC1.0 0x00AD580C XB1.0 ?. Name src: OR PDB
    static TESSound* pConjurationEnchantHitSound;
    // GLOBAL PC1.2.1 0x00B33590 XB1.2.1 ? PC1.2 0x00B33590 PC1.1 0x00AEB5E0 PC1.0 0x00AD5808 XB1.0 ?. Name src: OR PDB
    static TESSound* pAlterationEnchantHitSound;
    // GLOBAL PC1.2.1 0x00B3358C XB1.2.1 ? PC1.2 0x00B3358C PC1.1 0x00AEB5DC PC1.0 0x00AD5804 XB1.0 ?. Name src: OR PDB
    static TESSound* pRestorationEnchantDrawSound;
    // GLOBAL PC1.2.1 0x00B33588 XB1.2.1 ? PC1.2 0x00B33588 PC1.1 0x00AEB5D8 PC1.0 0x00AD5800 XB1.0 ?. Name src: OR PDB
    static TESSound* pMysticismEnchantDrawSound;
    // GLOBAL PC1.2.1 0x00B33584 XB1.2.1 ? PC1.2 0x00B33584 PC1.1 0x00AEB5D4 PC1.0 0x00AD57FC XB1.0 ?. Name src: OR PDB
    static TESSound* pIllusionEnchantDrawSound;
    // GLOBAL PC1.2.1 0x00B33580 XB1.2.1 ? PC1.2 0x00B33580 PC1.1 0x00AEB5D0 PC1.0 0x00AD57F8 XB1.0 ?. Name src: OR PDB
    static TESSound* pDestructionEnchantDrawSound;
    // GLOBAL PC1.2.1 0x00B3357C XB1.2.1 ? PC1.2 0x00B3357C PC1.1 0x00AEB5CC PC1.0 0x00AD57F4 XB1.0 ?. Name src: OR PDB
    static TESSound* pConjurationEnchantDrawSound;
    // GLOBAL PC1.2.1 0x00B33578 XB1.2.1 ? PC1.2 0x00B33578 PC1.1 0x00AEB5C8 PC1.0 0x00AD57F0 XB1.0 ?. Name src: OR PDB
    static TESSound* pAlterationEnchantDrawSound;
    // GLOBAL PC1.2.1 0x00B335B8 XB1.2.1 ? PC1.2 0x00B335B8 PC1.1 0x00AEB608 PC1.0 0x00AD5830 XB1.0 ?. Name src: OR PDB
    static TESEffectShader* pDetectLifeShaderEffect;
    // GLOBAL PC1.2.1 0x00B335B4 XB1.2.1 ? PC1.2 0x00B335B4 PC1.1 0x00AEB604 PC1.0 0x00AD582C XB1.0 ?. Name src: OR PDB
    static TESEffectShader* pReflectShaderEffect;
    // GLOBAL PC1.2.1 0x00B3355C XB1.2.1 ? PC1.2 0x00B3355C PC1.1 0x00AEB5AC PC1.0 0x00AD57D4 XB1.0 ?. Name src: OR PDB
    static bool bShowMagicStats;
    // GLOBAL PC1.2.1 0x00B03794 XB1.2.1 ? PC1.2 0x00B03794 PC1.1 0x00AC53A4 PC1.0 0x00AAFDAC XB1.0 ?. Name src: OR PDB
    static SettingT<GameSettingCollection>* pSchoolNames[];
    // GLOBAL PC1.2.1 0x00B037AC XB1.2.1 ? PC1.2 0x00B037AC PC1.1 0x00AC53BC PC1.0 0x00AAFDC4 XB1.0 ?. Name src: OR PDB
    static SettingT<GameSettingCollection>* pSpellTypeNames[10];
    // GLOBAL PC1.2.1 0x00B037D4 XB1.2.1 ? PC1.2 0x00B037D4 PC1.1 0x00AC53E4 PC1.0 0x00AAFDEC XB1.0 ?. Name src: OR PDB
    static SettingT<GameSettingCollection>* pCastingTypeNames[];
    // GLOBAL PC1.2.1 0x00B037E4 XB1.2.1 ? PC1.2 0x00B037E4 PC1.1 0x00AC53F4 PC1.0 0x00AAFDFC XB1.0 ?. Name src: OR PDB
    static SettingT<GameSettingCollection>* pRangeNames[];
    // GLOBAL PC1.2.1 0x00B037F0 XB1.2.1 ? PC1.2 0x00B037F0 PC1.1 0x00AC5400 PC1.0 0x00AAFE08 XB1.0 ?. Name src: OR PDB
    static SettingT<GameSettingCollection>* pProjectileTypeNames[];
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00412E00 XB1.2.1 ? PC1.2 0x00412E00 PC1.1 0x004125B0 PC1.0 0x004127B0 XB1.0 ?.
    static const char* GetMagicRangeName(MagicSystem::Range aiIndex);
private:
    // GLOBAL PC1.2.1 0x00B33560 XB1.2.1 ? PC1.2 0x00B33560 PC1.1 0x00AEB5B0 PC1.0 0x00AD57D8 XB1.0 ? MagicSystem::pAlterationFailureSound. Name src: OR PDB
    static TESSound* pAlterationFailureSound;
    // GLOBAL PC1.2.1 0x00B33564 XB1.2.1 ? PC1.2 0x00B33564 PC1.1 0x00AEB5B4 PC1.0 0x00AD57DC XB1.0 ? MagicSystem::pConjurationFailureSound. Name src: OR PDB
    static TESSound* pConjurationFailureSound;
    // GLOBAL PC1.2.1 0x00B33568 XB1.2.1 ? PC1.2 0x00B33568 PC1.1 0x00AEB5B8 PC1.0 0x00AD57E0 XB1.0 ? MagicSystem::pDestructionFailureSound. Name src: OR PDB
    static TESSound* pDestructionFailureSound;
    // GLOBAL PC1.2.1 0x00B3356C XB1.2.1 ? PC1.2 0x00B3356C PC1.1 0x00AEB5BC PC1.0 0x00AD57E4 XB1.0 ? MagicSystem::pIllusionFailureSound. Name src: OR PDB
    static TESSound* pIllusionFailureSound;
    // GLOBAL PC1.2.1 0x00B33570 XB1.2.1 ? PC1.2 0x00B33570 PC1.1 0x00AEB5C0 PC1.0 0x00AD57E8 XB1.0 ? MagicSystem::pMysticismFailureSound. Name src: OR PDB
    static TESSound* pMysticismFailureSound;
    // GLOBAL PC1.2.1 0x00B33574 XB1.2.1 ? PC1.2 0x00B33574 PC1.1 0x00AEB5C4 PC1.0 0x00AD57EC XB1.0 ? MagicSystem::pRestorationFailureSound. Name src: OR PDB
    static TESSound* pRestorationFailureSound;
public:
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0041B7C0 XB1.2.1 0x8212FE50 PC1.2 0x0041B580 PC1.1 0x0041A320 PC1.0 0x0041A470 XB1.0 ?.
    static MagicSystem::School MagicSkillToSchool(ActorValue::Index aeSkill);
    // Sound played when a spell of a school fails.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0041B820 XB1.2.1 0x82131160 PC1.2 0x0041B5E0 PC1.1 0x0041A3D0 PC1.0 0x0041A520 XB1.0 ?.
    static TESSound* GetMagicFailureSound(MagicSystem::School aeSchool);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0041B870 XB1.2.1 ? PC1.2 0x0041B630 PC1.1 0x0041A420 PC1.0 0x0041A570 XB1.0 ?.
    static SpellItem* GetDefaultPlayerSpell();
    // Display name of a magic item type (sSpell, sDisease...).
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0041B9E0 XB1.2.1 ? PC1.2 0x0041B7A0 PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static const char* GetMagicTypeName(MagicSystem::SpellType aiIndex);
    // Most effects an alchemist of a skill makes.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0041BA00 XB1.2.1 0x8212FEC0 PC1.2 0x0041B7C0 PC1.1 0x0041A380 PC1.0 0x0041A4D0 XB1.0 ?.
    static SInt32 GetWortcraftEffectCount(SInt32 aiSkillLevel);
    // Whether an effect code is the shield of a shield type.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0041B8C0 XB1.2.1 ? PC1.2 0x0041B680 PC1.1 0x0041A500 PC1.0 0x0041A650 XB1.0 ?.
    static bool ShouldEffectFlare(MagicSystem::FlareType aeFlareType, MagicSystem::EffectID aeID);
    // Optimal and maximum distances of a projectile type.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0041BA70 XB1.2.1 ? PC1.2 0x0041B830 PC1.1 0x0041A490 PC1.0 0x0041A5E0 XB1.0 ?.
    static void GetProjectileDistance(MagicSystem::ProjectileType aeProjectileType, float& afOptimalDistance, float& afMaximumDistance);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0041CAC0 XB1.2.1 0x821313F8 PC1.2 0x0041C880 PC1.1 0x0041A610 PC1.0 0x0041A760 XB1.0 ?.
    static bool CheckBoundItemEffects(EffectItem* apEffectToAdd, EffectItem* apEffectToCheck);
};

#include "TESShared/Settings/Setting.h"

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0041B9E0 XB1.2.1 ? PC1.2 0x0041B7A0 PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline const char* MagicSystem::GetMagicTypeName(MagicSystem::SpellType aiIndex)
{
    Setting* pSetting = MagicSystem::pSpellTypeNames[aiIndex];
    if (pSetting)
        return pSetting->uValue.str;
    return 0;
}

#endif
