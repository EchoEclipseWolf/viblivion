#pragma once
#include "Actions.h"
class Actor;
class TESForm;
class TESObjectREFR;
class MagicItem;
class MagicCaster;
class MagicTarget;
class ActiveEffect;
class EffectItem;
class EffectSetting;
class ExtraDataList;
class TESBoundObject;
class BaseExtraList;

namespace NativeMods {
int64_t MagicEffectValue(VibMagicProperty, int64_t fallback, EffectSetting*, EffectItem* = nullptr,
                         MagicItem* = nullptr, Actor* target = nullptr, bool* resolved = nullptr);
float ActorCalculation(unsigned hook, Actor* actor, unsigned attribute, float attributeValue, float amount);
void DescribeSpell(VibAction&, MagicCaster*, MagicItem*, TESForm*, MagicTarget* = nullptr);
void DescribeActor(VibAction&, Actor* subject, Actor* attacker);
void DescribeTransfer(Action&, TESObjectREFR* recipient, TESObjectREFR* source, TESForm* item, int count, unsigned origin);
void DescribeConsumption(Action&, Actor*, TESForm*);
unsigned StackToken(const BaseExtraList*);
void ForgetStack(const BaseExtraList*);
struct EquipmentAction : Action {
    EquipmentAction* previous = nullptr;
    bool owner = false, changed = false, blocked = false;
    enum Mode { Transaction, NotifyCommitted };
    EquipmentAction(unsigned first, Actor*, TESBoundObject*, int count, ExtraDataList*, bool forced, bool enabled = true, Mode mode = Transaction);
    ~EquipmentAction();
    bool allowed();
    bool replacementBlocked() const;
    static void didChange(unsigned first, Actor*, TESBoundObject*, ExtraDataList*, bool left);
};
struct DamageAction : Action {
    Actor* victim;
    DamageAction(Actor* actor, bool damage, Actor* source, unsigned origin, double delta);
    template<class Number> bool apply(Number& delta) {
        if (!interested) return true;
        if (!begin()) return false;
        delta = static_cast<Number>(-result.amount);
        result.amount = -static_cast<double>(delta);
        return true;
    }
    void finish();
};
struct ConsumptionScope {
    const Action* previous;
    explicit ConsumptionScope(const Action&);
    ~ConsumptionScope();
    static bool active(unsigned actor, unsigned item);
    static float potency(TESObjectREFR*, MagicItem*);
};
// A placed reference may be delivered as one step of an already accepted transfer.
struct PickupDelivery {
    const TESObjectREFR* previous;
    explicit PickupDelivery(const TESObjectREFR*);
    ~PickupDelivery();
    static bool active(const TESObjectREFR*);
};
struct WeaponSource {
    TESForm* previous;
    explicit WeaponSource(TESForm*);
    ~WeaponSource();
};
struct EffectSource {
    ActiveEffect* previous;
    explicit EffectSource(ActiveEffect*);
    ~EffectSource();
};
struct CastCharge {
    MagicCaster* caster;
    MagicItem* spell;
    float amount;
    CastCharge* previous;
    CastCharge(MagicCaster*, MagicItem*, float);
    ~CastCharge();
    static const CastCharge* find(MagicCaster*, MagicItem*);
};
// For paths with several successful return sites after accepting a transaction.
struct CommitOnExit {
    Action& action;
    explicit CommitOnExit(Action& value) : action(value) {}
    ~CommitOnExit() { action.committed(); }
};
}
