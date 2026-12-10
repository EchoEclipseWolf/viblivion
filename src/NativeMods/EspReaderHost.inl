namespace {
struct EspReaderInstance {
    std::unique_ptr<void, decltype(&DestroyEspReader)> vm{nullptr, DestroyEspReader};
    std::mutex lock;
    std::string package;
    std::set<std::pair<uint32_t, uint32_t>> conditions;
    std::shared_ptr<std::atomic<bool>> active;
    // A broken decoder for one file and record type cannot suppress other files
    // or query types. Keep no per-file state on the normal successful path.
    std::map<uint32_t, std::map<std::string, unsigned, std::less<>>> failures;
};
std::deque<EspReaderInstance> espInstances;
std::map<uint32_t, std::vector<EspReaderInstance*>> espReaders;

void prepareReader(Package& p, std::set<std::string>& visited)
{
    if (!visited.insert(p.id).second || p.state != State::Ready) return;
    for (const auto& id : p.requiredProviders) {
        auto& provider = packages.at(id);
        prepareReader(provider, visited);
        if (provider.state == State::Rejected) { reject(p, "required provider failed: " + id); return; }
    }
    for (const auto& id : p.optionalProviders) prepareReader(packages.at(id), visited);
    if (p.readerModule.empty() || !p.enabled) return;
    // The early VM exposes only the record and logging. Game scripts start on the first frame.
    p.host.context = &p;
    p.host.log = modLog;
    auto* vm = CreateEspReader(&p.host, (p.directory / "res").u8string().c_str(), p.readerModule.c_str());
    if (!vm) { reject(p, "ESP reader failed to initialize"); return; }
    auto& reader = espInstances.emplace_back();
    reader.vm.reset(vm);
    reader.package = p.id;
    reader.conditions = p.conditions;
    reader.active = p.readerActive = std::make_shared<std::atomic<bool>>(true);
    for (uint32_t type : p.readerTypes) espReaders[type].push_back(&reader);
}

void prepareEspReaders()
{
    std::set<std::string> visited;
    for (auto& [id, p] : packages) prepareReader(p, visited);
}
}

bool HasEspReaders(uint32_t type) { return espReaders.find(type) != espReaders.end(); }

void DecodeEspRecord(const EspRecord& record, EspEdits& output)
{
    const auto it = espReaders.find(record.type);
    if (it == espReaders.end()) return;
    for (auto* reader : it->second) {
        if (!reader->active->load()) continue;
        if (record.type == uint32_t(FileQuery::Condition) && !reader->conditions.empty() &&
            !reader->conditions.count({record.function,record.argument})) continue;
        EspEdits edit;
        {
            std::lock_guard<std::mutex> guard(reader->lock);
            if (!reader->active->load()) continue;
            auto& failures = reader->failures[record.type];
            const char* source = record.filename ? record.filename : "";
            auto failed = failures.find(source);
            if (failed != failures.end() && failed->second >= 3) continue;
            if (!RunEspReader(reader->vm.get(), record, edit)) {
                const std::string label = record.event ? std::string(record.event) + " function=" + std::to_string(record.function) :
                    std::string(source) + " form=" + std::to_string(record.formId);
                report(reader->package, "failed ESP reader for " + label);
                // Save-time queries can have no source file. They must not disable other callers.
                if (*source && ++failures[source] >= 3)
                    report(reader->package, "skipping this record type for the rest of the file after three failures: " + label);
                continue;
            }
            if (failed != failures.end()) failures.erase(failed);
        }
        // A later reader can replace the same span. Partial overlap would consume
        // another reader's chunks, so discard that callback's complete edit.
        bool overlaps = false;
        for (const auto& [start, e] : edit.effects) {
            auto next = output.effects.lower_bound(start);
            if (next != output.effects.begin() && std::prev(next)->second.lastOffset >= start) overlaps = true;
            if (next != output.effects.end() && next->first <= e.lastOffset &&
                (next->first != start || next->second.lastOffset != e.lastOffset)) overlaps = true;
        }
        if (overlaps) { report(reader->package, "overlapping ESP effect spans"); continue; }
        if (edit.skill.first) { output.skill = edit.skill; output.skill.provider = reader->package; }
        if (edit.formReference) output.formReference = true;
        if (!edit.alias.empty()) output.alias = std::move(edit.alias);
        if (edit.assetSlot > 0 && edit.assetSlot < 255) output.assetSlot = edit.assetSlot;
        if (edit.acceptModel) output.acceptModel = true;
        output.diagnostics |= edit.diagnostics;
        if (edit.setting.code) output.setting = std::move(edit.setting);
        for (const auto& [from,to] : edit.effectCodes) output.effectCodes[from] = to;
        for (auto& [offset,e] : edit.effects) output.effects[offset] = std::move(e);
    }
}
