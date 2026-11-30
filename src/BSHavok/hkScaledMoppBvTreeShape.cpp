// File src: OR PDB (W:/Altar/Oblivion/Sources/BSHavok/hkScaledMoppBvTreeShape.cpp).

#include <hkbase/debugutil/hkStatisticsCollector.h>
#include "BSHavok/hkScaledMoppBvTreeShape.h"
#include <hkinternal/collide/mopp/code/hkMoppCode.h>
#include <windows.h>
#include "OblivionVersion.h"

// Bethesda addition: one lock serializes queries that temporarily rescale the shared hkMoppCode. Name src: OR PDB.
CRITICAL_SECTION moppCrit;
DWORD hkScaledMoppCodeOwnerThread;
LONG hkScaledMoppCodeLockDepth;

// Type location src: inferred.
struct hkScaledMoppCodeCriticalSectionInit
{
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    hkScaledMoppCodeCriticalSectionInit() { InitializeCriticalSection(&moppCrit); }
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    ~hkScaledMoppCodeCriticalSectionInit() { DeleteCriticalSection(&moppCrit); }
};

// Name src: inferred.
// FUNCTION PC1.2.1 0x00A13980 XB1.2.1 ? PC1.2 0x00A01B00 PC1.1 0x009EB110 PC1.0 0x009D9AC0 XB1.0 ?.
// FUNCTION PC1.2.1 0x00A27BA0 XB1.2.1 ? PC1.2 0x00A26670 PC1.1 0x009FAB50 PC1.0 0x009E94E0 XB1.0 ?.
static hkScaledMoppCodeCriticalSectionInit hkScaledMoppCodeCriticalSectionInitializer;

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
HK_FORCE_INLINE void hkScaledMoppBvTreeShape::LockMopp(bool abLock)
{
    if (abLock)
    {
        EnterCriticalSection(&moppCrit);
        hkScaledMoppCodeOwnerThread = GetCurrentThreadId();
        hkScaledMoppCodeLockDepth += 1;
    }
    else
    {
        --hkScaledMoppCodeLockDepth;
        if (hkScaledMoppCodeLockDepth == 0)
            hkScaledMoppCodeOwnerThread = 0;
        LeaveCriticalSection(&moppCrit);
    }
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00913D30 XB1.2.1 0x828318F8 PC1.2 0x0076C040 PC1.1 0x00805C20 PC1.0 0x00805B00 XB1.0 ?.
void hkScaledMoppBvTreeShape::ChangeScaleOfMoppBeforeQuery(hkVector4& arOldOffset, float& arOldScale) const
{
    LockMopp(true);
    arOldScale = m_code->m_info.m_offset(3);
    arOldOffset.getQuad() = m_code->m_info.m_offset.getQuad();
    if (fScale != 1.0f)
    {
        hkMoppCode* pcode = const_cast<hkMoppCode*>(m_code);
        pcode->m_info.m_offset.mul4(fScale);
        pcode->m_info.m_offset(3) = arOldScale / fScale;
    }
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
HK_FORCE_INLINE void hkScaledMoppBvTreeShape::RestoreScaleOfMoppBackAfterQuery(const hkVector4& arOldOffset, float afOldScale) const
{
    if (fScale != 1.0f)
    {
        hkMoppCode* pcode = const_cast<hkMoppCode*>(m_code);
        pcode->m_info.m_offset.getQuad() = arOldOffset.getQuad();
        pcode->m_info.m_offset(3) = afOldScale;
    }
    LockMopp(false);
}

#if OBLIVION_VERSION < OBLIVION_1_2_0214
#define HK_SCALED_MOPP_BEGIN()     hkVector4 oldOffset; float oldScale;     ChangeScaleOfMoppBeforeQuery(oldOffset, oldScale)
#else
#define HK_SCALED_MOPP_BEGIN()     __declspec(align(16)) char oldOffsetBuf[sizeof(hkVector4)]; float oldScale;     hkVector4& oldOffset = *reinterpret_cast<hkVector4*>(oldOffsetBuf);     ChangeScaleOfMoppBeforeQuery(oldOffset, oldScale)
#endif
#define HK_SCALED_MOPP_END() RestoreScaleOfMoppBackAfterQuery(oldOffset, oldScale)

// FUNCTION PC1.2.1 0x008C3810 XB1.2.1 ? PC1.2 0x0071BAF0 PC1.1 0x007949F0 PC1.0 0x00794C20 XB1.0 ?.
hkScaledMoppBvTreeShape::hkScaledMoppBvTreeShape(const hkShapeCollection* collection, const hkMoppCode* code, float scale)
    : hkMoppBvTreeShape(collection, code)
{
    LockMopp(true);
    fScale = scale;
    LockMopp(false);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00913DB0 XB1.2.1 0x82831980 PC1.2 0x0076C0C0 PC1.1 0x00805CB0 PC1.0 0x00805B90 XB1.0 ?.
void hkScaledMoppBvTreeShape::querySphere(const hkSphere& arSphere, hkArray<unsigned int>& arHits) const
{
    HK_SCALED_MOPP_BEGIN();
    hkMoppBvTreeShape::querySphere(arSphere, arHits);
    HK_SCALED_MOPP_END();
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00913E40 XB1.2.1 0x828319F8 PC1.2 0x0076C150 PC1.1 0x00805D20 PC1.0 0x00805C00 XB1.0 ?.
void hkScaledMoppBvTreeShape::queryObb(const hkTransform& arBvToWorld, const hkVector4& arExtent, float afTolerance, hkArray<unsigned int>& arHits) const
{
    HK_SCALED_MOPP_BEGIN();
    hkMoppBvTreeShape::queryObb(arBvToWorld, arExtent, afTolerance, arHits);
    HK_SCALED_MOPP_END();
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00913EE0 XB1.2.1 0x82831A88 PC1.2 0x0076C1F0 PC1.1 0x00805DA0 PC1.0 0x00805C80 XB1.0 ?.
void hkScaledMoppBvTreeShape::queryAabb(const hkAabb& arAabb, hkArray<unsigned int>& arHits) const
{
    HK_SCALED_MOPP_BEGIN();
    hkMoppBvTreeShape::queryAabb(arAabb, arHits);
    HK_SCALED_MOPP_END();
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00913F70 XB1.2.1 0x82831B00 PC1.2 0x0076C280 PC1.1 0x00805E10 PC1.0 0x00805CF0 XB1.0 ?.
void hkScaledMoppBvTreeShape::getAabb(const hkTransform& arLocalToWorld, float afTolerance, hkAabb& arOut) const
{
    HK_SCALED_MOPP_BEGIN();
    hkMoppBvTreeShape::getAabb(arLocalToWorld, afTolerance, arOut);
    HK_SCALED_MOPP_END();
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00914010 XB1.2.1 0x82831B88 PC1.2 0x0076C320 PC1.1 0x00805E80 PC1.0 0x00805D60 XB1.0 ?.
hkBool hkScaledMoppBvTreeShape::castRay(const hkShapeRayCastInput& arInput, hkShapeRayCastOutput& arResults) const
{
    HK_SCALED_MOPP_BEGIN();
    bool bret = hkMoppBvTreeShape::castRay(arInput, arResults);
    HK_SCALED_MOPP_END();
    return bret;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x009140C0 XB1.2.1 0x82831C30 PC1.2 0x0076C3D0 PC1.1 0x00805F00 PC1.0 0x00805DE0 XB1.0 ?.
void hkScaledMoppBvTreeShape::castRayWithCollector(const hkShapeRayCastInput& arInput, const hkCdBody& arCdBody, hkRayHitCollector& arCollector) const
{
    HK_SCALED_MOPP_BEGIN();
    hkMoppBvTreeShape::castRayWithCollector(arInput, arCdBody, arCollector);
    HK_SCALED_MOPP_END();
}

// FUNCTION PC1.2.1 0x008C3880 XB1.2.1 0x827CDE78 PC1.2 0x0071BB60 PC1.1 0x00794A60 PC1.0 0x00794C90 XB1.0 ?.

// 1.0/1.1 copies of inline and template functions this file compiled, kept unfolded.
// FUNCTION PC1.2.1 - XB1.2.1 ? PC1.2 - PC1.1 0x00794A90 PC1.0 0x00794CC0 XB1.0 ?.
