// File src: OR PDB (W:/Altar/Oblivion/Sources/SDK/FaceGen/FutDensity.hpp).
#ifndef SDK_FACEGEN_FUTDENSITY_HPP
#define SDK_FACEGEN_FUTDENSITY_HPP

// The FaceGen fan controls (FanControls.cpp).
// Random number source of the FaceGen SDK densities.
// Type location src: FNV PDB.
// CLASS FutDensityC. Name src: OR PDB
class FutDensityC
{
public:
    // Uniform random number in [0, 1) built from four rand() calls.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x006F6A10 XB1.2.1 0x825A0A00 PC1.2 0x00954560 PC1.1 0x0095DD90 PC1.0 0x0095DC00 XB1.0 ?.
    static double rngUniform();
};

// Standard normal density.
// Type location src: OR PDB.
// CLASS FutStdNormDensityC. Name src: OR PDB
class FutStdNormDensityC : public FutDensityC
{
public:
    // Normal distributed random number (polar method).
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x006F6A80 XB1.2.1 0x825A0AA0 PC1.2 0x009545D0 PC1.1 0x0095DE00 PC1.0 0x0095DC70 XB1.0 ?.
    static double rand();
};

#endif
