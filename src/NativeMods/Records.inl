const RecordHooks* recordHooks;
bool recordsDirty = false;
std::shared_ptr<const RecordLayer> effectiveRecords;
std::atomic<unsigned> recordMask{0};
std::vector<uint32_t> listedRecords;

bool recordAccess(void* owner)
{
    if (!owner || !recordHooks || std::this_thread::get_id() != mainThread) return false;
    const auto state = static_cast<Package*>(owner)->state;
    return state == State::Loading || state == State::Active;
}

uint32_t VIB_MOD_CALL listRecords(void* owner, uint32_t type, const uint32_t** ids)
{
    if (!ids) return 0;
    *ids = nullptr;
    if (!recordAccess(owner) || !type) return 0;
    listedRecords.clear();
    recordHooks->list(type, listedRecords);
    std::sort(listedRecords.begin(), listedRecords.end());
    *ids = listedRecords.data();
    return static_cast<uint32_t>(listedRecords.size());
}

int VIB_MOD_CALL readRecord(void* owner, uint32_t id, VibRecord* out)
{
    return recordAccess(owner) && out && id && id >> 24 != 0xff && recordHooks->read(id, *out);
}

int VIB_MOD_CALL setRecord(void* owner, uint32_t id, uint32_t field, double value)
{
    VibRecord record{};
    if (field >= VIB_RECORD_FIELD_COUNT || !(value >= 0 && value <= 2147483647.0) ||
        (field != VIB_RECORD_WEIGHT && std::floor(value) != value) ||
        (field == VIB_RECORD_WEAPON_DAMAGE && value > 65535) ||
        !readRecord(owner, id, &record) || !(record.fields & (1u << field))) return 0;
    auto& layer = static_cast<Package*>(owner)->records;
    auto it = layer.find({id, field});
    if (it != layer.end() && it->second == value) return 1;
    layer[{id, field}] = value;
    recordsDirty = true;
    return 1;
}

int VIB_MOD_CALL clearRecord(void* owner, uint32_t id, uint32_t field)
{
    if (!recordAccess(owner) || !static_cast<Package*>(owner)->records.erase({id, field})) return 0;
    recordsDirty = true;
    return 1;
}

void publishRecords()
{
    if (!recordsDirty || !recordHooks) return;
    recordsDirty = false;
    auto next = std::make_shared<RecordLayer>();
    for (auto* p : activationOrder) {
        if (p->state != State::Active || (p->modifierOnly && !p->enabled)) continue;
        for (auto& item : p->records) next->insert_or_assign(item.first, item.second);
    }
    auto previous = std::atomic_load(&effectiveRecords);
    if ((!previous && next->empty()) || (previous && *previous == *next)) return;
    auto changes = [](const RecordLayer& a, const RecordLayer& b) {
        unsigned fields = 0;
        for (const auto& item : a) {
            auto it = b.find(item.first);
            if (it == b.end() || it->second != item.second) fields |= 1u << item.first.second;
        }
        return fields;
    };
    const RecordLayer empty;
    const auto& old = previous ? *previous : empty;
    const unsigned changed = changes(*next, old) | changes(old, *next);
    unsigned mask = 0;
    for (const auto& item : *next) mask |= 1u << item.first.second;
    std::atomic_store(&effectiveRecords, std::shared_ptr<const RecordLayer>(next));
    recordMask.store(mask, std::memory_order_release);
    if (recordHooks->changed) recordHooks->changed(changed);
}
