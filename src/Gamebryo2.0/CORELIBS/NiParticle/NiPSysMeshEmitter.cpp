// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiParticle/NiPSysMeshEmitter.cpp).
#include <assert.h>
#include "Gamebryo2.0/CORELIBS/NiMain/NiCloningProcess.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiGeometry.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiLines.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSkinData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSkinInstance.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSmartPointer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStream.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTArray.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriBasedGeom.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriBasedGeomData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriShape.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriShapeData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiViewerStrings.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiParticlePCH.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiParticleSystem.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiPSysEmitter.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiPSysMeshEmitter.h"
#include <math.h>
#include <new>
#include "SDK/BSMemory/MemoryHeap.h"
#include <stdlib.h>

// INIT PC1.2.1 0x00A0AD30 XB1.2.1 ? PC1.2 0x00A06D50 PC1.1 0x009DE110 PC1.0 0x009CCAC0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B408C8 XB1.2.1 0x82A860B4 PC1.2 0x00BA524C PC1.1 0x00B635E8 PC1.0 0x00B49968 XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(NiPSysMeshEmitter, NiPSysEmitter);

#define MAX_DEGENERATE_TRIANGLES 6

// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
static float MeshEmitterUnitRandom()
{
    return (float)rand() / (float)RAND_MAX;
}

// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
static float MeshEmitterSymmetricRandom()
{
    return 2.0f * MeshEmitterUnitRandom() - 1.0f;
}

// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
static NiPoint3 MeshTransformPoint(const NiTransform& transform,
    const NiPoint3& point)
{
    NiPoint3 result = transform.m_Rotate * point;
    result = result * transform.m_fScale + transform.m_Translate;
    return result;
}

// Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0074ACC0 XB1.2.1 0x82644F38 PC1.2 0x00910180 PC1.1 0x007600E0 PC1.0 0x007601E0 XB1.0 ?.
NiPSysMeshEmitter::NiPSysMeshEmitter()
    : m_kGeomEmitterArray(1, 2),
      m_eInitVelocityType(NI_VELOCITY_USE_NORMALS),
      m_eEmissionType(NI_EMIT_FROM_VERTICES), m_kEmitAxis(NiPoint3::UNIT_X)
{
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x0074AB20 XB1.2.1 ? PC1.2 0x0090FFE0 PC1.1 0x0075FF40 PC1.0 0x00760040 XB1.0 ?.
template <>
void NiTArray<NiPointer<NiGeometry> >::SetAt(
    unsigned int index, const NiPointer<NiGeometry>& element)
{
    // GLOBAL PC1.2.1 0x00B40888 XB1.2.1 ? PC1.2 0x00BA520C PC1.1 0x00B63594 PC1.0 0x00B49914 XB1.0 ? `NiTArray<NiPointer<NiGeometry> >::SetAt'::`2'::$S1. Name src: inferred
    // Name src: EXE.
    // FUNCTION PC1.2.1 0x00A26CF0 XB1.2.1 ? PC1.2 0x00A27560 PC1.1 0x009FA920 PC1.0 0x009E92B0 XB1.0 ?.
    // GLOBAL PC1.2.1 0x00B40884 XB1.2.1 ? PC1.2 0x00BA5208 PC1.1 0x00B63590 PC1.0 0x00B49910 XB1.0 ? `NiTArray<NiPointer<NiGeometry> >::SetAt'::`2'::null. Name src: inferred
    static NiPointer<NiGeometry> null;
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

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x0074ABF0 XB1.2.1 ? PC1.2 0x009100B0 PC1.1 0x00760010 PC1.0 0x00760110 XB1.0 ?.
template <>
void NiTArray<NiPointer<NiPSysMeshEmitter::NiSkinnedEmitterData> >::SetAt(
    unsigned int index, const NiPointer<NiPSysMeshEmitter::NiSkinnedEmitterData>& element)
{
    // GLOBAL PC1.2.1 0x00B40890 XB1.2.1 ? PC1.2 0x00BA5214 PC1.1 0x00B6359C PC1.0 0x00B4991C XB1.0 ? `NiTArray<NiPointer<NiPSysMeshEmitter::NiSkinnedEmitterData> >::SetAt'::`2'::$S2. Name src: inferred
    // Name src: EXE.
    // FUNCTION PC1.2.1 0x00A26CC0 XB1.2.1 ? PC1.2 0x00A27530 PC1.1 0x009FA8F0 PC1.0 0x009E9280 XB1.0 ?.
    // GLOBAL PC1.2.1 0x00B4088C XB1.2.1 ? PC1.2 0x00BA5210 PC1.1 0x00B63598 PC1.0 0x00B49918 XB1.0 ? `NiTArray<NiPointer<NiPSysMeshEmitter::NiSkinnedEmitterData> >::SetAt'::`2'::null. Name src: inferred
    static NiPointer<NiPSysMeshEmitter::NiSkinnedEmitterData> null;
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

// Name & args src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 0x0074C5D0 XB1.2.1 0x82647408 PC1.2 0x00911A90 PC1.1 0x00761790 PC1.0 0x00761890 XB1.0 ?.
template <>
__declspec(nothrow) unsigned int NiTArray<NiPointer<NiGeometry> >::AddFirstEmpty(
    const NiPointer<NiGeometry>& element)
{
    if (element == NiPointer<NiGeometry>(0))
        return 0xFFFFFFFF;
    unsigned short i;
    for (i = 0; i < m_usSize; ++i)
    {
        if (m_pBase[i] == NiPointer<NiGeometry>(0))
        {
            m_pBase[i] = element;
            ++m_usESize;
            return i;
        }
    }
    unsigned int index = m_usSize;
    if (index >= m_usMaxSize)
        SetSize(m_usGrowBy + index);
    SetAt(index, element);
    return index;
}

// Name & args src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 0x0074C6A0 XB1.2.1 0x826474E8 PC1.2 0x00911B60 PC1.1 0x00761850 PC1.0 0x00761950 XB1.0 ?.
template <>
__declspec(nothrow) unsigned int NiTArray<NiPointer<NiPSysMeshEmitter::NiSkinnedEmitterData> >::AddFirstEmpty(
    const NiPointer<NiPSysMeshEmitter::NiSkinnedEmitterData>& element)
{
    if (element == NiPointer<NiPSysMeshEmitter::NiSkinnedEmitterData>(0))
        return 0xFFFFFFFF;
    unsigned short i;
    for (i = 0; i < m_usSize; ++i)
    {
        if (m_pBase[i] == NiPointer<NiPSysMeshEmitter::NiSkinnedEmitterData>(0))
        {
            m_pBase[i] = element;
            ++m_usESize;
            return i;
        }
    }
    unsigned int index = m_usSize;
    if (index >= m_usMaxSize)
        SetSize(m_usGrowBy + index);
    SetAt(index, element);
    return index;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiPSysMeshEmitter::SetPrecacheAttributes(NiGeometry* pkGeom)
{
    NiGeometryData* pkData = pkGeom->GetModelData();
    if (pkData)
        pkData->AddKeepFlags(0x33);
}

// Name & args src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 0x0074BCD0 XB1.2.1 0x82646B90 PC1.2 0x00911190 PC1.1 0x00760F60 PC1.0 0x00761060 XB1.0 ?.
bool NiPSysMeshEmitter::EmitFromFace(NiGeometry* pkGeomEmitter, NiPoint3& kPosition, NiPoint3& kVelocity)
{
#if OBLIVION_VERSION < OBLIVION_1_2_0214
    unsigned short usIndex0, usIndex1, usIndex2;
#else
    unsigned short usIndex0 = 0;
    unsigned short usIndex1 = 0;
    unsigned short usIndex2 = 0;
#endif
    if (pkGeomEmitter && pkGeomEmitter->IsTriBasedGeom())
    {
        unsigned int uiTriCount =
            ((NiTriBasedGeomData*)pkGeomEmitter->GetModelData())->GetActiveTriangleCount();
        unsigned int uiWhichTri = rand() % uiTriCount;
        if (uiWhichTri == uiTriCount)
            uiWhichTri = uiTriCount - 1;
        int iDegenerateScan;
        for (iDegenerateScan = 0; iDegenerateScan < MAX_DEGENERATE_TRIANGLES; 
            iDegenerateScan++)
        {
            ((NiTriBasedGeomData*)pkGeomEmitter->GetModelData())->GetTriangleIndices(uiWhichTri, usIndex0, usIndex1, usIndex2);
            if (usIndex0 == usIndex1 || usIndex0 == usIndex2 || usIndex1 == usIndex2)
            {
                if (++uiWhichTri >= uiTriCount)
                    uiWhichTri = 0;
            }
            else
                break;
        }
    }
    else if (pkGeomEmitter && pkGeomEmitter->IsKindOf(&NiLines::ms_RTTI))
    {
        // It makes no sense to emit from a face here, just emit
        // from an edge
        return EmitFromEdge(pkGeomEmitter, kPosition, kVelocity);
    }
    else
        return false;

    NiGeometryData* data = pkGeomEmitter->GetModelData();
    const NiPoint3* pkVertices = data->GetVertices();
    const NiPoint3* pkNormals = data->GetNormals();
#ifdef XENON // geometry without CPU arrays is read from the packed vertex buffer
    NiPoint3 kVertex0, kVertex1, kVertex2;
    NiPoint3 kNormal0, kNormal1, kNormal2;
    if (pkVertices)
    {
        kVertex0 = pkVertices[usIndex0];
        kVertex1 = pkVertices[usIndex1];
        kVertex2 = pkVertices[usIndex2];
        if (pkNormals)
        {
            kNormal0 = pkNormals[usIndex0];
            kNormal1 = pkNormals[usIndex1];
            kNormal2 = pkNormals[usIndex2];
        }
    }
    else
    {
        NiGeometryDataIteratorNiPoint3 kVertices(0, 0, 0, false);
        NiGeometryDataIteratorNiPoint3 kNormals(0, 0, 0, false);
        if (!data->LockPackedVertexData(true))
            return false;
        data->GetVerticesIterator(kVertices);
        data->GetNormalsIterator(kNormals);
        kVertices.Get(usIndex0, kVertex0);
        kVertices.Get(usIndex1, kVertex1);
        kVertices.Get(usIndex2, kVertex2);
        if (kNormals.GetCurrentPosition())
        {
            kNormals.Get(usIndex0, kNormal0);
            kNormals.Get(usIndex1, kNormal1);
            kNormals.Get(usIndex2, kNormal2);
        }
        data->UnlockPackedVertexData();
    }
#else
    if (pkVertices == 0)
        return false;
    NiPoint3 kVertex0 = pkVertices[usIndex0];
    NiPoint3 kVertex1 = pkVertices[usIndex1];
    NiPoint3 kVertex2 = pkVertices[usIndex2];
#endif

    NiPoint3 kCenterpoint = (kVertex0 + kVertex1 + kVertex2)/3.0f;
    kPosition = kCenterpoint;

    // We can emit along the vertex normals
    if (m_eInitVelocityType == NI_VELOCITY_USE_NORMALS && pkNormals)
    {
        // Compute the average normal
#ifndef XENON
        NiPoint3 kNormal0 = pkNormals[usIndex0];
        NiPoint3 kNormal1 = pkNormals[usIndex1];
        NiPoint3 kNormal2 = pkNormals[usIndex2];
#endif
        NiPoint3 kAvgNormal = (kNormal0 + kNormal1 + kNormal2)/3.0f;
        NiPoint3::UnitizeVector(kAvgNormal);
        float fScalar = kVelocity.Length();
        kVelocity = fScalar * kAvgNormal;
    }

    // We can emit from a random position on the surface of the
    // triangle
    if (m_eEmissionType == NI_EMIT_FROM_FACE_SURFACE)
    {
        NiPoint3 kDir1 = kVertex1 - kVertex0;
        NiPoint3 kDir2 = kVertex2 - kVertex0;
        float random1 = MeshEmitterUnitRandom();
        kDir1 *= random1;
        kDir2 *= (1.0f - random1) * MeshEmitterUnitRandom();
        kPosition = kVertex0 + kDir1 + kDir2;
    }

    TransformIntoCoordinateSpace(pkGeomEmitter, kPosition, kVelocity);
    return true;
}

// FUNCTION PC1.2.1 0x0074A750 XB1.2.1 ? PC1.2 0x0090FE10 PC1.1 0x0075FDE0 PC1.0 0x0075FD10 XB1.0 ?.
NiPSysMeshEmitter::NiSkinnedEmitterData::NiSkinnedEmitterData() throw()
{
}

// Name & args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 1.2.2.6 (restructured).
// FUNCTION PC1.2.1 0x0074A2D0 XB1.2.1 0x826445A0 PC1.2 0x0090F990 PC1.1 0x0075F950 PC1.0 0x0075F880 XB1.0 ?.
bool NiPSysMeshEmitter::NiSkinnedEmitterData::CreatePartition(NiGeometry* pkGeom)
{
    if (!pkGeom || !pkGeom->IsTriBasedGeom())
        return false;

    NiTriBasedGeom* pkTriGeom = (NiTriBasedGeom*) pkGeom;
    if (pkTriGeom && pkTriGeom->GetSkinInstance())
    {
        NiSkinInstance* pkSkin = pkTriGeom->GetSkinInstance();
        NiSkinPartition* pkPartition = pkSkin->GetSkinPartition();

        // If we don't have a partition, make one
        if (pkPartition == NULL)
        {
            NiSkinData* pkData = pkSkin->GetSkinData();
            if (!pkData)
                return false;

            // Keep it simple, stupid.. use the maximum number of bones in the
            // mesh for the maximum number of bones in the partition. Limit
            // the mesh to 4 bones influencing a vertex.
            unsigned int uiMaxNumMatrices = pkData->GetBoneCount();
            if (uiMaxNumMatrices < 4)
                uiMaxNumMatrices = 4;
            pkPartition = new NiSkinPartition;
            bool bMade = pkPartition->MakePartitions((NiTriBasedGeomData*) 
                pkTriGeom->GetModelData(), pkSkin->GetSkinData(), 
                uiMaxNumMatrices, 4, false);
            if (!bMade)
                return false;
        }
        // Otherwise, just use the partition on the object

        m_spSkinPartition = pkPartition;
        return true;
    }

    return false;
}

// Name & args src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 0x0074AE30 XB1.2.1 0x82645370 PC1.2 0x009102F0 PC1.1 0x00760290 PC1.0 0x00760390 XB1.0 ?.
bool NiPSysMeshEmitter::EmitFromEdge(NiGeometry* pkGeomEmitter, NiPoint3& kPosition, NiPoint3& kVelocity)
{
#if OBLIVION_VERSION < OBLIVION_1_2_0214
    unsigned short usIndex0, usIndex1;
    if (pkGeomEmitter && pkGeomEmitter->IsTriBasedGeom())
    {
        unsigned short usIndex2;
#else
    unsigned short usIndex0 = 0;
    unsigned short usIndex1 = 0;
    if (pkGeomEmitter && pkGeomEmitter->IsTriBasedGeom())
    {
        unsigned short usIndex2 = 0;
#endif
        unsigned int triCount =
            ((NiTriBasedGeomData*)pkGeomEmitter->GetModelData())->GetActiveTriangleCount();
        unsigned int uiWhichTri = rand() % triCount;
        int iDegenerateScan;
        for (iDegenerateScan = 0; iDegenerateScan < MAX_DEGENERATE_TRIANGLES; 
            iDegenerateScan++)
        {
            ((NiTriBasedGeomData*)pkGeomEmitter->GetModelData())->GetTriangleIndices(uiWhichTri, usIndex0, usIndex1, usIndex2);
            if (usIndex0 == usIndex1 || usIndex0 == usIndex2 || usIndex1 == usIndex2)
            {
                if (++uiWhichTri >= triCount)
                    uiWhichTri = 0;
            }
            else
                break;
        }
        switch (rand() % 3)
        {
        default:
        case 0:
            break;
        case 1:
            usIndex0 = usIndex1;
            usIndex1 = usIndex2;
            break;
        case 2:
            usIndex1 = usIndex2;
            break;
        }

    }
    else if (NiLines::IsKindOf(&NiLines::ms_RTTI, pkGeomEmitter))
    {
        unsigned int uiWhichVertex = (int) (NiUnitRandom() * (float) 
            (pkGeomEmitter->GetVertexCount()-1));
        usIndex0 = uiWhichVertex;
        usIndex1 = uiWhichVertex + 1;
    }
    else
        return false;

    NiGeometryData* data = pkGeomEmitter->GetModelData();
    const NiPoint3* pkVertices = data->GetVertices();
    const NiPoint3* pkNormals = data->GetNormals();
    if (pkVertices == 0)
        return false;
    NiPoint3 kVertex0 = pkVertices[usIndex0];
    NiPoint3 kVertex1 = pkVertices[usIndex1];

    NiPoint3 kCenterpoint = (kVertex0 + kVertex1)/2.0f;
    kPosition = kCenterpoint;

    if (m_eInitVelocityType == NI_VELOCITY_USE_NORMALS && pkNormals)
    {
        // Compute the average normal
        NiPoint3 kNormal0 = pkNormals[usIndex0];
        NiPoint3 kNormal1 = pkNormals[usIndex1];
        NiPoint3 kAvgNormal = (kNormal0 + kNormal1)/2.0f;
        NiPoint3::UnitizeVector(kAvgNormal);
        float fSpeed = kVelocity.Length();
        kVelocity = fSpeed * kAvgNormal;
    }

    if (m_eEmissionType == NI_EMIT_FROM_EDGE_SURFACE)
    {
        // Emit from a random position on the line segment
        kPosition = kVertex0 + (kVertex1 - kVertex0) * NiUnitRandom();
    }

    TransformIntoCoordinateSpace(pkGeomEmitter, kPosition, kVelocity);
    return true;
}

// Name & args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x0074A0A0 XB1.2.1 0x826443C8 PC1.2 0x0090F760 PC1.1 0x0075F740 PC1.0 0x0075F670 XB1.0 ?.
void NiPSysMeshEmitter::TransformIntoCoordinateSpace(NiAVObject* pkObj, NiPoint3& kPosition, NiPoint3& kVelocity)
{
    // Modify velocity and position based on emitter object transforms.
    if (pkObj)
    {
        NiTransform kEmitter = pkObj->GetWorldTransform();
        NiTransform kPSys = m_pkTarget->GetWorldTransform();
        NiTransform kInvPSys;
        kPSys.Invert(kInvPSys);
        NiTransform kEmitterToPSys = kInvPSys * kEmitter;

        // Update position.
        kPosition = kEmitterToPSys * kPosition;

        // Update velocity
        switch (m_eInitVelocityType)
        {
        case NI_VELOCITY_USE_NORMALS:
            // Should have be precomputed by the Emit methods
            kVelocity = kEmitterToPSys.m_Rotate * kVelocity;
            break;
        case NI_VELOCITY_USE_RANDOM:
            kVelocity.x = NiSymmetricRandom();
            kVelocity.y = NiSymmetricRandom();
            kVelocity.z = NiSymmetricRandom();
            kVelocity.Unitize();
            kVelocity *= m_fSpeed + m_fSpeedVar * (NiUnitRandom() - 0.5f);
            break;
        case NI_VELOCITY_USE_DIRECTION:
            {
                // Emit along a specific axis relative to the emitter
                NiPoint3 kDirection = kEmitterToPSys.m_Rotate * m_kEmitAxis;
                float fSpeed = m_fSpeed + m_fSpeedVar *
                    (NiUnitRandom() - 0.5f);
                kDirection.Unitize();
                kVelocity = kDirection * fSpeed;
            }
            break;

        default:
            // Perhaps do something smarter here.  Is this an error we
            // should assert?
            break;
        }

    }

}

// Name & args src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 0x0074AD30 XB1.2.1 0x82645098 PC1.2 0x009101F0 PC1.1 0x00760190 PC1.0 0x00760290 XB1.0 ?.
bool NiPSysMeshEmitter::EmitFromVertex(NiGeometry* pkGeomEmitter,
    NiPoint3& kPosition, NiPoint3& kVelocity)
{
    int r = rand();
    unsigned int uiWhichVertex = r % pkGeomEmitter->GetModelData()->GetVertexCount();
    const NiPoint3* pkVertices = pkGeomEmitter->GetModelData()->GetVertices();
    const NiPoint3* pkNormals = pkGeomEmitter->GetModelData()->GetNormals();
#ifdef XENON // geometry without CPU arrays is read from the packed vertex buffer
    NiPoint3 kNormal;
    if (pkVertices)
    {
        kPosition = pkVertices[uiWhichVertex];
        kNormal = pkNormals[uiWhichVertex];
    }
    else
    {
        NiGeometryDataIteratorNiPoint3 kVertices(0, 0, 0, false);
        NiGeometryDataIteratorNiPoint3 kNormals(0, 0, 0, false);
        if (!pkGeomEmitter->GetModelData() || !pkGeomEmitter->GetModelData()->LockPackedVertexData(true))
            return false;
        pkGeomEmitter->GetModelData()->GetVerticesIterator(kVertices);
        pkGeomEmitter->GetModelData()->GetNormalsIterator(kNormals);
        kVertices.Get(uiWhichVertex, kPosition);
        kNormals.Get(uiWhichVertex, kNormal);
        pkGeomEmitter->GetModelData()->UnlockPackedVertexData();
    }
#else
    if (pkVertices == 0)
        return false;
    kPosition = pkVertices[uiWhichVertex];
    NiPoint3 kNormal = pkNormals[uiWhichVertex];
#endif
    if (m_eInitVelocityType == NI_VELOCITY_USE_NORMALS && pkGeomEmitter->GetModelData()->GetNormals())
    {
        float fSpeed = kVelocity.Length();
        kVelocity = fSpeed * kNormal;
    }
    TransformIntoCoordinateSpace(pkGeomEmitter, kPosition, kVelocity);
    return true;
}

// Name src: Gamebryo 2.3.0.1. Args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0074C910 XB1.2.1 0x82647790 PC1.2 0x00911DD0 PC1.1 0x00761A70 PC1.0 0x00761B70 XB1.0 ?.
void NiPSysMeshEmitter::AddGeometryEmitter(NiGeometry* pkGeomEmitter)
{
    if (pkGeomEmitter)
    {
#ifdef DEBUG
        unsigned int uiIndex = 
#endif
            m_kGeomEmitterArray.AddFirstEmpty(pkGeomEmitter);

        NiPSysMeshEmitter::NiSkinnedEmitterData* spEmitterData = NULL;
        if (pkGeomEmitter->GetSkinInstance())
        {
            NiSkinInstance* pkSkinInstance = pkGeomEmitter->GetSkinInstance();
            NiSkinPartition* pkPartition = pkSkinInstance->GetSkinPartition();
            
            if (pkPartition)
            {
                spEmitterData = new NiSkinnedEmitterData;
                spEmitterData->m_spSkinPartition = pkPartition;
            }
            else
            {
                spEmitterData = new NiSkinnedEmitterData;
            }
        }
        else
        {
            spEmitterData = new NiSkinnedEmitterData;
        }

#ifdef DEBUG
        unsigned int uiIndex2 = 
#endif
            m_kSkinnedEmitterData.AddFirstEmpty(spEmitterData);
#ifdef DEBUG
        assert(uiIndex == uiIndex2);
        assert(pkGeomEmitter->GetModelData() != NULL);
#endif

        SetPrecacheAttributes(pkGeomEmitter);
    }
}

#define NiMatrixTimesPoint(result,mat,pt) {     result.x = (mat).GetEntry( 0,0 ) * (pt).x +                (mat).GetEntry( 0,1 ) * (pt).y +                (mat).GetEntry( 0,2 ) * (pt).z;      result.y = (mat).GetEntry( 1,0 ) * (pt).x +                (mat).GetEntry( 1,1 ) * (pt).y +                (mat).GetEntry( 1,2 ) * (pt).z;      result.z = (mat).GetEntry( 2,0 ) * (pt).x +                (mat).GetEntry( 2,1 ) * (pt).y +                (mat).GetEntry( 2,2 ) * (pt).z;  }
#define NiMatrixTimesPointPlusPoint(result,mat,pt0,pt1) {     result.x = (mat).GetEntry( 0,0 ) * (pt0).x +                         (mat).GetEntry( 0,1 ) * (pt0).y +                         (mat).GetEntry( 0,2 ) * (pt0).z + (pt1).x;     result.y = (mat).GetEntry( 1,0 ) * (pt0).x +                         (mat).GetEntry( 1,1 ) * (pt0).y +                         (mat).GetEntry( 1,2 ) * (pt0).z + (pt1).y;     result.z = (mat).GetEntry( 2,0 ) * (pt0).x +                         (mat).GetEntry( 2,1 ) * (pt0).y +                         (mat).GetEntry( 2,2 ) * (pt0).z + (pt1).z; }

// Name src: Gamebryo 2.3.0.1. Args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0074C770 XB1.2.1 0x826475C8 PC1.2 0x00911C30 PC1.1 0x00761910 PC1.0 0x00761A10 XB1.0 ?.
void NiPSysMeshEmitter::ComputeInitialPositionAndVelocity(NiPoint3& kPosition, NiPoint3& kVelocity)
{
    unsigned int uiGeometryEmitterCount = GetGeometryEmitterCount();
    if (uiGeometryEmitterCount == 0)
        return;

    // Randomly select a mesh from the geometry emitter array
    unsigned int uiWhichEmitter = (int) (NiUnitRandom() * (float) 
        (uiGeometryEmitterCount));
    if (uiWhichEmitter == uiGeometryEmitterCount)
        uiWhichEmitter = uiGeometryEmitterCount - 1;

    NiGeometry* pkGeomEmitter = GetGeometryEmitter(uiWhichEmitter);

    if (!pkGeomEmitter)
    {
        return;
    }

    // We have separate paths to take if we are skinned, so check to see 
    // if we have an NiSkinInstance. We absolutely must have a partitioned
    // mesh. If necessary, we will partition the mesh for you.
    NiSkinInstance* pkSkin = pkGeomEmitter->GetSkinInstance();
    NiSkinnedEmitterData* pkEmitData = GetSkinnedEmitterData(uiWhichEmitter);
    if (pkSkin && pkEmitData && pkEmitData->m_spSkinPartition == NULL)
        pkEmitData->CreatePartition(pkGeomEmitter);

    switch (m_eEmissionType)
    {
        default:
        // Emit from the vertex positions themselves
        case NI_EMIT_FROM_VERTICES:
            {
                bool bEmitted;
                if (pkSkin)
                {
                    bEmitted = EmitFromSkinnedVertex(pkEmitData,
                        pkGeomEmitter, kPosition, kVelocity);
                }
                else
                {
                    bEmitted = EmitFromVertex(pkGeomEmitter, kPosition, 
                        kVelocity);
                }
                assert(bEmitted);
                break;
            }
        // Emit from the faces of triangles
        case NI_EMIT_FROM_FACE_CENTER:
        case NI_EMIT_FROM_FACE_SURFACE:
            {
                bool bEmitted;
                if (pkSkin)
                {
                    bEmitted = EmitFromSkinnedFace(pkEmitData, pkGeomEmitter,
                        kPosition, kVelocity);
                }
                else
                {
                    bEmitted = EmitFromFace(pkGeomEmitter, kPosition, 
                        kVelocity);
                }
                assert(bEmitted);
                break;
            }
        // Emit from the edges of the triangles
        case NI_EMIT_FROM_EDGE_CENTER:
        case NI_EMIT_FROM_EDGE_SURFACE:
            {
                bool bEmitted;
                if (pkSkin)
                {
                    bEmitted = EmitFromSkinnedEdge(pkEmitData, pkGeomEmitter,
                        kPosition, kVelocity);
                }
                else
                {
                    bEmitted = EmitFromEdge(pkGeomEmitter, kPosition, 
                        kVelocity);
                }
                assert(bEmitted);
                break;
            }
    };

}

// Name & args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 1.2.2.6 (restructured).
// FUNCTION PC1.2.1 0x0074B220 XB1.2.1 0x82645A40 PC1.2 0x009106E0 PC1.1 0x007605F0 PC1.0 0x007606F0 XB1.0 ?.
bool NiPSysMeshEmitter::EmitFromSkinnedVertex(NiSkinnedEmitterData* pkSkinEmitterData, NiGeometry* pkGeomEmitter, NiPoint3& kPosition, NiPoint3& kVelocity)
{
    if (!pkGeomEmitter || !pkGeomEmitter->IsTriBasedGeom())
        return false;

    // We absolutely have to have skin partitions 
    assert(pkSkinEmitterData->m_spSkinPartition);
    if (!pkSkinEmitterData->m_spSkinPartition)
        return false;

    unsigned short usPartCount = 
        pkSkinEmitterData->m_spSkinPartition->GetPartitionCount();

    // Select a random skin partition
    unsigned int uiWhichPartition = (int) (NiUnitRandom() * (float)
        (usPartCount));
    uiWhichPartition = NiMin((int) uiWhichPartition, usPartCount - 1);

    NiSkinPartition::Partition& kSubPartition = pkSkinEmitterData
        ->m_spSkinPartition->GetPartitions()[uiWhichPartition];
    
    assert(kSubPartition.m_usVertices > 0);
    unsigned int uiWhichVertex = (int) (NiUnitRandom() * (float) 
        (kSubPartition.m_usVertices-1));

    NiSkinInstance* pkSkin = pkGeomEmitter->GetSkinInstance();
    if (!pkSkin)
        return false;

    NiPoint3 kVertex;
    NiPoint3 kNormal;

    // We need to get the skinned mesh position, so we deform the vertex in
    // software
    DeformBySkin(kVertex, kNormal, (NiTriBasedGeom*) pkGeomEmitter, pkSkin,
        &kSubPartition, uiWhichVertex);

    kPosition = kVertex;
    if (m_eInitVelocityType == NI_VELOCITY_USE_NORMALS && 
        pkGeomEmitter->GetNormals())
    {
        float fSpeed = kVelocity.Length();
        kVelocity = fSpeed * kNormal;
    }
    
//    TransformIntoSkinnedCoordinateSpace(pkSkin, 
//        kPosition, kVelocity);

    TransformIntoCoordinateSpace(pkGeomEmitter, 
        kPosition, kVelocity);
    return true;
}

// Name & args src: Gamebryo 2.3.0.1. Locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (restructured).
// FUNCTION PC1.2.1 0x0074B3C0 XB1.2.1 0x82645BF8 PC1.2 0x00910880 PC1.1 0x00760740 PC1.0 0x00760840 XB1.0 ?.
bool NiPSysMeshEmitter::EmitFromSkinnedFace(NiSkinnedEmitterData* pkSkinEmitterData, NiGeometry* pkGeomEmitter, NiPoint3& kPosition, NiPoint3& kVelocity)
{
    // I'm not going to bother supporting skinned lines
    if (!pkGeomEmitter || !pkGeomEmitter->IsTriBasedGeom())
        return false;

    // We require skin partition
    assert(pkSkinEmitterData->m_spSkinPartition);
    if (!pkSkinEmitterData->m_spSkinPartition)
        return false;

    unsigned short usPartCount = 
        pkSkinEmitterData->m_spSkinPartition->GetPartitionCount();

    // Select a random skin partition
    unsigned int uiWhichPartition = (int) (NiUnitRandom() * (float)
        (usPartCount));
    uiWhichPartition = NiMin((int) uiWhichPartition, usPartCount - 1);

    NiSkinPartition::Partition& kSubPartition = pkSkinEmitterData
        ->m_spSkinPartition->GetPartitions()[uiWhichPartition];

    assert(kSubPartition.m_usVertices > 0);

    // We may not have a triangle in this partition, in this case, emit from
    // a vertex
    if (kSubPartition.m_usTriangles == 0)
    {
        return EmitFromSkinnedVertex(pkSkinEmitterData, pkGeomEmitter,
            kPosition, kVelocity);
    }

    // Randomly select a triangle
    unsigned int uiWhichTriangle = (int) (NiUnitRandom() * ((float) 
        kSubPartition.m_usTriangles));
    uiWhichTriangle = NiMin((int) uiWhichTriangle,
        kSubPartition.m_usTriangles - 1);

    assert(uiWhichTriangle < kSubPartition.m_usTriangles);

    NiSkinInstance* pkSkin = pkGeomEmitter->GetSkinInstance();
    if (!pkSkin)
        return false;

    unsigned int uiWhichVertex0;
    unsigned int uiWhichVertex1;
    unsigned int uiWhichVertex2;

    if (kSubPartition.m_usStrips != 0)
    {
       uiWhichVertex0 = kSubPartition.m_pusTriList[uiWhichTriangle];
       uiWhichVertex1 = kSubPartition.m_pusTriList[uiWhichTriangle + 1];
       uiWhichVertex2 = kSubPartition.m_pusTriList[uiWhichTriangle + 2];
    }
    else
    {
       uiWhichVertex0 = kSubPartition.m_pusTriList[uiWhichTriangle*3];
       uiWhichVertex1 = kSubPartition.m_pusTriList[uiWhichTriangle*3 + 1];
       uiWhichVertex2 = kSubPartition.m_pusTriList[uiWhichTriangle*3 + 2];
    }

    // We must now deform the vertices of the triangle
    NiPoint3 kVertex0;
    NiPoint3 kNormal0;
    NiPoint3 kVertex1;
    NiPoint3 kNormal1;
    NiPoint3 kVertex2;
    NiPoint3 kNormal2;

    assert(uiWhichVertex0 < kSubPartition.m_usVertices);
    assert(uiWhichVertex1 < kSubPartition.m_usVertices);
    assert(uiWhichVertex2 < kSubPartition.m_usVertices);

    DeformBySkin(kVertex0, kNormal0, (NiTriBasedGeom*) pkGeomEmitter, pkSkin,
        &kSubPartition, uiWhichVertex0);
    DeformBySkin(kVertex1, kNormal1, (NiTriBasedGeom*) pkGeomEmitter, pkSkin,
        &kSubPartition, uiWhichVertex1);
    DeformBySkin(kVertex2, kNormal2, (NiTriBasedGeom*) pkGeomEmitter, pkSkin,
        &kSubPartition, uiWhichVertex2);

    // Determine the average location of the vertices
    NiPoint3 kCenterpoint = (kVertex0 + kVertex1 + kVertex2)/3.0f;
    kPosition = kCenterpoint;

    if (m_eInitVelocityType == NI_VELOCITY_USE_NORMALS )
    {
        // Compute the average normal
        NiPoint3 kAvgNormal = (kNormal0 + kNormal1 + kNormal2)/3.0f;
        NiPoint3::UnitizeVector(kAvgNormal);
        float fSpeed = kVelocity.Length();
        kVelocity = fSpeed * kAvgNormal;
    }

    if (m_eEmissionType == NI_EMIT_FROM_FACE_SURFACE)
    {
        // Emit from a random position on the face of the skinned
        // triangle
        NiPoint3 kDir1 = kVertex1 - kVertex0;
        NiPoint3 kDir2 = kVertex2 - kVertex0;
        float fScalar = NiUnitRandom();
        kDir1 *= fScalar;
        kDir2 *= (1.0f - fScalar) * NiUnitRandom();

        kPosition = kVertex0 + kDir1 + kDir2;
    }

    TransformIntoCoordinateSpace(pkGeomEmitter, 
        kPosition, kVelocity);
    return true;
}

// Name & args & locals src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 0x0074B7A0 XB1.2.1 0x82645FF8 PC1.2 0x00910C60 PC1.1 0x00760AD0 PC1.0 0x00760BD0 XB1.0 ?.
bool NiPSysMeshEmitter::EmitFromSkinnedEdge(NiSkinnedEmitterData* pkSkinEmitterData, NiGeometry* pkGeomEmitter, NiPoint3& kPosition, NiPoint3& kVelocity)
{
    // I'm not going to bother supporting skinned lines
    if (!pkGeomEmitter || !pkGeomEmitter->IsTriBasedGeom())
        return false;

    // We require skin partitions
    assert(pkSkinEmitterData->m_spSkinPartition);
    if (!pkSkinEmitterData->m_spSkinPartition)
        return false;

    unsigned short usPartCount = 
        pkSkinEmitterData->m_spSkinPartition->GetPartitionCount();

    // Select a random skin partition
    unsigned int uiWhichPartition = (int) (NiUnitRandom() * (float)
        (usPartCount));
    uiWhichPartition = NiMin((int) uiWhichPartition, usPartCount - 1);

    NiSkinPartition::Partition& kSubPartition = pkSkinEmitterData
        ->m_spSkinPartition->GetPartitions()[uiWhichPartition];

    // Emit from a skinned vertex if there are no triangles in this partition
    if (kSubPartition.m_usTriangles == 0)
    {
        return EmitFromSkinnedVertex(pkSkinEmitterData, pkGeomEmitter,
            kPosition, kVelocity);
    }
  
    // Randomly select a triangle
    unsigned int uiWhichTriangle = (int) (NiUnitRandom() * ((float) 
        kSubPartition.m_usTriangles));
    uiWhichTriangle = NiMin((int) uiWhichTriangle,
        kSubPartition.m_usTriangles - 1);

    NiSkinInstance* pkSkin = pkGeomEmitter->GetSkinInstance();
    if (!pkSkin)
        return false;

    unsigned int uiWhichVertex0;
    unsigned int uiWhichVertex1;
    unsigned int uiWhichVertex2;

    if (kSubPartition.m_usStrips != 0)
    {
       uiWhichVertex0 = kSubPartition.m_pusTriList[uiWhichTriangle];
       uiWhichVertex1 = kSubPartition.m_pusTriList[uiWhichTriangle + 1];
       uiWhichVertex2 = kSubPartition.m_pusTriList[uiWhichTriangle + 2];
    }
    else
    {
       uiWhichVertex0 = kSubPartition.m_pusTriList[uiWhichTriangle*3];
       uiWhichVertex1 = kSubPartition.m_pusTriList[uiWhichTriangle*3 + 1];
       uiWhichVertex2 = kSubPartition.m_pusTriList[uiWhichTriangle*3 + 2];
    }

    // Randomly select an edge of the triangle
    switch(NiRand()%3)
    {
        default:
        case 0:
            break;
        case 1:
            uiWhichVertex0 = uiWhichVertex1;
            uiWhichVertex1 = uiWhichVertex2;
            break;
        case 2:
            uiWhichVertex1 = uiWhichVertex2;
            break;
    }

    // Deform the vertices of the edge
    NiPoint3 kVertex0;
    NiPoint3 kNormal0;
    NiPoint3 kVertex1;
    NiPoint3 kNormal1;

    DeformBySkin(kVertex0, kNormal0, (NiTriBasedGeom*) pkGeomEmitter, pkSkin,
        &kSubPartition, uiWhichVertex0);
    DeformBySkin(kVertex1, kNormal1, (NiTriBasedGeom*) pkGeomEmitter, pkSkin,
        &kSubPartition, uiWhichVertex1);

    // Compute the centerpoint
    {
        NiPoint3 kCenterpoint = ((kVertex0 + kVertex1) / 2.0f);
        kPosition = kCenterpoint;
    }

    if (m_eInitVelocityType == NI_VELOCITY_USE_NORMALS)
    {
        // Compute the average normal
        NiPoint3 kAvgNormal = (kNormal0 + kNormal1)/2.0f;
        NiPoint3::UnitizeVector(kAvgNormal);
        float fSpeed = kVelocity.Length();
        kVelocity = fSpeed * kAvgNormal;
    }

    if (m_eEmissionType == NI_EMIT_FROM_EDGE_SURFACE)
    {
        kPosition = kVertex0 + (kVertex1 - kVertex0) * NiUnitRandom();
    }

    TransformIntoCoordinateSpace(pkGeomEmitter, 
        kPosition, kVelocity);

    return true;
}

// Name src: Gamebryo 2.3.0.1. Args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0074A390 XB1.2.1 0x82644678 PC1.2 0x0090FA50 PC1.1 0x0075FA00 PC1.0 0x0075F930 XB1.0 ?.
void NiPSysMeshEmitter::DeformBySkin(NiPoint3& kVert, NiPoint3& kNormal, NiTriBasedGeom* pkGeom, NiSkinInstance* pkSkin, NiSkinPartition::Partition* pkPart, unsigned int uiWhichIndex)
{
    assert(pkGeom);
    assert(pkPart);
    assert(pkSkin);

    NiSkinData* pkSkinData = pkSkin->GetSkinData();
    unsigned int i = 0;
    NiTransform kWorldToSkin, kWorldToRootParent;
    pkSkin->GetRootParent()->GetWorldTransform().Invert(kWorldToRootParent);
    kWorldToSkin = pkSkinData->GetRootParentToSkin() * kWorldToRootParent;
    const NiSkinData::BoneData* pkBoneData = pkSkinData->GetBoneData();

    NiPoint3 kDstVert = NiPoint3::ZERO;
    NiPoint3 kDstNormal = NiPoint3::ZERO;

    // Positions and normals only
    NiPoint3* pVertices = pkGeom->GetVertices();
    NiPoint3* pNormals = pkGeom->GetNormals();
    assert(pVertices);
    
    NiPoint3 kSrcVert = pVertices[pkPart->m_pusVertexMap[uiWhichIndex]];
    NiPoint3 kSrcNorm;
    if (pNormals)
        kSrcNorm = pNormals[pkPart->m_pusVertexMap[uiWhichIndex]];
    else
        kSrcNorm = NiPoint3(1.0f, 0.0f, 0.0f);

    for (i = 0; i < pkPart->m_usBonesPerVertex; i++)
    {
        unsigned short usBoneIndex = 0;
        
        if (pkPart->m_pucBonePalette)
        {
            unsigned short usBonesLookup = pkPart->m_pucBonePalette[
                uiWhichIndex*pkPart->m_usBonesPerVertex + i];
            usBoneIndex = pkPart->m_pusBones[usBonesLookup];
        }
        else
        {
            usBoneIndex = pkPart->m_pusBones[i];
        }

        NiTransform kXform;
        
        assert(usBoneIndex < pkSkinData->GetBoneCount());
        NiAVObject* pkBone = pkSkin->GetBones()[usBoneIndex];
        kXform = kWorldToSkin * pkBone->GetWorldTransform() *
            pkBoneData[usBoneIndex].m_kSkinToBone;
               
        NiMatrix3 kScaledRotate = kXform.m_Rotate * kXform.m_fScale;
        
        float fWeight = pkPart->m_pfWeights[4*uiWhichIndex + i];
     
        NiPoint3 kVertex;
        NiMatrixTimesPointPlusPoint(kVertex, kScaledRotate, 
            kSrcVert, kXform.m_Translate);
        NiPoint3 kNormal;
        NiMatrixTimesPoint(kNormal, kXform.m_Rotate, kSrcNorm);
        
        kDstVert += fWeight * kVertex;
        kDstNormal += fWeight * kNormal;
        
    }
    
    kDstNormal.Unitize();
    kVert = kDstVert;
    kNormal = kDstNormal;
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0074C1E0 XB1.2.1 0x82647378 PC1.2 0x009116A0 PC1.1 0x00761380 PC1.0 0x00761480 XB1.0 ?.
NiObject* NiPSysMeshEmitter::CreateClone(NiCloningProcess& kCloning)
{
    NiPSysMeshEmitter* pkClone = new NiPSysMeshEmitter;
    CopyMembers(pkClone, kCloning);
    return pkClone;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void NiPSysMeshEmitter::CopyMembers(NiPSysMeshEmitter* dest,
    NiCloningProcess& cloning)
{
    NiPSysEmitter::CopyMembers(dest, cloning);
    dest->m_kGeomEmitterArray.SetSize(m_kGeomEmitterArray.GetSize());
    dest->m_eInitVelocityType = m_eInitVelocityType;
    dest->m_eEmissionType = m_eEmissionType;
    dest->m_kEmitAxis = m_kEmitAxis;
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0074CA00 XB1.2.1 0x82647A00 PC1.2 0x00911EC0 PC1.1 0x00761B60 PC1.0 0x00761C60 XB1.0 ?.
void NiPSysMeshEmitter::ProcessClone(NiCloningProcess& kCloning)
{
    NiPSysEmitter::ProcessClone(kCloning);

    NiObject* pkClone;
    bool bCloned = kCloning.m_pkCloneMap->GetAt(this, pkClone);
    assert(bCloned);
    NiPSysMeshEmitter* pkDest = (NiPSysMeshEmitter*) pkClone;

    for (unsigned int ui = 0; ui < GetGeometryEmitterCount(); ui++)
    {
        NiGeometry* pkEmitter = GetGeometryEmitter(ui);
        if (pkEmitter)
        {
            bCloned = kCloning.m_pkCloneMap->GetAt(pkEmitter, pkClone);
            if (bCloned)
            {
                assert(pkEmitter->GetRTTI() == pkClone->GetRTTI());
                pkDest->AddGeometryEmitter((NiGeometry*) pkClone);
            }
            else
            {
                pkDest->AddGeometryEmitter((NiGeometry*) pkEmitter);
            }
        }
    }
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0074BB40 XB1.2.1 0x826463F8 PC1.2 0x00911000 PC1.1 0x00760E00 PC1.0 0x00760F00 XB1.0 ?.
void NiPSysMeshEmitter::LoadBinary(NiStream& kStream)
{
    NiPSysEmitter::LoadBinary(kStream);

    kStream.ReadMultipleLinkIDs();   // m_kGeomEmitterArray

    NiStreamLoadEnum(kStream, m_eInitVelocityType);
    NiStreamLoadEnum(kStream, m_eEmissionType);
    m_kEmitAxis.LoadBinary(kStream);
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0074CA80 XB1.2.1 0x82647AA0 PC1.2 0x00911F40 PC1.1 0x00761BE0 PC1.0 0x00761CE0 XB1.0 ?.
void NiPSysMeshEmitter::LinkObject(NiStream& kStream)
{
    NiPSysEmitter::LinkObject(kStream);

     // link children
    unsigned int uiSize = kStream.GetNumberOfLinkIDs();
    if (uiSize)
    {
        m_kGeomEmitterArray.SetSize(uiSize);
        for (unsigned int i = 0; i < uiSize; i++)
        {
            NiGeometry* pkChild = 
                (NiGeometry*) kStream.GetObjectFromLinkID();

            AddGeometryEmitter((NiGeometry*) pkChild);
        }
    }
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0074BBC0 XB1.2.1 0x82646488 PC1.2 0x00911080 PC1.1 0x00760E80 PC1.0 0x00760F80 XB1.0 ?.
void NiPSysMeshEmitter::SaveBinary(NiStream& kStream)
{
    NiPSysEmitter::SaveBinary(kStream);

    // save GeomEmitters
    unsigned int uiGeomEmittersSize = m_kGeomEmitterArray.GetSize();
    NiStreamSaveBinary(kStream, uiGeomEmittersSize);
    for (unsigned int i = 0; i < uiGeomEmittersSize; i++)
    {
        NiGeometry* pkGeom = m_kGeomEmitterArray.GetAt(i);
        kStream.SaveLinkID(pkGeom);
    }

    NiStreamSaveEnum(kStream, m_eInitVelocityType);
    NiStreamSaveEnum(kStream, m_eEmissionType);
    m_kEmitAxis.SaveBinary(kStream);
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0074A780 XB1.2.1 0x82644C18 PC1.2 0x0090FE40 PC1.1 0x0075FE10 PC1.0 0x0075FD40 XB1.0 ?.
bool NiPSysMeshEmitter::IsEqual(NiObject* pkObject)
{
    if (!NiPSysEmitter::IsEqual(pkObject))
    {
        return false;
    }

    NiPSysMeshEmitter* pkDest = (NiPSysMeshEmitter*) pkObject;

    // children
    unsigned int uiCount0 = m_kGeomEmitterArray.GetSize();
    unsigned int uiCount1 = pkDest->m_kGeomEmitterArray.GetSize();
    if (uiCount0 != uiCount1)
        return false;

    for (unsigned int i = 0; i < uiCount0; i++)
    {
        NiAVObject* pkGeomEmitter0 = m_kGeomEmitterArray.GetAt(i);
        NiAVObject* pkGeomEmitter1 = pkDest->m_kGeomEmitterArray.GetAt(i);
        if ((pkGeomEmitter0 && !pkGeomEmitter1) || 
            (!pkGeomEmitter0 && pkGeomEmitter1))
        {
            return false;
        }

        if (pkGeomEmitter0 && !pkGeomEmitter0->IsEqual(pkGeomEmitter1))
            return false;
    }

    if (m_eInitVelocityType != pkDest->m_eInitVelocityType)
        return false;

    if (m_eEmissionType != pkDest->m_eEmissionType)
        return false;

    if (m_kEmitAxis != pkDest->m_kEmitAxis)
        return false;

    return true;
}

// Name src: EXE. Args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x0074C250 XB1.2.1 0x82646570 PC1.2 0x00911710 PC1.1 0x007613F0 PC1.0 0x007614F0 XB1.0 ?.
void NiPSysMeshEmitter::GetViewerStrings(NiViewerStringsArray* pkStrings)
{
    NiPSysEmitter::GetViewerStrings(pkStrings);

    pkStrings->Add(NiGetViewerString(NiPSysMeshEmitter::ms_RTTI.GetName()));
    for (unsigned int ui = 0; ui < GetGeometryEmitterCount(); ui++)
    {
        NiGeometry* pkGeom = GetGeometryEmitter(ui);
        if (pkGeom)
        {
            pkStrings->Add(NiGetViewerString("Emitter Object", 
                pkGeom->GetName()));
        }
    }

    switch (m_eEmissionType)
    {
        case NI_EMIT_FROM_VERTICES:
            pkStrings->Add(NiGetViewerString("m_eEmissionType",
                "NI_EMIT_FROM_VERTICES"));
            break;
        case NI_EMIT_FROM_FACE_CENTER:
            pkStrings->Add(NiGetViewerString("m_eEmissionType",
                "NI_EMIT_FROM_FACE_CENTER"));
            break;
        case NI_EMIT_FROM_EDGE_CENTER:
            pkStrings->Add(NiGetViewerString("m_eEmissionType",
                "NI_EMIT_FROM_EDGE_CENTER"));
            break;
        case NI_EMIT_FROM_FACE_SURFACE:
            pkStrings->Add(NiGetViewerString("m_eEmissionType",
                "NI_EMIT_FROM_FACE_SURFACE"));
            break;
        case NI_EMIT_FROM_EDGE_SURFACE:
            pkStrings->Add(NiGetViewerString("m_eEmissionType",
                "NI_EMIT_FROM_EDGE_SURFACE"));
            break;
        case NI_EMIT_MAX:
        default:
            pkStrings->Add(NiGetViewerString("m_eEmissionType",
                "UNKNOWN!!!"));
            break;
    }

    switch (m_eInitVelocityType)
    {
        case NI_VELOCITY_USE_NORMALS:
            pkStrings->Add(NiGetViewerString("m_eInitVelocityType",
                "NI_VELOCITY_USE_NORMALS"));
            break;
        case NI_VELOCITY_USE_RANDOM:
            pkStrings->Add(NiGetViewerString("m_eInitVelocityType",
                "NI_VELOCITY_USE_RANDOM"));
            break;
        case NI_VELOCITY_USE_DIRECTION:
            pkStrings->Add(NiGetViewerString("m_eInitVelocityType",
                "NI_VELOCITY_USE_DIRECTION"));
            break;
        case NI_VELOCITY_MAX:
        default:
            pkStrings->Add(NiGetViewerString("m_eInitVelocityType",
                "UNKNOWN!!!"));
            break;
    }

    pkStrings->Add(NiGetViewerString("m_kEmissionAxis.x", 
        m_kEmitAxis.x));
    pkStrings->Add(NiGetViewerString("m_kEmissionAxis.y", 
        m_kEmitAxis.y));
    pkStrings->Add(NiGetViewerString("m_kEmissionAxis.z", 
        m_kEmitAxis.z));
    
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x00753050 XB1.2.1 ? PC1.2 F0x008E6380 PC1.1 F0x007A8AB0 PC1.0 F0x0075F5C0 XB1.0 ?.
bool NiPSysMeshEmitter::RegisterStreamables(NiStream& kStream)
{
    return NiPSysEmitter::RegisterStreamables(kStream);
}

// FUNCTION PC1.2.1 0x0074BAD0 XB1.2.1 ? PC1.2 0x00910F90 PC1.1 0x00760DB0 PC1.0 0x00760EB0 XB1.0 ?.

// FUNCTION PC1.2.1 0x0074BC80 XB1.2.1 0x82645048 PC1.2 0x00911140 PC1.1 0x00760F30 PC1.0 0x00761030 XB1.0 ?.

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0074BB20 XB1.2.1 0x826463B0 PC1.2 0x00910FE0 PC1.1 0x00760DE0 PC1.0 0x00760EE0 XB1.0 ?.
NiObject* NiPSysMeshEmitter::CreateObject()
{
    return new NiPSysMeshEmitter;
}

// FUNCTION PC1.2.1 0x0074A000 XB1.2.1 ? PC1.2 0x0090F6C0 PC1.1 0x0075F4D0 PC1.0 0x0075F5D0 XB1.0 ?.
// FUNCTION PC1.2.1 0x0074AAC0 XB1.2.1 ? PC1.2 0x0090FF80 PC1.1 0x0075FF10 PC1.0 0x0075FFE0 XB1.0 ?.
template class NiTArray<NiPointer<NiGeometry> >;

// FUNCTION PC1.2.1 0x0074AAF0 XB1.2.1 ? PC1.2 0x0090FFB0 PC1.1 0x0075FEE0 PC1.0 0x00760010 XB1.0 ?.
template class NiTArray<NiPointer<NiPSysMeshEmitter::NiSkinnedEmitterData> >;

// FUNCTION PC1.2.1 0x0074A820 XB1.2.1 ? PC1.2 0x0090FEE0 PC1.1 0x006C4810 PC1.0 0x006C46F0 XB1.0 ?.
