// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiMain/Win32/NiAVObject_Win32.cpp).
#include "Gamebryo2.0/CORELIBS/NiMain/NiAVObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCollisionObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPropertyState.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTimeController.h"

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0070C120 XB1.2.1 0x82600AF0 PC1.2 0x008D7830 PC1.1 0x007068C0 PC1.0 0x00706AB0 XB1.0 ?.
void NiAVObject::UpdateWorldData()
{
    if (m_pkParent)
        m_kWorld = m_pkParent->m_kWorld * m_kLocal;
    else
        m_kWorld = m_kLocal;
    if (m_spCollisionObject)
        m_spCollisionObject->UpdateWorldData();
}
