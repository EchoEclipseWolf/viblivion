// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiSystem/NiSearchPath.h).
#ifndef GAMEBRYO_NISEARCHPATH_H
#define GAMEBRYO_NISEARCHPATH_H
#include "Gamebryo2.0/CORELIBS/NiSystem/NiSystem.h"
#include <stddef.h>
#include "Types.h"

// Name src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x0060D0A0 XB1.2.1 ? PC1.2 F0x009569D0 PC1.1 F0x005287E0 PC1.0 F0x00463110 XB1.0 ?.
void NiStandardizeFilePath(char* path);

// Type location src: OR PDB.
// CLASS NiSearchPath. Name src: EXE
class NiSearchPath
{
public:
    // Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x007478C0 XB1.2.1 ? PC1.2 0x008C46B0 PC1.1 0x006F81C0 PC1.0 0x006F8250 XB1.0 ?.
    NiSearchPath();
    // Search path for a new stream: the factory override, or a default one.
    static NiSearchPath* GetSearchPath();
    // Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x007478E0 XB1.2.1 0x8263E880 PC1.2 0x008C46D0 PC1.1 0x006F81E0 PC1.0 0x006F8270 XB1.0 ?.
    virtual ~NiSearchPath();
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x0046C9C0 XB1.2.1 ? PC1.2 F0x004702B0 PC1.1 F0x00469A20 PC1.0 F0x00469B30 XB1.0 ?.
    virtual void Reset();
    // Name src: Gamebryo 1.2.2.6. Args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x007479F0 XB1.2.1 ? PC1.2 0x008C47E0 PC1.1 0x006F82B0 PC1.0 0x006F8340 XB1.0 ?.
    virtual bool GetNextSearchPath(char* pcPath, UInt32 uiStringLen);
    // Name & args src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x007478F0 XB1.2.1 0x8263E8E8 PC1.2 0x008C46E0 PC1.1 0x006F81F0 PC1.0 0x006F8280 XB1.0 ?.
    void SetFilePath(const char* pcFilePath);
    // Name & args src: Gamebryo 1.2.2.6. Locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00747930 XB1.2.1 0x8263E960 PC1.2 0x008C4720 PC1.1 0x006F8230 PC1.0 0x006F82C0 XB1.0 ?.
    void SetReferencePath(const char* pcReferencePath);
protected:
    // GLOBAL PC1.2.1 0x00B40230 XB1.2.1 ? PC1.2 0x00BA3EE8 PC1.1 0x00B61E08 PC1.0 0x00B48180 XB1.0 ?. Name src: OR PDB
    static char ms_acDefPath[260];
    UInt32 m_uiNextPath;  // Name src: Gamebryo 1.2.2.6
    char m_acFilePath[260];  // Name src: Gamebryo 1.2.2.6
    char m_acReferencePath[260];  // Name src: Gamebryo 1.2.2.6

public:
    // Name src: OR PDB. Body: Gamebryo 2.3 donor.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static const char* GetDefaultPath();

    // Name src: OR PDB. Body: Gamebryo 2.3 donor.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static void SetDefaultPath(const char* pcPath);
};
// Type location src: inferred.
struct NiSearchPathLayoutCheck
{
};
// Name src: OR PDB. Body: Gamebryo 2.3 donor.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline const char* NiSearchPath::GetDefaultPath()
{ 
    return ms_acDefPath; 
}

// Name src: OR PDB. Body: Gamebryo 2.3 donor.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiSearchPath::SetDefaultPath(const char* pcPath) 
{ 
    NiStrncpy(ms_acDefPath, NI_MAX_PATH, pcPath, NI_MAX_PATH - 1); 
}

#endif
