// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiMain/NiTaskManager.cpp).
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTask.h"
#include "Types.h"

// INIT PC1.2.1 0x00A0A380 XB1.2.1 ? PC1.2 0x00A06520 PC1.1 0x009E4340 PC1.0 0x009D2D10 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3FFB8 XB1.2.1 ? PC1.2 0x00BA4F3C PC1.1 0x00B6565C PC1.0 0x00B4B9E4 XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(NiTaskManager, NiObject);

#ifdef XENON
// Name src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 - XB1.2.1 0x82629BB8 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
NiTaskManager::NiTaskManager()
{
    m_eStatus = STOPPED;
}
#endif
