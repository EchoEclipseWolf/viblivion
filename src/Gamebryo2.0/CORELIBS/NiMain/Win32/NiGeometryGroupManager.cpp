// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiMain/Win32/NiGeometryGroupManager.cpp).
#include "Gamebryo2.0/CORELIBS/NiMain/Win32/NiGeometryGroupManager.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSkinInstance.h"

NiGeometryGroupManager* NiGeometryGroupManager::ms_pkManager = 0;

// Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00725D70 XB1.2.1 ? PC1.2 0x008F16B0 PC1.1 0x00744C60 PC1.0 0x00744D50 XB1.0 ?.
NiGeometryGroupManager::NiGeometryGroupManager()
{
    ms_pkManager = this;
}

// Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00725D80 XB1.2.1 ? PC1.2 0x008F16C0 PC1.1 0x00744C70 PC1.0 0x00744D60 XB1.0 ?.
NiGeometryGroupManager::~NiGeometryGroupManager() throw()
{
    ms_pkManager = 0;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 F0x004943A0 XB1.2.1 ? PC1.2 F0x0060CE30 PC1.1 F0x007C4820 PC1.0 F0x007B5DF0 XB1.0 ?.
NiGeometryGroup* NiGeometryGroupManager::CreateGroup(RepackingBehavior)
{
    return 0;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x006FE080 XB1.2.1 ? PC1.2 F0x00401230 PC1.1 F0x006D2060 PC1.0 F0x00401500 XB1.0 ?.
bool NiGeometryGroupManager::DestroyGroup(NiGeometryGroup*)
{
    return false;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x006FDFF0 XB1.2.1 ? PC1.2 F0x00986350 PC1.1 F0x00905740 PC1.0 F0x00905580 XB1.0 ?.
bool NiGeometryGroupManager::IsGroupEmpty(NiGeometryGroup*) const
{
    return true;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
bool NiGeometryGroupManager::AddObjectToGroup(NiGeometryGroup*, NiScreenTexture*)
{
    return false;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
bool NiGeometryGroupManager::AddObjectToGroup(NiGeometryGroup*,
    NiGeometryData*, NiSkinInstance*)
{
    return false;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
bool NiGeometryGroupManager::RemoveObjectFromGroup(NiScreenTexture*)
{
    return false;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
bool NiGeometryGroupManager::RemoveObjectFromGroup(NiGeometryData*,
    NiSkinInstance*)
{
    return false;
}

// FUNCTION PC1.2.1 0x00725DB0 XB1.2.1 ? PC1.2 0x008F16E0 PC1.1 0x00744C90 PC1.0 0x00744D80 XB1.0 ?.
