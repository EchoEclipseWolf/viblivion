#include "NativeMods/NativeMods.h"
#include <cstdio>
#include <cstring>
#include <string>
#include <vector>

static int VIB_MOD_CALL lookup(const char* filename, uint32_t id, VibForm* out)
{
    if (std::strcmp(filename, "Oblivion.esm") || id != 0x14) return 0;
    *out = {0x14, 0x31};
    return 1;
}

static VibActorSnapshot player{7, 0x100, 75.5f, "First actor"};
static int VIB_MOD_CALL readActor(uint32_t id, VibActorSnapshot* out)
{
    if (id != 0x14 || !player.base_id) return 0;
    *out = player;
    return 1;
}

static void dump(const char* id, uint32_t schema, const uint8_t* bytes, uint32_t size)
{
    std::printf("record %s schema=%u bytes=", id, schema);
    for (uint32_t i = 0; i < size; ++i) std::printf("%02x", bytes[i]);
    std::puts("");
}

static bool stage(const std::string& id, uint32_t schema, const std::vector<uint8_t>& payload)
{
    std::vector<uint8_t> bytes{static_cast<uint8_t>(id.size())};
    bytes.insert(bytes.end(), id.begin(), id.end());
    bytes.insert(bytes.end(), payload.begin(), payload.end());
    return NativeMods::StageRecord(schema, bytes.data(), static_cast<uint32_t>(bytes.size()));
}

int liveControls(const std::string& stage);
int assetOverrides(bool restored);
int codePackageAssets(bool restarted);

int frameworkReload(bool legacy);
int runActorLoad(const char* mode);
void scanFixture(NativeMods::ActorBatch&, uint32_t, uint32_t);
void scanWorldFixture(NativeMods::ActorBatch&);
bool enemyFixture(uint32_t, uint32_t);

int runDiagnostics();
int liveCatalog();
int checkModPage(bool restored);

int editableSystems();
int weatherEffects();
int areaHarvest();
int herosPath();
const NativeMods::RecordHooks& fixtureRecordHooks();

int main(int argc, char** argv)
{
    if (argc == 2 && !std::strcmp(argv[1], "heros-path"))
        return herosPath();
    if (argc == 2 && !std::strcmp(argv[1], "area-harvest"))
        return areaHarvest();
    if (argc == 2 && !std::strcmp(argv[1], "weather-effects")) return weatherEffects();
    if (argc == 2 && std::strcmp(argv[1], "diagnostic-tools") == 0) return runDiagnostics();
    if (argc == 2 && std::strcmp(argv[1], "live-catalog") == 0) return liveCatalog();
    if (argc == 2 && std::string(argv[1]) == "editable") return editableSystems();
    const bool queryTest = argc == 2 && std::string(argv[1]).find("query-") == 0;
    NativeMods::Start([](const char* line) { std::puts(line); }, lookup,
                      argc == 2 && !std::strcmp(argv[1], "no-actors") ? nullptr : readActor,
                      queryTest ? scanFixture : nullptr, queryTest ? scanWorldFixture : nullptr, enemyFixture, nullptr,
                      argc == 2 && !std::strncmp(argv[1], "managed", 7) ? &fixtureRecordHooks() : nullptr);
    if (argc == 2 && (!std::strcmp(argv[1], "mod-page") || !std::strcmp(argv[1], "mod-page-restored")))
        return checkModPage(!std::strcmp(argv[1], "mod-page-restored"));
    if (queryTest) return runActorLoad(argv[1]);
    if (argc == 2 && !std::strncmp(argv[1], "managed", 7)) return frameworkReload(std::string(argv[1])=="managed-legacy");
    if (argc == 2 && !std::strncmp(argv[1], "code-assets-", 12))
        return codePackageAssets(!std::strcmp(argv[1], "code-assets-restarted"));
    if (argc == 2 && !std::strncmp(argv[1], "asset-", 6)) return assetOverrides(!std::strcmp(argv[1], "asset-restored"));
    if (argc == 2 && !std::strncmp(argv[1], "controls-", 9)) return liveControls(argv[1]);
    if (argc == 2 && !std::strcmp(argv[1], "actors")) {
        NativeMods::Dispatch({sizeof(VibEvent), VIB_EVENT_GAME_LOADED, 0, 0, 0});
        player = {7, 0x200, 25.25f, "Second actor"};
        NativeMods::Dispatch({sizeof(VibEvent), VIB_EVENT_NEW_GAME, 0, 0, 0});
        player = {};
        NativeMods::Dispatch({sizeof(VibEvent), VIB_EVENT_HEALTH_DAMAGE, 0x14, 0, -2});
        return 0;
    }
    if (argc == 2 && !std::strcmp(argv[1], "saves")) {
        if (stage("", 1, {2}) || stage("UPPER", 1, {2}) || stage("valid", 0, {2}) || stage("valid", 1, {}) ||
            stage("large", 1, std::vector<uint8_t>(VIB_MOD_MAX_SAVE_BYTES + 1)) ||
            !stage("example.journal", 1, {41}) || stage("example.journal", 1, {99}) ||
            !stage("absent", 87, {0, 255})) return 1;
        NativeMods::FinishLoad(true);
        NativeMods::Dispatch({sizeof(VibEvent), VIB_EVENT_GAME_LOADED, 0, 0, 0});
        if (!stage("aborted", 2, {3})) return 2;
        NativeMods::FinishLoad(false);
        NativeMods::WriteRecords(dump);
        if (!stage("example.journal", 9, {255, 0})) return 3;
        NativeMods::FinishLoad(true);
        NativeMods::Dispatch({sizeof(VibEvent), VIB_EVENT_GAME_LOADED, 0, 0, 0});
        NativeMods::WriteRecords(dump);
        NativeMods::FinishLoad(true);
        std::puts("empty world");
        NativeMods::WriteRecords(dump);
        return 0;
    }
    NativeMods::Dispatch({sizeof(VibEvent), VIB_EVENT_GAME_LOADED, 0, 0, 0});
    NativeMods::Dispatch({sizeof(VibEvent), VIB_EVENT_HEALTH_DAMAGE, 0x14, 0, -2});
    return 0;
}
