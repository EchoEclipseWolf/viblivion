// File src: inferred.
#include "Gamebryo2.0/CORELIBS/NiMain/NiNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"

// Node holding the references of a cell. Only the RTTI is recovered so far.
// Type location src: inferred.
// CLASS BSCellNode. Name src: EXE
class BSCellNode : public NiNode
{
public:
    NiDeclareRTTI;
};

// INIT PC1.2.1 0x009E0060 XB1.2.1 ? PC1.2 0x009DFD80 PC1.1 0x009A5FC0 PC1.0 0x0099EBC0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B35278 XB1.2.1 ? PC1.2 0x00B35278 PC1.1 0x00AF0BDC PC1.0 0x00AD993C XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(BSCellNode, NiNode);
