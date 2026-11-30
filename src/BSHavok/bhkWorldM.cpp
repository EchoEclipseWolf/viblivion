// File src: OR PDB (W:/Altar/Oblivion/Sources/BSHavok/bhkWorldM.cpp).
#include "BSHavok/bhkConvert.h"
#include "BSHavok/bhkWorldM.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint3.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiViewerStrings.h"
#include <hkdynamics/world/hkWorld.h>
#include <hkinternal/collide/broadphase/hkBroadPhase.h>
#include <intrin.h>
#include <math.h>

// FUNCTION PC1.2.1 0x008A7D20 XB1.2.1 0x827B37D8 PC1.2 0x007000B0 PC1.1 0x00749FE0 PC1.0 0x0074A080 XB1.0 ?.

// INIT PC1.2.1 0x00A12360 XB1.2.1 ? PC1.2 0x00A004E0 PC1.1 0x009DD9C0 PC1.0 0x009CC370 XB1.0 ?.
// GLOBAL PC1.2.1 0x00BA7DA4 XB1.2.1 0x82AEC3C4 PC1.2 0x00B9C7A4 PC1.1 0x00B63280 PC1.0 0x00B49600 XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(bhkWorldM, bhkWorld);

// Converts a Havok vector to a Gamebryo point.

// Name src: EXE. Args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x008A7E30 XB1.2.1 0x827B3AA0 PC1.2 0x007001C0 PC1.1 0x0074A0C0 PC1.0 0x0074A160 XB1.0 ?.
void bhkWorldM::GetViewerStrings(NiViewerStringsArray* apStrings)
{
    bhkWorld::GetViewerStrings(apStrings);
    apStrings->Add(NiGetViewerString(ms_RTTI.GetName()));
    NiPoint3 pnt;
    HK2NI(&pnt, &WorldTotalSize);
    apStrings->Add(pnt.GetViewerString("WorldTotalSize"));
    HK2NI(&pnt, &BorderSize);
    apStrings->Add(pnt.GetViewerString("BorderSize"));
}

// Name src: inferred.
// FUNCTION PC1.2.1 0x008A7BA0 XB1.2.1 ? PC1.2 0x006FFF30 PC1.1 0x00749ED0 PC1.0 0x00749F70 XB1.0 ?.
void bhkWorldM::ClampToWorld(hkVector4& arPos) const
{
    float* pfPos = (float*)&arPos;
    const float* pfSize = (const float*)&WorldTotalSize;
    const float* pfExtent = (const float*)&BroadPhaseSize;
    for (int i = 0; i < 3; i++)
    {
        float fPos = pfPos[i];
        float fExtent = pfExtent[i];
        float fSize = pfSize[i];
        if (fPos < 0.0f)
        {
            fPos -= fExtent;
            fPos += fSize;
            if (fPos < 0.0f)
                pfPos[i] -= fPos;
        }
        else
        {
            fPos += fExtent;
            fPos -= fSize;
            if (fPos > 0.0f)
                pfPos[i] -= fPos;
        }
    }
}

// Game units to Havok units.
// GLOBAL PC1.2.1 0x00A39088 XB1.2.1 0x820BD604 PC1.2 0x00A39110 PC1.1 0x00A05934 PC1.0 0x009F4C34 XB1.0 ?. Name src: EXE
#if OBLIVION_VERSION < OBLIVION_1_2_0214
static const float hkFactor = 0.142876729f;
#else
extern const double hkFactor;
#endif

// The broad phase world size (262144 game units) and border (4096 game units) in Havok units; the extent is
// read from the cinfo's broad phase world extent at +0x40.
// Args src: OR PDB.
// FUNCTION PC1.2.1 0x008A7B20 XB1.2.1 0x827B3740 PC1.2 0x006FFEB0 PC1.1 0x00749E40 PC1.0 0x00749EE0 XB1.0 ?.
bhkWorldM::bhkWorldM(bhkWorldCinfo* apInfo) : bhkWorld(apInfo)
{
    WorldTotalSize(0) = 37454.277f;
    WorldTotalSize(1) = 37454.277f;
    WorldTotalSize(2) = 37454.277f;
    const hkVector4& kExtent = apInfo->m_broadPhaseWorldAabb.m_max;
    BroadPhaseSize = kExtent;
    BorderSize(0) = kExtent(0) - 585.2230834960938f;
    BorderSize(1) = kExtent(1) - 585.2230834960938f;
    BorderSize(2) = kExtent(2) - 585.2230834960938f;
}

// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 0x00749EC0 PC1.0 0x00749F60 XB1.0 ?.
bhkWorldM::~bhkWorldM()
{}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004CA2F0 XB1.2.1 ? PC1.2 0x004CA320 PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
#if OBLIVION_VERSION >= OBLIVION_1_2_0214
bool bhkWorldM::CheckForMove(NiPoint3& arPos)
{
    hkVector4 newPos;
    newPos(0) = arPos.x * hkFactor;
    newPos(1) = arPos.y * hkFactor;
    newPos(2) = arPos.z * hkFactor;
    return CalcNewCenter(newPos);
}
#endif

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x008A7D50 XB1.2.1 0x827B3928 PC1.2 0x007000E0 PC1.1 0x0074A010 PC1.0 0x0074A0B0 XB1.0 ?.
bool bhkWorldM::CalcNewCenter(const hkVector4& arCenter)
{
    hkVector4 kOrigin = Origin;
    bool bOutside = false;
    hkVector4 kDelta;
    kDelta.setSub4(arCenter, kOrigin);
    for (UInt32 i = 0; i < 3; i++)
    {
        if (hkMath::fabs(kDelta(i)) >= BorderSize(i))
        {
            bOutside = true;
            break;
        }
    }
    if (bOutside)
    {
    hkVector4 kClamped = arCenter;
    ClampToWorld(kClamped);
    hkVector4 kMove;
    kMove.setSub4(kClamped, kOrigin);
    kMove.setAbs4(kMove);
    hkVector4 kEps;
    kEps.setAll(0.5f);
    UInt32 uiOutside = kEps.compareLessThan4(kMove);
    if (!(uiOutside & 7))
        return false;
    SethkOrigin(kClamped);
    }
    return bOutside;
}
