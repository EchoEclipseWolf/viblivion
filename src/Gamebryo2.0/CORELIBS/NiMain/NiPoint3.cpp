// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiMain/NiPoint3.cpp).
#include <assert.h>
#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint3.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStream.h"
#include "Gamebryo2.0/CORELIBS/NiSystem/NiSystem.h"
#include <math.h>
#include "SDK/BSMemory/MemoryHeap.h"
#include <string.h>

const NiPoint3 NiPoint3::ZERO(0.0f, 0.0f, 0.0f);
const NiPoint3 NiPoint3::UNIT_X(1.0f, 0.0f, 0.0f);
const NiPoint3 NiPoint3::UNIT_Y(0.0f, 1.0f, 0.0f);
const NiPoint3 NiPoint3::UNIT_Z(0.0f, 0.0f, 1.0f);
const NiPoint3 NiPoint3::UNIT_ALL(1.0f, 1.0f, 1.0f);

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x00709430 XB1.2.1 ? PC1.2 F0x008D29E0 PC1.1 F0x006FCE00 PC1.0 F0x006FFC70 XB1.0 ?.
void NiPoint3::LoadBinary(NiStream& stream)
{
    NiStreamLoadBinary(stream, x);
    NiStreamLoadBinary(stream, y);
    NiStreamLoadBinary(stream, z);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x007094A0 XB1.2.1 ? PC1.2 F0x008D4BA0 PC1.1 F0x006FFA40 PC1.0 F0x006FCFB0 XB1.0 ?.
void NiPoint3::SaveBinary(NiStream& stream)
{
    NiStreamSaveBinary(stream, x);
    NiStreamSaveBinary(stream, y);
    NiStreamSaveBinary(stream, z);
}

// Name src: Gamebryo 1.2.2.6. Args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x00707280 XB1.2.1 0x825EEAA8 PC1.2 0x008D28F0 PC1.1 0x006FCD30 PC1.0 0x006FCEE0 XB1.0 ?.
char* NiPoint3::GetViewerString(const char* pPrefix) const
{
    unsigned int uiLen = strlen(pPrefix) + 64;
    char* pString = NiAlloc(char, uiLen);
    NiSprintf(pString, uiLen, "%s = (%g,%g,%g)", pPrefix, x, y, z);
    return pString;
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x004BF9E0 XB1.2.1 0x821FEDD0 PC1.2 0x004BF8D0 PC1.1 0x004B5D00 PC1.0 0x004B5E20 XB1.0 ?.
NiPoint3 NiPoint3::UnitCross(const NiPoint3& pt) const
{
    NiPoint3 cross(y*pt.z-z*pt.y,z*pt.x-x*pt.z,x*pt.y-y*pt.x);
    float fLength = cross.Length();
    if ( fLength > 1e-06f )
        return cross/fLength;
    else
        return NiPoint3(0.0f,0.0f,0.0f);
}

// Name src: Gamebryo 2.3.0.1. Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00725860 XB1.2.1 0x82620BF0 PC1.2 0x008F11A0 PC1.1 0x007447B0 PC1.0 0x007448A0 XB1.0 ?.
void NiPoint3::_SDMInit()
{
    ms_pSqrtTable = InitSqrtTable();
}
