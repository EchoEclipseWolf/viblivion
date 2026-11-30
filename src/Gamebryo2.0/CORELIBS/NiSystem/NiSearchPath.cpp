// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiSystem/NiSearchPath.cpp).
#include "Gamebryo2.0/CORELIBS/NiSystem/NiSearchPath.h"
#include "Gamebryo2.0/CORELIBS/NiSystem/NiFilename.h"
#include <string.h>

char NiSearchPath::ms_acDefPath[260];


// Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x007478C0 XB1.2.1 ? PC1.2 0x008C46B0 PC1.1 0x006F81C0 PC1.0 0x006F8250 XB1.0 ?.
NiSearchPath::NiSearchPath()
{
    m_uiNextPath = 0;
    m_acFilePath[0] = '\0';
    m_acReferencePath[0] = '\0';
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x0046C9C0 XB1.2.1 ? PC1.2 F0x004702B0 PC1.1 F0x00469A20 PC1.0 F0x00469B30 XB1.0 ?.
void NiSearchPath::Reset() { m_uiNextPath = 0; }

// Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x007478E0 XB1.2.1 0x8263E880 PC1.2 0x008C46D0 PC1.1 0x006F81E0 PC1.0 0x006F8270 XB1.0 ?.
NiSearchPath::~NiSearchPath()
{
}

// Name & args src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x007478F0 XB1.2.1 0x8263E8E8 PC1.2 0x008C46E0 PC1.1 0x006F81F0 PC1.0 0x006F8280 XB1.0 ?.
void NiSearchPath::SetFilePath(const char* pcFilePath)
{
    if (pcFilePath && pcFilePath[0] != '\0')
    {
#if OBLIVION_VERSION >= OBLIVION_1_2_0214
        strncpy_s(m_acFilePath, sizeof(m_acFilePath), pcFilePath, 259);
#else
        strncpy(m_acFilePath, pcFilePath, 259)[259] = 0;
#endif
        NiStandardizeFilePath(m_acFilePath);
    }
    else m_acFilePath[0] = 0;
}

// Name & args src: Gamebryo 1.2.2.6. Locals src: OR PDB.
// FUNCTION PC1.2.1 0x00747930 XB1.2.1 0x8263E960 PC1.2 0x008C4720 PC1.1 0x006F8230 PC1.0 0x006F82C0 XB1.0 ?.
void NiSearchPath::SetReferencePath(const char* pcReferencePath)
{
    if (pcReferencePath && pcReferencePath[0] != '\0')
    {
        NiFilename kSearchPath(pcReferencePath);
        kSearchPath.SetFilename("");
        kSearchPath.SetExt("");
        kSearchPath.GetFullPath(m_acReferencePath, sizeof(m_acReferencePath));
        NiStandardizeFilePath(m_acReferencePath);
    }
    else m_acReferencePath[0] = 0;
}

// Name src: Gamebryo 1.2.2.6. Args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x007479F0 XB1.2.1 ? PC1.2 0x008C47E0 PC1.1 0x006F82B0 PC1.0 0x006F8340 XB1.0 ?.
bool NiSearchPath::GetNextSearchPath(char* pcPath, UInt32 uiStringLen)
{
    NiFilename kFullPath(m_acFilePath);
    switch (m_uiNextPath)
    {
    case 0: break;
    case 1: kFullPath.SetDrive(""); kFullPath.SetDir(""); break;
    case 2:
    {
        kFullPath.SetDrive("");
        kFullPath.SetDir(m_acReferencePath);
        NiFilename inputURL(m_acFilePath);
        kFullPath.SetPlatformSubDir(inputURL.GetDir());
        break;
    }
    case 3:
        kFullPath.SetDrive("");
        kFullPath.SetDir(m_acReferencePath);
        kFullPath.SetPlatformSubDir("");
        break;
    case 4:
        if (!ms_acDefPath[0]) return false;
        kFullPath.SetDrive("");
        kFullPath.SetDir(ms_acDefPath);
        break;
    default: return false;
    }
    kFullPath.GetFullPath(pcPath, uiStringLen);
    NiStandardizeFilePath(pcPath);
    ++m_uiNextPath;
    return true;
}

// FUNCTION PC1.2.1 0x00747B80 XB1.2.1 ? PC1.2 0x008C4970 PC1.1 0x006F83E0 PC1.0 0x006F8470 XB1.0 ?.
