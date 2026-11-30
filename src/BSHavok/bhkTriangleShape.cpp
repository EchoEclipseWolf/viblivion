// File src: OR PDB (W:/Altar/Oblivion/Sources/BSHavok/bhkTriangleShape.cpp).
#include "BSHavok/bhkTriangleShape.h"
#include "BSShared/BSCloningProcess.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCloningProcess.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiViewerStrings.h"
#include <hkcollide/shape/Triangle/hkTriangleShape.h>

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline const hkVector4* bhkTriangleShape::GethkVertices()
{
    return (this && phkObject) ? &(**this)->getVertex(0) : 0;
}

// INIT PC1.2.1 0x00A12900 XB1.2.1 ? PC1.2 0x00A00A80 PC1.1 0x009E4580 PC1.0 0x009D2F50 XB1.0 ?.
// GLOBAL PC1.2.1 0x00BA8104 XB1.2.1 0x82AEC5F0 PC1.2 0x00B9CB04 PC1.1 0x00B65730 PC1.0 0x00B4BAB8 XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(bhkTriangleShape, bhkConvexShape);


// FUNCTION PC1.2.1 0x008C3C00 XB1.2.1 0x827D6A38 PC1.2 0x0071BEE0 PC1.1 0x00794DB0 PC1.0 0x00794FD0 XB1.0 ?.
bhkTriangleShape::bhkTriangleShape()
{
    ++iCount;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x008C3D20 XB1.2.1 0x827D6CA8 PC1.2 0x0071C000 PC1.1 0x00794EC0 PC1.0 0x007950E0 XB1.0 ?.
NiObject* bhkTriangleShape::CreateObject()
{
    return new bhkTriangleShape;
}

// FUNCTION PC1.2.1 0x008C3FA0 XB1.2.1 0x827D6AA0 PC1.2 0x0071C260 PC1.1 0x00795120 PC1.0 0x00795310 XB1.0 ?.

// GLOBAL PC1.2.1 0x00BA8100 XB1.2.1 ? PC1.2 0x00B9CB00 PC1.1 0x00B6572C PC1.0 0x00B4BAB4 XB1.0 ?. Name src: OR PDB
UInt32 bhkTriangleShape::iCount;

// FUNCTION PC1.2.1 0x008C3C60 XB1.2.1 0x827D6AA0 PC1.2 0x0071BF40 PC1.1 0x00794E10 PC1.0 0x00795030 XB1.0 ?.
bhkTriangleShape::~bhkTriangleShape()
{
    bhkSerializable::Kill();
    --iCount;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x008C3CD0 XB1.2.1 0x827C7368 PC1.2 0x0071BFB0 PC1.1 0x00794E70 PC1.0 0x00795090 XB1.0 ?.
void bhkTriangleShape::GetCinfo(hkTriangleShapeCinfo& arInfo)
{
    bhkConvexShape::GetCinfo(arInfo);
    const hkVector4* pVertices = GethkVertices();
    if (pVertices)
    {
        arInfo.m_vertexA.FromHK(pVertices);
        arInfo.m_vertexB.FromHK(pVertices + 1);
        arInfo.m_vertexC.FromHK(pVertices + 2);
    }
}

// Name src: Gamebryo 1.2.2.6. Args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x008C3D90 XB1.2.1 0x827D6CF0 PC1.2 0x0071C070 PC1.1 0x00794F20 PC1.0 0x00795140 XB1.0 ?.
NiObject* bhkTriangleShape::CreateClone(NiCloningProcess& arCloneData)
{
    CloneCrit.Lock();
    bhkTriangleShape* pobj = new bhkTriangleShape;
    CopyMembers(pobj, arCloneData);
    CloneCrit.Unlock();
    return pobj;
}

// FUNCTION PC1.2.1 0x008C3F40 XB1.2.1 ? PC1.2 0x0071C200 PC1.1 0x007950C0 PC1.0 0x007952B0 XB1.0 ?.
hkTriangleShapeCinfo::hkTriangleShapeCinfo()
{
    m_vertexA.set(0.0f, 0.0f, 0.0f, 0.0f);
    m_vertexB.set(0.0f, 0.0f, 0.0f, 0.0f);
    m_vertexC.set(0.0f, 0.0f, 0.0f, 0.0f);
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x008C3E50 XB1.2.1 0x827D6D90 PC1.2 0x0071C130 PC1.1 0x00794FD0 PC1.0 0x007951F0 XB1.0 ?.
void bhkTriangleShape::CopyMembers(bhkSerializable* apDest, NiCloningProcess& arCloneData)
{
    bool bcreated;
    hkTriangleShapeCinfo* pi = (hkTriangleShapeCinfo*)CreateCinfo(bcreated);
    if (pi)
    {
        float fscale = static_cast<BSCloningProcess&>(arCloneData).Scale.x;
        if (fscale != 1.0f)
        {
            pi->m_vertexA.mul4(fscale);
            pi->m_vertexB.mul4(fscale);
            pi->m_vertexC.mul4(fscale);
        }
    }
    bhkShape::CopyMembers(apDest, arCloneData);
}

// Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
// FUNCTION PC1.2.1 F0x008B6A30 XB1.2.1 ? PC1.2 0x0071C1F0 PC1.1 F0x00766A70 PC1.0 F0x0075E240 XB1.0 ?.
void bhkTriangleShape::LoadBinary(NiStream& arStream)
{
    bhkConvexShape::LoadBinary(arStream);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x008C3FC0 XB1.2.1 0x827D71C8 PC1.2 0x0071C280 PC1.1 0x00795140 PC1.0 0x00795330 XB1.0 ?.
hkSerializableCinfo* bhkTriangleShape::CreateCinfo(bool& arCreated)
{
    if (!pInfo)
    {
        hkTriangleShapeCinfo* pkInfo = new hkTriangleShapeCinfo;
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
// FUNCTION PC1.2.1 0x008C4010 XB1.2.1 0x827D6F60 PC1.2 0x0071C2D0 PC1.1 0x007951A0 PC1.0 0x00795390 XB1.0 ?.
void bhkTriangleShape::Init(hkSerializableCinfo* apInfo)
{
    if (apInfo)
    {
        hkTriangleShapeCinfo* pkInfo = (hkTriangleShapeCinfo*)apInfo;
        hkVector4 hka;
        hkVector4 hkb;
        hkVector4 hkc;
        hkTriangleShape* pShape = new hkTriangleShape(pkInfo->m_vertexA.ToHK(hka), pkInfo->m_vertexB.ToHK(hkb), pkInfo->m_vertexC.ToHK(hkc), hkConvexShapeDefaultRadius);
        pShape->m_radius = pkInfo->m_radius;
        SethkObject(pShape);
        pShape->removeReference();
        PostInit(apInfo);
    }
}

// Name src: EXE. Args src: OR PDB.
// FUNCTION PC1.2.1 0x008C4130 XB1.2.1 0x827D7258 PC1.2 0x0071C3F0 PC1.1 0x007952A0 PC1.0 0x00795490 XB1.0 ?.
void bhkTriangleShape::GetViewerStrings(NiViewerStringsArray* apStrings)
{
    bhkConvexShape::GetViewerStrings(apStrings);
    apStrings->Add(NiGetViewerString(ms_RTTI.GetName()));
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 F0x008B6950 XB1.2.1 ? PC1.2 F0x00707970 PC1.1 F0x00757FB0 PC1.0 F0x0079AC60 XB1.0 ?.
void bhkTriangleShape::KillCinfo(bool abCreated)
{
    if (abCreated)
    {
        operator delete(pInfo);
        pInfo = 0;
    }
}
