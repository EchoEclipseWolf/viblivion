#pragma once
#include <cstdint>
#include <map>
#include <string>
#include <vector>

namespace NativeMods {
struct EspChunk {
    uint32_t tag, offset;
    std::string bytes;
};
// Reserved non-record queries use a disjoint key space below printable FourCCs.
enum class FileQuery : uint32_t { Condition = 1, Asset, Alias, Compiler, Model };
enum DiagnosticSupport : uint32_t { Errors = 1, Warnings = 2 };
struct ModelPlacement {
    const char* world;
    const char* model;
    int x, y;
    uint32_t count;
    float position[3], rotation[3], scale;
};
struct EspRecord {
    uint32_t type, formId, slot;
    const char* filename;
    std::vector<uint32_t> masters;
    std::vector<EspChunk> chunks;
    void* file;
    uint32_t (*resolveForm)(void*, uint32_t);
    const ModelPlacement* placement = nullptr;
    const char* event = nullptr;
    const char* description = nullptr;
    uint32_t function = 0, argument = 0, value = 0;
};
struct MagicSettingProperties {
    std::map<std::string, uint32_t> metadata;
    bool resolvedAssociated = false, hasBeneficial = false, beneficial = false;
};
enum MagicField : uint32_t {
    Hostile = 1u << 0, Beneficial = 1u << 1, ScriptID = 1u << 2, School = 1u << 3,
    Name = 1u << 4, Visual = 1u << 5, Cost = 1u << 6, Resist = 1u << 7, Icon = 1u << 8
};
struct MagicItemProperties {
    bool hostile = false, beneficial = false;
    uint32_t mask = 0, script = 0, school = 0, visual = 0, resist = 0;
    float cost = 0;
    std::string name, icon;
};
struct DecodedSetting {
    uint32_t code = 0, associated = 0, resistance = 0, flags = 0;
    MagicSettingProperties properties;
    std::string editorId;
    bool hasEditorId = false, hasFlags = false, hasResistance = false;
};
struct DecodedEffect {
    uint32_t code = 0, magnitude = 0, area = 0, duration = 0, range = 0, actorValue = 0;
    uint32_t lastOffset = 0, chunkCount = 0;
    MagicItemProperties properties;
    bool hasProperties = false, scriptData = false, scriptName = false;
};
struct EspEdits {
    struct Skill {
        uint32_t first = 0, last = 0, key = 0, aliasForm = 0, nameForm = 0;
        std::string name, provider;
    } skill;
    bool formReference = false, acceptModel = false;
    std::string alias;
    uint32_t assetSlot = UINT32_MAX, diagnostics = 0;
    DecodedSetting setting;
    std::map<uint32_t, uint32_t> effectCodes;
    std::map<uint32_t, DecodedEffect> effects;
};
#ifdef TES4_PTR64
bool HasEspReaders(uint32_t recordType);
void DecodeEspRecord(const EspRecord&, EspEdits&);
#else
inline bool HasEspReaders(uint32_t) { return false; }
inline void DecodeEspRecord(const EspRecord&, EspEdits&) {}
#endif
inline EspEdits QueryFile(FileQuery kind, const char* name, const char* description = nullptr,
                          uint32_t function = 0, uint32_t argument = 0, uint32_t value = 0,
                          const ModelPlacement* placement = nullptr)
{
    EspEdits out;
    if (!HasEspReaders(uint32_t(kind))) return out;
    EspRecord input{};
    input.type = uint32_t(kind);
    input.filename = name ? name : "";
    input.description = description;
    input.placement = placement;
    input.function = function;
    input.argument = argument;
    input.value = value;
    switch (kind) {
    case FileQuery::Condition: input.event = "condition"; break;
    case FileQuery::Asset: input.event = "asset"; break;
    case FileQuery::Alias: input.event = "alias"; break;
    case FileQuery::Model: input.event = "model"; break;
    case FileQuery::Compiler: input.event = "compiler"; break;
    }
    DecodeEspRecord(input, out);
    return out;
}
}
