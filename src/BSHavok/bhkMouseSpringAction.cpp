// File src: OR PDB (W:/Altar/Oblivion/Sources/BSHavok/bhkMouseSpringAction.cpp).
#include "BSHavok/bhkMouseSpringAction.h"
#include "BSHavok/bhkConvert.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint3.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiViewerStrings.h"
#include <hkutilities/mousespring/hkMouseSpringAction.h>
#include "Types.h"

// INIT PC1.2.1 0x00A121E0 XB1.2.1 ? PC1.2 0x00A00360 PC1.1 0x009DCEB0 PC1.0 0x009CB860 XB1.0 ?.
// GLOBAL PC1.2.1 0x00BA7D1C XB1.2.1 0x82AEC0CC PC1.2 0x00B9C71C PC1.1 0x00B62A24 PC1.0 0x00B48DA4 XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(bhkMouseSpringAction, bhkUnaryAction);

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x0089E430 XB1.2.1 0x827A94C0 PC1.2 0x006F6850 PC1.1 0x0072B7B0 PC1.0 0x0072BA60 XB1.0 ?.
NiObject* bhkMouseSpringAction::CreateObject()
{
    return new bhkMouseSpringAction;
}

// FUNCTION PC1.2.1 0x0047DF20 XB1.2.1 0x821AD5C0 PC1.2 0x0047DD40 PC1.1 0x004765C0 PC1.0 0x004766E0 XB1.0 ?.

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00532D70 XB1.2.1 0x827DBB78 PC1.2 0x005329D0 PC1.1 0x006821A0 PC1.0 0x00799030 XB1.0 ?.
UInt32 bhkMouseSpringAction::QCinfoSize()
{
    return 0x40;
}

// GLOBAL PC1.2.1 0x00BA7D18 XB1.2.1 ? PC1.2 0x00B9C718 PC1.1 0x00B62A20 PC1.0 0x00B48DA0 XB1.0 ?. Name src: OR PDB
UInt32 bhkMouseSpringAction::iCount;

// FUNCTION PC1.2.1 0x0089E300 XB1.2.1 0x827A92C0 PC1.2 0x006F6720 PC1.1 0x0072B6A0 PC1.0 0x0072B950 XB1.0 ?.
bhkMouseSpringAction::~bhkMouseSpringAction()
{
    bhkSerializable::Kill();
    --iCount;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0089E370 XB1.2.1 0x827A9310 PC1.2 0x006F6790 PC1.1 0x0072B700 PC1.0 0x0072B9B0 XB1.0 ?.
void bhkMouseSpringAction::GetCinfo(hkMouseSpringActionCinfo& arInfo)
{
    bhkUnaryAction::GetCinfo(arInfo);
    arInfo.m_springDamping = GetDamping();
    arInfo.m_springElasticity = GetElasticity();
    arInfo.m_objectDamping = GetObjectDamping();

    hkMouseSpringAction* pa = **this;
    if (pa)
    {
        arInfo.m_positionInRbLocal.FromHK(&pa->m_positionInRbLocal);
        arInfo.m_mousePositionInWorld.FromHK(&pa->m_mousePositionInWorld);
        arInfo.m_maxRelativeForce = pa->m_maxRelativeForce;
    }
    else
    {
        arInfo.m_positionInRbLocal.set(0.0f, 0.0f, 0.0f, 0.0f);
        arInfo.m_mousePositionInWorld.set(0.0f, 0.0f, 0.0f, 0.0f);
        arInfo.m_maxRelativeForce = 0.0f;
    }
}

// Name src: Gamebryo 1.2.2.6. Args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0089E4D0 XB1.2.1 0x827A9538 PC1.2 0x006F68F0 PC1.1 0x0072B840 PC1.0 0x0072BAF0 XB1.0 ?.
NiObject* bhkMouseSpringAction::CreateClone(NiCloningProcess& arCloneData)
{
    CloneCrit.Lock();
    bhkMouseSpringAction* pobj = new bhkMouseSpringAction;
    CopyMembers(pobj, arCloneData);
    CloneCrit.Unlock();
    return pobj;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0089E5C0 XB1.2.1 0x827A97F8 PC1.2 0x006F69F0 PC1.1 0x0072B920 PC1.0 0x0072BBE0 XB1.0 ?.
hkSerializableCinfo* bhkMouseSpringAction::CreateCinfo(bool& arCreated)
{
    if (!pInfo)
    {
        hkMouseSpringActionCinfo* pkInfo = new hkMouseSpringActionCinfo;
        pInfo = pkInfo;
        if (phkObject)
            GetCinfo(*pkInfo);
        arCreated = true;
        return (hkSerializableCinfo*)pInfo;
    }
    arCreated = false;
    return (hkSerializableCinfo*)pInfo;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0089E620 XB1.2.1 0x827A96B8 PC1.2 0x006F6A50 PC1.1 0x0072B980 PC1.0 0x0072BC40 XB1.0 ?.
void bhkMouseSpringAction::Init(hkSerializableCinfo* apInfo)
{
    if (apInfo)
    {
        hkMouseSpringActionCinfo* pkInfo = (hkMouseSpringActionCinfo*)apInfo;
        hkVector4 hkva, hkvb;
        hkMouseSpringAction* po = new hkMouseSpringAction(pkInfo->m_positionInRbLocal.ToHK(hkva), pkInfo->m_mousePositionInWorld.ToHK(hkvb), pkInfo->m_springDamping, pkInfo->m_springElasticity, pkInfo->m_objectDamping, pkInfo->m_body);
        po->setMaxRelativeForce(pkInfo->m_maxRelativeForce);
        SethkObject(po);
        po->removeReference();
        PostInit(apInfo);
    }
}

// Name src: EXE. Args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0089E7A0 XB1.2.1 0x827A9898 PC1.2 0x006F6BD0 PC1.1 0x0072BA80 PC1.0 0x0072BD40 XB1.0 ?.
void bhkMouseSpringAction::GetViewerStrings(NiViewerStringsArray* apStrings)
{
    bhkUnaryAction::GetViewerStrings(apStrings);
    apStrings->Add(NiGetViewerString(ms_RTTI.GetName()));
    hkMouseSpringActionCinfo ci;
    GetCinfo(ci);
    apStrings->Add(NiGetViewerString("Damping", ci.m_springDamping));
    apStrings->Add(NiGetViewerString("Elasticity", ci.m_springElasticity));
    apStrings->Add(NiGetViewerString("Object Damping", ci.m_objectDamping));
    apStrings->Add(NiGetViewerString("Max Force", ci.m_maxRelativeForce));
}

// Game units to Havok units.
// GLOBAL PC1.2.1 0x00A39088 XB1.2.1 0x820BD604 PC1.2 0x00A39110 PC1.1 0x00A05934 PC1.0 0x009F4C34 XB1.0 ?. Name src: EXE
#if OBLIVION_VERSION < OBLIVION_1_2_0214
static const float hkFactor = 0.142876729f;
#else
extern const double hkFactor;
#endif

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00605DC0 XB1.2.1 0x823957C8 PC1.2 0x00605C00 PC1.1 0x005F6280 PC1.0 0x005F6370 XB1.0 ?.
void bhkMouseSpringAction::SetMousePosition(const NiPoint3& arPos)
{
    hkVector4 kPos;
    kPos(0) = arPos.x * hkFactor;
    kPos(1) = arPos.y * hkFactor;
    kPos(2) = arPos.z * hkFactor;
    hkMouseSpringAction* pAction = this ? static_cast<hkMouseSpringAction*>(phkObject) : 0;
    if (pAction)
        pAction->setMousePosition(kPos);
}

// Whether two floats differ by less than a non-negative epsilon.
// Name src: inferred.
// FUNCTION PC1.2.1 0x0047DF40 XB1.2.1 ? PC1.2 0x0047DD60 PC1.1 0x004765E0 PC1.0 0x00476420 XB1.0 ?.
bool IsNearlyEqual(float afA, float afB, float afEpsilon)
{
    if (afEpsilon < 0.0f)
        return false;
    return (afA > afB ? afA - afB : afB - afA) < afEpsilon;
}

// Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
// FUNCTION PC1.2.1 F0x008BEA70 XB1.2.1 ? PC1.2 0x006F69E0 PC1.1 F0x0078FD20 PC1.0 0x0072BBD0 XB1.0 ?.
void bhkMouseSpringAction::LoadBinary(NiStream& arStream)
{
    bhkUnaryAction::LoadBinary(arStream);
}
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 F0x008BD910 XB1.2.1 ? PC1.2 F0x00716DA0 PC1.1 F0x0078F770 PC1.0 F0x0078FF90 XB1.0 ?.
void bhkMouseSpringAction::KillCinfo(bool abCreated)
{
    if (abCreated)
    {
        hkMouseSpringActionCinfo* pi = (hkMouseSpringActionCinfo*)pInfo;
        if (pi)
            g_formHeap.FreeIfNotNull((char*)pi - ((UInt8*)pi)[-1]);
        pInfo = 0;
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline float bhkMouseSpringAction::GetDamping()
{
    hkMouseSpringAction* pm = **this;
    return pm ? pm->m_springDamping : 0.0f;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline float bhkMouseSpringAction::GetElasticity()
{
    hkMouseSpringAction* pm = **this;
    return pm ? pm->m_springElasticity : 0.0f;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline float bhkMouseSpringAction::GetObjectDamping()
{
    hkMouseSpringAction* pm = **this;
    return pm ? pm->m_objectDamping : 0.0f;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void bhkMouseSpringAction::SetMousePosition(const hkVector4& arPos)
{
    hkMouseSpringAction* pAction = this ? (hkMouseSpringAction*)phkObject : 0;
    if (pAction)
        pAction->setMousePosition(arPos);
}
