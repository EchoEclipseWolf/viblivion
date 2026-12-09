#include "NativeMods/Luau/Framework.h"
#include "NativeMods/Luau/Runtime.h"
#include "NativeMods/NativeMods.h"
#include <cstdio>
#include <initializer_list>
#include <memory>
#include <vector>

namespace NativeMods {
const FrameworkMethods* ImportedMethods(void*, const char*, uint32_t) { return nullptr; }
}

int main(int argc, char** argv)
{
    if (argc != 2) return 2;
    struct Save { uint32_t schema{}; std::vector<uint8_t> bytes; } save;
    VibHost host{};
    host.context = &save;
    host.get_save_data = [](void* c, VibSaveData* out) {
        auto& s = *static_cast<Save*>(c);
        *out = {s.schema, static_cast<uint32_t>(s.bytes.size()), s.bytes.data()};
        return s.schema ? 1 : 0;
    };
    host.set_save_data = [](void* c, uint32_t schema, const void* data, uint32_t size) {
        auto& s = *static_cast<Save*>(c);
        s.schema = schema;
        s.bytes.clear();
        if (size) {
            auto* begin = static_cast<const uint8_t*>(data);
            s.bytes.assign(begin, begin + size);
        }
        return 1;
    };
    host.log = [](void*, const char* msg) { std::puts(msg); };
    host.import_service = [](void*, const char*, uint32_t, uint32_t, uint32_t) -> const void* { return nullptr; };
    const auto& runtime = *NativeMods::LuauRuntime();
    std::unique_ptr<void, decltype(runtime.destroy)> vm(runtime.create(&host, argv[1]), runtime.destroy);
    if (!vm || !NativeMods::LuauHasScriptCommand(vm.get())) return 1;
    int failures = 0;
    uint32_t generation = 0;
    auto check = [&](unsigned opcode, std::initializer_list<NativeMods::ScriptCommandField> fields, double expected) {
        double actual = 0;
        if (!NativeMods::LuauScriptCommand(vm.get(), opcode, fields.begin(), fields.size(), generation, actual) || actual != expected) {
            std::fprintf(stderr, "%04x: got %g, expected %g\n", opcode, actual, expected);
            ++failures;
        }
    };
    for (int mode = 0; mode != 4; ++mode) {
        const double results[] = {.25, 360, 240, -1};
        check(0x26be, {{"position",240.0}, {"canvas",960.0}, {"pixels",1440.0}, {"mode",double(mode)}}, results[mode]);
    }
    const int indices[] = {6, 1, 8, 1, 6};
    for (int which = -2; which <= 2; ++which) {
        check(0x26cb, {{"tileFound",1.0}, {"which",double(which)}, {"children",8.0},
                       {"siblings",6.0}, {"parentNamedChildren",1.0}}, indices[which+2]);
    }
    check(0x26cb, {{"tileFound",0.0},{"which",0.0}}, -1);
    check(0x26c4, {{"tileFound",1.0},{"traitFound",1.0},{"numeric",1.0},{"value",-5.5}}, -5.5);
    check(0x26c5, {{"tileFound",1.0},{"traitFound",1.0},{"numeric",1.0}}, 0);
    check(0x26c8, {{"tileFound",1.0},{"traitFound",0.0},{"traitValid",1.0},{"canCreate",0.0}}, 0);
    check(0x26c9, {{"tileFound",1.0},{"traitFound",0.0},{"traitValid",1.0},{"canCreate",1.0}}, 1);
    check(0x26c6, {{"tileFound",1.0},{"traitFound",1.0}}, 1);
    check(0x27ca, {{"tileFound",1.0}}, 1);
    check(0x27ca, {{"tileFound",0.0}}, 0);
    check(0x25e4, {{"tileFound",1.0},{"hasXML",1.0}}, 1);
    check(0x25e4, {{"tileFound",0.0},{"hasXML",1.0}}, 0);
    check(0x26b6, {{"event","OnOpen"}}, 1);
    check(0x26b6, {{"event","OnClose"}}, 2);
    check(0x25ec, {{"tileFound",1.0},{"templateFound",0.0}}, 0);
    check(0x26b6, {{"event","oNClIcK"}}, 3);
    check(0x26b7, {{"event","OnMouseover"}}, 4);
    check(0x26b6, {{"event","OnUnknown"}}, 0);
    check(0x26b8, {{"kind",2.0}}, 2);
    check(0x26b2, {{"canOpen",1.0},{"path","link/mods_vanilla.xml"},{"closingID",100.0}}, 1);
    check(0x26ca, {{"traitFound",1.0},{"numeric",1.0},{"duration",0.25},{"flags",0.0}}, 1);
    check(0x26ca, {{"traitFound",1.0},{"numeric",1.0},{"duration",0.0},{"flags",0.0}}, 2);
    check(0x26ca, {{"traitFound",1.0},{"numeric",1.0},{"duration",-0.25},{"flags",0.0}}, 3);
    check(0x26ca, {{"traitFound",1.0},{"numeric",1.0},{"duration",0.25},{"flags",1.0}}, -1);
    const char* skill = "riding.esp:47533";
    check(0x27b4, {{"key",skill}}, 0);
    check(0x27b2, {{"key",skill},{"usage",0.125}}, 0.125);
    const Save saved = save;
    save = {};
    ++generation;
    check(0x27b4, {{"key",skill}}, 0);
    save = saved;
    ++generation;
    check(0x27b4, {{"key",skill}}, 0.125);
    check(0x27b2, {{"key",skill},{"usage",0.0}}, 0);
    if (save.schema || !save.bytes.empty()) ++failures;
    return failures ? 1 : 0;
}
