#pragma once
#include "viblivion_mod.h"

#define VIB_ACTIONS_SERVICE_ID "viblivion.actions"
enum VibActionHook {
    VIB_BEFORE_CAST, VIB_ON_CAST, VIB_AFTER_CAST,
    VIB_BEFORE_DAMAGE, VIB_ON_DAMAGE, VIB_AFTER_DAMAGE,
    VIB_BEFORE_DEATH, VIB_ON_DEATH, VIB_AFTER_DEATH,
    VIB_BEFORE_CONSUME, VIB_ON_CONSUME, VIB_AFTER_CONSUME,
    VIB_BEFORE_PICKUP, VIB_ON_PICKUP, VIB_AFTER_PICKUP,
    VIB_ON_SPELL_COST_CALCULATION, VIB_ACTION_HOOK_COUNT
};
enum VibActionOrigin {
    VIB_ORIGIN_UNKNOWN, VIB_ORIGIN_GAME, VIB_ORIGIN_MAGIC, VIB_ORIGIN_SCRIPT,
    VIB_ORIGIN_GROUND, VIB_ORIGIN_TRANSFER, VIB_ORIGIN_BUY, VIB_ORIGIN_SELL, VIB_ORIGIN_TAKE_ALL
};
/* IDs are runtime form IDs, zero when unavailable. Self is the action owner.
   Amount means magicka cost, positive damage, or a consumable potency multiplier.
   Skill is an actor-value index, or UINT32_MAX when a spell has no associated skill. */
typedef struct VibAction {
    uint32_t hook, self_id, target_id, source_id, item_id, spell_id, skill, spell_type, origin;
    int32_t count;
    double base_amount, skill_value, health_before, health_after;
    uint32_t self_is_player, effect_id, delivery; /* delivery bits 1 self, 2 touch, 4 target */
    double caster_magicka;
} VibAction;
typedef struct VibActionResult {
    double amount, health; /* health is the requested surviving health on a death veto */
    uint32_t cancel;
    int32_t count; /* transferable quantity for an individual inventory transaction */
} VibActionResult;
/* Each subscriber sees the accepted result of its predecessor. Return zero to
   discard this edit and retire this subscription. After hooks are observational. */
typedef int (VIB_MOD_CALL *VibActionCallback)(void* user, const VibAction*, VibActionResult*);
typedef struct VibActionsService {
    int (VIB_MOD_CALL *subscribe)(void* owner, uint32_t hook, VibActionCallback callback, void* user);
} VibActionsService;
