// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiMain/NiObjectGroup.cpp).
#include "Gamebryo2.0/CORELIBS/NiMain/NiObjectGroup.h"

// Args src: OR PDB. Locals src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x007329D0 XB1.2.1 ? PC1.2 0x00902630 PC1.1 0x007A2100 PC1.0 0x007A22B0 XB1.0 ?.
NiObjectGroup::NiObjectGroup(UInt32 uiBytes)
{
    m_uiSize = uiBytes;

    if (uiBytes)
        m_pvBuffer = new char[uiBytes];
    else
        m_pvBuffer = 0;
    m_pvFree = static_cast<UInt8*>(m_pvBuffer);
    m_uiRefCount = 0;
}

// Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00732A20 XB1.2.1 0x825EB2D8 PC1.2 0x00902680 PC1.1 0x007A2150 PC1.0 F0x0069C630 XB1.0 ?.
NiObjectGroup::~NiObjectGroup()
{
    delete[] (char*) m_pvBuffer;
}
