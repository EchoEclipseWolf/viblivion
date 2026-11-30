// File src: OR PDB (W:/Altar/Oblivion/Sources/BSHavok/bhkGeometryUtil.cpp).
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

namespace bhkGeometryUtil { void ComputePlanesFromVertices(const hkArray<hkVector4>& arPoints, hkArray<hkVector4>& arPlanes, hkArray<hkVector4>& arHullVertices); }

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00917820 XB1.2.1 0x8283C0E0 PC1.2 0x0076FB40 PC1.1 0x008095D0 PC1.0 0x008094A0 XB1.0 ?.
void bhkGeometryUtil::ComputePlanesFromVertices(const hkArray<hkVector4>& arVerts, hkArray<hkVector4>& arPlaneEquations, hkArray<hkVector4>& arOutVerts)
{
    hkStridedVertices vertData;
    vertData.m_vertices = (float*)arVerts.m_data;
    vertData.m_numVertices = arVerts.m_size;
    vertData.m_striding = 16;
    hkGeometry outGeom;
    hkGeometryUtility::createConvexGeometry(vertData, outGeom, arPlaneEquations, HK_GEOM_CONVEXHULL_MODE_FAST);
    arOutVerts.swap(outGeom.m_vertices);
}
