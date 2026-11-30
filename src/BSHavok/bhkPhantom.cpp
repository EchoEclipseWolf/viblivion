// File src: OR PDB (W:/Altar/Oblivion/Sources/BSHavok/bhkPhantom.cpp).
#include "BSHavok/bhkAabbPhantom.h"
#include "BSHavok/bhkPhantom.h"
#include "BSHavok/bhkWorld.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiViewerStrings.h"
#include <hkbase/memory/hkMemory.h>
#include <hkdynamics/world/hkWorld.h>
#include <intrin.h>

// FUNCTION PC1.2.1 0x00531F70 XB1.2.1 0x82286C98 PC1.2 0x00531B70 PC1.1 0x00526830 PC1.0 0x00526D90 XB1.0 ?.

// INIT PC1.2.1 0x00A12460 XB1.2.1 ? PC1.2 0x00A005E0 PC1.1 0x009DDB20 PC1.0 0x009CC4D0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00BA7F60 XB1.2.1 0x82AEC430 PC1.2 0x00B9C960 PC1.1 0x00B63450 PC1.0 0x00B497D0 XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(bhkPhantom, bhkWorldObject);

// GLOBAL PC1.2.1 0x00BA7F5C XB1.2.1 ? PC1.2 0x00B9C95C PC1.1 0x00B6344C PC1.0 0x00B497CC XB1.0 ?. Name src: OR PDB
UInt32 bhkPhantom::iCount;

// FUNCTION PC1.2.1 0x008AEC30 XB1.2.1 0x827B8210 PC1.2 0x00706FF0 PC1.1 0x00756570 PC1.0 0x00756520 XB1.0 ?.
bhkPhantom::~bhkPhantom()
{
    bhkSerializable::Kill();
    --iCount;
}

// Name src: EXE. Args src: OR PDB.
// FUNCTION PC1.2.1 0x008AED00 XB1.2.1 0x827B8320 PC1.2 0x007070C0 PC1.1 0x00756620 PC1.0 0x007565D0 XB1.0 ?.
void bhkPhantom::GetViewerStrings(NiViewerStringsArray* apStrings)
{
    bhkWorldObject::GetViewerStrings(apStrings);
    apStrings->Add(NiGetViewerString(ms_RTTI.GetName()));
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008AECA0 XB1.2.1 0x827B8260 PC1.2 0x00707060 PC1.1 0x007565D0 PC1.0 0x00756580 XB1.0 ?.
bool bhkPhantom::Remove()
{
    bool bResult = false;
    char* pHkWorld = (char*)GethkWorld();
    bhkWorld* pbw = pHkWorld ? ((ahkWorld*)pHkWorld)->GetbhkWorld() : 0;
    if (pbw)
        bResult = pbw->Remove((hkPhantom*)phkObject);
    return bResult;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x008AECE0 XB1.2.1 0x827B82D0 PC1.2 0x007070A0 PC1.1 0x00756600 PC1.0 0x007565B0 XB1.0 ?.
void bhkPhantom::UpdateCFilter()
{
    hkWorld* pw = (hkWorld*)GethkWorld();
    if (pw)
        pw->updateCollisionFilterOnPhantom((hkPhantom*)phkObject, HK_UPDATE_COLLECTION_FILTER_PROCESS_SHAPE_COLLECTIONS);
}



