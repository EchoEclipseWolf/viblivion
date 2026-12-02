// POSIX entry point: indexes Data and runs WinMain with the command line joined as Windows passes it.
#ifndef _WIN32

#include "Port/Win32Compat.h"
#include "Port/Switch/SwitchPort.h"
#include <string>

int WinMain(HINSTANCE hInInstance, HINSTANCE hPrevInstance, LPSTR pCmdLine, int nCmdShow);

int main(int argc, char** argv)
{
    std::string kCmd;
    for (int i = 1; i < argc; ++i)
    {
        if (i > 1)
            kCmd += ' ';
        kCmd += argv[i];
    }
#ifdef __SWITCH__
    port::nx::PrepareIni();   // userAppInit (Horizon.cpp) already moved to the SD card home
    // nxlink arguments for testing without the SD card: NAME=value sets the environment, Section:Key=value the ini.
    for (int i = 1; i < argc; ++i)
    {
        std::string kArg = argv[i];
        size_t uiEq = kArg.find('=');
        if (uiEq == std::string::npos || !uiEq)
            continue;
        size_t uiColon = kArg.find(':');
        if (uiColon != std::string::npos && uiColon < uiEq)
            WritePrivateProfileStringA(kArg.substr(0, uiColon).c_str(), kArg.substr(uiColon + 1, uiEq - uiColon - 1).c_str(),
                kArg.substr(uiEq + 1).c_str(), "Oblivion.ini");
        else
            setenv(kArg.substr(0, uiEq).c_str(), kArg.substr(uiEq + 1).c_str(), 1);
        fprintf(stderr, "Switch: override %s\n", argv[i]);
    }
#endif
    port::IndexDataFolder();
    return WinMain(0, 0, &kCmd[0], 1);
}

#endif
