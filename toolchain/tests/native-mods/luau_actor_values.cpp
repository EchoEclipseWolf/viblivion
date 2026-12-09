#include "NativeMods/Luau/Framework.h"
#include "NativeMods/Luau/Runtime.h"
#include "NativeMods/NativeMods.h"
#include <cstdio>
#include <iterator>
#include <memory>
#include <stdexcept>
#include <vector>

namespace NativeMods {
const FrameworkMethods* ImportedMethods(void*, const char*, uint32_t) { return nullptr; }
}

namespace {
struct Save {
    uint32_t schema{};
    std::vector<uint8_t> data;
    bool writable = true;
};

void test(const char* resources)
{
    Save save;
    VibHost host{};
    host.context = &save;
    host.log = [](void*, const char* msg) { std::puts(msg); };
    host.import_service = [](void*, const char*, uint32_t, uint32_t, uint32_t) -> const void* { return nullptr; };
    host.get_save_data = [](void* p, VibSaveData* out) {
        const auto& s = *static_cast<Save*>(p);
        *out = {s.schema, static_cast<uint32_t>(s.data.size()), s.data.data()};
        return s.schema ? 1 : 0;
    };
    host.set_save_data = [](void* p, uint32_t schema, const void* bytes, uint32_t size) {
        auto& s = *static_cast<Save*>(p);
        if (!s.writable) return 0;
        s.schema = schema;
        s.data.clear();
        if (size) {
            auto* ptr = static_cast<const uint8_t*>(bytes);
            s.data.assign(ptr, ptr + size);
        }
        return 1;
    };
    const auto& runtime = *NativeMods::LuauRuntime();
    std::unique_ptr<void, decltype(runtime.destroy)> vm(runtime.create(&host, resources), runtime.destroy);
    if (!vm || !NativeMods::LuauHasScriptCommand(vm.get())) throw std::runtime_error("package activation");
    uint32_t actorId = 20, tokenId = 0x1000805;
    const char* actorKey = "oblivion.esm:20";
    const char* modifier = "max";
    double base = 0;
    uint32_t gen = 0;
    auto invoke = [&](uint32_t op, double amount, double& result) {
        const NativeMods::ScriptCommandField args[] = {
            {"actorId", double(actorId)}, {"actorKey", actorKey}, {"actorBaseKey", "oblivion.esm:7"},
            {"tokenId", double(tokenId)}, {"valueId", double(tokenId)}, {"valueKey", "demo.esp:2053"},
            {"modifier", modifier}, {"value", amount}, {"base", base}
        };
        return NativeMods::LuauScriptCommand(vm.get(), op, args, std::size(args), gen, result);
    };
    auto call = [&](uint32_t op, double value, double expected) {
        double result = 0;
        if (!invoke(op, value, result) || result != expected) {
            std::fprintf(stderr, "%04x(%g) returned %g, expected %g\n", op, value, result, expected);
            throw std::runtime_error("unexpected command result");
        }
    };
    call(0x4003, 100, 100);    // Fortify through code, restore through token.
    call(0x4006, -100, 0);
    if (save.schema || !save.data.empty()) throw std::runtime_error("empty modifier collection persisted");
    call(0x4007, -4, -4);
    modifier = "damage";
    call(0x4003, 5, 0);
    call(0x4003, -10, -10);
    modifier = "script";
    call(0x4006, 3, 3);
    modifier = "base";
    call(0x4007, 8, 8);
    base = 2.5;
    call(0x4009, 0, 10.5);
    call(0x400b, 0, 10.5); // A negative max modifier contributes only to current.
    call(0x400d, 0, -0.5);
    const Save previous = save;
    actorId = 21;
    actorKey = "demo.esp:21";
    call(0x400c, 0, 10.5); // Two actors sharing the same TESActorBase.
    ++gen;
    save = {};
    call(0x400d, 0, 2.5);
    save = previous;
    ++gen;
    actorId = 20;
    actorKey = "oblivion.esm:20";
    tokenId = 0x4000805; // same token with another load index
    call(0x400c, 0, -0.5);
    save.writable = false;
    double ignored;
    if (invoke(0x4007, 40, ignored))
        throw std::runtime_error("write failure accepted");
    call(0x4005, 0, 8);
    ++gen;
    save = {2, {0xaa}};
    if (invoke(0x4007, 40, ignored) ||
        save.schema != 2 || save.data != std::vector<uint8_t>{0xaa})
        throw std::runtime_error("unknown schema did not survive");
}
}

int main(int argc, char** argv)
{
    if (argc != 2) return 2;
    try { test(argv[1]); }
    catch (const std::exception& e) { std::fprintf(stderr, "%s\n", e.what()); return 1; }
    return 0;
}
