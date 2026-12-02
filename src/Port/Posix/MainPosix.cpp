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
#endif
    port::IndexDataFolder();
    return WinMain(0, 0, &kCmd[0], 1);
}

#endif
