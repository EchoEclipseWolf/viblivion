// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/Havok/CellMopp.cpp).
#include "BSHavok/bhkWorld.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiQuaternion.h"
#include "Havok/sdk/include/common/hkvisualize/type/hkColor.h"
#include <math.h>
#include "TESShared/Havok/CellMopp.h"
#include "BSHavok/bhkRigidBody.h"
#include "BSHavok/bhkTriSampledHeightFieldBvTreeShape.h"
#include "BSHavok/bhkWorldObject.h"
#include "BSHavok/bhkConvert.h"
#include <float.h>
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriStrips.h"
#include <hkcollide/agent/hkCollidable.h>
#include <hkcollide/castutil/hkLinearCastInput.h>
#include <hkcollide/shape/Convex/hkConvexShape.h>
#include <hkdynamics/common/hkProperty.h>
#include <hkdynamics/Phantom/hkShapePhantom.h>
#include <hkdynamics/world/hkWorldObject.h>
#include <hkvisualize/type/hkColor.h>
#include <intrin.h>
#include "TESShared/Havok/DecalCaster.h"
#include "TESShared/Havok/XBlendSettings.h"
#include "TESShared/Settings/XRegSetting.h"
#include "TESShared/Settings/XINISetting.h"
#include "TESShared/Settings/Setting.h"
#include "BSHavok/bhkCollisionFilter.h"
#include "BSHavok/bhkNiCollisionObject.h"
#include "BSHavok/bhkSimpleShapePhantom.h"
#include "BSHavok/bhkSphereShape.h"
#include "BSHavok/hkBSHeightFieldShape.h"

// The serialized creation info of a land height field shape.
struct __declspec(align(16)) CellMoppHeightFieldInfo
{
    UInt32 uiReserved00;                // 00. Name src: inferred
    UInt32 uiReserved04;                // 04. Name src: inferred
    UInt32 pad08[2];                    // 08
    hkBSHeightFieldShapeCinfo kInfo;         // 10
};

extern SettingT<INISettingCollection> fLandFriction;


// World the land bodies are in.
// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 0x82287120 PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline bhkWorld* CellMopp::GetParent()
{
    if (QCreated())
    {
        bhkRigidBody* pFirst = spRigidBodyA.GetAt(0);
        if (pFirst)
        {
            hkWorld* pWorld = pFirst->GethkWorld();
            class bhkWorld* pParent = pWorld ? ((ahkWorld*)pWorld)->GetbhkWorld() : 0;
            return pParent;
        }
    }
    return 0;
}

SInt32 CellMopp::iCMCount;

// Name & locals src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 F0x00477EF0 XB1.2.1 ? PC1.2 0x00532FE0 PC1.1 0x005279D0 PC1.0 0x00527EC0 XB1.0 ?.
template <>
void NiTArray<NiPointer<bhkRigidBody> >::RemoveAll()
{
    for (UInt16 i = 0; i < m_usSize; ++i)
        m_pBase[i] = 0;
    m_usESize = 0;
    m_usSize = 0;
}

#if OBLIVION_VERSION < OBLIVION_1_2_0214
// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x00527AB0 PC1.0 0x00527FA0 XB1.0 ?.
template void NiTArray<NiPointer<bhkRigidBody> >::SetSize(unsigned int size);
#endif

// GLOBAL PC1.2.1 0x00B36590 XB1.2.1 ? PC1.2 0x00B36590 PC1.1 0x00AF4DA0 PC1.0 0x00ADC298 XB1.0 ? `NiTArray<NiPointer<bhkRigidBody> >::SetAt'::`2'::$S1. Name src: inferred
// GLOBAL PC1.2.1 0x00B3658C XB1.2.1 ? PC1.2 0x00B3658C PC1.1 0x00AF4D9C PC1.0 0x00ADC294 XB1.0 ? `NiTArray<NiPointer<bhkRigidBody> >::SetAt'::`2'::null. Name src: inferred

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x005331C0 XB1.2.1 0x82287818 PC1.2 0x00533080 PC1.1 0x00527CC0 PC1.0 0x005281B0 XB1.0 ?.
template <>
void NiTArray<NiPointer<bhkRigidBody> >::SetAt(
    unsigned int index, const NiPointer<bhkRigidBody>& element)
{
    // Name src: EXE.
    // FUNCTION PC1.2.1 0x00A1C550 XB1.2.1 ? PC1.2 0x00A1C270 PC1.1 0x009F2480 PC1.0 0x009E0E00 XB1.0 ?.
    static NiPointer<bhkRigidBody> null;
    if (index >= m_usSize)
    {
        m_usSize = static_cast<unsigned short>(index + 1);
        if (element != null)
            ++m_usESize;
    }
    else if (element != null)
    {
        if (m_pBase[index] == null)
            ++m_usESize;
    }
    else
    {
        if (m_pBase[index] != null)
            --m_usESize;
    }
    m_pBase[index] = element;
}

// FUNCTION PC1.2.1 0x00533380 XB1.2.1 ? PC1.2 0x00533240 PC1.1 0x00527E70 PC1.0 0x00528360 XB1.0 ?.
CellMopp::CellMopp()
{
    ++iCMCount;
}

// FUNCTION PC1.2.1 0x00533420 XB1.2.1 ? PC1.2 0x005332E0 PC1.1 0x00527F50 PC1.0 0x00528440 XB1.0 ?.
CellMopp::~CellMopp()
{
    --iCMCount;
    Kill();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00533400 XB1.2.1 0x82287048 PC1.2 0x005332C0 PC1.1 0x00527F30 PC1.0 0x00528420 XB1.0 ?.
void CellMopp::Kill()
{
    Remove();
    spRigidBodyA.RemoveAll();
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00532EF0 XB1.2.1 0x822870B0 PC1.2 0x00532D10 PC1.1 0x00527EE0 PC1.0 0x005283D0 XB1.0 ?.
void CellMopp::Remove()
{
    if (GetParent())
    {
        for (UInt32 I = 0; I < spRigidBodyA.GetEffectiveSize(); ++I)
        {
            bhkRigidBody* prb = spRigidBodyA.GetAt(I);
            if (prb)
                prb->Remove();
        }
    }
}

// FUNCTION PC1.2.1 0x005334D0 XB1.2.1 0x82286F80 PC1.2 0x00533390 PC1.1 0x00527FF0 PC1.0 0x00528520 XB1.0 ?.

// FUNCTION PC1.2.1 0x00532EA0 XB1.2.1 0x82287918 PC1.2 0x00532CC0 PC1.1 0x00527A60 PC1.0 0x00527F50 XB1.0 ?.

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00532F50 XB1.2.1 0x82287448 PC1.2 0x00532D70 PC1.1 0x00527760 PC1.0 0x00527C50 XB1.0 ?.
bool CellMopp::Make(bhkWorld* apWorld, const NiPoint3& arPosition, const NiQuaternion& arRotation)
{
    if (!apWorld || !QCreated())
        return false;
    NiQuaternion rot;
    rot.FromAngleAxisX(1.5707964f);
    float fy = 0.0f;
    UInt32 uiIndex = 0;
    for (int I = 0; I < 2; I++)
    {
        float fx = -2048.0f;
        for (int j = 0; j < 2; j++)
        {
            bhkRigidBody* prb = spRigidBodyA.GetAt(uiIndex++);
            NiPoint3 pos = arPosition;
            pos.x += fx;
            pos.y += fy;
            prb->SetPosition(pos);
            prb->SetRotation(rot);
            fx += 2048.0f;
        }
        fy += 2048.0f;
    }
    if (GetParent())
        return false;
    for (UInt32 K = 0; K < spRigidBodyA.GetEffectiveSize(); ++K)
    {
        bhkRigidBody* prb = spRigidBodyA.m_pBase[K];
        if (prb)
            prb->Add((bhkWorld*)apWorld);
        ((bhkWorld*)apWorld)->SetDebugObjectColor((bhkWorldObject*)prb, hkColor::rgbFromChars(0xDC, 0x96, 0x28, 0xFF));
    }
    return false;
}

// FUNCTION PC1.2.1 0x00532E70 XB1.2.1 ? PC1.2 0x00532C90 PC1.1 0x005279A0 PC1.0 0x00527E90 XB1.0 ?.

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005334F0 XB1.2.1 0x82287188 PC1.2 0x005333B0 PC1.1 0x00528010 PC1.0 0x00528540 XB1.0 ?.
bool CellMopp::Create(NiTriStrips** apGeometry, UInt32 auiCount)
{
    bool bResult = false;
    if (!spRigidBodyA.GetEffectiveSize())
    {
        if (apGeometry)
        {
            bhkRigidBodyCinfo rbinfo;
            rbinfo.GetHK().m_mass = 0.0f;
            rbinfo.GetHK().m_friction = fLandFriction.uValue.f;
            rbinfo.m_collisionFilterInfo = 0x10011;
            rbinfo.GetHK().m_collisionFilterInfo = 0x10011;
            rbinfo.SetMotionType(hkMotion::MOTION_FIXED);
            for (UInt32 i = 0; i < auiCount; i++)
            {
                NiTriStrips* pGeometry = apGeometry[i];
                if (!pGeometry)
                    continue;
                NiGeometryData* pData = pGeometry->GetModelData();
                CellMoppHeightFieldInfo kShapeInfo;
                kShapeInfo.uiReserved00 = 0;
                kShapeInfo.uiReserved04 = 0;
                kShapeInfo.kInfo.m_scale.set(18.288221f, 0.14287673f, 18.288221f, 0.0f);
                kShapeInfo.kInfo.m_zRes = 0x11;
                kShapeInfo.kInfo.m_xRes = 0x11;
                kShapeInfo.kInfo.pData = pData->GetVertices();
                kShapeInfo.kInfo.CalcMinMax();
                NiPointer<bhkTriSampledHeightFieldBvTreeShape> spShape =
                    new bhkTriSampledHeightFieldBvTreeShape((hkTriSampledHeightFieldBvTreeShapeCinfo*)&kShapeInfo);
                rbinfo.SetShape((hkShape*)spShape->GethkObject());
                NiPointer<bhkRigidBody> spBody = new bhkRigidBody(&rbinfo);
                spRigidBodyA.Add(spBody);
            }
        }
        bResult = true;
    }
    return bResult;
}

// INIT PC1.2.1 0x009E4240 XB1.2.1 0x829E5E48 PC1.2 0x009E3F60 PC1.1 0x009B1EE0 PC1.0 0x009A4C00 XB1.0 ?.
// DEST PC1.2.1 0x00A1C580 XB1.2.1 0x82A19A98 PC1.2 0x00A1C2A0 PC1.1 0x009F24B0 PC1.0 0x009E0E30 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B114A4 XB1.2.1 ? PC1.2 0x00B114A4 PC1.1 0x00AF4D74 PC1.0 0x00ADC28C XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> fLandFriction("fLandFriction:Landscape", 2.5f);
