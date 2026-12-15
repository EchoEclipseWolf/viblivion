#pragma once
#include "viblivion_mod.h"

#define VIB_ACTIONS_SERVICE_ID "viblivion.actions"
enum VibActionHook
{
    VIB_BEFORE_CAST,
    VIB_ON_CAST,
    VIB_AFTER_CAST,
    VIB_BEFORE_DAMAGE,
    VIB_ON_DAMAGE,
    VIB_AFTER_DAMAGE,
    VIB_BEFORE_DEATH,
    VIB_ON_DEATH,
    VIB_AFTER_DEATH,
    VIB_BEFORE_CONSUME,
    VIB_ON_CONSUME,
    VIB_AFTER_CONSUME,
    VIB_BEFORE_PICKUP,
    VIB_ON_PICKUP,
    VIB_AFTER_PICKUP,
    VIB_ON_SPELL_COST_CALCULATION,
    /* Added in actions@1.1. Existing hook numbers and struct prefixes are stable. */
    VIB_ON_CARRY_CAPACITY,
    VIB_ON_SKILL_USE_GAIN,
    VIB_ON_FATIGUE_RECOVERY,
    VIB_BEFORE_EFFECT,
    VIB_ON_EFFECT,
    VIB_AFTER_EFFECT,
    VIB_BEFORE_EQUIP,
    VIB_ON_EQUIP,
    VIB_AFTER_EQUIP,
    VIB_BEFORE_UNEQUIP,
    VIB_ON_UNEQUIP,
    VIB_AFTER_UNEQUIP,
    VIB_ON_BARTER_PRICE,
    VIB_ON_RESOLVE_MAGIC_EFFECT,
    /* actions@1.4 */
    VIB_AFTER_ACTIVATE,
    VIB_ON_MESSAGE,
    VIB_ACTION_HOOK_COUNT
};
enum VibEffectOutcome { VIB_EFFECT_PENDING, VIB_EFFECT_APPLIED, VIB_EFFECT_CANCELED,
    VIB_EFFECT_REFLECTED, VIB_EFFECT_ABSORBED, VIB_EFFECT_RESISTED, VIB_EFFECT_REJECTED };
enum VibActionOrigin {
    VIB_ORIGIN_UNKNOWN, VIB_ORIGIN_GAME, VIB_ORIGIN_MAGIC, VIB_ORIGIN_SCRIPT,
    VIB_ORIGIN_GROUND, VIB_ORIGIN_TRANSFER, VIB_ORIGIN_BUY, VIB_ORIGIN_SELL, VIB_ORIGIN_TAKE_ALL
};
/* actions@1.2. The context and its snapshots are borrowed for this callback only. */
enum VibHostility { VIB_NEUTRAL = 1, VIB_HOSTILE = 2, VIB_BENEFICIAL = 4 };
/* A bounded snapshot of provider-defined integer fields. Names are UTF-8, up to 31 bytes. */
typedef struct VibMagicMetadata {
    uint32_t count;
    struct { char name[32]; uint32_t value; } entries[8];
} VibMagicMetadata;
typedef struct VibMagicEffectInfo {
    uint32_t spell_id, effect_id, spell_type, enchantment_type, setting_flags;
    uint32_t associated_item, extended, hostility, worn, has_duration, has_magnitude;
    double magnitude, duration, elapsed, base_cost;
    VibMagicMetadata metadata;
} VibMagicEffectInfo;
typedef struct VibMagicEffectContext {
    VibMagicEffectInfo incoming;
    void* context;
    const VibMagicEffectInfo* (VIB_MOD_CALL *active_effects)(void*, uint32_t* count);
    float (VIB_MOD_CALL *effect_cost)(float base_cost, int area, int seconds, int magnitude, int ranged);
    int (VIB_MOD_CALL *float_setting)(const char* key, float* value);
} VibMagicEffectContext;
enum VibEffectEditKind { VIB_REMOVE_EFFECT, VIB_SET_EFFECT_DURATION, VIB_SET_EFFECT_MAGNITUDE };
typedef struct VibEffectEdit {
    uint32_t handle, kind; /* one-based index in the OnEffect snapshot */
    double value;
} VibEffectEdit;
/* actions@1.3. Each query starts with the native value. A subscriber may supply
   an integer override for the requested property. Raw fields never issue nested queries. */
enum VibMagicProperty {
    VIB_MAGIC_BENEFICIAL, VIB_MAGIC_FACTORY, VIB_MAGIC_SCRIPT_ID,
    VIB_MAGIC_ACTOR_VALUE, VIB_MAGIC_MODIFIER_PART, VIB_MAGIC_LIMIT_GROUP, VIB_MAGIC_LIMIT
};
enum VibMagicFactory { VIB_FACTORY_BASE = -1, VIB_FACTORY_VALUE = -2, VIB_FACTORY_SUMMON = -3, VIB_FACTORY_BOUND = -4 };
enum VibModifierPart { VIB_PART_DEFAULT = -1, VIB_PART_MAX, VIB_PART_OFFSET, VIB_PART_DAMAGE, VIB_PART_BASE };
typedef struct VibMagicQuery {
    uint32_t property, setting_flags, extended, associated_item, item_actor_value;
    VibMagicMetadata metadata;
    uint32_t has_script, script_id;
    int (VIB_MOD_CALL *global_value)(uint32_t form_id, float* value);
} VibMagicQuery;
/* IDs are runtime form IDs, zero when unavailable. Self is the action owner.
   Amount is measured in the units of the hook (gold per unit, XP, weight, fatigue per second,
   effect magnitude, magicka, damage or potency). Skill identifies the relevant actor value.
   A spell without an associated skill uses UINT32_MAX. */
typedef struct VibAction {
    uint32_t hook, self_id, target_id, source_id, item_id, spell_id, skill, spell_type, origin;
    int32_t count;
    double base_amount, skill_value, health_before, health_after;
    uint32_t self_is_player, effect_id, delivery; /* delivery bits 1 self, 2 touch, 4 target */
    double caster_magicka;
    double base_duration, resistance, instance_health, instance_charge;
    uint32_t outcome, instance_poison, stack_count, worn_left, forced, has_instance;
    uint32_t instance_id; /* Opaque session token for this extra-data stack. Zero for an undifferentiated item. */
    const VibMagicEffectContext* magic; /* actions@1.2, only for individual magic effects */
    const VibMagicQuery* magic_query; /* Only on OnResolveMagicEffect. */
    /* actions@1.4. Borrowed for the callback. AfterActivate supplies the base
       record signature. OnMessage may identify a setting and its text argument. */
    const char* record_type;
    const char* setting;
    const char* argument;
    uint32_t is_notice;
} VibAction;
typedef struct VibActionResult {
    double amount, health; /* health is the requested surviving health on a death veto */
    uint32_t cancel;
    int32_t count; /* transferable quantity for an individual inventory transaction */
    double duration; /* Seconds for an individual active effect. */
    uint32_t handled; /* OnEffect may replace the incoming effect with an immediate application. */
    uint32_t edit_count;
    const VibEffectEdit* edits; /* Subscriber-owned until the next callback. Copied by the host. */
    int64_t effect_value; /* OnResolveMagicEffect only. */
    /* OnMessage only. Replace with a NUL-terminated string of at most 2048
       bytes, valid until the next callback. The host copies accepted edits. */
    const char* text;
} VibActionResult;
/* Each subscriber sees the accepted result of its predecessor. Returning zero
   discards the edit and retires the subscription, except for OnResolveMagicEffect.
   A failed query leaves the resolver subscribed. After hooks are observational. */
typedef int (VIB_MOD_CALL *VibActionCallback)(void* user, const VibAction*, VibActionResult*);
typedef struct VibActionsService {
    int (VIB_MOD_CALL *subscribe)(void* owner, uint32_t hook, VibActionCallback callback, void* user);
} VibActionsService;
