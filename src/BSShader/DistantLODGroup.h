// File src: OR PDB (W:/Altar/Oblivion/Sources/VtsNullRenderer/DistantLODGroup.h).
#ifndef BSSHADER_DISTANTLODGROUP_H
#define BSSHADER_DISTANTLODGROUP_H

#include "BSShader/BSShaderProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSmartPointer.h"
#include "Types.h"

class BSShaderProperty;
class NiTransform;
class NiObject;
class NiAVObject;

// Instance pool of the distant tree LOD shape; same layout as the grass vertex pool.
// Type location src: FNV PDB.
// CLASS DistantLODGroup. Name src: EXE
class DistantLODGroup
{
public:
    // Name src: inferred. Args src: FNV PDB.
    // FUNCTION PC1.2.1 F0x00812510 XB1.2.1 ? PC1.2 0x00811EB0 PC1.1 F0x008BC960 PC1.0 F0x008BC750 XB1.0 ?.
    bool Add(const UInt32* apRecord, UInt32 auiPayload);
    // Builds a pool of tree LOD instances for a shape description.
    // FUNCTION PC1.2.1 0x00802E00 XB1.2.1 0x8275A668 PC1.2 0x00812350 PC1.1 0x0089A050 PC1.0 0x008B7F10 XB1.0 ?.
    DistantLODGroup(DistantLODShaderProperty::CachedGeometry* apDesc, UInt32 auiA, bool abFlag);
    // Detaches the shape from its parent and releases the references.
    // FUNCTION PC1.2.1 0x00803210 XB1.2.1 0x8275A918 PC1.2 0x00812760 PC1.1 0x0089A460 PC1.0 0x008B8320 XB1.0 ?.
    ~DistantLODGroup();
    // Removes the entry at the index by moving the last entry over it.
    // Name src: inferred.
    // FUNCTION PC1.2.1 0x008029C0 XB1.2.1 ? PC1.2 0x00811F10 PC1.1 0x00899C90 PC1.0 0x008B7B50 XB1.0 ?.
    UInt32 Remove(UInt16 ausIndex);
    // Removes every entry carrying the weight.
    // Name src: inferred.
    // FUNCTION PC1.2.1 0x00802A60 XB1.2.1 0x8275A2A8 PC1.2 0x00811FB0 PC1.1 0x00899D20 PC1.0 0x008B7BE0 XB1.0 ?.
    SInt32 RemoveTerrainChunk(UInt32 auiWeight);
    // Sets the tree instance info and resets the property flags.
    // Name & args src: FNV PDB.
    // FUNCTION PC1.2.1 0x00802A90 XB1.2.1 ? PC1.2 0x00811FE0 PC1.1 0x00899D50 PC1.0 0x008B7C10 XB1.0 ?.
    void SetDistantLODParam(const DistantLODShaderProperty::DistantLODParam* apInfo);
    // Recomputes the instance bound of the shape from the used vertices.
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x00802AE0 XB1.2.1 0x8275A3F0 PC1.2 0x00812030 PC1.1 0x00899DC0 PC1.0 0x008B7C80 XB1.0 ?.
    void UpdateGroupBound();
    // Name src: inferred.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    UInt16 GetInstanceCount() const { return usUsed; }
    // Clears every used entry and updates the bound.
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x00802DB0 XB1.2.1 ? PC1.2 0x00812300 PC1.1 0x0089A010 PC1.0 0x008B7ED0 XB1.0 ?.
    void Clear();

    NiPointer<NiAVObject> m_pShape;     // 00. Name src: inferred
    NiPointer<DistantLODShaderProperty::CachedGeometry> pInfo; // 04. Name src: inferred
    NiPointer<BSShaderProperty> spProperty; // 08. Name src: inferred
    UInt16 m_usCount;                   // 0C. Name src: inferred
    UInt16 usUsed;                    // 0E. Name src: inferred
    UInt8* m_pVertices;                 // 10. Name src: inferred
    UInt32* m_pWeights;                 // 14. Name src: inferred
    DistantLODShaderProperty::DistantLODParam kInfo; // 18. Name src: inferred
    UInt32 uiCellChunk;                   // 24. Name src: inferred
};

#endif
