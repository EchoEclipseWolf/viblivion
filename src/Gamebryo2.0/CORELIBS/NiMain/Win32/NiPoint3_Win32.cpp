// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiMain/Win32/NiPoint3_Win32.cpp).
#include <assert.h>
#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint3.h"
#include "Gamebryo2.0/CORELIBS/NiSystem/NiSystem.h"
#include <math.h>
#include "SDK/BSMemory/MemoryHeap.h"

unsigned int* NiPoint3::ms_pSqrtTable = 0;

// Name & args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x00725870 XB1.2.1 0x82620C18 PC1.2 0x008F11B0 PC1.1 0x007447C0 PC1.0 0x007448B0 XB1.0 ?.
void NiPoint3::_SDMShutdown()
{
    NiFree(ms_pSqrtTable); 
    ms_pSqrtTable = 0;
}

// Name src: Gamebryo 2.3.0.1. Args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00725890 XB1.2.1 ? PC1.2 0x008F11D0 PC1.1 0x007447E0 PC1.0 0x007448D0 XB1.0 ?.
void NiPoint3::UnitizeVectors(NiPoint3* pkV, unsigned int uiNum, unsigned int uiStride)
{
    float fLeng;
    short sExp;

    // This pointer allows us to treat the float as its integer bit 
    // representation.
    unsigned int *puiRep = (unsigned int*) &fLeng;

    assert(uiStride % sizeof(float) == 0);

    // WARNING:  SERIOUS ALIASING going on here.  Be very careful with
    // optimization flags.
    for (unsigned int i = 0; i < uiNum; i++)
    {
        // Compute the squared length normally.
        fLeng = pkV->x * pkV->x + pkV->y * pkV->y + pkV->z * pkV->z;
   
        if (!(*puiRep)) // If the squared length is zero, exit.
        {
            fLeng = 0.0f;
        }
        else
        {
            // Shift and mask the exponent from the float.
            sExp = ((*puiRep) >> 23) - 127;

            // Mask the exponent away.
            *puiRep &= 0x7fffff;

            // If the exponent is odd, use the upper half of the square root
            // table.
            if (sExp & 0x1)
                *puiRep |= 0x800000;

            // Compute the sqrt'ed exponent (divide by 2).
            sExp >>= 1;

            // Build the new floating point representation by ORing the
            // looked-up mantissa with the computed exponent.
            *puiRep = ms_pSqrtTable[(*puiRep) >> 16] | ((sExp + 127) << 23);

            fLeng = 1.0f / fLeng;   // Invert the length.
        }

        pkV->x *= fLeng;
        pkV->y *= fLeng; 
        pkV->z *= fLeng;

        pkV = (NiPoint3*) ((char*) pkV + uiStride);
    }
}

// Name src: Gamebryo 2.3.0.1. Args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00725BD0 XB1.2.1 0x82620CF8 PC1.2 0x008F1510 PC1.1 0x00744AF0 PC1.0 0x00744BE0 XB1.0 ?.
void NiPoint3::PointsPlusEqualFloatTimesPoints(NiPoint3* pkDst, float f, const NiPoint3* pkSrc, unsigned int uiVerts)
{
    for (unsigned int i = 0; i < uiVerts; i++)
    {
        pkDst[i] += f * pkSrc[i];
    }
}

// Name & args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x007072E0 XB1.2.1 0x825EEB38 PC1.2 0x008D2950 PC1.1 0x006FCD90 PC1.0 0x006FCF40 XB1.0 ?.
unsigned int* NiPoint3::InitSqrtTable()
{
    float f;
    unsigned int* pUIRep = (unsigned int*)&f;

    // A table of square roots with 7-bit precision requires 256 entries.
    unsigned int* pSqrtTable = NiAlloc(unsigned int, 256);

    for(unsigned int i=0; i < 128; i++)
    {
        // Build a float with the bit pattern i as mantissa and 0 as exponent.
        *pUIRep = (i<<16) | (127<<23);
        f = NiSqrt(f);

        // Store the first 7 bits of the mantissa in the table.
        pSqrtTable[i] = ((*pUIRep) & 0x7fffff);

        // Build a float with the bit pattern i as mantissa and 1 as exponent.
        *pUIRep = (i << 16) | (128 << 23);
        f = NiSqrt(f);

        // Store the first 7 bits of the mantissa in the table.
        pSqrtTable[i+128] = ((*pUIRep) & 0x7fffff);
    }

    return pSqrtTable;
}

