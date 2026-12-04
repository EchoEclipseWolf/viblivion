#include "NativeMods/NativeMods.h"
#include <cstdio>
#include <cstring>

static int VIB_MOD_CALL lookup(const char* filename, uint32_t id, VibForm* out)
{
    if (std::strcmp(filename, "Oblivion.esm") || id != 0x14) return 0;
    *out = {0x14, 0x31};
    return 1;
}

int main()
{
    NativeMods::Start([](const char* line) { std::puts(line); }, lookup);
    NativeMods::Dispatch({sizeof(VibEvent), VIB_EVENT_GAME_LOADED, 0, 0, 0});
    return 0;
}
