// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiMain/NiColor.cpp).
#include "Gamebryo2.0/CORELIBS/NiMain/NiColor.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStream.h"
#include "Gamebryo2.0/CORELIBS/NiSystem/NiSystem.h"
#include "SDK/BSMemory/MemoryHeap.h"
#include <string.h>

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00709340 XB1.2.1 ? PC1.2 0x008D4AB0 PC1.1 0x006FF940 PC1.0 0x006FFB70 XB1.0 ?.
void NiColor::Clamp()
{
    if (r > 1.0f)
        r = 1.0f;
    if (g > 1.0f)
        g = 1.0f;
    if (b > 1.0f)
        b = 1.0f;
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 2.3.0.1 (restructured).
// FUNCTION PC1.2.1 0x00709370 XB1.2.1 0x825FAA60 PC1.2 0x008D4AE0 PC1.1 0x006FF980 PC1.0 0x006FFBB0 XB1.0 ?.
char* NiColor::GetViewerString(const char* pPrefix) const
{
    size_t uiLen = strlen(pPrefix) + OBLIVION_PER_VERSION(100, 28, 28);  // 1.2 Gamebryo widened the pad
    char* pString = NiAlloc(char, uiLen);
    NiSprintf(pString, uiLen, "%s = (%5.3f,%5.3f,%5.3f)", pPrefix, r, g, b);
    return pString;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00709430 XB1.2.1 0x825FAB88 PC1.2 0x008D29E0 PC1.1 0x006FCE00 PC1.0 0x006FFC70 XB1.0 ?.
void NiColor::LoadBinary(NiStream& stream)
{
    NiStreamLoadBinary(stream, r);
    NiStreamLoadBinary(stream, g);
    NiStreamLoadBinary(stream, b);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x007094A0 XB1.2.1 0x825FAC18 PC1.2 0x008D4BA0 PC1.1 0x006FFA40 PC1.0 0x006FCFB0 XB1.0 ?.
void NiColor::SaveBinary(NiStream& stream)
{
    NiStreamSaveBinary(stream, r);
    NiStreamSaveBinary(stream, g);
    NiStreamSaveBinary(stream, b);
}

// Name src: Gamebryo 1.2.2.6. Locals src: OR PDB.
// FUNCTION PC1.2.1 0x00775F60 XB1.2.1 ? PC1.2 0x007E0E50 PC1.1 0x006DADB0 PC1.0 0x006DAE00 XB1.0 ?.
NiColor NiColor::operator*(float scalar) const
{
    NiColor Result = *this;
    Result.r *= scalar;
    Result.g *= scalar;
    Result.b *= scalar;
    return Result;
}

// GLOBAL PC1.2.1 0x00B3FA90 XB1.2.1 0x82A85230 PC1.2 0x00BA4990 PC1.1 0x00B62070 PC1.0 0x00B483F0 XB1.0 ? NiColor::BLACK. Name src: Gamebryo 1.2.2.6
const NiColor NiColor::BLACK(0.0f, 0.0f, 0.0f);
// GLOBAL PC1.2.1 0x00B25AC4 XB1.2.1 ? PC1.2 0x00B2C6FC PC1.1 0x00AE4E24 PC1.0 0x00ACF814 XB1.0 ? NiColor::WHITE. Name src: Gamebryo 1.2.2.6
const NiColor NiColor::WHITE(1.0f, 1.0f, 1.0f);

// GLOBAL PC1.2.1 0x00B25AD0 XB1.2.1 ? PC1.2 0x00B2C708 PC1.1 0x00AE4E30 PC1.0 0x00ACF820 XB1.0 ? NiColorA::BLACK. Name src: Gamebryo 1.2.2.6
const NiColorA NiColorA::BLACK(0.0f, 0.0f, 0.0f, 1.0f);

// GLOBAL PC1.2.1 0x00B25AE0 XB1.2.1 ? PC1.2 0x00B2C718 PC1.1 0x00AE4E40 PC1.0 0x00ACF830 XB1.0 ? NiColorA::WHITE. Name src: Gamebryo 1.2.2.6
const NiColorA NiColorA::WHITE(1.0f, 1.0f, 1.0f, 1.0f);

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x00715420 XB1.2.1 0x825FACA8 PC1.2 0x008D4C10 PC1.1 F0x00724910 PC1.0 F0x00724B70 XB1.0 ?.
void NiColorA::LoadBinary(NiStream& stream)
{
    NiStreamLoadBinary(stream, r);
    NiStreamLoadBinary(stream, g);
    NiStreamLoadBinary(stream, b);
    NiStreamLoadBinary(stream, a);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00709510 XB1.2.1 0x825FAD58 PC1.2 0x008D4CA0 PC1.1 0x006FFAB0 PC1.0 0x006FFCE0 XB1.0 ?.
void NiColorA::SaveBinary(NiStream& stream)
{
    NiStreamSaveBinary(stream, r);
    NiStreamSaveBinary(stream, g);
    NiStreamSaveBinary(stream, b);
    NiStreamSaveBinary(stream, a);
}

#ifndef XENON
// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 - PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 -.
static inline bool NiColorAEqual(const NiColorA& x, const NiColorA& y)
{
    return x.r == y.r && x.g == y.g && x.b == y.b && x.a == y.a;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x0073B770 XB1.2.1 - PC1.2 0x009582F0 PC1.1 0x00616C30 PC1.0 0x006BBAD0 XB1.0 -.
bool NiColorA::operator==(const NiColorA& other) const
{
    return NiColorAEqual(*this, other);
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x00632310 XB1.2.1 - PC1.2 0x00909400 PC1.1 0x007E25E0 PC1.0 0x0061B720 XB1.0 -.
bool NiColorA::operator!=(const NiColorA& other) const
{
    return !NiColorAEqual(*this, other);
}

#endif

// Name src: Gamebryo 1.2.2.6. Args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x007093D0 XB1.2.1 0x825FAAF0 PC1.2 0x008D4B40 PC1.1 0x006FF9E0 PC1.0 0x006FFC10 XB1.0 ?.
char* NiColorA::GetViewerString(const char* pPrefix) const
{
    unsigned int uiLen = strlen(pPrefix) + 36;
    char* pString = NiAlloc(char, uiLen);
    NiSprintf(pString, uiLen, "%s = (%5.3f,%5.3f,%5.3f,%5.3f)",
        pPrefix, r, g, b, a);
    return pString;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008823C0 XB1.2.1 ? PC1.2 0x00891820 PC1.1 - PC1.0 - XB1.0 ?.
float NiColor::Luminance()
{
    return (float)(g * 0.36f + r * 0.31f + b * 0.32f);
}
