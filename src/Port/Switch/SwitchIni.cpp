// Engine side of the Switch port (see SwitchPort.h): Oblivion.ini in the SD card home, sized for the dock state.
#ifdef __SWITCH__

#include "Port/Win32Compat.h"
#include "Port/Switch/SwitchPort.h"

namespace
{
    const char kIni[] = ".\\Oblivion.ini";

    // "Section:Key=Value" lines, '#' comments (the format of toolchain/tools/presets).
    void ApplyPreset(const char* apPath)
    {
        FILE* f = fopen(apPath, "r");
        if (!f)
            return;
        char acLine[512];
        while (fgets(acLine, sizeof(acLine), f))
        {
            acLine[strcspn(acLine, "\r\n")] = 0;
            char* pColon = strchr(acLine, ':');
            char* pEq = pColon ? strchr(pColon, '=') : 0;
            if (acLine[0] == '#' || !pEq)
                continue;
            *pColon = *pEq = 0;
            WritePrivateProfileStringA(acLine, pColon + 1, pEq + 1, kIni);
        }
        fclose(f);
    }
}

namespace port
{
namespace nx
{
    void PrepareIni()
    {
        if (GetFileAttributesA("Data\\Oblivion.esm") == INVALID_FILE_ATTRIBUTES)
        {
            ShowError("Oblivion data not found.",
                "Copy the Data folder of your own Oblivion installation (with Oblivion.esm and the .bsa archives) "
                "to sdmc:/switch/oblivion/Data, and optionally Oblivion_default.ini next to it.");
            exit(1);
        }
        if (GetFileAttributesA(kIni) == INVALID_FILE_ATTRIBUTES)
        {
            // The user's own Oblivion_default.ini if they copied it, then the Switch preset (which keeps the ini,
            // saves and plugins.txt in this folder rather than My Games).
            CopyFileA("Oblivion_default.ini", kIni, TRUE);
            ApplyPreset("romfs:/preset.txt");
            fprintf(stderr, "Switch: created Oblivion.ini\n");
        }
        if (GetPrivateProfileIntA("Switch", "bAutoResolution", 1, kIni))
        {
            bool bDocked = IsDocked();
            WritePrivateProfileStringA("Display", "iSize W", bDocked ? "1920" : "1280", kIni);
            WritePrivateProfileStringA("Display", "iSize H", bDocked ? "1080" : "720", kIni);
        }
    }
}
}

#endif
