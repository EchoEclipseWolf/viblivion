#pragma once
#include "../../sdk/native/include/viblivion_actor_details.h"
#include "../../sdk/native/include/viblivion_geography.h"
#include "../../sdk/native/include/viblivion_overlay.h"
#include "../../sdk/native/include/viblivion_world_draw.h"
#include "../../sdk/native/include/viblivion_world_map.h"
#include "../../sdk/native/include/viblivion_effects.h"
#include <cstddef>
#include <vector>
#include "../../sdk/native/include/viblivion_world.h"

namespace NativeMods
{
class NavigationSnapshot;
struct RecordHooks;
struct DisplayHooks {
    VibActorDetailsService details;
    decltype(VibOverlayService::project) project;
    void (*clear)();
    void (*panel)(const char* owner, const VibPanel&);
    bool (*pressed)(uint32_t chord);
    void (*scanNavigation)(NavigationSnapshot&) = nullptr;
    void* (*buildGeometry)(const std::vector<VibDrawVertex>& lines, const std::vector<VibDrawVertex>& triangles) = nullptr;
    void (*dropGeometry)(void*) = nullptr;
    int (*setPathEdge)(uint32_t, uint32_t, uint32_t, uint32_t, bool) = nullptr;
    void* (*updateSprites)(void* previous, const char* texture, const std::vector<VibSceneSprite>& sprites) = nullptr;
    bool (*castSegment)(VibEffectPoint, VibEffectPoint, VibEffectPoint&) = nullptr;
    decltype(VibActorDetailsService11::profile) profile = nullptr;
    decltype(VibActorDetailsService11::skills) skills = nullptr;
    const VibGeographyService* geography = nullptr;
    decltype(VibGeographyService11::actor_pose) actorPose = nullptr;
    bool (*activate)(uint32_t reference, uint32_t expectedBase) = nullptr;
    bool (*notify)(const char* text, float seconds) = nullptr;
    bool (*playShader)(uint32_t reference, uint32_t shader, float seconds) = nullptr;
    // A null settings pointer retires the field on omission, failure or unload.
    bool (*blizzard)(const VibEffectFrame*, const VibEffectPoint*, const VibBlizzardSettings*) = nullptr;
    bool (*mapFrame)(VibMapFrame&) = nullptr;
    bool (*mapDraw)(const VibMapLayer&) = nullptr;
    bool (*held)(uint32_t chord) = nullptr;
    int (*mapPlayback)(const VibMapPlayback&, float&) = nullptr;
    int (*mapSnapshot)(VibMapIcon*) = nullptr;
    uint32_t (*mapTravel)() = nullptr;
    bool (*mapReplay)(const VibMapReplay*) = nullptr; // nullptr restores the live map
};
using Log = void (*)(const char*);
using LookupForm = decltype(VibHost::lookup_form);
using ReadActor = decltype(VibActorService::read);
// Engine scanners fill a small row batch inline. The cache receives a span
// instead of making an indirect call for every loaded reference.
class ActorBatch {
public:
    using Sink = void (*)(void*, const VibActiveActor*, std::size_t);
    ActorBatch(void* context, Sink sink) : context(context), sink(sink) {}
    void add(const VibActiveActor& row) {
        rows[count++] = row;
        if (count == Capacity) flush();
    }
    void flush() {
        if (count) sink(context, rows, count);
        count = 0;
    }
private:
    static constexpr std::size_t Capacity = 64;
    void* context;
    Sink sink;
    std::size_t count = 0;
    VibActiveActor rows[Capacity];
};
using IsEnemy = bool (*)(uint32_t actor, uint32_t center);
using ScanWorld = void (*)(ActorBatch&);
using ScanActors = void (*)(ActorBatch&, uint32_t firstTier, uint32_t lastTier); // High to Low, inclusive.

// The co-save can also pass through a package's data on a build without a native loader.
using SaveWriter = void (*)(const char* id, uint32_t schema, const uint8_t* data, uint32_t size);
constexpr uint32_t MaxPackageId = 96;
constexpr uint32_t MaxRecordLength = 1 + MaxPackageId + VIB_MOD_MAX_SAVE_BYTES;
void WriteRecords(SaveWriter writer);
bool StageRecord(uint32_t schema, const uint8_t* record, uint32_t length);
void ClearPendingRecords();
void FinishLoad(bool success);

// Native command adapters resolve game references before calling the package.
// Field names and text are borrowed for this synchronous call. A null text maps to nil.
// Up to 32 distinct field names (1..63 bytes), finite numbers and text up to
// 4096 bytes. The runtime adds saveGeneration when it delivers the argument table.
struct ScriptCommandField {
    enum class Type { Number, Text };
    const char* name;
    Type type;
    union { double number; const char* text; };
    ScriptCommandField(const char* key, double value) : name(key), type(Type::Number), number(value) {}
    ScriptCommandField(const char* key, const char* value) : name(key), type(Type::Text), text(value) {}
};

#if defined(VIBLIVION)
bool IsCommandProviderActive(const char* packageId);
bool InvokeScriptCommand(const char* packageId, uint32_t opcode, const ScriptCommandField* fields, size_t count, double& result);
struct EffectInput { const char* slot; float intensity; };
bool HasEffectHandlers();
// The return mask identifies engine inputs replaced during this pass (up to 32).
uint32_t RunEffectPass(const EffectInput* inputs, unsigned count, const VibEffectFrame& frame,
                       const VibEffectPoint* wind = nullptr);
void ClearEffectVisuals();
void Start(Log log, LookupForm lookup, ReadActor readActor, ScanActors scan = nullptr,
           ScanWorld scanWorld = nullptr, IsEnemy isEnemy = nullptr, const DisplayHooks* display = nullptr,
           const RecordHooks* records = nullptr, bool beforeRecords = false);
void Frame(bool worldReady);
void PollShortcuts();
void InvalidateActorViews();
void Dispatch(const VibEvent& event);
#else
inline bool IsCommandProviderActive(const char*) { return false; }
inline bool InvokeScriptCommand(const char*, uint32_t, const ScriptCommandField*, size_t, double&) { return false; }
inline void Start(Log, LookupForm, ReadActor, ScanActors = nullptr, ScanWorld = nullptr, IsEnemy = nullptr, const DisplayHooks* = nullptr, const RecordHooks* = nullptr, bool = false) {}
inline void Frame(bool) {}
inline void PollShortcuts() {}
inline void InvalidateActorViews() {}
inline void Dispatch(const VibEvent&) {}
#endif
}
