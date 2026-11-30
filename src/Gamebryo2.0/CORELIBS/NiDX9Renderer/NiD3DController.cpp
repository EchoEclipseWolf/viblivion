// File src: Gamebryo 1.2.2.6 (CoreLibs/NiDX9Renderer/NiD3DController.cpp).
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTimeController.h"

// Only the RTTI is recovered so far.
// Type location src: FNV PDB.
// CLASS NiD3DController. Name src: EXE
class NiD3DController : public NiTimeController
{
public:
    NiDeclareRTTI;
};

// INIT PC1.2.1 0x00A10B80 XB1.2.1 ? PC1.2 0x00A05880 PC1.1 0x009D97A0 PC1.0 0x009C8150 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B42850 XB1.2.1 ? PC1.2 0x00BA3C88 PC1.1 0x00B00E70 PC1.0 0x00AE71F0 XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(NiD3DController, NiTimeController);
