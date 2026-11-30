// File src: TDU PDB (d:/eden-prog/games/testdrive/dev/libs/xenon/middleware/havok3.1.1/include/common/hkvisualize/type/hkcolor.h).

#include <hkvisualize/type/hkColor.h>

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x008AEB80 XB1.2.1 0x827B8EE8 PC1.2 0x00706F40 PC1.1 0x00756F50 PC1.0 0x00756F70 XB1.0 ?.
int hkColor::rgbFromChars(unsigned char red, unsigned char green, unsigned char blue, unsigned char alpha)
{
    return (alpha << 24) + (red << 16) + (green << 8) + blue;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008AEBB0 XB1.2.1 0x827B8F10 PC1.2 0x00706F70 PC1.1 0x00756F80 PC1.0 0x00756FA0 XB1.0 ?.
int hkColor::rgbFromFloats(float r, float g, float b, float a)
{
    unsigned char alpha = (unsigned char)hkMath::hkFloatToInt(a * 255.0f);
    unsigned char red = (unsigned char)hkMath::hkFloatToInt(r * 255.0f);
    unsigned char green = (unsigned char)hkMath::hkFloatToInt(g * 255.0f);
    unsigned char blue = (unsigned char)hkMath::hkFloatToInt(b * 255.0f);
    return (((((alpha << 8) + red) << 8) + green) << 8) + blue;
}
