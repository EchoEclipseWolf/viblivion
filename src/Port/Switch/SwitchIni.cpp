// Engine side of the Switch port (see SwitchPort.h): Oblivion.ini in the SD card home, sized for the dock state.
#ifdef __SWITCH__

#include "Port/Win32Compat.h"
#include "Port/Switch/SwitchPort.h"
#include "Port/Platform.h"

namespace
{
    const char kIni[] = ".\\Oblivion.ini";

    // "Section:Key=Value" lines, '#' comments (the format of toolchain/tools/presets); "Docked." lines apply only
    // while docked, as session values (ApplyDockProfile).
    void ApplyPreset(const char* apPath, bool abDocked = false)
    {
        FILE* f = fopen(apPath, "r");
        if (!f)
            return;
        char acLine[512];
        while (fgets(acLine, sizeof(acLine), f))
        {
            acLine[strcspn(acLine, "\r\n")] = 0;
            bool bDockedLine = !strncmp(acLine, "Docked.", 7);
            char* pSection = bDockedLine ? acLine + 7 : acLine;
            char* pColon = strchr(pSection, ':');
            char* pEq = pColon ? strchr(pColon, '=') : 0;
            if (acLine[0] == '#' || !pEq || bDockedLine != abDocked)
                continue;
            *pColon = *pEq = 0;
            if (abDocked)
                port::SetSessionIni(pSection, pColon + 1, pEq + 1);
            else
                WritePrivateProfileStringA(pSection, pColon + 1, pEq + 1, kIni);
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
    }

    void ApplyDockProfile()
    {
        const char* pForce = getenv("SWITCH_FORCE_DOCKED");
        bool bForced = pForce && *pForce == '1' && !IsDocked();
        bool bDocked = bForced || IsDocked();
        if (bDocked)
            ApplyPreset("romfs:/preset.txt", true);
        if (bForced)   // the docked clocks on the handheld screen
        {
            SetGpuClock(768, false);
            if (!getenv("SWITCH_EMC_MHZ"))
                setenv("SWITCH_EMC_MHZ", "1600", 1);
        }
        else
        {
            // 460.8 MHz is the fastest handheld GPU clock the system profiles use; 0 leaves the clock to the system.
            int iGpuMHz = (int)GetPrivateProfileIntA("Switch", "iHandheldGpuMHz", 0, kIni);
            if (iGpuMHz > 0)
                SetGpuClock((unsigned)iGpuMHz, true);
        }
        if (GetPrivateProfileIntA("Switch", "bAutoResolution", 1, kIni))
        {
            // The screen's size times Switch:iRenderScale (percent), on the 16:9 sizes the mode list offers.
            int iScale = (int)GetPrivateProfileIntA("Switch", "iRenderScale", 100, kIni);
            iScale = iScale < 50 ? 50 : iScale > 100 ? 100 : iScale;
            int iW = ((bDocked ? 1920 : 1280) * iScale / 100 + 8) / 16 * 16;
            char acW[16], acH[16];
            snprintf(acW, sizeof(acW), "%d", iW);
            snprintf(acH, sizeof(acH), "%d", iW * 9 / 16);
            SetSessionIni("Display", "iSize W", acW);
            SetSessionIni("Display", "iSize H", acH);
        }
        fprintf(stderr, "Switch: %s profile\n", bForced ? "docked (forced)" : bDocked ? "docked" : "handheld");
    }
}
}

#endif
