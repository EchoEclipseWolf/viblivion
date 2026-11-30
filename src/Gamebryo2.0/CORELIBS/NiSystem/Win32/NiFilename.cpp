// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiSystem/Win32/NiFilename.cpp).
#include "Gamebryo2.0/CORELIBS/NiSystem/NiFilename.h"
#include <stdlib.h>
#include <string.h>

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiFilename::Splitpath(const char* pcStr)
{
#ifdef XENON
    // The Xenon build calls the non-secure CRT _splitpath, as NiLogger uses _vsnprintf.
    _splitpath(pcStr, m_acDrive, m_acDir, m_acFname, m_acExt);
#else
    _splitpath_s(pcStr, m_acDrive, sizeof(m_acDrive), m_acDir,
        sizeof(m_acDir), m_acFname, sizeof(m_acFname), m_acExt,
        sizeof(m_acExt));
#endif
}

// Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x00748760 XB1.2.1 0x8263F4C0 PC1.2 0x008C5550 PC1.1 0x007719C0 PC1.0 0x00771C60 XB1.0 ?.
NiFilename::NiFilename(const char* pcFullPath)
{
    m_acSubDir[0] = '\0';

    // Break down the file name here
    Splitpath(pcFullPath);
}
// Name src: Gamebryo 1.2.2.6. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x007487B0 XB1.2.1 0x8263F5E8 PC1.2 0x008C55A0 PC1.1 0x00771A00 PC1.0 0x00771CA0 XB1.0 ?.
void NiFilename::GetFullPath(char* pcFullPath, unsigned int uiStrLen) const
{
    return Makepath(pcFullPath, uiStrLen);
}

// Name src: Gamebryo 1.2.2.6. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x00748670 XB1.2.1 0x8263F510 PC1.2 0x008C5460 PC1.1 0x007718A0 PC1.0 0x00771B40 XB1.0 ?.
void NiFilename::Makepath(char* pcStr, size_t) const
{
    char directory[256];
#ifdef XENON
    // The Xenon NiFilename null-tests the subdirectory pointer first.
    if (m_acSubDir && m_acSubDir[0])
#else
    if (m_acSubDir[0])
#endif
    {
        directory[0] = 0;
        strcat_s(directory, sizeof(directory), m_acDir);
        int length = strlen(directory);
        if (length && directory[length - 1] != '\\' && directory[length - 1] != '/')
        {
            directory[length + 1] = 0;
            directory[length] = '\\';
        }
        strcat_s(directory, sizeof(directory), m_acSubDir);
        _makepath(pcStr, m_acDrive, directory, m_acFname, m_acExt);
    }
    else
        _makepath(pcStr, m_acDrive, m_acDir, m_acFname, m_acExt);
}


// Empty in retail: the call in NiSourceTexture::Create lands on the shared ret stub.
// Name src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x0060D0A0 XB1.2.1 ? PC1.2 F0x009569D0 PC1.1 F0x005287E0 PC1.0 F0x00463110 XB1.0 ?.
void NiStandardizeFilePath(char*)
{
}
