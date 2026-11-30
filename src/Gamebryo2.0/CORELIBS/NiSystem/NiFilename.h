// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiSystem/NiFileName.h).
#ifndef GAMEBRYO_NIFILENAME_H
#define GAMEBRYO_NIFILENAME_H
#include <string.h>
#include "Gamebryo2.0/CORELIBS/NiSystem/NiSystem.h"
// Type location src: OR PDB.
// CLASS NiFilename. Name src: Gamebryo 1.2.2.6
class NiFilename
{
public:
    // Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x00748760 XB1.2.1 0x8263F4C0 PC1.2 0x008C5550 PC1.1 0x007719C0 PC1.0 0x00771C60 XB1.0 ?.
    explicit NiFilename(const char* pcFullPath);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 0x006F8090 PC1.0 0x006F8120 XB1.0 ?.
    inline void SetDrive(const char* value) { NiStrcpy(m_acDrive, sizeof(m_acDrive), value); }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 0x006F8050 PC1.0 0x006F80E0 XB1.0 ?.
    inline void SetDir(const char* value) { NiStrcpy(m_acDir, sizeof(m_acDir), value); }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 0x006F8120 PC1.0 0x006F81B0 XB1.0 ?.
    inline void SetFilename(const char* value) { NiStrcpy(m_acFname, sizeof(m_acFname), value); }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 0x006F80D0 PC1.0 0x006F8160 XB1.0 ?.
    inline void SetExt(const char* value) { NiStrcpy(m_acExt, sizeof(m_acExt), value); }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 0x006F8170 PC1.0 0x006F8200 XB1.0 ?.
    inline void SetPlatformSubDir(const char* value) { NiStrcpy(m_acSubDir, 256, value); }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    const char* GetDrive() const { return m_acDrive; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    const char* GetDir() const { return m_acDir; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    const char* GetExt() const { return m_acExt; }
    // Name src: Gamebryo 1.2.2.6. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x007487B0 XB1.2.1 0x8263F5E8 PC1.2 0x008C55A0 PC1.1 0x00771A00 PC1.0 0x00771CA0 XB1.0 ?.
    void GetFullPath(char* pcFullPath, unsigned int uiStrLen) const;
private:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void Splitpath(const char* pcStr);
    // Name src: Gamebryo 1.2.2.6. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x00748670 XB1.2.1 0x8263F510 PC1.2 0x008C5460 PC1.1 0x007718A0 PC1.0 0x00771B40 XB1.0 ?.
    void Makepath(char* fullPath, size_t bufferSize) const;
    char m_acDir[256];  // Name src: Gamebryo 1.2.2.6
    char m_acDrive[3];  // Name src: Gamebryo 1.2.2.6
    char m_acExt[256];  // Name src: Gamebryo 1.2.2.6
    char m_acFname[256];  // Name src: Gamebryo 1.2.2.6
    char m_acSubDir[256];  // Name src: Gamebryo 1.2.2.6

public:
    // Name src: OR PDB. Body: Gamebryo 2.3 donor.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    const char* GetFilename() const;

    // Name src: OR PDB. Body: Gamebryo 2.3 donor.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    const char* GetPlatformSubDir() const;
};
// Name src: OR PDB. Body: Gamebryo 2.3 donor.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline const char* NiFilename::GetFilename() const
{
    return m_acFname;
}

// Name src: OR PDB. Body: Gamebryo 2.3 donor.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline const char* NiFilename::GetPlatformSubDir() const
{
    return m_acSubDir;
}

// Name src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x0060D0A0 XB1.2.1 ? PC1.2 F0x009569D0 PC1.1 F0x005287E0 PC1.0 F0x00463110 XB1.0 ?.
void NiStandardizeFilePath(char*);

#endif
