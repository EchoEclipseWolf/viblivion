// File src: OR PDB (W:/Altar/Oblivion/Sources/BSShared/WildCard.cpp).
#include "BSShared/WildCard.h"
#include <ctype.h>
#include <stdlib.h>
#include <string.h>

// Whether a pattern contains an unescaped wildcard character (* ? [ ] ^).
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline bool WildCard::IsWild(const char* apPattern)
{
    for (; *apPattern; ++apPattern)
    {
        switch (*apPattern)
        {
        case '\\':
            if (apPattern[1])
                ++apPattern;
            break;
        case '*': case '?': case '[': case ']': case '^':
            return true;
        }
    }
    return false;
}


// GLOBAL PC1.2.1 0x00B3F480 XB1.2.1 0x82A83FD4 PC1.2 0x00B9E700 PC1.1 0x00B62300 PC1.0 0x00B48680 XB1.0 ?. Name src: OR PDB
UInt32 WildCard::iFlags;

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x006FA3F0 XB1.2.1 ? PC1.2 0x007B3080 PC1.1 0x0070FDE0 PC1.0 0x00710040 XB1.0 ?.
int WildCard::DoCase(char acChar)
{
    if (WildCard::iFlags & WildCard::WILDCARD_CASEON)
        return acChar;
    return toupper(acChar);
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x006FA6F0 XB1.2.1 0x825A64C8 PC1.2 0x007B3380 PC1.1 0x007100C0 PC1.0 0x00710320 XB1.0 ?.
bool WildCard::Match(const char* apString, const char* apPattern)
{
    char cpfile[_MAX_PATH];
    char cppat[_MAX_PATH];
    MakeString(cpfile, apString);
    MakeString(cppat, apPattern);
    return RecMatch(cpfile, cppat) == 1;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x006FA410 XB1.2.1 0x825A6118 PC1.2 0x007B30A0 PC1.1 0x0070FE00 PC1.0 0x00710060 XB1.0 ?.
int WildCard::RecMatch(const char* apString, const char* apPattern)
{
    char c = *apPattern++;
    if (!c)
        return *apString == 0;

    if (c == '?')
    {
        return apString ? RecMatch(apString + 1, apPattern) : 0;
    }

    if (c == '*')
    {
        if (!*apPattern)
            return 1;
        for (const char* pcTail = apString; *pcTail; ++pcTail)
        {
            int i = RecMatch(pcTail, apPattern);
            if (i)
                return i;
        }
        return 2;
    }

    if (c == '[')
    {
        if (!*apString)
            return 0;
        bool bNegate = *apPattern == '^';
        if (bNegate)
            ++apPattern;

        // Find the closing bracket, skipping escaped characters.
        const char* cpend = apPattern;
        char cFirst = *apPattern;
        bool blit = false;
        while (*cpend)
        {
            if (blit)
                blit = false;
            else if (*cpend == '\\')
                blit = true;
            else if (*cpend == ']')
                break;
            ++cpend;
        }
        if (*cpend != ']')
            return 0;

        bool bMatched = false;
        char cRangeStart = 0;
        blit = cFirst == '-';
        for (const char* pcClass = apPattern; pcClass < cpend; ++pcClass)
        {
            if (!blit)
            {
                if (*pcClass == '\\')
                {
                    blit = true;
                    continue;
                }
                if (*pcClass == '-')
                {
                    cRangeStart = pcClass[-1];
                    continue;
                }
            }
            char cInput = *apString;
            if (!(iFlags & WILDCARD_CASEON))
                cInput = (char)toupper(cInput);
            if (pcClass[1] != '-')
            {
                if (!cRangeStart)
                    cRangeStart = *pcClass;
                if (cRangeStart <= *pcClass)
                {
                    do
                    {
                        if ((unsigned char)DoCase(cRangeStart) == cInput)
                        {
                            bMatched = true;
                            break;
                        }
                        ++cRangeStart;
                    } while (cRangeStart <= *pcClass);
                    if (bMatched)
                        break;
                }
            }
            blit = false;
            cRangeStart = 0;
        }

        if (bMatched)
        {
            if (bNegate)
                return 0;
            int result = RecMatch(apString + 1, cpend + 1);
            return result;
        }
        if (bNegate)
        {
            int result = RecMatch(apString + 1, cpend + 1);
            return result;
        }
        return 0;
    }

    if (c == '\\')
    {
        c = *apPattern++;
        if (!c)
            return 0;
    }
    char cInput = (char)DoCase(*apString);
    if ((char)DoCase(c) == cInput)
    {
        int result = RecMatch(apString + 1, apPattern);
        return result;
    }
    return 0;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x006FA600 XB1.2.1 0x825A63D0 PC1.2 0x007B3290 PC1.1 0x0070FFF0 PC1.0 0x00710250 XB1.0 ?.
void WildCard::MakeString(char* apDest, const char* apSrc)
{
    if ((iFlags) & WILDCARD_SKIPLEADSPACE)
    {
        for (char cChar = *apSrc; cChar && cChar == ' '; cChar = *++apSrc)
        {
        }
    }

    if ((iFlags) & WILDCARD_ALL)
    {
        char fname[_MAX_FNAME];
        char dir[_MAX_DIR];
        char ext[_MAX_EXT];
        char drive[_MAX_DRIVE];
        _splitpath(apSrc, drive, dir, fname, ext);
        if (!(iFlags & WILDCARD_PATHON))
        {
            drive[0] = 0;
            dir[0] = 0;
        }
        if (!(iFlags & WILDCARD_EXTON))
            ext[0] = 0;
        _makepath(apDest, drive, dir, fname, ext);
    }
    else
    {
        strcpy(apDest, apSrc);
    }
}
