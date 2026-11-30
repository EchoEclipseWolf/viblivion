// File src: OR PDB (W:/Altar/Oblivion/Sources/SDK/FaceGen/assert.cpp).
#include "Gamebryo2.0/CORELIBS/NiMain/NiLines.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiVertexColorProperty.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiPSysEmitter.h"
#include <math.h>
#include "SDK/FaceGen/binaryFile.hpp"
#include <stdlib.h>
#include <string>
#include <string.h>
#include "Types.h"
#include <vector>

SInt32 (Warning)(const char* fmt, ...);

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x006ED6D0 XB1.2.1 ? PC1.2 0x0094B6F0 PC1.1 0x00956210 PC1.0 0x00955FD0 XB1.0 ?.
void __cdecl fr2Assert(const char* fname, int line)
{
    Warning("FR2 ASSERT violation in %s line %i. Code may crash.", fname, line);
}

