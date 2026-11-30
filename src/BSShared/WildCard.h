// File src: OR PDB (W:/Altar/Oblivion/Sources/BSShared/WildCard.h).
#ifndef WILDCARD_H_GUARD
#define WILDCARD_H_GUARD

#include "Types.h"

// Type location src: OR PDB.
// CLASS WildCard. Name src: OR PDB
class WildCard
{
public:
    // Enum src: OR PDB.
    // Type location src: OR PDB.
    enum WILDCARD_FLAGS
    {
        WILDCARD_CASEON = 1,
        WILDCARD_PATHON = 2,
        WILDCARD_EXTON = 4,
        WILDCARD_SKIPLEADSPACE = 8,
        WILDCARD_ALL = 6,
    };

    // Matches a string against a pattern with ?, * and [] classes.
    // Returns 0 on mismatch, 1 on match, 2 when no later start can match.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x006FA410 XB1.2.1 0x825A6118 PC1.2 0x007B30A0 PC1.1 0x0070FE00 PC1.0 0x00710060 XB1.0 ?.
    static int RecMatch(const char* apString, const char* apPattern);
    // Copies a path keeping only the parts selected by the flags.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x006FA600 XB1.2.1 0x825A63D0 PC1.2 0x007B3290 PC1.1 0x0070FFF0 PC1.0 0x00710250 XB1.0 ?.
    static void MakeString(char* apDest, const char* apSrc);

    // Whether a string matches a wildcard pattern.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x006FA6F0 XB1.2.1 0x825A64C8 PC1.2 0x007B3380 PC1.1 0x007100C0 PC1.0 0x00710320 XB1.0 ?.
    static bool Match(const char* apString, const char* apPattern);
    // Name src: OR PDB
    static bool Match(const char*, const char*, UInt32);
    // Whether a pattern contains an unescaped wildcard character (* ? [ ] ^).
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static bool IsWild(const char* apPattern);

    // GLOBAL PC1.2.1 0x00B3F480 XB1.2.1 0x82A83FD4 PC1.2 0x00B9E700 PC1.1 0x00B62300 PC1.0 0x00B48680 XB1.0 ?. Name src: OR PDB
    static UInt32 iFlags;

    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static UInt32 GetFlags(UInt32 auiFlags) { return iFlags & auiFlags; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static void SetFlags(UInt32 auiFlags) { iFlags |= auiFlags; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static void ClearFlags(UInt32 auiFlags) { iFlags &= ~auiFlags; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static bool IsWildChar(char acChar)
    {
        return acChar == '*' || acChar == '?' || acChar == '[' || acChar == ']' || acChar == '^';
    }
    // Folds a character unless matching is case sensitive.
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x006FA3F0 XB1.2.1 ? PC1.2 0x007B3080 PC1.1 0x0070FDE0 PC1.0 0x00710040 XB1.0 ?.
    static int DoCase(char acChar);
};

#endif
