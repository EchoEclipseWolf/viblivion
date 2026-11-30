// File src: OR PDB (W:/Altar/Oblivion/Sources/BSHavok/bhkEntity.cpp).
#include "BSHavok/bhkEntity.h"
#include "BSHavok/bhkWorld.h"
#include "BSHavok/bhkWorldObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStream.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiViewerStrings.h"
#include <hkdynamics/entity/hkEntity.h>
#include <hkdynamics/world/hkWorld.h>
#include "BSHavok/bhkRefObject.h"
#include <stdio.h>

// Name src: EXE. Args src: OR PDB.
// FUNCTION PC1.2.1 0x008B0080 XB1.2.1 0x827BD900 PC1.2 0x007084D0 PC1.1 0x00757910 PC1.0 0x00757930 XB1.0 ?.
void bhkEntity::GetViewerStrings(NiViewerStringsArray* apStrings)
{
    bhkWorldObject::GetViewerStrings(apStrings);
    apStrings->Add(NiGetViewerString(ms_RTTI.GetName()));
    apStrings->Add(NiGetViewerString("Active", IsActive()));
    apStrings->Add(NiGetViewerString("Fixed", this && Gethk() ? Gethk()->isFixed() : hkBool(false)));
    char pstr[64];
    uintptr_t uiIsland = (uintptr_t)GetSimulationIsland();
    sprintf(pstr, "0x%08X", uiIsland);
    apStrings->Add(NiGetViewerString("SimIsland", pstr));
}

// FUNCTION PC1.2.1 0x00532C60 XB1.2.1 0x82287B98 PC1.2 0x005328C0 PC1.1 0x005275E0 PC1.0 0x00527AF0 XB1.0 ?.

// INIT PC1.2.1 0x00A124E0 XB1.2.1 ? PC1.2 0x00A00660 PC1.1 0x009DDBA0 PC1.0 0x009CC550 XB1.0 ?.
// GLOBAL PC1.2.1 0x00BA7F90 XB1.2.1 0x82AEC454 PC1.2 0x00B9C990 PC1.1 0x00B63480 PC1.0 0x00B49800 XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(bhkEntity, bhkWorldObject);

// Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
// FUNCTION PC1.2.1 0x008B0010 XB1.2.1 0x827BD7E8 PC1.2 0x00708460 PC1.1 0x007578B0 PC1.0 0x007578D0 XB1.0 ?.
void bhkEntity::LoadBinary(NiStream& arStream)
{
    bhkWorldObject::LoadBinary(arStream);
#ifdef XENON
    // Xbox 360 only: the 16-bit cinfo field is read little-endian and swapped in place.
    bool bCreated;
    hkEntityCinfo* pkInfo = (hkEntityCinfo*)CreateCinfo(bCreated);
    if (pkInfo)
        NiEndian::Swap16((char*)&pkInfo->m_processContactCallbackDelay, 1);
#endif
}

// GLOBAL PC1.2.1 0x00BA7F8C XB1.2.1 ? PC1.2 0x00B9C98C PC1.1 0x00A22C7C PC1.0 0x00A11EF4 XB1.0 ?. Name src: OR PDB
UInt32 bhkEntity::iCount;

// FUNCTION PC1.2.1 0x008AFFA0 XB1.2.1 0x827BD798 PC1.2 0x007083F0 PC1.1 0x00757850 PC1.0 0x00757870 XB1.0 ?.
bhkEntity::~bhkEntity()
{
    bhkSerializable::Kill();
    --iCount;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008B0020 XB1.2.1 0x827BD840 PC1.2 0x00708470 PC1.1 0x007578C0 PC1.0 0x007578E0 XB1.0 ?.
bool bhkEntity::Remove()
{
    bool bResult = false;
    ahkWorld* pHkWorld = (ahkWorld*)GethkWorld();
    bhkWorld* pbw = pHkWorld ? pHkWorld->GetbhkWorld() : 0;
    if (pbw)
        bResult = pbw->Remove((hkEntity*)phkObject);
    return bResult;
}

// Name src: inferred.
// FUNCTION PC1.2.1 0x00532C80 XB1.2.1 0x82287A00 PC1.2 0x005328E0 PC1.1 0x00527600 PC1.0 0x00527BF0 XB1.0 ?.
UInt32 bhkWorld::AddWorldObject(bhkWorldObject* apObject)
{
    if (apObject)
        return apObject->Add(this);
    return 0;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x008B0060 XB1.2.1 0x827BD8B0 PC1.2 0x007084B0 PC1.1 0x007578F0 PC1.0 0x00757910 XB1.0 ?.
void bhkEntity::UpdateCFilter()
{
    hkWorld* pw = (hkWorld*)GethkWorld();
    if (pw)
        pw->updateCollisionFilterOnEntity((hkEntity*)phkObject, HK_UPDATE_FILTER_ON_ENTITY_FULL_CHECK, HK_UPDATE_COLLECTION_FILTER_PROCESS_SHAPE_COLLECTIONS);
}
