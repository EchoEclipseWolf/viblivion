// File src: TDU PDB (d:/eden-prog/games/testdrive/dev/libs/xenon/middleware/havok3.1.1/include/physics/hkcollide/shape/storagemesh/hkstoragemeshshape.h).

#include <hkcollide/shape/storagemesh/hkStorageMeshShape.h>

// Name src: TDU map. Args src: TH1 PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
static int numIndices(int stride, int numTri)
{
    switch (stride)
    {
        case 1: return numTri + 2;
        case 2: return 2 * numTri + 1;
        default: return 3 * numTri;
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0090D0E0 XB1.2.1 0x8282F2E0 PC1.2 0x00765390 PC1.1 0x007FF080 PC1.0 0x007FEF00 XB1.0 ?.
hkStorageMeshShape::hkStorageMeshShape(const hkMeshShape* mesh)
    : hkMeshShape(mesh->m_radius, mesh->m_numBitsForSubpartIndex)
{
    m_scaling.getQuad() = mesh->m_scaling.getQuad();
    m_userData = mesh->m_userData;
    m_disableWelding = mesh->m_disableWelding;

    for (int i = 0; i < mesh->m_subparts.m_size; ++i)
    {
        addSubpart(mesh->m_subparts.m_data[i]);
    }
}

// FUNCTION PC1.2.1 0x009176F0 XB1.2.1 0x8283BF40 PC1.2 0x0076FA10 PC1.1 F0x007FF100 PC1.0 F0x007FEF80 XB1.0 ?.

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0090D020 XB1.2.1 0x8282F230 PC1.2 0x007652D0 PC1.1 0x007FEFC0 PC1.0 0x007FEE40 XB1.0 ?.
hkStorageMeshShape::~hkStorageMeshShape()
{
    for (int i = 0; i < m_storage.getSize(); ++i)
    {
        delete m_storage[i];
    }
}

// Name src: TDU PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline hkStorageMeshShape::SubpartStorage::SubpartStorage()
{
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0090CAE0 XB1.2.1 0x8282EAE8 PC1.2 0x00764D90 PC1.1 0x007FEA80 PC1.0 0x007FE900 XB1.0 ?.
void hkStorageMeshShape::addSubpart(const Subpart& partIn)
{
    Subpart& part = m_subparts.expandOne();
    m_storage.pushBack(new SubpartStorage());
    SubpartStorage* storage = m_storage.back();

    // vertices
    {
        float* dst = storage->m_vertices.expandBy(3 * partIn.m_numVertices);
        const float* src = partIn.m_vertexBase;
        for (int i = 0; i < partIn.m_numVertices; ++i)
        {
            dst[0] = src[0];
            dst[1] = src[1];
            dst[2] = src[2];
            dst += 3;
            src = reinterpret_cast<const float*>(reinterpret_cast<const char*>(src) + partIn.m_vertexStriding);
        }
        part.m_vertexBase = storage->m_vertices.begin();
        part.m_vertexStriding = 3 * sizeof(float);
        part.m_numVertices = partIn.m_numVertices;
    }

    // indices
    void* indexBase;
    if (partIn.m_stridingType == INDICES_INT16)
    {
        int indexStride = partIn.m_indexStriding / sizeof(hkUint16);
        int stride = indexStride;
        if (stride > 2)
        {
            stride = 3;
        }
        part.m_indexStriding = stride * sizeof(hkUint16);
        hkUint16* dst = storage->m_indices16.expandBy(numIndices(indexStride, partIn.m_numTriangles));
        const hkUint16* src = static_cast<const hkUint16*>(partIn.m_indexBase);
        indexBase = dst;
        for (int i = 0; i < partIn.m_numTriangles; ++i)
        {
            dst[0] = src[0];
            dst[1] = src[1];
            dst[2] = src[2];
            src = reinterpret_cast<const hkUint16*>(reinterpret_cast<const char*>(src) + partIn.m_indexStriding);
            dst += indexStride;
        }
    }
    else
    {
        int indexStride = partIn.m_indexStriding / sizeof(hkUint32);
        int stride = indexStride;
        if (stride > 2)
        {
            stride = 3;
        }
        part.m_indexStriding = stride * sizeof(hkUint32);
        hkUint32* dst = storage->m_indices32.expandBy(numIndices(indexStride, partIn.m_numTriangles));
        const hkUint32* src = static_cast<const hkUint32*>(partIn.m_indexBase);
        indexBase = dst;
        for (int i = 0; i < partIn.m_numTriangles; ++i)
        {
            dst[0] = src[0];
            dst[1] = src[1];
            dst[2] = src[2];
            src = reinterpret_cast<const hkUint32*>(reinterpret_cast<const char*>(src) + partIn.m_indexStriding);
            dst += indexStride;
        }
    }
    part.m_stridingType = partIn.m_stridingType;
    part.m_numTriangles = partIn.m_numTriangles;
    part.m_indexBase = indexBase;
    part.m_materialIndexStridingType = partIn.m_materialIndexStridingType;

    // material indices
    if (partIn.m_materialIndexBase)
    {
        if (partIn.m_materialIndexStridingType == MATERIAL_INDICES_INT8)
        {
            if (partIn.m_materialIndexStriding == 0)
            {
                storage->m_materialIndices.pushBack(*static_cast<const hkUint8*>(partIn.m_materialIndexBase));
                part.m_materialIndexBase = &storage->m_materialIndices.back();
            }
            else
            {
                hkUint8* dst = storage->m_materialIndices.expandBy(partIn.m_numTriangles);
                part.m_materialIndexBase = dst;
                const hkUint8* src = static_cast<const hkUint8*>(partIn.m_materialIndexBase);
                for (int i = 0; i < partIn.m_numTriangles; ++i)
                {
                    dst[i] = *src;
                    src += partIn.m_materialIndexStriding;
                }
            }
        }
        else
        {
            if (partIn.m_materialIndexStriding == 0)
            {
                storage->m_materialIndices16.pushBack(*static_cast<const hkUint16*>(partIn.m_materialIndexBase));
                part.m_materialIndexBase = &storage->m_materialIndices16.back();
            }
            else
            {
                hkUint16* dst = storage->m_materialIndices16.expandBy(partIn.m_numTriangles);
                part.m_materialIndexBase = dst;
                const hkUint16* src = static_cast<const hkUint16*>(partIn.m_materialIndexBase);
                for (int i = 0; i < partIn.m_numTriangles; ++i)
                {
                    dst[i] = *src;
                    src = reinterpret_cast<const hkUint16*>(reinterpret_cast<const char*>(src) + partIn.m_materialIndexStriding);
                }
            }
        }
        part.m_materialIndexStriding = partIn.m_materialIndexStriding;
        if (part.m_materialIndexStriding)
        {
            switch (part.m_materialIndexStridingType)
            {
                case MATERIAL_INDICES_INT8:
                    part.m_materialIndexStriding = sizeof(hkUint8);
                    break;
                case MATERIAL_INDICES_INT16:
                    part.m_materialIndexStriding = sizeof(hkUint16);
                    break;
            }
        }
    }
    else
    {
        part.m_materialIndexBase = HK_NULL;
        part.m_materialIndexStriding = 0;
    }

    // materials
    if (part.m_materialIndexBase)
    {
        hkArray<hkUint32>& materials = storage->m_materials;
        if (partIn.m_materialStriding == 0)
        {
            materials.pushBack(*reinterpret_cast<const hkUint32*>(partIn.m_materialBase));
            part.m_materialStriding = 0;
            part.m_numMaterials = 1;
        }
        else
        {
            hkUint32* dst = materials.expandBy(partIn.m_numMaterials);
            const hkUint32* src = reinterpret_cast<const hkUint32*>(partIn.m_materialBase);
            for (int i = 0; i < partIn.m_numMaterials; ++i)
            {
                dst[i] = *src;
                src = reinterpret_cast<const hkUint32*>(reinterpret_cast<const char*>(src) + partIn.m_materialStriding);
            }
            part.m_materialStriding = sizeof(hkUint32);
            part.m_numMaterials = partIn.m_numMaterials;
        }
        part.m_materialBase = reinterpret_cast<const hkMeshMaterial*>(materials.begin());
    }
    else
    {
        part.m_materialStriding = 0;
        part.m_numMaterials = 1;
        part.m_materialBase = reinterpret_cast<const hkMeshMaterial*>(&hkVector4Zero);
        part.m_materialIndexBase = const_cast<hkVector4*>(&hkVector4Zero);
    }
}

// FUNCTION PC1.2.1 0x0090C940 XB1.2.1 0x8282E8D0 PC1.2 0x00764BF0 PC1.1 0x007FE8E0 PC1.0 0x007FE760 XB1.0 ?.
hkStorageMeshShape::SubpartStorage::~SubpartStorage()
{
}
