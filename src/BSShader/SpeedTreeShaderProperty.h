// File src: OR PDB (W:/Altar/Oblivion/Sources/VtsNullRenderer/SpeedTreeShaderProperty.h).
#ifndef GAMEBRYO_SPEEDTREESHADERPROPERTY_H
#define GAMEBRYO_SPEEDTREESHADERPROPERTY_H

#include "Gamebryo2.0/CORELIBS/NiMain/NiRefObject.h"
#include "Types.h"

struct D3DXVECTOR4;

// Type location src: FNV PDB.
// CLASS STSPData. Name src: EXE
class STSPData : public NiRefObject
{
public:
    // FUNCTION PC1.2.1 0x007F2360 XB1.2.1 0x8270BEC8 PC1.2 0x008015E0 PC1.1 0x00896350 PC1.0 0x008960D0 XB1.0 ?.
    STSPData();
    // FUNCTION PC1.2.1 0x007F23D0 XB1.2.1 ? PC1.2 0x00801660 PC1.1 0x00896430 PC1.0 0x008961B0 XB1.0 ?.
    virtual ~STSPData();

    D3DXVECTOR4* pWindInfo;                    // 08. Name src: FNV PDB
    UInt16 sVertexCount;                          // 0C. Name src: FNV PDB
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    UInt16 GetVertexCount() const { return sVertexCount; }
};

#endif
