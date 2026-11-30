// File src: OR PDB (W:/Altar/Oblivion/Sources/BSHavok/bhkAction.cpp).
#include "BSHavok/bhkAction.h"
#include "BSHavok/bhkRefObject.h"
#include "BSHavok/bhkWorld.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiViewerStrings.h"
#include <hkcollide/agent/hkCollidable.h>
#include <hkdynamics/action/hkAction.h>
#include <intrin.h>

// FUNCTION PC1.2.1 0x0047DDC0 XB1.2.1 0x821AD4E0 PC1.2 0x0047DBF0 PC1.1 0x00476480 PC1.0 0x00476560 XB1.0 ?.

// INIT PC1.2.1 0x00A121A0 XB1.2.1 ? PC1.2 0x00A00320 PC1.1 0x009DCE70 PC1.0 0x009CB820 XB1.0 ?.
// GLOBAL PC1.2.1 0x00BA7D04 XB1.2.1 0x82AEC0E4 PC1.2 0x00B9C704 PC1.1 0x00B62A0C PC1.0 0x00B48D8C XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(bhkAction, bhkSerializable);

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 F0x0089D6F0 XB1.2.1 0x8267F628 PC1.2 F0x009744E0 PC1.1 F0x00777F10 PC1.0 F0x0072AB50 XB1.0 ?.
bool bhkAction::IsEqual(NiObject* apObject)
{
    return bhkRefObject::IsEqual(apObject);
}

// GLOBAL PC1.2.1 0x00BA7D00 XB1.2.1 ? PC1.2 0x00B9C700 PC1.1 0x00B62A08 PC1.0 0x00B48D88 XB1.0 ?. Name src: OR PDB
UInt32 bhkAction::iCount;

// FUNCTION PC1.2.1 0x0089D870 XB1.2.1 0x827A9E98 PC1.2 0x006F5CB0 PC1.1 0x0072AC40 PC1.0 0x0072AEF0 XB1.0 ?.
bhkAction::~bhkAction()
{
    bhkSerializable::Kill();
    --iCount;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0089D8E0 XB1.2.1 0x827A9EE8 PC1.2 0x006F5D20 PC1.1 0x0072ACA0 PC1.0 0x0072AF50 XB1.0 ?.
void bhkAction::GetCinfo(hkActionCinfo& arInfo)
{
    hkAction* pa = **this;

    arInfo.m_userData = pa ? pa->m_userData : 0;
}

// Name src: EXE. Args src: OR PDB.
// FUNCTION PC1.2.1 0x0089DA00 XB1.2.1 0x827AA080 PC1.2 0x006F5E20 PC1.1 0x0072ADB0 PC1.0 0x0072B060 XB1.0 ?.
void bhkAction::GetViewerStrings(NiViewerStringsArray* apStrings)
{
    bhkSerializable::GetViewerStrings(apStrings);
    apStrings->Add(NiGetViewerString(ms_RTTI.GetName()));
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0089D910 XB1.2.1 0x827A9F18 PC1.2 0x006F5D50 PC1.1 0x0072ACD0 PC1.0 0x0072AF80 XB1.0 ?.
void bhkAction::Link(bool abAttach)
{
    hkAction* pa = **this;
    if (pa)
        pa->setUserData((hkUlong)(abAttach ? this : 0));
    bhkSerializable::Link(abAttach);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0089D940 XB1.2.1 ? PC1.2 F0x006F78A0 PC1.1 0x0072AD00 PC1.0 0x0072AFB0 XB1.0 ?.
hkWorld* bhkAction::GethkWorld()
{
    hkAction* pa = **this;
    if (pa)
        return pa->getWorld();
    return 0;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0089D960 XB1.2.1 0x827A9F70 PC1.2 0x006F5D80 PC1.1 0x0072AD20 PC1.0 0x0072AFD0 XB1.0 ?.
bool bhkAction::Add(bhkWorld* apWorld)
{
    hkAction* pa;
    if (this)
        pa = (hkAction*)phkObject;
    else
        pa = 0;
    bool bResult = false;
    if (pa)
    {
        if (apWorld)
        {
            hkWorld* pcur = GethkWorld();
            if (pcur != apWorld->GethkObject())
            {
                Remove();
                apWorld->Add(pa);
                bResult = true;
            }
        }
        else
        {
            Remove();
        }
    }
    return bResult;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0089D9C0 XB1.2.1 0x827AA010 PC1.2 0x006F5DE0 PC1.1 0x0072AD80 PC1.0 0x0072B030 XB1.0 ?.
bool bhkAction::Remove()
{
    bool bResult = false;
    ahkWorld* pHkWorld = (ahkWorld*)GethkWorld();
    bhkWorld* pbw = pHkWorld ? pHkWorld->GetbhkWorld() : 0;
    if (pbw)
        bResult = pbw->Remove((hkAction*)phkObject);
    return bResult;
}
