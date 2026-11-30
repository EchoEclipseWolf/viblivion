// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiMain/NiRendererSpecificProperty.cpp).
#include <assert.h>
#include "Gamebryo2.0/CORELIBS/NiMain/NiNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint3.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRendererSpecificProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStream.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiViewerStrings.h"
#include <malloc.h>
#include <math.h>
#include "TESShared/MessageHandler.h"
#include "SDK/BSMemory/MemoryHeap.h"
#include <string.h>
#include "TESShared/RegionSystem/TESRegion.h"
#include "TESShared/RegionSystem/TESRegionData.h"
#include "TESShared/RegionSystem/TESRegionDataGrass.h"
#include "TESShared/RegionSystem/TESRegionDataLandscape.h"
#include "TESShared/RegionSystem/TESRegionDataManager.h"
#include "TESShared/RegionSystem/TESRegionDataMap.h"
#include "TESShared/RegionSystem/TESRegionDataSound.h"
#include "TESShared/RegionSystem/TESRegionDataWeather.h"
#include "TESShared/RegionSystem/TESRegionGrassObject.h"
#include "TESShared/RegionSystem/TESRegionGrassObjectList.h"
#include "TESShared/RegionSystem/TESRegionList.h"
#include "TESShared/TESDataHandler.h"
#include "TESShared/TESFile.h"
#include "TESShared/TESGrass.h"
#include "TESShared/TESLand.h"
#include "TESShared/TESObjectCELL.h"

// INIT PC1.2.1 0x00A0A6E0 XB1.2.1 ? PC1.2 0x00A06670 PC1.1 0x009E9BC0 PC1.0 0x009D8570 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B401D0 XB1.2.1 0x82A859B8 PC1.2 0x00BA50B0 PC1.1 0x00B66E74 PC1.0 0x00B4D1EC XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(NiRendererSpecificProperty, NiProperty);

// INIT PC1.2.1 0x00A0A700 XB1.2.1 ? PC1.2 0x00A06690 PC1.1 0x009E9BE0 PC1.0 0x009D8590 XB1.0 ?.
// DEST PC1.2.1 0x00A26C20 XB1.2.1 ? PC1.2 0x00A274A0 PC1.1 0x009FAA00 PC1.0 0x009E9390 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B401D8 XB1.2.1 ? PC1.2 0x00BA50B8 PC1.1 0x00B66E7C PC1.0 0x00B4D1F4 XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiPointer<NiRendererSpecificProperty> NiRendererSpecificProperty::ms_spDefault;

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void NiRendererSpecificProperty::CopyMembers(NiRendererSpecificProperty* pkDest, NiCloningProcess& kCloning)
{
    NiProperty::CopyMembers(pkDest, kCloning);
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0073FE50 XB1.2.1 0x82632830 PC1.2 0x00908E80 PC1.1 0x007DD5C0 PC1.0 0x007DD550 XB1.0 ?.
NiObject* NiRendererSpecificProperty::CreateClone(NiCloningProcess& kCloning)
{
    NiRendererSpecificProperty* pkDest = new NiRendererSpecificProperty;
    CopyMembers(pkDest, kCloning);
    return pkDest;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0073FDC0 XB1.2.1 ? PC1.2 0x00908DF0 PC1.1 0x007DD540 PC1.0 0x007DD4D0 XB1.0 ?.
void NiRendererSpecificProperty::LoadBinary(NiStream& kStream)
{
    NiProperty::LoadBinary(kStream);
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0073FDD0 XB1.2.1 0x826327B8 PC1.2 0x00908E00 PC1.1 0x007DD550 PC1.0 0x007DD4E0 XB1.0 ?.
bool NiRendererSpecificProperty::RegisterStreamables(NiStream& kStream)
{
    if (!NiProperty::RegisterStreamables(kStream))
        return false;

    return true;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0073FDF0 XB1.2.1 0x826327E8 PC1.2 0x00908E20 PC1.1 0x007DD570 PC1.0 0x007DD500 XB1.0 ?.
void NiRendererSpecificProperty::SaveBinary(NiStream& kStream)
{
    NiProperty::SaveBinary(kStream);
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0073FE00 XB1.2.1 0x826327F0 PC1.2 0x00908E30 PC1.1 0x007DD580 PC1.0 0x007DD510 XB1.0 ?.
bool NiRendererSpecificProperty::IsEqual(NiObject* pkObject)
{
    if (!NiProperty::IsEqual(pkObject))
        return false;

    return true;
}

// Name src: EXE. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x0073FFC0 XB1.2.1 0x826329C8 PC1.2 0x00908FF0 PC1.1 0x007DD720 PC1.0 0x007DD6B0 XB1.0 ?.
void NiRendererSpecificProperty::GetViewerStrings(NiViewerStringsArray* pkStrings)
{
    NiProperty::GetViewerStrings(pkStrings);

    pkStrings->Add(NiGetViewerString(
        NiRendererSpecificProperty::ms_RTTI.GetName()));
}

// FUNCTION PC1.2.1 0x0073FE20 XB1.2.1 0x8211B690 PC1.2 0x00908E50 PC1.1 0x007DD5A0 PC1.0 0x007DD530 XB1.0 ?.

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0073FD60 XB1.2.1 ? PC1.2 0x00908D90 PC1.1 0x007DD4E0 PC1.0 0x007DD470 XB1.0 ?.
NiObject* NiRendererSpecificProperty::CreateObject()
{
    return new NiRendererSpecificProperty;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0073FED0 XB1.2.1 0x82632958 PC1.2 0x00908F00 PC1.1 0x007DD640 PC1.0 0x007DD5D0 XB1.0 ?.
void NiRendererSpecificProperty::_SDMInit()
{
    ms_spDefault = new NiRendererSpecificProperty;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0073FF80 XB1.2.1 ? PC1.2 0x00908FB0 PC1.1 0x007DD6E0 PC1.0 0x007DD670 XB1.0 ?.
void NiRendererSpecificProperty::_SDMShutdown()
{
    assert(ms_spDefault->GetRefCount() == 1);
    ms_spDefault = NULL;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x00741340 XB1.2.1 ? PC1.2 F0x008FE6A0 PC1.1 F0x007E4360 PC1.0 F0x006FFFB0 XB1.0 ?.
void NiRendererSpecificProperty::LinkObject(NiStream& kStream)
{
    NiProperty::LinkObject(kStream);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0073FD50 XB1.2.1 ? PC1.2 0x004A5520 PC1.1 0x0081E460 PC1.0 0x00632E30 XB1.0 ?.
REGION_DATA_ID TESRegionDataWeather::GetID() const
{
    return REGION_DATA_WEATHER_ID;
}
