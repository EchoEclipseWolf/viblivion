// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/Region System/TESRegionObject.cpp).
#include "Gamebryo2.0/CORELIBS/NiMain/NiNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint3.h"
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
#include "TESShared/RegionSystem/TESRegionObject.h"
#include "TESShared/TESDataHandler.h"
#include "TESShared/TESFile.h"
#include "TESShared/TESGrass.h"
#include "TESShared/TESLand.h"
#include "TESShared/TESObjectCELL.h"
#include "Types.h"

// Slope angle of a surface normal.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004A6810 XB1.2.1 ? PC1.2 0x004A6650 PC1.1 0x0049F150 PC1.0 0x0049F270 XB1.0 ?.
float TESRegionObject::ConvertNormalToAngle(NiPoint3 aNormal)
{
    NiPoint3 temp = aNormal;
    float fLength = temp.Unitize();
    float fCos = temp.z / fLength;
    return acos(fCos);
}
