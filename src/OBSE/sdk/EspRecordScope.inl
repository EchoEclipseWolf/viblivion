#include "OBSE/sdk/EspRecordScope.h"

thread_local EspRecordScope* EspRecordScope::current = nullptr;

EspRecordScope::EspRecordScope(TESFile* input) : previous(current), file(input)
{
    current = this;
    const auto* form = file->GetFormData();
    if (!NativeMods::HasEspReaders(form->form)) return;
    NativeMods::EspRecord record{form->form, form->iFormID, file->GetCompileIndex(), file->GetFilename(), {}, {}, file,
        [](void* context, uint32_t value) { TESForm::AddCompileIndex(value, static_cast<TESFile*>(context)); return value; }};
    for (int i = 1, count = file->GetMasterList()->ItemsInList(); i <= count; ++i) {
        auto* master = file->GetIndexFile(i);
        record.masters.push_back(master ? master->GetCompileIndex() : UINT32_MAX);
    }
    // NextChunk follows the file's existing compressed/XXXX handling. Rewind
    // before returning so the actual form loader always starts at its first chunk.
    struct Rewind { TESFile* f; ~Rewind() { f->TESRewindChunk(); } } rewind{file};
    do {
        const auto tag = file->GetTESChunk();
        if (!tag) break;
        const auto offset = file->GetChunkRecordOffset(), size = file->GetChunkSize();
        if (file->GetRecordPayloadSize() > 4 * 1024 * 1024 || record.chunks.size() >= 8192 ||
            uint64_t(offset) + 6 + size > file->GetRecordPayloadSize()) return;
        auto& chunk = record.chunks.emplace_back();
        chunk.tag = tag;
        chunk.offset = offset;
        chunk.bytes.resize(size);
        if (size && !file->GetChunkData(&chunk.bytes[0], size)) return;
    } while (file->NextChunk());
    edits = std::make_unique<NativeMods::EspEdits>();
    NativeMods::DecodeEspRecord(record, *edits);
}
EspRecordScope::~EspRecordScope() { current = previous; }
const NativeMods::EspEdits* EspRecordScope::Current(const TESFile* file)
{
    return current && current->file == file ? current->edits.get() : nullptr;
}

UInt32 MagicExtensions::EffectCode(TESFile* file, UInt32 value)
{
    if (const auto* edits = EspRecordScope::Current(file)) {
        const auto it = edits->effectCodes.find(value);
        if (it != edits->effectCodes.end()) return it->second;
    }
    return value;
}

bool MagicExtensions::ApplyEffectEntry(EffectItemList* list, TESFile* file, bool& more)
{
    const auto* edits = EspRecordScope::Current(file);
    if (!edits) return false;
    const auto found = edits->effects.find(file->GetChunkRecordOffset());
    if (found == edits->effects.end()) return false;
    const auto& effect = found->second;
    auto id = static_cast<MagicSystem::EffectID>(effect.code);
    auto* setting = effect.code ? EffectSettingCollection::GetEffectSetting(id) : nullptr;
    if (setting) {
        auto* item = new EffectItem(setting);
        EIData(item) = {id, SInt32(effect.magnitude), SInt32(effect.area), SInt32(effect.duration),
            static_cast<MagicSystem::Range>(effect.range), static_cast<ActorValue::Index>(effect.actorValue)};
        if (effect.hasProperties) {
            const auto& data = effect.properties;
            Store(item, data);
            if (auto* script = EIScript(item)) {
                if (effect.scriptData) {
                    script->iScriptID = data.script;
                    script->iMagicSchool = static_cast<MagicSystem::School>(data.school);
                    script->iVisualsEffectID = static_cast<MagicSystem::EffectID>(data.visual);
                    script->bHostile = data.hostile;
                }
                if (effect.scriptName) script->cEffectName.Set(data.name.c_str(), 0);
            }
        }
        list->AddItem(item);
    }
    for (unsigned i = 0; i < effect.chunkCount; ++i)
        if (!file->NextChunk()) { more = false; return true; }
    more = true;
    return true;
}
