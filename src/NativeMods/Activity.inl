// Included in the desktop host translation unit.
namespace NativeMods
{
std::atomic<uint64_t> recording{0};
namespace
{
uint64_t ticks()
{
    using namespace std::chrono;
    return duration_cast<nanoseconds>(steady_clock::now().time_since_epoch()).count();
}
struct FormNames {
    std::mutex lock;
    std::unordered_map<const void*, std::string> names;
};
// Forms can be destroyed after the engine's static objects during shutdown.
FormNames& formNames()
{
    static auto* names = new FormNames;
    return *names;
}
std::mutex activityLock;
thread_local ActivityScope* running;
// Loaded script forms aggregate across instances. Unnumbered scripts and
// callbacks use their stable in-process identity for this interval.
std::unordered_map<uint32_t, VibActivityRow> forms;
std::unordered_map<const void*, VibActivityRow> instances;
std::vector<VibActivityRow> completed;
uint64_t startedAt, sequence, nextEpoch;
double duration;
bool requested;

void resetActivity()
{
    requested = false;
    if (!recording.load(std::memory_order_relaxed)) return;
    std::lock_guard<std::mutex> guard(activityLock);
    recording.store(0, std::memory_order_relaxed);
    forms.clear();
    instances.clear();
    duration = 0;
    ++sequence;
}

VibActivitySample requestSample()
{
    requested = true;
    if (!recording.load(std::memory_order_relaxed)) {
        startedAt = ticks();
        recording.store(++nextEpoch, std::memory_order_relaxed);
    }
    return {sequence, duration, duration ? uint32_t(completed.size()) : 0, completed.data()};
}

void publishActivity()
{
    requested = false;
    if (!recording.load(std::memory_order_relaxed)) return;
    uint64_t now = ticks();
    if (now - startedAt < 1000000000) return;
    std::lock_guard<std::mutex> guard(activityLock);
    completed.clear();
    for (const auto& entry : forms)
        completed.push_back(entry.second);
    for (const auto& entry : instances)
        completed.push_back(entry.second);
    forms.clear();
    instances.clear();
    duration = double(now - startedAt) / 1e9;
    startedAt = now;
    ++sequence;
}
} // namespace

void RememberFormName(const void* form, const char* name)
{
    auto& table = formNames();
    std::lock_guard<std::mutex> guard(table.lock);
    if (name)
        table.names[form] = name;
    else
        table.names.erase(form);
}

void CopyFormName(const void* form, char* out, size_t size)
{
    auto& table = formNames();
    std::lock_guard<std::mutex> guard(table.lock);
    auto it = table.names.find(form);
    std::snprintf(out, size, "%s", it == table.names.end() ? "" : it->second.c_str());
}

void ActivityScope::begin(uint32_t kind, const void* identity, uint32_t id, const char* name)
{
    key = identity;
    formId = id;
    source = kind;
    label = name;
    parent = running;
    running = this;
    nested = 0;
    start = ticks();
}

void ActivityScope::finish()
{
    uint64_t elapsed = ticks() - start;
    running = parent;
    if (parent && parent->epoch == epoch) parent->nested += elapsed;
    std::lock_guard<std::mutex> guard(activityLock);
    if (recording.load(std::memory_order_relaxed) != epoch) return;
    auto& row = formId ? forms[formId] : instances[key];
    if (!row.calls) {
        row.kind = source;
        row.form_id = formId;
        if (source == VIB_ACTIVITY_SCRIPT) CopyFormName(key, row.name, sizeof(row.name));
        if (!row.name[0] && label) std::snprintf(row.name, sizeof(row.name), "%s", label);
        if (!row.name[0]) std::snprintf(row.name, sizeof(row.name), "Script %08X", formId);
    }
    ++row.calls;
    row.self_ns += elapsed - nested;
}
} // namespace NativeMods
