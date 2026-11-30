// File src: inferred.
#include "Gamebryo2.0/CORELIBS/NiMain/NiNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"

// Timed node. Only the RTTI is recovered so far.
// Type location src: inferred.
// CLASS BSTimingNode. Name src: EXE
class BSTimingNode : public NiNode
{
public:
    NiDeclareRTTI;
};

// INIT PC1.2.1 0x009E01C0 XB1.2.1 ? PC1.2 0x009DFEE0 PC1.1 0x009A6920 PC1.0 0x0099EFA0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B35400 XB1.2.1 ? PC1.2 0x00B35400 PC1.1 0x00AF0F58 PC1.0 0x00AD9B80 XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(BSTimingNode, NiNode);
