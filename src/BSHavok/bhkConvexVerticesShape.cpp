// File src: OR PDB (W:/Altar/Oblivion/Sources/BSHavok/bhkConvexVerticesShape.cpp).
#include "BSHavok/bhkCharControllerShape.h"
#include "BSHavok/bhkConvexVerticesShape.h"
#include "BSHavok/bhkStream.h"
#include "BSHavok/bhkConvert.h"
#include "BSShared/BSCloningProcess.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCloningProcess.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint3.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStream.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTransform.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiViewerStrings.h"
#include <hkbase/htl/hkAlgorithm.h>
#include <hkbase/memory/hkMemory.h>
#include <hkcollide/shape/ConvexVertices/hkConvexVerticesShape.h>
#include <hkinternal/preprocess/convexhull/hkGeometryUtility.h>
#include <hkmath/basetypes/hkGeometry.h>
#include <hkmath/basetypes/hkStridedVertices.h>
#include <intrin.h>
#include "SDK/BSMemory/MemoryHeap.h"
#include <xmmintrin.h>
// INIT PC1.2.1 0x00A129D0 XB1.2.1 ? PC1.2 0x00A00B50 PC1.1 0x009E4660 PC1.0 0x009D3030 XB1.0 ?.
// GLOBAL PC1.2.1 0x00BA8150 XB1.2.1 0x82AEC63C PC1.2 0x00B9CB50 PC1.1 0x00B6577C PC1.0 0x00B4BB04 XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(bhkConvexVerticesShape, bhkConvexShape);

// Args src: FNV PDB.
// FUNCTION PC1.2.1 0x008D26C0 XB1.2.1 0x827E64E0 PC1.2 0x0072A930 PC1.1 0x007A64D0 PC1.0 0x007A6620 XB1.0 ?.
bhkCharControllerShape::bhkCharControllerShape(hkConvexVerticesShapeCinfo* arInfo)
{
    Init((hkSerializableCinfo*)arInfo);
    ++iCount;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x008C8900 XB1.2.1 0x827DC748 PC1.2 0x00720BE0 PC1.1 0x00799700 PC1.0 0x007998F0 XB1.0 ?.
NiObject* bhkConvexVerticesShape::CreateObject()
{
    return new bhkConvexVerticesShape;
}

// GLOBAL PC1.2.1 0x00BA814C XB1.2.1 ? PC1.2 0x00B9CB4C PC1.1 0x00B65778 PC1.0 0x00B4BB00 XB1.0 ?. Name src: OR PDB
UInt32 bhkConvexVerticesShape::iCount;

// Name src: EXE.
// FUNCTION PC1.2.1 F0x008C8A80 XB1.2.1 ? PC1.2 F0x00720D60 PC1.1 F0x00799860 PC1.0 F0x00799A50 XB1.0 ?.
// FUNCTION PC1.2.1 0x008C8890 XB1.2.1 0x827DC6D0 PC1.2 0x00720B70 PC1.1 0x007996A0 PC1.0 0x00799890 XB1.0 ?.
bhkConvexVerticesShape::~bhkConvexVerticesShape()
{
    bhkSerializable::Kill();
    --iCount;
}

// Name src: Gamebryo 1.2.2.6. Args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x008C8970 XB1.2.1 0x827DC790 PC1.2 0x00720C50 PC1.1 0x00799760 PC1.0 0x00799950 XB1.0 ?.
NiObject* bhkConvexVerticesShape::CreateClone(NiCloningProcess& arCloneData)
{
    CloneCrit.Lock();
    bhkConvexVerticesShape* pobj = new bhkConvexVerticesShape;
    CopyMembers(pobj, arCloneData);
    CloneCrit.Unlock();
    return pobj;
}

// Writes the count followed by the vectors; defined with bhkMoppBvTreeShape.

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x008C8C50 XB1.2.1 0x827DCCA0 PC1.2 0x00720F30 PC1.1 0x00799A00 PC1.0 0x00799BF0 XB1.0 ?.
void bhkConvexVerticesShape::GetCinfo(hkConvexVerticesShapeCinfo& arInfo)
{
    bhkConvexShape::GetCinfo(arInfo);
    hkConvexVerticesShape* ps = this ? static_cast<hkConvexVerticesShape*>(phkObject) : 0;
    if (ps)
    {
        ps->getOriginalVertices(arInfo.m_vertices);
        arInfo.m_planeEquations = ps->getPlaneEquations();
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x008C8AA0 XB1.2.1 0x827DC830 PC1.2 0x00720D80 PC1.1 0x00799880 PC1.0 0x00799A70 XB1.0 ?.
void bhkConvexVerticesShape::CopyMembers(bhkSerializable* apDest, NiCloningProcess& arCloneData)
{
    hkConvexVerticesShapeCinfo* pi = QCinfoPtr();
    if (pi)
    {
        float fScale = static_cast<BSCloningProcess&>(arCloneData).Scale.x;
        if (fScale != 1.0f)
        {
            int i = pi->m_vertices.m_size;
            while (i--)
                pi->m_vertices[i].mul4(fScale);
            i = pi->m_planeEquations.m_size;
            while (i--)
                pi->m_planeEquations[i](3) *= fScale;
        }
    }
    bhkShape::CopyMembers(apDest, arCloneData);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x008C8D40 XB1.2.1 0x827DCDB0 PC1.2 0x00721020 PC1.1 0x00799AE0 PC1.0 0x00799CD0 XB1.0 ?.
hkSerializableCinfo* bhkConvexVerticesShape::CreateCinfo(bool& arCreated)
{
    if (!pInfo)
    {
        hkConvexVerticesShapeCinfo* pkInfo = new hkConvexVerticesShapeCinfo;
        pInfo = pkInfo;
        if (phkObject)
            GetCinfo(*pkInfo);
        arCreated = true;
        return (hkSerializableCinfo*)pInfo;
    }
    arCreated = false;
    return (hkSerializableCinfo*)pInfo;
}

// FUNCTION PC1.2.1 0x008C8DB0 XB1.2.1 0x827DCA80 PC1.2 0x00721090 PC1.1 0x00799B50 PC1.0 0x00799D40 XB1.0 ?.
hkConvexVerticesShapeCinfo::~hkConvexVerticesShapeCinfo()
{
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x008C9040 XB1.2.1 0x827DCEE8 PC1.2 0x00721320 PC1.1 0x00799DC0 PC1.0 0x00799FF0 XB1.0 ?.
void bhkConvexVerticesShape::KillCinfo(bool abCreated)
{
    if (abCreated)
    {
        hkConvexVerticesShapeCinfo* pi = (hkConvexVerticesShapeCinfo*)pInfo;
        delete pi;
        pInfo = 0;
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x008C8B60 XB1.2.1 0x827DC908 PC1.2 0x00720E40 PC1.1 0x00799930 PC1.0 0x00799B20 XB1.0 ?.
void bhkConvexVerticesShape::Init(hkSerializableCinfo* apInfo)
{
    if (apInfo)
    {
        hkConvexVerticesShapeCinfo* pkInfo = (hkConvexVerticesShapeCinfo*)apInfo;
        hkStridedVertices svs;
        svs.m_numVertices = pkInfo->m_vertices.m_size;
        svs.m_striding = sizeof(hkVector4);
        svs.m_vertices = (float*)pkInfo->m_vertices.m_data;
        hkConvexVerticesShape* po = new hkConvexVerticesShape(svs, pkInfo->m_planeEquations, 0.05f);
        po->setRadius(hkConvexShapeCinfo::fDefaultRadius);
        SethkObject(po);
        po->removeReference();
        PostInit(apInfo);
    }
}

// Name src: Gamebryo 1.2.2.6. Args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x008C8A30 XB1.2.1 0x827DCA00 PC1.2 0x00720D10 PC1.1 0x00799810 PC1.0 0x00799A00 XB1.0 ?.
void bhkConvexVerticesShape::LoadBinary(NiStream& arStream)
{
    bhkConvexShape::LoadBinary(arStream);
    hkConvexVerticesShapeCinfo* pi = QCinfoPtr();
    if (pi)
    {
        pi->m_radius = hkConvexShapeCinfo::fDefaultRadius;
        bhkStream::LoadBinary(arStream, pi->m_vertices);
        bhkStream::LoadBinary(arStream, pi->m_planeEquations);
    }
}

// Name src: Gamebryo 1.2.2.6. Args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x008C8E70 XB1.2.1 0x827DCB28 PC1.2 0x00721150 PC1.1 0x00799C00 PC1.0 0x00799DF0 XB1.0 ?.
void bhkConvexVerticesShape::SaveBinary(NiStream& arStream)
{
    bool bcreated;
    hkConvexVerticesShapeCinfo* pi = (hkConvexVerticesShapeCinfo*)CreateCinfo(bcreated);
    hkArray<hkVector4> verts;
    hkArray<hkVector4> planes;
    if (pi)
    {
        verts.swap(pi->m_vertices);
        planes.swap(pi->m_planeEquations);
    }
    bhkShape::SaveBinary(arStream);
    if (pi)
    {
        bhkStream::SaveBinary(arStream, verts);
        bhkStream::SaveBinary(arStream, planes);
        KillCinfo(bcreated);
    }
}

// Name src: EXE. Args src: OR PDB.
// FUNCTION PC1.2.1 0x008C8FF0 XB1.2.1 0x827DCE70 PC1.2 0x007212D0 PC1.1 0x00799D70 PC1.0 0x00799FA0 XB1.0 ?.
void bhkConvexVerticesShape::GetViewerStrings(NiViewerStringsArray* apStrings)
{
    bhkConvexShape::GetViewerStrings(apStrings);
    apStrings->Add(NiGetViewerString(ms_RTTI.GetName()));
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x008C9070 XB1.2.1 0x827DCF48 PC1.2 0x00721350 PC1.1 0x00799DF0 PC1.0 0x0079A020 XB1.0 ?.
void bhkConvexVerticesShape::BuildDisplayGeometry(NiNode* apNode)
{
    hkConvexVerticesShape* ps = this ? static_cast<hkConvexVerticesShape*>(phkObject) : 0;
    hkSphereRepShape::hkCollisionSpheresInfo info;
    ps->getCollisionSpheresInfo(info);
    hkArray<hkVector4> transformedVertices;
    if (info.m_useBuffer)
        transformedVertices.setSize(info.m_numSpheres);
    const hkSphere* spheres = ps->getCollisionSpheres((hkSphere*)transformedVertices.m_data);
    hkArray<hkVector4> vertices;
    vertices.setSize(info.m_numSpheres);
    for (int i = 0; i < info.m_numSpheres; ++i)
        vertices.m_data[i] = ((const hkVector4*)spheres)[i];
    hkStridedVertices verts;
    verts.m_numVertices = vertices.m_size;
    verts.m_striding = 16;
    verts.m_vertices = (float*)vertices.m_data;
    hkGeometry geom;
    hkGeometryUtility::createConvexGeometry(verts, geom, HK_GEOM_CONVEXHULL_MODE_FAST);
    BuildDisplayFromhkGeometry(apNode, &geom, "bhkConvexVerticesShape");
}

// Builds the convex hull of the points: its plane equations go to arPlanes and its vertices replace arHullVertices.
namespace bhkGeometryUtil { void ComputePlanesFromVertices(const hkArray<hkVector4>& arPoints, hkArray<hkVector4>& arPlanes, hkArray<hkVector4>& arHullVertices); }

// FUNCTION PC1.2.1 0x008D2690 XB1.2.1 0x827E6470 PC1.2 0x0072A900 PC1.1 0x007A6490 PC1.0 0x007A65E0 XB1.0 ?.

// Name src: inferred.
// FUNCTION PC1.2.1 0x008C9290 XB1.2.1 ? PC1.2 0x00721570 PC1.1 0x00733C20 PC1.0 0x0079A220 XB1.0 ?.
void DeleteHavokShape(void* apObject)
{
    hkMemory::getInstance().deallocateChunk(apObject, static_cast<hkReferencedObject*>(apObject)->m_memSizeAndFlags, (HK_MEMORY_CLASS)0x24);
}

