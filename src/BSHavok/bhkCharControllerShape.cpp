// File src: OR PDB (W:/Altar/Oblivion/Sources/BSHavok/bhkCharControllerShape.cpp).
#include "BSHavok/bhkCharControllerShape.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include <hkmath/basetypes/hkStridedVertices.h>
#include "Types.h"

// Type location src: inferred.
struct bhkStridedVertices : public hkStridedVertices
{
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bhkStridedVertices(const hkVector4* apVertices, int aiNumVertices)
    {
        m_vertices = (float*)apVertices;
        m_numVertices = aiNumVertices;
        m_striding = sizeof(hkVector4);
    }
};

// Name src: EXE. Args src: OR PDB.
// FUNCTION PC1.2.1 0x008C8A80 XB1.2.1 ? PC1.2 0x00720D60 PC1.1 0x00799860 PC1.0 0x00799A50 XB1.0 ?.

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x008D25A0 XB1.2.1 0x827E6370 PC1.2 0x0072A810 PC1.1 0x007A63B0 PC1.0 0x007A6500 XB1.0 ?.
void bhkCharControllerShape::Init(hkSerializableCinfo* apInfo)
{
    if (apInfo)
    {
        hkConvexVerticesShapeCinfo* pInfo = (hkConvexVerticesShapeCinfo*)apInfo;
        bhkStridedVertices kVertices(pInfo->m_vertices.m_data, pInfo->m_vertices.m_size);
#if OBLIVION_VERSION < OBLIVION_1_2_0214 || defined(XENON)
        hkCharControllerShape* pShape = new hkCharControllerShape(kVertices, pInfo->m_planeEquations, hkConvexShapeCinfo::fDefaultRadius);
#else
        hkCharControllerShape* pShape = new hkCharControllerShape(kVertices, pInfo->m_planeEquations, 0.05f);
#endif
        pShape->m_radius = pInfo->m_radius;
        SethkObject(pShape);
        pShape->removeReference();
        PostInit(apInfo);
    }
}

// INIT PC1.2.1 0x00A12B00 XB1.2.1 ? PC1.2 0x00A00C80 PC1.1 0x009E4A70 PC1.0 0x009D3440 XB1.0 ?.
// GLOBAL PC1.2.1 0x00BA8178 XB1.2.1 ? PC1.2 0x00B9CB78 PC1.1 0x00B6599C PC1.0 0x00B4BD1C XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(bhkCharControllerShape, bhkConvexVerticesShape);

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x008D2450 XB1.2.1 ? PC1.2 0x0072A710 PC1.1 0x007A62B0 PC1.0 0x007A6400 XB1.0 ?.
void hkCharControllerShape::getAabb(const hkTransform& arLocalToWorld, hkReal afTolerance, hkAabb& arOut) const
{
    hkVector4 kCenter;
    kCenter.setAdd4(m_aabbCenter, arLocalToWorld.getTranslation());
    hkVector4 newExtents;
    newExtents.setAll(afTolerance);
    newExtents.add4(m_aabbHalfExtents);
    arOut.m_min.setSub4(kCenter, newExtents);
    arOut.m_max.setAdd4(kCenter, newExtents);
}

// Defined in bhkConvexVerticesShape.cpp.
namespace bhkGeometryUtil { void ComputePlanesFromVertices(const hkArray<hkVector4>& arPoints, hkArray<hkVector4>& arPlanes, hkArray<hkVector4>& arHullVertices); }

// Builds a character controller shape from the convex hull of a point set.
// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x008D2770 XB1.2.1 0x827E65D8 PC1.2 0x0072A9E0 PC1.1 0x007A65A0 PC1.0 0x007A66F0 XB1.0 ?.
bhkCharControllerShape* bhkCharControllerShape::CreateFromHull(hkArray<hkVector4>& arVerts)
{
    hkConvexVerticesShapeCinfo ci;
    ci.m_radius = hkConvexShapeCinfo::fDefaultRadius;
    bhkCharControllerShape* pshape = 0;
    if (arVerts.m_size)
    {
        bhkGeometryUtil::ComputePlanesFromVertices(arVerts, ci.m_planeEquations, ci.m_vertices);
        pshape = new bhkCharControllerShape(&ci);
    }
    return pshape;
}

// 1.0/1.1 copies of inline and template functions this file compiled, kept unfolded.
// FUNCTION PC1.2.1 - XB1.2.1 ? PC1.2 - PC1.1 0x007A6590 PC1.0 0x007A66E0 XB1.0 ?.
// FUNCTION PC1.2.1 - XB1.2.1 ? PC1.2 - PC1.1 0x007A64C0 PC1.0 0x007A6610 XB1.0 ?.
