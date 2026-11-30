// File src: OR PDB (W:/Altar/Oblivion/Sources/SDK/FaceGen/TriFileIO.hpp).
#ifndef SDK_FACEGEN_TRIFILEIO_HPP
#define SDK_FACEGEN_TRIFILEIO_HPP

#include "SDK/FaceGen/matrixVT.hpp"
#include "SDK/FaceGen/vect2.hpp"
#include "SDK/FaceGen/vect3.hpp"
#include "SDK/FaceGen/vect4.hpp"
#include <string>
#include "Types.h"
#include <vector>

// Labelled vertex of a TRI file.
// Type location src: inferred.
// CLASS FffTriVtxLabelS. Name src: OR PDB
struct FffTriVtxLabelS
{
    UInt32 idx;                     // 00. Name src: OR PDB
    std::string label;              // 04. Name src: OR PDB
};

// Labelled surface point of a TRI file: a triangle and barycentric weights.
// Type location src: inferred.
// CLASS FffTriSurfLabelS. Name src: OR PDB
struct FffTriSurfLabelS
{
    UInt32 idx;                     // 00. Name src: OR PDB
    FR2Vect3TC<float> vtxIntWgt;    // 04. Name src: OR PDB
    std::string label;              // 10. Name src: OR PDB
};

// Morph that offsets every vertex.
// Type location src: inferred.
// CLASS FffTriDiffMorphS. Name src: OR PDB
struct FffTriDiffMorphS
{
    std::string label;              // 00. Name src: OR PDB
    std::vector<FR2Vect3TC<float>, FaceGenAlloc<FR2Vect3TC<float> > > vtxDelta; // 1C. Name src: OR PDB
};

// Morph target that replaces a set of vertices.
// Type location src: inferred.
// CLASS FffTriStatMorphS. Name src: OR PDB
struct FffTriStatMorphS
{
    std::string label;              // 00. Name src: OR PDB
    UInt32 firstVtxOffset;          // 1C, index of its first vertex in vtxList. Name src: OR PDB
    std::vector<UInt32> vtxIdxList;  // 20. Name src: OR PDB
};

// FaceGen triangle mesh as read from a TRI file.
// Type location src: OR PDB.
// CLASS FffTriFileDataS. Name src: OR PDB
struct FffTriFileDataS
{
    // Name src: OR PDB
    // FUNCTION PC1.2.1 0x005586C0 XB1.2.1 ? PC1.2 0x00558BF0 PC1.1 0x0054C790 PC1.0 0x0054CD50 XB1.0 ?.
    FffTriFileDataS();
    // FUNCTION PC1.2.1 0x00557CF0 XB1.2.1 ? PC1.2 0x00558220 PC1.1 0x0054CAA0 PC1.0 0x0054D060 XB1.0 ?.
    ~FffTriFileDataS();
    // Smallest vertex count over the mesh and its morphs. Name src: OR PDB
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00556800 XB1.2.1 ? PC1.2 0x00556C90 PC1.1 0x0054B5E0 PC1.0 0x0054BBB0 XB1.0 ?.
    UInt32 numModelVtx() const;

    std::vector<FR2Vect3TC<float>, FaceGenAlloc<FR2Vect3TC<float> > > vtxList; // 00, base vertices then morph vertices. Name src: OR PDB
    std::vector<FR2Vect3TC<int> > triList;                  // 10. Name src: OR PDB
    std::vector<FutVect4TC<int>, FaceGenAlloc<FutVect4TC<int> > > quadList; // 20. Name src: OR PDB
    std::vector<FR2Vect2TC<float>, FaceGenAlloc<FR2Vect2TC<float> > > txtData; // 30. Name src: OR PDB
    std::vector<FR2Vect3TC<int> > txtTriList;               // 40. Name src: OR PDB
    std::vector<FutVect4TC<int>, FaceGenAlloc<FutVect4TC<int> > > txtQuadList; // 50. Name src: OR PDB
    std::vector<FffTriVtxLabelS> vtxLabelList;              // 60. Name src: OR PDB
    std::vector<FffTriSurfLabelS> surfLabelList;            // 70. Name src: OR PDB
    std::vector<FffTriDiffMorphS> diffMorphList;            // 80. Name src: OR PDB
    std::vector<FffTriStatMorphS> statMorphList;            // 90. Name src: OR PDB
};

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00556800 XB1.2.1 ? PC1.2 0x00556C90 PC1.1 0x0054B5E0 PC1.0 0x0054BBB0 XB1.0 ?.
inline UInt32 FffTriFileDataS::numModelVtx() const
{
    UInt32 numVtx = vtxList.size();
    for (UInt32 xx = 0; xx < statMorphList.size(); xx++)
    {
        if (statMorphList[xx].firstVtxOffset < numVtx)
            numVtx = statMorphList[xx].firstVtxOffset;
    }
    return numVtx;
}

#endif
