// File src: OR PDB (W:/Altar/Oblivion/Sources/BSHavok/bhkEntityListener.cpp).
#include "BSHavok/bhkEntityListener.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include <hkcollide/agent/hkCollidable.h>
#include <hkdynamics/common/hkProperty.h>
#include <hkdynamics/world/hkWorldObject.h>

// FUNCTION PC1.2.1 0x005360D0 XB1.2.1 0x82210850 PC1.2 0x004D3260 PC1.1 0x0052AB20 PC1.0 0x0052B070 XB1.0 ?.

template <> NiTSimpleList<NiPointer<bhkEntity> >::NiTSimpleList(NiPointer<bhkEntity> aspItem)
{
    m_item = aspItem;
    m_pkNext = 0;
}

// FUNCTION PC1.2.1 0x00536060 XB1.2.1 ? PC1.2 0x00535F70 PC1.1 0x0052AAB0 PC1.0 0x0052B000 XB1.0 ?.
bhkEntityListener::bhkEntityListener(UInt32 aiFlag)
    : Entities(NiPointer<bhkEntity>(0))
{
    iFlag = aiFlag;
    bEnabled = true;
}

// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 0x0052D080 PC1.0 0x0052D5F0 XB1.0 ? NiTSimpleList<NiPointer<bhkEntity> >::Remove.

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x008A9420 XB1.2.1 0x827B3EA0 PC1.2 0x00701890 PC1.1 0x00750D30 PC1.0 0x00750D10 XB1.0 ?.
void bhkEntityListener::entityRemovedCallback(hkEntity* apEntity)
{
    bhkRigidBody* pb = GetRB(apEntity);
    if (pb)
        Entities.Remove(NiPointer<bhkEntity>(pb));
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 F0x008A4070 XB1.2.1 ? PC1.2 F0x00701770 PC1.1 0x00750C20 PC1.0 0x00750C00 XB1.0 ?.

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x008A93E0 XB1.2.1 0x827B3E30 PC1.2 0x00701850 PC1.1 0x00750CF0 PC1.0 0x00750CD0 XB1.0 ?.
void bhkEntityListener::entityAddedCallback(hkEntity* apEntity)
{
    bhkRigidBody* pb = GetRB(apEntity);
    if (pb)
        Entities.AddHead(NiPointer<bhkEntity>(pb));
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x008A9390 XB1.2.1 0x827B3C50 PC1.2 0x00701720 PC1.1 0x00750BD0 PC1.0 0x00750BB0 XB1.0 ?.
bhkRigidBody* bhkEntityListener::GetRB(hkEntity* apEntity)
{
    NiObject* pWrapper = apEntity ? (NiObject*)((hkWorldObject*)apEntity)->getUserData() : 0;
    if (pWrapper)
    {
        bhkRigidBody* pb = NiIsKindOf(bhkRigidBody, pWrapper) ? (bhkRigidBody*)pWrapper : 0;
        if (pb && (iFlag & pb->iFlags))
            return pb;
    }
    return 0;
}

// The destructor is compiler-generated (member release, then the base); its callers emit it.
// FUNCTION PC1.2.1 0x004CD260 XB1.2.1 ? PC1.2 0x004CD2B0 PC1.1 0x004C1DF0 PC1.0 0x004C1C10 XB1.0 ?.

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 F0x0068F970 XB1.2.1 ? PC1.2 F0x0060CEB0 PC1.1 F0x004C06E0 PC1.0 F0x00465800 XB1.0 ?.
void bhkEntityListener::entityDeletedCallback(hkEntity* apEntity)
{
}
