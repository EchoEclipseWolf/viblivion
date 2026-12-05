// Game-side adapters. Included in Actor.cpp after the game types are complete.
namespace NativeMods {
static thread_local const TESObjectREFR* deliveredPickup;
PickupDelivery::PickupDelivery(const TESObjectREFR* ref) : previous(deliveredPickup) { deliveredPickup = ref; }
PickupDelivery::~PickupDelivery() { deliveredPickup = previous; }
bool PickupDelivery::active(const TESObjectREFR* ref) { return ref == deliveredPickup; }

static thread_local ActiveEffect* currentEffect;
static thread_local Actor* recoveringHealth;
static thread_local TESForm* currentWeapon;
static thread_local const Action* currentConsumption;
WeaponSource::WeaponSource(TESForm* weapon) : previous(currentWeapon) { currentWeapon = weapon; }
WeaponSource::~WeaponSource() { currentWeapon = previous; }
ConsumptionScope::ConsumptionScope(const Action& a) : previous(currentConsumption) {
    if (a.interested) currentConsumption = &a;
}
ConsumptionScope::~ConsumptionScope() { currentConsumption = previous; }
bool ConsumptionScope::active(unsigned actor, unsigned item) {
    return currentConsumption && currentConsumption->event.self_id == actor && currentConsumption->event.item_id == item;
}
static thread_local CastCharge* currentCharge;
float ConsumptionScope::potency(TESObjectREFR* actor, MagicItem* spell) {
    return currentConsumption && actor && active(actor->GetFormID(), spell->GetMagicItemFormID()) ?
        static_cast<float>(currentConsumption->result.amount) : 1.f;
}
EffectSource::EffectSource(ActiveEffect* e) : previous(currentEffect) { currentEffect = e; }
EffectSource::~EffectSource() { currentEffect = previous; }
CastCharge::CastCharge(MagicCaster* c, MagicItem* s, float cost)
    : caster(c), spell(s), amount(cost), previous(currentCharge) { currentCharge = this; }
CastCharge::~CastCharge() { currentCharge = previous; }
const CastCharge* CastCharge::find(MagicCaster* c, MagicItem* s) {
    return currentCharge && currentCharge->caster == c && currentCharge->spell == s ? currentCharge : nullptr;
}

float ActorCalculation(unsigned hook, Actor* actor, unsigned attribute, float attributeValue, float amount) {
    VibAction e{};
    e.hook = hook;
    e.self_id = e.target_id = actor->GetFormID();
    e.self_is_player = actor == pPlayer;
    e.skill = attribute;
    e.skill_value = attributeValue;
    e.base_amount = amount;
    VibActionResult result{amount};
    RunAction(e, result);
    return static_cast<float>(result.amount);
}

void DescribeSpell(VibAction& e, MagicCaster* caster, MagicItem* spell, TESForm* item, MagicTarget* target) {
    auto* actor = caster->GetCasterAsActor();
    auto* self = caster->GetCasterStatsObject();
    auto* ref = target ? target->GetTargetStatsObject() : nullptr;
    e.self_id = self ? self->GetFormID() : 0;
    e.source_id = e.self_id;
    e.target_id = ref ? ref->GetFormID() : (!spell->HasTargetEffect() && !spell->HasTouchEffect() ? e.self_id : 0);
    e.self_is_player = actor && actor == pPlayer;
    e.spell_id = spell->GetMagicItemFormID();
    e.item_id = item ? item->GetFormID() : 0;
    e.spell_type = spell->GetSpellType();
    e.delivery = (spell->HasSelfEffect() ? 1u : 0u) | (spell->HasTouchEffect() ? 2u : 0u) | (spell->HasTargetEffect() ? 4u : 0u);
    if (actor) e.caster_magicka = actor->GetActorFloatValue(ActorValue::MAGICKA);
    e.skill = UINT32_MAX;
    if (auto* effect = spell->GetCostliestEffect(static_cast<MagicSystem::Range>(3), false)) {
        auto skill = MagicSystem::MagicSchoolToSkill(effect->GetMagicSchool());
        e.skill = skill;
        if (actor && ActorValue::IsSkill(skill)) e.skill_value = actor->GetActorFloatValue(skill);
    }
}
void DescribeActor(VibAction& e, Actor* subject, Actor* attacker) {
    e.self_id = e.target_id = subject->GetFormID();
    e.self_is_player = subject == pPlayer;
    e.source_id = attacker ? attacker->GetFormID() : 0;
    if (currentWeapon) e.item_id = currentWeapon->GetFormID();
    if (currentEffect && currentEffect->GetSpell() && currentEffect->GetTarget() &&
        currentEffect->GetTarget()->GetTargetStatsObject() == subject) {
        if (!e.source_id && currentEffect->GetCaster()) {
            auto* source = currentEffect->GetCaster()->GetCasterStatsObject();
            if (source) e.source_id = source->GetFormID();
        }
        if (auto* item = currentEffect->GetEnchantmentSource()) e.item_id = item->GetFormID();
        e.spell_id = currentEffect->GetSpell()->GetMagicItemFormID();
        e.spell_type = currentEffect->GetSpell()->GetSpellType();
        if (currentEffect->GetEffectItem()) e.effect_id = currentEffect->GetEffectItem()->GetEffectID();
        e.origin = VIB_ORIGIN_MAGIC;
    }
    e.health_before = subject->GetActorFloatValue(ActorValue::HEALTH);
    e.health_after = e.health_before;
}
DamageAction::DamageAction(Actor* actor, bool damage, Actor* source, unsigned origin, double delta)
    : Action(VIB_BEFORE_DAMAGE, damage && actor != recoveringHealth), victim(actor) {
    if (!interested) return;
    event.origin = origin;
    DescribeActor(event, actor, source);
    result.amount = event.base_amount = -delta;
}
void DamageAction::finish() {
    if (interested) {
        event.health_after = victim->GetActorFloatValue(ActorValue::HEALTH);
        committed();
    }
}
void DescribeTransfer(Action& a, TESObjectREFR* to, TESObjectREFR* from, TESForm* item, int count, unsigned origin) {
    if (!a.interested) return;
    a.event.self_id = a.event.target_id = to ? to->GetFormID() : 0;
    a.event.self_is_player = to && to == pPlayer;
    a.event.source_id = from ? from->GetFormID() : 0;
    a.event.item_id = item ? item->GetFormID() : 0;
    a.result.count = a.event.count = count;
    a.event.origin = origin;
}
void RestoreVetoedHealth(Actor* actor, float desired) {
    Actor* previous = recoveringHealth;
    recoveringHealth = actor;
    const float current = actor->GetActorFloatValue(ActorValue::HEALTH);
    // Repair existing damage before applying any reference-local extra health.
    if (desired > current) actor->GameModActorValue(ActorValue::HEALTH, desired - current, nullptr);
    const float remainder = desired - actor->GetActorFloatValue(ActorValue::HEALTH);
    if (remainder) actor->ScriptModActorValue(ActorValue::HEALTH, remainder, nullptr);
    recoveringHealth = previous;
}
void DescribeConsumption(Action& a, Actor* actor, TESForm* item) {
    DescribeTransfer(a, actor, actor, item, 1, VIB_ORIGIN_GAME);
    a.result.amount = a.event.base_amount = 1;
}
}
