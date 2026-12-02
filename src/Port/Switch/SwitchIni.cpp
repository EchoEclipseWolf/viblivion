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

    // The preset's Switch:iPresetVersion.
    int PresetVersion(const char* apPath)
    {
        FILE* f = fopen(apPath, "r");
        if (!f)
            return 0;
        char acLine[512];
        int iVersion = 0;
        while (fgets(acLine, sizeof(acLine), f))
        {
            if (!strncmp(acLine, "Switch:iPresetVersion=", 22))
                iVersion = atoi(acLine + 22);
        }
        fclose(f);
        return iVersion;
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
        else if (GetPrivateProfileIntA("Switch", "iPresetVersion", 0, kIni) < PresetVersion("romfs:/preset.txt"))
        {
            ApplyPreset("romfs:/preset.txt");   // newer Switch defaults over an older ini
            fprintf(stderr, "Switch: applied preset version %d\n", PresetVersion("romfs:/preset.txt"));
        }
        // 460.8 MHz is the fastest handheld GPU clock the system profiles use; 0 leaves the clock to the system.
        int iGpuMHz = (int)GetPrivateProfileIntA("Switch", "iHandheldGpuMHz", 0, kIni);
        if (iGpuMHz > 0)
            SetGpuClock((unsigned)iGpuMHz, true);
        if (GetPrivateProfileIntA("Switch", "bAutoResolution", 1, kIni))
        {
            // The screen's size times Switch:iRenderScale (percent), on the 16:9 sizes the mode list offers.
            int iScale = (int)GetPrivateProfileIntA("Switch", "iRenderScale", 100, kIni);
            iScale = iScale < 50 ? 50 : iScale > 100 ? 100 : iScale;
            int iBase = IsDocked() ? 1920 : 1280;
            int iW = (iBase * iScale / 100 + 8) / 16 * 16;
            char acW[16], acH[16];
            snprintf(acW, sizeof(acW), "%d", iW);
            snprintf(acH, sizeof(acH), "%d", iW * 9 / 16);
            WritePrivateProfileStringA("Display", "iSize W", acW, kIni);
            WritePrivateProfileStringA("Display", "iSize H", acH, kIni);
        }
    }
}
}

#endif
