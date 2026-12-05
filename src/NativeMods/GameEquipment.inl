namespace NativeMods {
static thread_local EquipmentAction* equipmentScope;

static void describeStack(VibAction& e, ExtraDataList* stack) {
    e.has_instance = stack != nullptr;
    e.instance_health = stack ? stack->GetHealth() : -1;
    e.instance_charge = stack ? stack->GetCharge() : -1;
    e.stack_count = stack ? stack->GetCount() : 0;
    e.worn_left = stack && stack->GetWorn(true);
    auto* poison = stack ? stack->GetPoison() : nullptr;
    e.instance_poison = poison ? poison->GetFormID() : 0;
#if defined(TES4_PTR64) && !defined(__SWITCH__)
    e.instance_id = stack ? StackToken(stack) : 0;
#endif
}

EquipmentAction::EquipmentAction(unsigned first, Actor* actor, TESBoundObject* item, int count,
                                 ExtraDataList* extra, bool forced, bool enabled, Mode mode)
    : Action(first, enabled) {
    // Track replacements even if only the displaced item's unequip hook has subscribers.
    if (!enabled || !actor || !item || (!interested && !(first == VIB_BEFORE_EQUIP &&
        HasActions(VIB_BEFORE_UNEQUIP, VIB_AFTER_UNEQUIP))) || (pSaveLoadGame && pSaveLoadGame->GetLoading())) {
        interested = false;
        return;
    }
    previous = equipmentScope;
    if (previous && (previous->event.hook == first || previous->event.hook == first + 1) &&
        previous->event.self_id == actor->GetFormID() && previous->event.item_id == item->GetFormID()) {
        interested = false;
        return;
    }
    owner = true;
    event.self_id = event.target_id = actor->GetFormID(); event.self_is_player = actor == pPlayer;
    event.item_id = item->GetFormID(); event.origin = VIB_ORIGIN_GAME; event.forced = forced;
    result.count = event.count = count;
    if (mode == NotifyCommitted) ++event.hook;
    else if (interested) {
        if (!extra && first == VIB_BEFORE_UNEQUIP)
            if (auto* inventory = actor->GetExtra()->GetContainerChanges()) extra = inventory->WearingObject(item, false);
        describeStack(event, extra);
    }
    equipmentScope = this;
}

bool EquipmentAction::allowed() {
    if (begin()) return true;
    if (previous && (event.hook == VIB_BEFORE_UNEQUIP || event.hook == VIB_ON_UNEQUIP))
        previous->blocked = true;
    return false;
}
bool EquipmentAction::replacementBlocked() const {
    return owner ? blocked : equipmentScope && equipmentScope->blocked;
}

void EquipmentAction::didChange(unsigned first, Actor* actor, TESBoundObject* item, ExtraDataList* stack, bool left) {
    auto* scope = equipmentScope;
    if (!scope || !scope->interested || scope->event.hook != first + 1 ||
        scope->event.item_id != item->GetFormID() || scope->event.self_id != actor->GetFormID()) return;
    describeStack(scope->event, stack);
    scope->result.count = scope->event.count = scope->event.stack_count;
    scope->event.worn_left = left;
    scope->changed = true;
}

EquipmentAction::~EquipmentAction() {
    if (!owner) return;
    equipmentScope = previous;
    if (changed) committed();
}
}
