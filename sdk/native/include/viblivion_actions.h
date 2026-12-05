#pragma once
#include "viblivion_mod.h"

#define VIB_ACTIONS_SERVICE_ID "viblivion.actions"
enum VibActionHook {
    VIB_BEFORE_CAST, VIB_ON_CAST, VIB_AFTER_CAST,
    VIB_BEFORE_DAMAGE, VIB_ON_DAMAGE, VIB_AFTER_DAMAGE,
    VIB_BEFORE_DEATH, VIB_ON_DEATH, VIB_AFTER_DEATH,
    VIB_BEFORE_CONSUME, VIB_ON_CONSUME, VIB_AFTER_CONSUME,
    VIB_BEFORE_PICKUP, VIB_ON_PICKUP, VIB_AFTER_PICKUP,
    VIB_ON_SPELL_COST_CALCULATION,
    /* Added in actions@1.1. Existing hook numbers and struct prefixes are stable. */
    VIB_ON_CARRY_CAPACITY, VIB_ON_SKILL_USE_GAIN, VIB_ON_FATIGUE_RECOVERY,
    VIB_BEFORE_EFFECT, VIB_ON_EFFECT, VIB_AFTER_EFFECT,
    VIB_BEFORE_EQUIP, VIB_ON_EQUIP, VIB_AFTER_EQUIP,
    VIB_BEFORE_UNEQUIP, VIB_ON_UNEQUIP, VIB_AFTER_UNEQUIP,
    VIB_ON_BARTER_PRICE, VIB_ACTION_HOOK_COUNT
};
enum VibEffectOutcome { VIB_EFFECT_PENDING, VIB_EFFECT_APPLIED, VIB_EFFECT_CANCELED,
    VIB_EFFECT_REFLECTED, VIB_EFFECT_ABSORBED, VIB_EFFECT_RESISTED, VIB_EFFECT_REJECTED };
enum VibActionOrigin {
    VIB_ORIGIN_UNKNOWN, VIB_ORIGIN_GAME, VIB_ORIGIN_MAGIC, VIB_ORIGIN_SCRIPT,
    VIB_ORIGIN_GROUND, VIB_ORIGIN_TRANSFER, VIB_ORIGIN_BUY, VIB_ORIGIN_SELL, VIB_ORIGIN_TAKE_ALL
};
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
} VibAction;
typedef struct VibActionResult {
    double amount, health; /* health is the requested surviving health on a death veto */
    uint32_t cancel;
    int32_t count; /* transferable quantity for an individual inventory transaction */
    double duration; /* Seconds for an individual active effect. */
} VibActionResult;
/* Each subscriber sees the accepted result of its predecessor. Return zero to
   discard this edit and retire this subscription. After hooks are observational. */
typedef int (VIB_MOD_CALL *VibActionCallback)(void* user, const VibAction*, VibActionResult*);
typedef struct VibActionsService {
    int (VIB_MOD_CALL *subscribe)(void* owner, uint32_t hook, VibActionCallback callback, void* user);
} VibActionsService;
