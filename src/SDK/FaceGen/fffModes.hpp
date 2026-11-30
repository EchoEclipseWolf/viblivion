// File src: inferred.
#ifndef SDK_FACEGEN_FFFMODES_HPP
#define SDK_FACEGEN_FFFMODES_HPP

#include "SDK/FaceGen/matrixVT.hpp"
#include "SDK/FaceGen/vect3.hpp"
#include "Types.h"
#include <vector>

// One EGM geometry mode: a scale and one packed delta per vertex.
// Type location src: inferred.
// CLASS FffModeGS. Name src: OR PDB
struct FffModeGS
{
    float scale;                                                            // 00. Name src: OR PDB
    std::vector<FR2Vect3TC<short>, FaceGenAlloc<FR2Vect3TC<short> > > vertPos; // 04. Name src: OR PDB
};

// One EGT texture mode: a scale, the image size and three channel images.
// Type location src: inferred.
// CLASS FffModeTexS. Name src: OR PDB
struct FffModeTexS
{
    float scale;                                            // 00. Name src: OR PDB
    UInt32 width;                                           // 04. Name src: OR PDB
    UInt32 height;                                          // 08. Name src: OR PDB
    UInt32 rowPad;                                          // 0C. Name src: inferred
    std::vector<UInt8, FaceGenAlloc<UInt8> > img[3];        // 10. Name src: OR PDB
};

// EGM file header after the "FREGM002" magic.
// Type location src: inferred.
// CLASS FffEgmFileHeaderS. Name src: OR PDB
struct FffEgmFileHeaderS
{
    UInt32 numPoints;   // 00. Name src: OR PDB
    UInt32 numSym;      // 04. Name src: OR PDB
    UInt32 numAsym;     // 08. Name src: OR PDB
    UInt32 basisKey;    // 0C. Name src: OR PDB
    char reserve[40];  // 10. Name src: OR PDB
};

// EGT file header after the "FREGT003" magic.
// Type location src: inferred.
// CLASS FffEgtFileHeaderS. Name src: OR PDB
struct FffEgtFileHeaderS
{
    UInt32 nrows;       // 00. Name src: OR PDB
    UInt32 ncols;       // 04. Name src: OR PDB
    UInt32 numSym;      // 08. Name src: OR PDB
    UInt32 numAsym;     // 0C. Name src: OR PDB
    UInt32 basisKey;    // 10. Name src: OR PDB
    char reserve[36];  // 14. Name src: OR PDB
};

#endif
