// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiSystem/Win32/NiLog_Win32.cpp).
#include "Gamebryo2.0/CORELIBS/NiSystem/NiLog.h"
#include "Gamebryo2.0/CORELIBS/NiSystem/NiSystem.h"
#include <string.h>
#include <windows.h>


// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00748AB0 XB1.2.1 0x8263FFB0 PC1.2 0x008C56D0 PC1.1 0x007B5010 PC1.0 0x007B4F40 XB1.0 ?.
void NiLogger::NiLogFile::Log(const char* pcMessage)
{
    if (!m_pkFile)
        return;

    fwrite(pcMessage, sizeof(char), strlen(pcMessage), m_pkFile);
    if (m_bFlushOnWrite)
        fflush(m_pkFile);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00748B00 XB1.2.1 0x82640028 PC1.2 0x008C5720 PC1.1 0x007B5060 PC1.0 0x007B4F90 XB1.0 ?.
void NiLogger::NiLogFile::CloseFile()
{
    if (m_pkFile)
    {
        Log("/******************************************************\n");
        char message[256];
        NiSprintf(message, 256, "* %s - Log File Closed\n", m_acName);
        Log(message);

        SYSTEMTIME systemTime;
        GetSystemTime(&systemTime);
        SYSTEMTIME localTime;
        GetLocalTime(&localTime);
        NiSprintf(message, 256,
            "*     %02d/%02d/%04d - %2d:%02d:%02d UTC (%2d:%02d:%02d local)\n",
            systemTime.wMonth, systemTime.wDay, systemTime.wYear,
            systemTime.wHour, systemTime.wMinute, systemTime.wSecond,
            localTime.wHour, localTime.wMinute, localTime.wSecond);
        Log(message);

        Log("******************************************************/\n");
        fclose(m_pkFile);
    }
    m_pkFile = 0;
}

// Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00748C00 XB1.2.1 ? PC1.2 0x008C5820 PC1.1 0x007B5150 PC1.0 0x007B5080 XB1.0 ?.
NiLogger::NiLogFile::~NiLogFile()
{
    CloseFile();
}
