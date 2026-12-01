// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/FileIO/BSSearchPath.cpp).
#include "TESShared/FileIO/BSSearchPath.h"

// Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
// FUNCTION PC1.2.1 0x00430D30 XB1.2.1 0x82148368 PC1.2 0x00430A70 PC1.1 0x00431140 PC1.0 0x004311F0 XB1.0 ?.
bool BSSearchPath::GetNextSearchPath(char* apPath, UInt32 uiStringLen)
{
    if (m_uiNextPath != 0)
        return false;

    char* source = m_acFilePath;
    const ptrdiff_t destinationOffset = apPath - source;  // pointer-sized: the buffers can be far apart on 64-bit
    char value;
    do
    {
        value = *source;
        source[destinationOffset] = value;
        ++source;
    }
    while (value != '\0');

    ++m_uiNextPath;
    return true;
}

// FUNCTION PC1.2.1 0x00430DC0 XB1.2.1 0x82148420 PC1.2 0x00430B00 PC1.1 0x004311D0 PC1.0 0x00431280 XB1.0 ?.

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00430D60 XB1.2.1 0x821483B0 PC1.2 0x00430AA0 PC1.1 0x00431170 PC1.0 0x00431220 XB1.0 ?.
NiSearchPath* BSSearchPath::GetBSSearchPath()
{
    return new BSSearchPath;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 F0x006FDFF0 XB1.2.1 ? PC1.2 F0x00986350 PC1.1 F0x00905740 PC1.0 F0x00905580 XB1.0 ?.
bool BSSearchPath::Access(char* apFile)
{
    return true;
}

// 1.0/1.1 copies of inline and template functions this file compiled, kept unfolded.
// FUNCTION PC1.2.1 - XB1.2.1 ? PC1.2 - PC1.1 0x004311F0 PC1.0 0x004312A0 XB1.0 ?.
