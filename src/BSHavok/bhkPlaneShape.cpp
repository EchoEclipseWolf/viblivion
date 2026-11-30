// File src: OR PDB (W:/Altar/Oblivion/Sources/BSHavok/bhkPlaneShape.cpp).
#include "BSHavok/bhkConvert.h"
#include "BSHavok/bhkHeightFieldShape.h"
#include "Gamebryo2.0/CORELIBS/NiSystem/NiEndian.h"
#include "BSHavok/bhkPlaneShape.h"
#include "BSShared/BSCloningProcess.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCloningProcess.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint3.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStream.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiViewerStrings.h"
#include <hkbase/memory/hkMemory.h>
#include <hkcollide/shape/plane/hkPlaneShape.h>
#include <hkmath/linear/hkVector4.h>
#include <intrin.h>

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void bhkPlaneShape::GetPlane(hkVector4& arPlane)
{
    if (this && phkObject)
        arPlane = static_cast<hkPlaneShape*>(phkObject)->getPlane();
}

// INIT PC1.2.1 0x00A12920 XB1.2.1 ? PC1.2 0x00A00AA0 PC1.1 0x009E45A0 PC1.0 0x009D2F70 XB1.0 ?.
// GLOBAL PC1.2.1 0x00BA8110 XB1.2.1 0x82AEC5FC PC1.2 0x00B9CB10 PC1.1 0x00B6573C PC1.0 0x00B4BAC4 XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(bhkPlaneShape, bhkHeightFieldShape);

// Converts a Havok vector to a Gamebryo point.

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x008C4210 XB1.2.1 0x827D7598 PC1.2 0x0071C4D0 PC1.1 0x007953A0 PC1.0 0x00795590 XB1.0 ?.
NiObject* bhkPlaneShape::CreateObject()
{
    return new bhkPlaneShape;
}

// Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
// FUNCTION PC1.2.1 F0x008AEAB0 XB1.2.1 0x827D6E90 PC1.2 F0x00706E70 PC1.1 0x007955B0 PC1.0 F0x00756460 XB1.0 ?.
void bhkPlaneShape::LoadBinary(NiStream& arStream)
{
    bhkHeightFieldShape::LoadBinary(arStream);
#ifdef XENON
    // Xbox 360 only: the cinfo is read little-endian and swapped in place.
    bool bCreated;
    hkPlaneShapeCinfo* pkInfo = (hkPlaneShapeCinfo*)CreateCinfo(bCreated);
    if (pkInfo)
    {
        char* pc0 = (char*)&pkInfo->m_plane;
        NiEndian::Swap32(pc0, 1);
        NiEndian::Swap32(pc0 + 4, 1);
        NiEndian::Swap32(pc0 + 8, 1);
        NiEndian::Swap32(pc0 + 12, 1);
        char* pc1 = (char*)&pkInfo->m_aabbHalfExtents;
        NiEndian::Swap32(pc1, 1);
        NiEndian::Swap32(pc1 + 4, 1);
        NiEndian::Swap32(pc1 + 8, 1);
        NiEndian::Swap32(pc1 + 12, 1);
        char* pc2 = (char*)&pkInfo->m_aabbCenter;
        NiEndian::Swap32(pc2, 1);
        NiEndian::Swap32(pc2 + 4, 1);
        NiEndian::Swap32(pc2 + 8, 1);
        NiEndian::Swap32(pc2 + 12, 1);
    }
#endif
}

// Name src: EXE. Args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x008C46A0 XB1.2.1 0x827D7B00 PC1.2 0x0071C960 PC1.1 0x00795770 PC1.0 0x00795950 XB1.0 ?.
void bhkPlaneShape::GetViewerStrings(NiViewerStringsArray* apStrings)
{
    bhkHeightFieldShape::GetViewerStrings(apStrings);
    apStrings->Add(NiGetViewerString(ms_RTTI.GetName()));
    hkVector4 plane;
    GetPlane(plane);
    NiPoint3 norm;
    HK2NI(&norm, &plane);
    apStrings->Add(norm.GetViewerString("Normal"));
    apStrings->Add(NiGetViewerString("Constant", plane(3)));
}

// GLOBAL PC1.2.1 0x00BA810C XB1.2.1 ? PC1.2 0x00B9CB0C PC1.1 0x00B65738 PC1.0 0x00B4BAC0 XB1.0 ?. Name src: OR PDB
SInt32 bhkPlaneShape::iCount;

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x008C41C0 XB1.2.1 ? PC1.2 0x0071C480 PC1.1 0x00795350 PC1.0 0x00795540 XB1.0 ?.
void bhkPlaneShape::GetCinfo(hkPlaneShapeCinfo& arInfo)
{
    bhkShape::GetCinfo(*(hkSphereRepShapeCinfo*)&arInfo);
    hkPlaneShape* ps = (hkPlaneShape*)**this;
    if (ps)
    {
        arInfo.m_aabbCenter.FromHK(&ps->m_aabbCenter);
        arInfo.m_aabbHalfExtents.FromHK(&ps->m_aabbHalfExtents);
        arInfo.m_plane.FromHK((hkVector4*)&ps->getPlane());
    }
}

// Name src: Gamebryo 1.2.2.6. Args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x008C42C0 XB1.2.1 0x827D7610 PC1.2 0x0071C580 PC1.1 0x00795430 PC1.0 0x00795620 XB1.0 ?.
NiObject* bhkPlaneShape::CreateClone(NiCloningProcess& arCloneData)
{
    CloneCrit.Lock();
    bhkPlaneShape* pobj = new bhkPlaneShape;
    CopyMembers(pobj, arCloneData);
    CloneCrit.Unlock();
    return pobj;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x008C43B0 XB1.2.1 0x827D76D0 PC1.2 0x0071C670 PC1.1 0x00795510 PC1.0 0x00795700 XB1.0 ?.
void bhkPlaneShape::CopyMembers(bhkSerializable* apDest, NiCloningProcess& arCloneData)
{
    bool bcreated;
    hkPlaneShapeCinfo* pi = (hkPlaneShapeCinfo*)CreateCinfo(bcreated);
    if (pi)
    {
        float fscale = static_cast<BSCloningProcess&>(arCloneData).Scale.x;
        if (fscale != 1.0f)
        {
            pi->m_aabbHalfExtents.mul4(fscale);
            pi->m_aabbCenter.mul4(fscale);
        }
    }
    bhkShape::CopyMembers(apDest, arCloneData);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x008C4610 XB1.2.1 0x827D7A28 PC1.2 0x0071C8D0 PC1.1 0x007956F0 PC1.0 0x007958D0 XB1.0 ?.
hkSerializableCinfo* bhkPlaneShape::CreateCinfo(bool& arCreated)
{
    if (!pInfo)
    {
        hkPlaneShapeCinfo* pkInfo = new hkPlaneShapeCinfo;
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
// FUNCTION PC1.2.1 F0x008BD910 XB1.2.1 ? PC1.2 F0x00716DA0 PC1.1 F0x0078F770 PC1.0 F0x0078FF90 XB1.0 ?.
void bhkPlaneShape::KillCinfo(bool abCreated)
{
    if (abCreated)
    {
        hkPlaneShapeCinfo* pi = (hkPlaneShapeCinfo*)pInfo;
        if (pi)
            g_formHeap.FreeIfNotNull((char*)pi - ((UInt8*)pi)[-1]);
        pInfo = 0;
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x008C4480 XB1.2.1 0x827D78C8 PC1.2 0x0071C740 PC1.1 0x007955E0 PC1.0 0x007957C0 XB1.0 ?.
void bhkPlaneShape::Init(hkSerializableCinfo* apInfo)
{
    if (apInfo)
    {
        hkPlaneShapeCinfo* pkInfo = (hkPlaneShapeCinfo*)apInfo;
        hkVector4 hkp, hkc, hke;
        hkPlaneShape* po = new hkPlaneShape(pkInfo->m_plane.ToHK(hkp), pkInfo->m_aabbCenter.ToHK(hkc), pkInfo->m_aabbHalfExtents.ToHK(hke));
        SethkObject(po);
        po->removeReference();
        PostInit(apInfo);
    }
}

// FUNCTION PC1.2.1 0x008C4450 XB1.2.1 0x827D73B8 PC1.2 0x0071C710 PC1.1 0x007955C0 PC1.0 0x007957A0 XB1.0 ?.
bhkPlaneShape::~bhkPlaneShape()
{
    --iCount;
}
