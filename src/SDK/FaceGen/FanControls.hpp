// File src: OR PDB (W:/Altar/Oblivion/Sources/SDK/FaceGen/FanControls.hpp).
#ifndef SDK_FACEGEN_FANCONTROLS_HPP
#define SDK_FACEGEN_FANCONTROLS_HPP

#include "SDK/BSMemory/MemoryHeap.h"
#include "SDK/FaceGen/matrixCT.hpp"
#include "SDK/FaceGen/matrixVT.hpp"
#include "SDK/FaceGen/FutDensity.hpp"
#include <string>
#include <string.h>
#include "TESShared/TESForm.h"
#include "Types.h"
#include <vector>

// Enum src: OR PDB
// Type location src: inferred.
enum FanTypeE
{
    FANTYPE_GEO = 0,
    FANTYPE_TEX = 1,
    FANTYPE_SIZE = 2,
};

// Enum src: OR PDB
// Type location src: inferred.
enum FanSymmE
{
    FANSYMM_SYMM = 0,
    FANSYMM_ASYM = 1,
    FANSYMM_SIZE = 2,
};

// Enum src: OR PDB
// Type location src: inferred.
enum FanRaceE
{
    FANRACE_ALL = 0,
    FANRACE_AFRO = 1,
    FANRACE_ASIA = 2,
    FANRACE_EIND = 3,
    FANRACE_EURO = 4,
    FANRACE_SIZE = 5,
};

// Enum src: OR PDB
// Type location src: inferred.
enum FanAttribE
{
    FANATT_AGE = 0,
    FANATT_GENDER = 1,
    FANATT_SIZE = 2,
};

// Face data of one sex.
// FaceGenData. Name src: OR PDB
typedef FR2MatrixVTC<float> FaceGenData[2][2];  // [FanTypeE][FanSymmE];

// One attribute control of the fan controls: a linear control with a scale and an offset.
// Type location src: inferred.
// CLASS FanPrtOffLinCtlS. Name src: OR PDB
struct FanPrtOffLinCtlS
{
    FR2MatrixVTC<float> ctl;        // 00. Name src: OR PDB
    float scale;                    // 18. Name src: OR PDB
    float off;                      // 1C. Name src: OR PDB
};

// Per race distribution of the fan controls.
// Type location src: inferred.
// CLASS FanRaceDistS. Name src: OR PDB
struct FanRaceDistS
{
    FR2MatrixVTC<float> mean[2];    // 00. Name src: OR PDB
    FR2MatrixVTC<float> eigBasis;   // 30. Name src: OR PDB
    FR2MatrixVTC<float> invEigBasis[2]; // 48. Name src: OR PDB
};

// Race-to-race control of the fan controls: one linear control per type, a scale and an offset.
// Type location src: inferred.
// CLASS FanOffLinCtlS. Name src: OR PDB
struct FanOffLinCtlS
{
    FR2MatrixVTC<float> ctl[2];     // 00. Name src: OR PDB
    float scale;                    // 30. Name src: OR PDB
    float off;                      // 34. Name src: OR PDB
};

// Type location src: OR PDB.
// CLASS FanGenCtlsGrpC. Name src: OR PDB
struct FanGenCtlsGrpC
{
    // FUNCTION PC1.2.1 0x00552D90 XB1.2.1 0x822AB6F8 PC1.2 0x00553200 PC1.1 0x00546470 PC1.0 0x00546A80 XB1.0 ?.
    FanGenCtlsGrpC();
    // Evaluates one control value from the face data.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x006EDD30 XB1.2.1 0x825962F0 PC1.2 0x0094BC10 PC1.1 0x009566F0 PC1.0 0x009564B0 XB1.0 ?.
    float getAttribute(FanRaceE race, FanAttribE att, FanTypeE type, const FaceGenData coord) const;
    // Writes one control value from the per-sex values.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x006EDE10 XB1.2.1 0x825963F8 PC1.2 0x0094BCF0 PC1.1 0x009567C0 PC1.0 0x00956580 XB1.0 ?.
    void setAttributes(FanRaceE auiAge, FanTypeE auiPart, const float* apValues, FaceGenData apData) const;
    // Fills one face data with a random variation of another.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x006EE010 XB1.2.1 0x825965E8 PC1.2 0x0094BEF0 PC1.1 0x009569A0 PC1.0 0x00956760 XB1.0 ?.
    void geneticRandom(float randomness, const FaceGenData currCoord, FaceGenData outCoord) const;
    // Reads the fan control tables from the control file.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x006EE270 XB1.2.1 0x82596838 PC1.2 0x0094C150 PC1.1 0x00956BE0 PC1.0 0x009569A0 XB1.0 ?.
    bool readFromFile(class FutBinaryFileC& file, UInt32 dims[2][2]);

private:
    bool initialized;               // 00. Name src: OR PDB
    FanRaceDistS distrib[5];        // 04. Name src: OR PDB
    FanPrtOffLinCtlS attr[5][2][2]; // 25C, per race, attribute and type. Name src: OR PDB
    FanOffLinCtlS race[5][5];       // 4DC, from race, to race. Name src: OR PDB
    FR2MatrixVTC<float> basis[5][2][2]; // A54. Name src: OR PDB
    FR2MatrixCTC<float, 2, 2> invAttCov[5][2]; // C34 (per race and type: maps control deltas to the two bases). Name src: OR PDB
};

// Residual control of a FaceGen FG file.
// Type location src: inferred.
// CLASS FanFgResidualS. Name src: OR PDB
struct FanFgResidualS
{
    float resOffset;                // 00. Name src: OR PDB
    float resScale;                 // 04. Name src: OR PDB
    FR2MatrixVTC<float> resMode[2][2]; // 08. Name src: OR PDB
};

// Data of a FaceGen FG file: the basis keys, a coordinate, residual controls and a detail texture.
// Type location src: inferred.
// CLASS FanFgFileDataS. Name src: OR PDB
struct FanFgFileDataS
{
    // FUNCTION PC1.2.1 0x00552ED0 XB1.2.1 0x822A5A48 PC1.2 0x00553340 PC1.1 0x00546AE0 PC1.0 0x005470F0 XB1.0 ?.
    FanFgFileDataS();
    // FUNCTION PC1.2.1 0x00552F40 XB1.2.1 ? PC1.2 0x005533B0 PC1.1 0x00546B40 PC1.0 0x00547150 XB1.0 ?.
    ~FanFgFileDataS();

    UInt32 egmKey;                  // 00. Name src: OR PDB
    UInt32 egtKey;                  // 04. Name src: OR PDB
    FR2MatrixVTC<float> coord[2][2]; // 08. Name src: OR PDB
    std::vector<FanFgResidualS, FaceGenAlloc<FanFgResidualS> > residualCtrls; // 68. Name src: OR PDB
    std::vector<UInt8, FaceGenAlloc<UInt8> > detailTexJpeg; // 78. Name src: OR PDB
};

// One labelled linear control of the FaceGen SDK.
// Type location src: inferred.
// CLASS FanLinCtlS. Name src: OR PDB
struct FanLinCtlS
{
    FR2MatrixVTC<float> ctl;        // 00. Name src: OR PDB
    std::string label;              // 18. Name src: OR PDB
};

// The linear controls per type and symmetry.
// Type location src: OR PDB.
// CLASS FanLinCtlGrpS. Name src: OR PDB
struct FanLinCtlGrpS
{
    // Reads the entries of the four tables from the data file.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x006EF020 XB1.2.1 0x82597660 PC1.2 0x0094CF00 PC1.1 0x00957930 PC1.0 0x009576F0 XB1.0 ?.
    bool readFromFile(class FutBinaryFileC& file, UInt32 dims[2][2]) throw();

    std::vector<FanLinCtlS> grp[2][2]; // 00. Name src: OR PDB
};

#endif
