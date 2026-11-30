// File src: OR PDB (W:/Altar/Oblivion/Sources/SDK/FaceGen/FutDensity.cpp).
#include <math.h>
#include "SDK/FaceGen/FutDensity.hpp"

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x006F6A80 XB1.2.1 0x825A0AA0 PC1.2 0x009545D0 PC1.1 0x0095DE00 PC1.0 0x0095DC70 XB1.0 ?.
double FutStdNormDensityC::rand()
{
    double dX;
    double dY;
    double dRadius;
    do
    {
        dX = rngUniform() * 2.0 - 1.0;
        dY = rngUniform() * 2.0 - 1.0;
        dRadius = dY * dY + dX * dX;
    } while (dRadius > 1.0 || dRadius == 0.0);
    return sqrt(-2.0 * log(dRadius) / dRadius) * dY;
}
