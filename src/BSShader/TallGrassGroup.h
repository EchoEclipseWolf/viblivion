// File src: FNV PDB (d:/_fallout3/platforms/common/code/bsshader/tallgrassgroup.h).
#ifndef BSSHADER_TALLGRASSGROUP_H
#define BSSHADER_TALLGRASSGROUP_H

#include "BSShader/BSShaderProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSmartPointer.h"
#include "Types.h"

class NiTransform;
class NiObject;
class NiAVObject;

// Vertex pool: 4-byte weights at +0x14, 16-byte vertices at +0x10 (count at +0xC, used at +0xE).
// Type location src: FNV PDB.
// CLASS TallGrassGroup. Name src: EXE
class TallGrassGroup
{
public:
    // Appends a record and its payload when there is room.
    // Name & args src: FNV PDB.
    // FUNCTION PC1.2.1 0x00812510 XB1.2.1 ? PC1.2 F0x00811EB0 PC1.1 0x008BC960 PC1.0 0x008BC750 XB1.0 ?.
    bool Add(const UInt32* apRecord, UInt32 auiPayload);
    // Removes a record by moving the last one into its slot; returns the remaining count.
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x00812570 XB1.2.1 ? PC1.2 0x008219A0 PC1.1 0x008BC9C0 PC1.0 0x008BC7B0 XB1.0 ?.
    UInt32 Remove(UInt16 aiInstanceIndex);
    // Removes every record carrying the payload and returns the remaining count.
    // Name & args src: FNV PDB.
    // FUNCTION PC1.2.1 0x00812630 XB1.2.1 0x8272E388 PC1.2 0x00821A60 PC1.1 0x008BCA80 PC1.0 0x008BC870 XB1.0 ?.
    UInt32 RemoveTerrainChunk(SInt32 alTerrainChunkSeed);
    // Copies the grass settings (when given) and mirrors their three flags into the shader property.
    // Name & args src: FNV PDB.
    // FUNCTION PC1.2.1 0x00812660 XB1.2.1 ? PC1.2 0x00821A90 PC1.1 0x008BCAB0 PC1.0 0x008BC8A0 XB1.0 ?.
    void SetGrassParam(const TallGrassShaderProperty::GrassParam* apGrassParam);
    // Clears the pool, resets the vertices to the default weight and releases the used count.
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x00812980 XB1.2.1 0x8272E6B0 PC1.2 0x00821DB0 PC1.1 0x008BCD90 PC1.0 0x008BCB80 XB1.0 ?.
    void Clear();
    // Recomputes the instance bound of the grass shape from the used vertices.
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x008126D0 XB1.2.1 0x8272E4B0 PC1.2 0x00821B00 PC1.1 0x008BCB50 PC1.0 0x008BC940 XB1.0 ?.
    void UpdateGroupBound();

    // Builds a pool of grass instances for a shape description.
    // Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x008129F0 XB1.2.1 0x8272E768 PC1.2 0x00821E20 PC1.1 0x008BCE10 PC1.0 0x008BCC00 XB1.0 ?.
    TallGrassGroup(TallGrassShaderProperty::CachedGeometry* apDesc, SInt32 aiCellX, SInt32 aiCellY, bool abLowDetail);
    // Detaches the shape from its parent and releases the references.
    // FUNCTION PC1.2.1 0x00812D60 XB1.2.1 0x8272E980 PC1.2 0x00822190 PC1.1 0x008BD190 PC1.0 0x008BCF80 XB1.0 ?.
    ~TallGrassGroup();

    NiPointer<NiAVObject> spGrassGeometry;     // 00. Name src: FNV PDB
    NiPointer<TallGrassShaderProperty::CachedGeometry> spCachedGeometry; // 04. Name src: FNV PDB
    NiPointer<NiRefObject> spGrassProperty;   // 08. Name src: FNV PDB
    UInt16 iMaxInstanceCount;                   // 0C. Name src: FNV PDB
    UInt16 iInstanceCount;                    // 0E. Name src: FNV PDB
    UInt8* pInstanceData;                 // 10. Name src: FNV PDB
    void* plTerrainChunkSeed;                   // 14. Name src: FNV PDB
    TallGrassShaderProperty::GrassParam kGrassParam; // 18. Name src: FNV PDB
    SInt32 iCellCoord[2];               // 38 cell X, Y. Name src: FNV PDB
    UInt8 bLowDetail;                   // 40. Name src: FNV PDB
    UInt8 aucPad41[3];                // 41. Name src: inferred
};

#endif
