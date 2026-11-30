// File src: OR PDB (W:/Altar/Oblivion/Sources/BSHavok/bhkAvoidBox.cpp).
#include "BSHavok/bhkAvoidBox.h"
#include "BSHavok/bhkBoxShape.h"
#include "BSHavok/bhkRigidBody.h"
#include "BSHavok/bhkSphereRepShape.h"
#include "BSHavok/bhkWorld.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiViewerStrings.h"
#include <hkcollide/agent/hkProcessCollisionInput.h>
#include <hkcollide/castutil/hkWorldRayCaster.h>
#include <hkcollide/castutil/hkWorldRayCastInput.h>
#include <hkcollide/collector/bodypaircollector/hkFirstCdBodyPairCollector.h>
#include <hkcollide/collector/raycollector/hkClosestRayHitCollector.h>
#include <hkcollide/dispatch/hkCollisionDispatcher.h>
#include <hkcollide/shape/Box/hkBoxShape.h>
#include <hkdynamics/entity/hkRigidBody.h>
#include <hkdynamics/world/hkWorld.h>
#include <hkvisualize/hkDebugDisplay.h>
#include <hkvisualize/type/hkColor.h>
#include <math.h>
#include "Types.h"

// GLOBAL PC1.2.1 0x00BA7A08 XB1.2.1 0x82AEBF04 PC1.2 0x00B9C408 PC1.1 0x00B6211C PC1.0 0x00B4849C XB1.0 ?. Name src: OR PDB
hkAvoidBox::CollidableCallback hkAvoidBox::pfnCollidableCallback;

// GLOBAL PC1.2.1 0x00B2E500 XB1.2.1 ? PC1.2 0x00B24318 PC1.1 0x00AE4E80 PC1.0 0x00ACF870 XB1.0 ?. Name src: OR PDB
UInt8 hkAvoidBox::cSubBoxAreas[8][3][3] = { { { 0, 1, 2 }, { 3, 4, 5 }, { 6, 7, 8 } }, { { 3, 1, 8 }, { 4, 5, 2 }, { 0, 6, 7 } }, { { 4, 1, 7 }, { 5, 2, 8 }, { 3, 0, 6 } }, { { 5, 1, 6 }, { 2, 8, 7 }, { 4, 3, 0 } }, { { 2, 1, 0 }, { 8, 7, 6 }, { 5, 4, 3 } }, { { 8, 1, 3 }, { 7, 6, 0 }, { 2, 5, 4 } }, { { 7, 1, 4 }, { 6, 0, 3 }, { 8, 2, 5 } }, { { 6, 1, 5 }, { 0, 3, 4 }, { 7, 8, 2 } } };

// GLOBAL PC1.2.1 0x00B2E548 XB1.2.1 ? PC1.2 0x00B24360 PC1.1 0x00AE4EC8 PC1.0 0x00ACF8B8 XB1.0 ?. Name src: OR PDB
float hkAvoidBox::fAabbAreaCLR[3] = { 0.3333f, 0.0f, 0.6666f };

// GLOBAL PC1.2.1 0x00B2E554 XB1.2.1 ? PC1.2 0x00B2436C PC1.1 0x00AE4ED4 PC1.0 0x00ACF8C4 XB1.0 ?. Name src: OR PDB
UInt8 hkAvoidBox::cStandAreaToBoxPos[9][2] = { { 0, 0 }, { 0, 1 }, { 0, 2 }, { 1, 0 }, { 1, 1 }, { 1, 2 }, { 2, 0 }, { 2, 1 }, { 2, 2 } };

// GLOBAL PC1.2.1 0x00BA7A04 XB1.2.1 0x82AEBF00 PC1.2 0x00B9C404 PC1.1 0x00B62118 PC1.0 0x00B48498 XB1.0 ?. Name src: OR PDB
bool bhkAvoidBox::bNoAvoidance;

// Running doubles the box offset; walking halves it again.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void bhkAvoidBox::SetRunning(bool abTF)
{
    if (abTF == bRunning)
        return;
    bRunning = abTF;
    if (abTF)
        Offset.getQuad() = _mm_mul_ps(Offset.getQuad(), _mm_set_ps1(2.0f));
    else
        Offset.getQuad() = _mm_mul_ps(Offset.getQuad(), _mm_set_ps1(0.5f));
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void bhkAvoidBox::SetMinimal(bool abVal)
{
    hkAvoidBox* pab = **this;
    if (pab)
        pab->bMinimal = abVal;
}

// Bottom-layer cell point used for the ground picks.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline hkVector4 hkAvoidBox::GetSubBoxPickPos(UInt32 aiCLR, UInt32 aiNCF)
{
    return GetSubBoxPos(aiCLR, 0, aiNCF);
}


// FUNCTION PC1.2.1 0x0088D8A0 XB1.2.1 0x82795938 PC1.2 0x006E5CD0 PC1.1 0x00704E80 PC1.0 0x007050D0 XB1.0 ?.

// Out-of-line copy made for the ray-hit collector array of hkAvoidBox.
// FUNCTION PC1.2.1 0x00535980 XB1.2.1 ? PC1.2 0x00535890 PC1.1 0x0052A360 PC1.0 0x0052A8B0 XB1.0 ?.

// INIT PC1.2.1 0x00A12080 XB1.2.1 ? PC1.2 0x00A00200 PC1.1 0x009DBE00 PC1.0 0x009CA7B0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00BA7A0C XB1.2.1 0x82AEBF08 PC1.2 0x00B9C40C PC1.1 0x00B62120 PC1.0 0x00B484A0 XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(bhkAvoidBox, bhkAabbPhantom);

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x0092A380 XB1.2.1 ? PC1.2 F0x00725C70 PC1.1 F0x008868F0 PC1.0 F0x00818730 XB1.0 ?.
hkPhantomType hkAvoidBox::getType() const
{
    return HK_PHANTOM_AABB;
}

// Name src: EXE. Args src: OR PDB.
// FUNCTION PC1.2.1 0x0088E2C0 XB1.2.1 0x827967E8 PC1.2 0x006E66C0 PC1.1 0x00705820 PC1.0 0x00705AB0 XB1.0 ?.
void bhkAvoidBox::GetViewerStrings(NiViewerStringsArray* apStrings)
{
    bhkAabbPhantom::GetViewerStrings(apStrings);
    apStrings->Add(NiGetViewerString(ms_RTTI.GetName()));
}

// Type location src: inferred.
struct hkAvoidBoxSlots
{
    virtual void Slot00() = 0; virtual void Slot01() = 0; virtual void Slot02() = 0; virtual void Slot03() = 0;
    virtual void Slot04() = 0; virtual void Slot05() = 0; virtual void Slot06() = 0; virtual void Slot07() = 0;
    virtual void Slot08() = 0; virtual void Slot09() = 0; virtual void Slot0A() = 0; virtual void Slot0B() = 0;
    virtual void Slot0C() = 0; virtual void Slot0D() = 0; virtual void Slot0E() = 0; virtual void Slot0F() = 0;
};

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0088E6F0 XB1.2.1 0x82796BE8 PC1.2 0x006E6AF0 PC1.1 0x00705BF0 PC1.0 0x00705E80 XB1.0 ?.
void bhkAvoidBox::Init(hkSerializableCinfo* apInfo)
{
    fLastAngle = 0.0f;
    Offset = hkVector4Zero;
    LastCheckedTrans = hkVector4Zero;
    fCheckDistance = 0.0f;
    bDisabled = false;
    bRunning = false;
    if (apInfo)
    {
        hkAabbPhantomCinfo* pInfo = (hkAabbPhantomCinfo*)apInfo;
        Min = pInfo->aabb.m_min;
        Max = pInfo->aabb.m_max;
        hkAvoidBox* po = new hkAvoidBox(*pInfo);
        SethkObject(po);
        po->removeReference();
        PostInit(apInfo);
    }
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0088D560 XB1.2.1 0x827959A0 PC1.2 0x006E5990 PC1.1 0x00704BC0 PC1.0 0x00704E10 XB1.0 ?.
void bhkAvoidBox::SetDisabled(bool abTF)
{
    if (abTF != bDisabled)
    {
        hkAvoidBoxSlots* pab = (hkAvoidBoxSlots*)phkObject;
        bDisabled = abTF;
        if (pab && !((hkAvoidBox*)pab)->QMinimal())
        {
            if (abTF)
                pab->Slot0F();
            else
            {
                pab->Slot0C();
                pab->Slot0E();
            }
        }
    }
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0088D5A0 XB1.2.1 0x82795A28 PC1.2 0x006E59D0 PC1.1 0x00704C00 PC1.0 0x00704E50 XB1.0 ?.
bool bhkAvoidBox::Add(bhkWorld* apWorld)
{
    bool bres = false;
    if (!bDisabled)
    {
        bres = bhkAabbPhantom::Add(apWorld);
        if (bres)
            apWorld->SetDebugObjectColor(this, hkColor::rgbFromChars(0x1E, 0x82, 0, 0x14));
    }
    return bres;
}

// FUNCTION PC1.2.1 0x00890A70 XB1.2.1 0x827993C8 PC1.2 0x006E8E60 PC1.1 0x00719710 PC1.0 0x0071AA50 XB1.0 ?.
bhkAvoidBox::bhkAvoidBox(hkSerializableCinfo* apInfo)
{
    Init(apInfo);
}

// Args src: OR PDB.
// FUNCTION PC1.2.1 0x0088E560 XB1.2.1 0x82796A40 PC1.2 0x006E6960 PC1.1 0x00705A80 PC1.0 0x00705D10 XB1.0 ?.
hkAvoidBox::hkAvoidBox(const hkAabbPhantomCinfo& arInfo)
    : hkAabbPhantom(arInfo.aabb, arInfo.m_collisionFilterInfo)
{
    iOctant = 0;
    bIgnoreChars = 0;
    bMinimal = 1;
    RecreateBox();
}

// Creates the keyframed box body that covers the phantom bounds and keeps it in the reference at B0.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0088E310 XB1.2.1 0x82796860 PC1.2 0x006E6710 PC1.1 0x00705870 PC1.0 0x00705B00 XB1.0 ?.
void hkAvoidBox::RecreateBox()
{
    hkVector4 hkv;
    hkv.setSub4(m_aabb.m_max, m_aabb.m_min);
    hkv.mul4(0.3333f);
    hkBoxShapeCinfo bsi;
    bsi.m_halfExtents.FromHK(&hkv);
    hkBoxShape* pbox = new hkBoxShape(bhkVector4(bsi.m_halfExtents), bsi.m_radius);
    bhkRigidBodyCinfo rbi;
    rbi.SetMotionType(hkMotion::MOTION_KEYFRAMED);
    rbi.GetHK().m_mass = 0.0f;
    if (&m_collidable)
        rbi.m_collisionFilterInfo = m_collidable.getCollisionFilterInfo();
    rbi.m_shape = pbox;
    bhkRigidBody* pBody = new bhkRigidBody(&rbi);
    spBoxCol = pBody;
    pbox->removeReference();
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0088D5E0 XB1.2.1 0x82795AF0 PC1.2 0x006E5A10 PC1.1 0x00704C50 PC1.0 0x00704EA0 XB1.0 ?.
hkVector4 hkAvoidBox::GetSubBoxPos(UInt32 aiCLR, UInt32 aiTCB, UInt32 aiNCF)
{
    hkVector4 dif;
    const hkAabb& kAabb = m_aabb;
    dif.setSub4(kAabb.m_max, kAabb.m_min);
    UInt32 uiEntry = hkAvoidBox::cSubBoxAreas[iOctant][aiCLR][aiNCF];
    int iboxx = (int)uiEntry / 3;
    int iboxy = (int)uiEntry - iboxx * 3;
    dif(0) *= hkAvoidBox::fAabbAreaCLR[iboxx] + 0.16666f;
    dif(1) *= iboxy * 0.3333f + 0.16666f;
    dif(2) *= (float)(UInt32)(2 - aiTCB) * 0.3333f + 0.16666f;
    hkVector4 pos;
    pos.setAdd4(m_aabb.m_min, dif);
    return pos;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0088D6C0 XB1.2.1 0x82795870 PC1.2 0x006E5AF0 PC1.1 0x00704D10 PC1.0 0x00704F60 XB1.0 ?.
void hkAvoidBox::SetOctant(float afAngle)
{
    const float fTwoPi = 6.2831854820251465f;
    if (afAngle > fTwoPi)
    {
        afAngle = fmod(afAngle, (float)fTwoPi);
    }
    else if (afAngle < 0.0f)
    {
        float fWrapped = (float)fmod((double)afAngle, (double)fTwoPi);
        afAngle = (float)(fWrapped + fTwoPi);
    }
    afAngle = (float)(afAngle + 0.39269909262657166f);
    afAngle = (float)(afAngle / 0.7853981852531433f);
    iOctant = (int)afAngle;
    if (iOctant > 7)
        iOctant = 0;
}

// Heading offsets of the avoid box per movement direction (forward/back x left/right).
// GLOBAL PC1.2.1 0x00B2E4DC XB1.2.1 ? PC1.2 0x00B242F4 PC1.1 0x00AE4E58 PC1.0 0x00ACF848 XB1.0 ?. Name src: OR PDB
float bhkAvoidBox::fDirAngles[9] = { 0.0f, 4.712389f, 1.5707964f, 0.0f, 5.497787f, 0.7853982f, 3.1415927f, 3.9269907f, 2.3561945f };

// Rotates the avoid box around the character to face the movement direction, moves its phantom when the box
// shifted, and recomputes the avoid areas once the heading sector changed or the character left the radius.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0088D900 XB1.2.1 0x82795E78 PC1.2 0x006E5D00 PC1.1 0x00704EE0 PC1.0 0x00705130 XB1.0 ?.
void bhkAvoidBox::SetTransform(const hkVector4& arPosRot, UInt32 aiDirection)
{
    bhkAvoidBox* pBox = this;
    if (bhkAvoidBox::bNoAvoidance)
        return;
    float fangle = CalcDir(aiDirection) + arPosRot(3);
    hkVector4 zAxis;
    zAxis.set(0.0f, 0.0f, 1.0f, 0.0f);
    hkQuaternion hkrot;
    hkrot.setAxisAngle(zAxis, -fangle);
    hkTransform hkt(hkrot, arPosRot);
    hkVector4 aabboff;
    aabboff.setTransformedPos(hkt, pBox->Offset);
    hkAabb aabb;
    aabb.m_min.setAdd4(aabboff, pBox->Min);
    aabb.m_max.setAdd4(aabboff, pBox->Max);
    {
        hkAabb prev;
        pBox->GetAabb(prev);
        __m128 kDelta = _mm_and_ps(_mm_sub_ps(prev.m_min.getQuad(), aabb.m_min.getQuad()), *(const __m128*)hkVectorAbsMask);
        if (!(_mm_movemask_ps(_mm_cmplt_ps(_mm_set_ps1(0.001f), kDelta)) & 7))
            return;
    }
    pBox->SetAabb(aabb);
    hkAvoidBox* pab = (hkAvoidBox*)pBox->phkObject;
    if (!pab)
        return;
    UInt32 iprev = pab->iOctant;
    pab->SetOctant(fangle);
    if (iprev == pab->iOctant)
    {
        float fcheck = pBox->fCheckDistance;
        if (pBox->bRunning)
            fcheck = (float)(fcheck * 0.5f);
        if (fcheck > 0.0f)
        {
            hkVector4 kOffset;
            kOffset.setSub4(arPosRot, pBox->LastCheckedTrans);
            if (!(kOffset.length3() > fcheck))
                return;
        }
    }
    pBox->LastCheckedTrans = arPosRot;
    if (!pBox->bDisabled && !((hkAvoidBox*)pBox->phkObject)->QMinimal())
    {
        pab->RecalcAreas();
        pab->CheckGround();
    }
}

// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
static inline bhkWorld* hkAvoidBox_GetOwner(hkWorld* apWorld)
{
    return apWorld ? (bhkWorld*)static_cast<ahkWorld*>(apWorld)->getUserData() : 0;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline float bhkAvoidBox::CalcDir(UInt32 aiDirection)
{
    int idir = 0;
    if (aiDirection & 1)
        idir = 3;
    else if (aiDirection & 2)
        idir = 6;
    if (aiDirection & 8)
        idir += 2;
    else if (aiDirection & 4)
        idir += 1;
    return bhkAvoidBox::fDirAngles[idir];
}

// Asked before an avoid box forgets an overlapping collidable; false keeps it.
typedef bool (__cdecl* AvoidBoxRemoveCollidableFunc)(hkAvoidBox* apBox, hkCollidable* apCollidable, int aiUnk);

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0088E0F0 XB1.2.1 0x82796150 PC1.2 0x006E64F0 PC1.1 0x00705660 PC1.0 0x007058F0 XB1.0 ?.
void hkAvoidBox::addOverlappingCollidable(hkCollidable* apCollidable)
{
    const int elayer = m_overlappingCollidables.indexOf(apCollidable);
    const bool badd = elayer >= 0;
    if (bIgnoreChars && CFilter(apCollidable->getCollisionFilterInfo()).GetLayer() == L_CHARCONTROLLER)
        return;
    if (fireCollidableAdded(apCollidable) != HK_COLLIDABLE_ACCEPT)
        return;
    if (badd)
        return;
    if (hkAvoidBox::pfnCollidableCallback && !hkAvoidBox::pfnCollidableCallback(this, apCollidable, HKAVOID_ADD))
        return;
    m_overlappingCollidables.pushBack(apCollidable);
    AreasA.pushBack(0);
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0088DB30 XB1.2.1 0x827962B0 PC1.2 0x006E5F30 PC1.1 0x00705100 PC1.0 0x00705350 XB1.0 ?.
void hkAvoidBox::removeOverlappingCollidable(hkCollidable* apCollidable)
{
    const int index = m_overlappingCollidables.indexOf(apCollidable);
    const bool bremove = index >= 0;
    fireCollidableRemoved(apCollidable, bremove);
    if (bremove && (!hkAvoidBox::pfnCollidableCallback || hkAvoidBox::pfnCollidableCallback(this, apCollidable, HKAVOID_REMOVE)))
    {
        m_overlappingCollidables.removeAt(index);
        if (AreasA.m_size > index)
            AreasA.removeAt(index);
    }
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0088DBE0 XB1.2.1 0x827963C8 PC1.2 0x006E5FE0 PC1.1 0x007051A0 PC1.0 0x007053F0 XB1.0 ?.
void hkAvoidBox::RecalcAreas()
{
    int isize = AreasA.getSize();
    for (int I = 0; I < isize; I++)
        CalcAreas(I);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0088E1D0 XB1.2.1 0x82796418 PC1.2 0x006E65D0 PC1.1 0x00705740 PC1.0 0x007059D0 XB1.0 ?.
UInt32 hkAvoidBox::CalcAreas(int aiIndex)
{
    UInt32 iareas = 0;
    if (aiIndex < AreasA.getSize())
    {
        hkCollidable* pcol = GetCollidable(aiIndex);
        if (pcol)
        {
            UInt32 ibit = 1;
            for (UInt32 x = 0; x < 3; x++)
            {
                for (UInt32 y = 0; y < 3; y++)
                {
                    bool bhit = false;
                    for (UInt32 z = 0; z < 3; z++)
                    {
                        if (!bhit || (y == 2 && z == 1))
                        {
                            hkAabb kCell;
                            if (CheckBox(pcol, kCell, x, y, z))
                                bhit = true;
                        }
                        if (bhit)
                            iareas |= ibit;
                        ibit <<= 1;
                    }
                }
            }
            AreasA[aiIndex] = iareas;
        }
    }
    return iareas;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0088DC10 XB1.2.1 0x827964F8 PC1.2 0x006E6010 PC1.1 0x007051D0 PC1.0 0x00705420 XB1.0 ?.
void hkAvoidBox::CheckGround()
{
    bhkWorld* pw = m_world ? ((ahkWorld*)m_world)->GetbhkWorld() : 0;
    if (!pw)
        return;
    float fSize;
    _mm_store_ss(&fSize, _mm_sub_ss(_mm_shuffle_ps(m_aabb.m_max.getQuad(), m_aabb.m_max.getQuad(), _MM_SHUFFLE(2, 2, 2, 2)), _mm_shuffle_ps(m_aabb.m_min.getQuad(), m_aabb.m_min.getQuad(), _MM_SHUFFLE(2, 2, 2, 2))));
    float fDepth = fSize;
    UInt32 fltr = (m_collidable.getCollisionFilterInfo() & ~0x24) | 0x1B;
    if (fDepth < 17.145208f)
        fDepth = 17.145208f;
    hkVector4 len;
    len(0) = 0.0f;
    len(1) = 0.0f;
#if OBLIVION_VERSION < OBLIVION_1_2_0214
    len(2) = fDepth * -2.0f;
#else
    len(2) = fDepth * -2.0;
#endif
    len(3) = 0.0f;
    hkClosestRayHitCollector collectorA[9];
    hkWorldRayCastInput inputA[9];
    for (int i = 0; i < 9; i++)
    {
        UInt8 ucX = hkAvoidBox::cStandAreaToBoxPos[i][0];
        inputA[i].m_from = GetSubBoxPickPos(ucX, hkAvoidBox::cStandAreaToBoxPos[i][1]);
        hkVector4& kFrom = inputA[i].m_from;
        inputA[i].m_filterInfo = fltr;
        inputA[i].m_to.setAdd4(len, kFrom);
    }
    hkWorldRayCaster rayCaster;
    pw->MarkForWrite();
    const hkCollisionFilter* pFilter = pw->GethkWorld()->m_collisionFilter;
    hkBroadPhase* pBroadPhase = pw->GethkWorld()->m_broadPhase;
    rayCaster.castRayGroup(*pBroadPhase, inputA, 9, pFilter, collectorA, sizeof(hkClosestRayHitCollector));
    pw->UnMarkForWrite();
    for (int j = 0; j < 9; j++)
    {
        hkBool bHit = collectorA[j].hasHit();
        if (bHit)
        {
            GroundInfo[j].pStandObject = collectorA[j].getHit().m_rootCollidable;
            float fFromZ = inputA[j].m_from.getSimdAt(2);
            float fRayZ = len.getSimdAt(2);
            GroundInfo[j].fStandHeight = collectorA[j].getHit().m_hitFraction * fRayZ + fFromZ;
        }
        else
        {
            GroundInfo[j].pStandObject = 0;
            GroundInfo[j].fStandHeight = -2147483648.0f;
        }
        hkDebugDisplay::getInstance().displayLine(inputA[j].m_from, inputA[j].m_to, bHit ? 0xFFFF0000 : 0xFF808080, 0);
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0088DF30 XB1.2.1 ? PC1.2 0x006E6330 PC1.1 0x007054C0 PC1.0 0x00705710 XB1.0 ?.
void hkAvoidBox::ClearAvoidData()
{
    UInt32 isize = AreasA.getSize();
    for (UInt32 i = 0; i < isize; i++)
        AreasA[i] = 0;
    for (int j = 0; j < 9; j++)
    {
        GroundInfo[j].pStandObject = 0;
        GroundInfo[j].fStandHeight = -2147483648.0f;
    }
}

// Moves the avoid body to cell (x, y, z) and tests it against the collidable for penetration.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0088DFD0 XB1.2.1 0x82795BF0 PC1.2 0x006E63D0 PC1.1 0x00705560 PC1.0 0x007057B0 XB1.0 ?.
bool hkAvoidBox::CheckBox(hkCollidable* apCol, hkAabb& arSource, UInt32 aiCLR, UInt32 aiTCB, UInt32 aiNCF)
{
    hkVector4 pos = GetSubBoxPos(aiCLR, aiTCB, aiNCF);
    spBoxCol->SetPosition(pos);
    hkCollisionInput*pinput = m_world->getCollisionInput();
    hkCollisionDispatcher* pdispatcher = pinput->m_dispatcher;
    bhkRigidBody* pBody = spBoxCol;
    const hkCollidable* pBoxCollidable = (pBody && pBody->phkObject) ? ((hkRigidBody*)pBody->GethkObject())->getCollidable() : 0;
    hkShapeType typeA = pBoxCollidable->getShape()->getType();
    if (apCol->getShape())
    {
        hkShapeType typeB = apCol->getShape()->getType();
        hkCollisionDispatcher::GetPenetrationsFunc getPenetrations = pdispatcher->getGetPenetrationsFunc(typeA, typeB);
        hkFirstCdBodyPairCollector collector;
        getPenetrations(*pBoxCollidable, *apCol, *pinput, collector);
        bool bres = collector.hasHit();
        return bres;
    }
    return false;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004BFC80 XB1.2.1 ? PC1.2 0x004BFB60 PC1.1 0x004B5FB0 PC1.0 0x004B60D0 XB1.0 ?.

// FUNCTION PC1.2.1 0x0088E600 XB1.2.1 0x82796AB8 PC1.2 0x006E6A00 PC1.1 0x00705B40 PC1.0 0x00705DD0 XB1.0 ?.

// FUNCTION PC1.2.1 0x0088E6C0 XB1.2.1 0x82796B78 PC1.2 0x006E6AC0 PC1.1 0x00705B10 PC1.0 0x00705DA0 XB1.0 ?.

bhkAvoidBox::~bhkAvoidBox()
{}


// 1.0/1.1 copies of inline and template functions this file compiled, kept unfolded.
// FUNCTION PC1.2.1 - XB1.2.1 ? PC1.2 - PC1.1 0x00704BA0 PC1.0 0x00704DF0 XB1.0 ?.
