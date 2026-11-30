// File src: OR PDB (W:/Altar/Oblivion/Sources/BSHavok/bhkTriSampledHeightFieldBvTreeShape.cpp).
#include "BSHavok/bhkBvTreeShape.h"
#include "Gamebryo2.0/CORELIBS/NiSystem/NiEndian.h"
#include "BSHavok/bhkSphereRepShape.h"
#include "BSHavok/bhkTriSampledHeightFieldBvTreeShape.h"
#include "BSHavok/hkBSHeightFieldShape.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStream.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiViewerStrings.h"
#include <hkcollide/shape/sampledheightfield/hkSampledHeightFieldBaseCinfo.h>
#include <hkcollide/shape/trisampledheightfield/hkTriSampledHeightFieldBvTreeShape.h>
#include <hkcollide/shape/trisampledheightfield/hkTriSampledHeightFieldCollection.h>

// FUNCTION PC1.2.1 0x00532D80 XB1.2.1 0x82287D78 PC1.2 0x005329E0 PC1.1 0x005276E0 PC1.0 0x00527BD0 XB1.0 ?.

// INIT PC1.2.1 0x00A12520 XB1.2.1 ? PC1.2 0x00A006A0 PC1.1 0x009DDBE0 PC1.0 0x009CC590 XB1.0 ?.
// GLOBAL PC1.2.1 0x00BA7FA8 XB1.2.1 0x82AEC43C PC1.2 0x00B9C9A8 PC1.1 0x00B63498 PC1.0 0x00B49818 XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(bhkTriSampledHeightFieldBvTreeShape, bhkBvTreeShape);

// Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
// FUNCTION PC1.2.1 0x008B08E0 XB1.2.1 0x827BCD78 PC1.2 0x00708D30 PC1.1 0x00758150 PC1.0 0x00758150 XB1.0 ?.
void bhkTriSampledHeightFieldBvTreeShape::LoadBinary(NiStream& arStream)
{
    bhkBvTreeShape::LoadBinary(arStream);
#ifdef XENON
    // Xbox 360 only: the cinfo is read little-endian and swapped in place.
    bool bCreated;
    hkTriSampledHeightFieldBvTreeShapeCinfo* pkInfo = (hkTriSampledHeightFieldBvTreeShapeCinfo*)CreateCinfo(bCreated);
    if (pkInfo)
    {
        char* pcVector = (char*)&pkInfo->m_scale;
        NiEndian::Swap32(pcVector, 1);
        NiEndian::Swap32(pcVector + 4, 1);
        NiEndian::Swap32(pcVector + 8, 1);
        NiEndian::Swap32(pcVector + 12, 1);
        NiEndian::Swap32((char*)&pkInfo->m_xRes, 1);
        NiEndian::Swap32((char*)&pkInfo->m_zRes, 1);
        NiEndian::Swap32((char*)&pkInfo->m_minHeight, 1);
        NiEndian::Swap32((char*)&pkInfo->m_maxHeight, 1);
        pkInfo->pData = 0;
    }
#endif
}

// Args src: FNV PDB.
// FUNCTION PC1.2.1 F0x008C3F10 XB1.2.1 ? PC1.2 F0x0071CAF0 PC1.1 F0x00795090 PC1.0 F0x00795AE0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00BA7FA4 XB1.2.1 ? PC1.2 0x00B9C9A4 PC1.1 0x00B63494 PC1.0 0x00B49814 XB1.0 ?. Name src: OR PDB
UInt32 bhkTriSampledHeightFieldBvTreeShape::iCount;

// FUNCTION PC1.2.1 0x008B0560 XB1.2.1 0x827BC9A0 PC1.2 0x007089B0 PC1.1 0x00757DE0 PC1.0 0x00757E10 XB1.0 ?.
bhkTriSampledHeightFieldBvTreeShape::~bhkTriSampledHeightFieldBvTreeShape()
{
    bhkSerializable::Kill();
    --iCount;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x008B05D0 XB1.2.1 0x827BCA38 PC1.2 0x00708A20 PC1.1 0x00757E40 PC1.0 0x00757E70 XB1.0 ?.
void bhkTriSampledHeightFieldBvTreeShape::GetCinfo(hkTriSampledHeightFieldBvTreeShapeCinfo& arInfo)
{
    bhkBvTreeShape::GetCinfo(arInfo);
    const hkTriSampledHeightFieldBvTreeShape* ps1 = (const hkTriSampledHeightFieldBvTreeShape*)phkObject;
    if (ps1)
    {
        const hkTriSampledHeightFieldCollection* ps2 = (const hkTriSampledHeightFieldCollection*)ps1->getShapeCollection();
        if (ps2)
        {
            const hkBSHeightFieldShape* ps3 = (const hkBSHeightFieldShape*)ps2->getHeightFieldShape();
            if (ps3)
            {
                arInfo.m_maxHeight = ps3->m_extents(2) + ps3->m_heightCenter;
                arInfo.m_minHeight = ps3->m_heightCenter - ps3->m_extents(2);
                *(__m128*)&arInfo.m_scale = *(const __m128*)&ps3->m_intToFloatScale;
                arInfo.m_xRes = ps3->m_xRes;
                arInfo.m_zRes = ps3->m_zRes;
                arInfo.pData = ps3->pData;
            }
        }
    }
}

// Name src: Gamebryo 1.2.2.6. Args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x008B0630 XB1.2.1 0x827BCAE0 PC1.2 0x00708A80 PC1.1 0x00757EA0 PC1.0 0x00757ED0 XB1.0 ?.
NiObject* bhkTriSampledHeightFieldBvTreeShape::CreateClone(NiCloningProcess& arCloneData)
{
    CloneCrit.Lock();
    bhkTriSampledHeightFieldBvTreeShape* pobj = new bhkTriSampledHeightFieldBvTreeShape;
    CopyMembers(pobj, arCloneData);
    CloneCrit.Unlock();
    return pobj;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x008B0720 XB1.2.1 0x827BC9F0 PC1.2 0x00708B70 PC1.1 0x00757F80 PC1.0 0x00757FB0 XB1.0 ?.
void bhkTriSampledHeightFieldBvTreeShape::CopyMembers(bhkSerializable* apDest, NiCloningProcess& arCloneData)
{
    bool bcreated;
    CreateCinfo(bcreated);
    bhkBvTreeShape::CopyMembers(apDest, arCloneData);
}

// Name src: EXE. Args src: OR PDB.
// FUNCTION PC1.2.1 0x008B0BE0 XB1.2.1 0x827BD168 PC1.2 0x00709030 PC1.1 0x00758460 PC1.0 0x00758450 XB1.0 ?.
void bhkTriSampledHeightFieldBvTreeShape::GetViewerStrings(NiViewerStringsArray* apStrings)
{
    bhkBvTreeShape::GetViewerStrings(apStrings);
    apStrings->Add(NiGetViewerString(ms_RTTI.GetName()));
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x008B0B50 XB1.2.1 0x827BD080 PC1.2 0x00708FA0 PC1.1 0x007583E0 PC1.0 0x007583D0 XB1.0 ?.
hkSerializableCinfo* bhkTriSampledHeightFieldBvTreeShape::CreateCinfo(bool& arCreated)
{
    if (!pInfo)
    {
        hkTriSampledHeightFieldBvTreeShapeCinfo* pkInfo = new hkTriSampledHeightFieldBvTreeShapeCinfo;
        pInfo = pkInfo;
        if (phkObject)
            GetCinfo(*pkInfo);
        arCreated = true;
    }
    else
        arCreated = false;
    return (hkSerializableCinfo*)pInfo;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 F0x008B6950 XB1.2.1 ? PC1.2 F0x00707970 PC1.1 0x00757FB0 PC1.0 F0x0079AC60 XB1.0 ?.
void bhkTriSampledHeightFieldBvTreeShape::KillCinfo(bool abCreated)
{
    if (abCreated)
    {
        operator delete(pInfo);
        pInfo = 0;
    }
}

// Builds the height field shape, its triangle collection (with the default sphere radius) and the bounding volume tree
// without the AABB rejection test from the cinfo.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x008B0750 XB1.2.1 0x827BCBA0 PC1.2 0x00708BA0 PC1.1 0x00757FE0 PC1.0 0x00757FE0 XB1.0 ?.
void bhkTriSampledHeightFieldBvTreeShape::Init(hkSerializableCinfo* apInfo)
{
    if (apInfo)
    {
        const hkBSHeightFieldShapeCinfo* pBase = (hkTriSampledHeightFieldBvTreeShapeCinfo*)apInfo;
        hkBSHeightFieldShape* ps = new hkBSHeightFieldShape(*pBase);
        ps->pData = pBase->pData;
        hkTriSampledHeightFieldCollection* pcol = new hkTriSampledHeightFieldCollection(ps, hkConvexShapeCinfo::fDefaultRadius);
        hkTriSampledHeightFieldBvTreeShape* po = new hkTriSampledHeightFieldBvTreeShape(pcol, true);
        po->m_wantAabbRejectionTest = false;
        SethkObject(po);
        po->removeReference();
        pcol->removeReference();
        ps->removeReference();
        PostInit(apInfo);
    }
}

// Args src: FNV PDB.
// FUNCTION PC1.2.1 0x00532CD0 XB1.2.1 ? PC1.2 0x00532930 PC1.1 0x00527650 PC1.0 0x00527B40 XB1.0 ?.
bhkTriSampledHeightFieldBvTreeShape::bhkTriSampledHeightFieldBvTreeShape(hkTriSampledHeightFieldBvTreeShapeCinfo* arInfo)
{
    Init((hkBvTreeShapeCinfo*)arInfo);
    ++iCount;
}
