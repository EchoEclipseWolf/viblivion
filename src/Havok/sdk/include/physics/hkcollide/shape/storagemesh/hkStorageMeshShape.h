// File src: TDU PDB (d:/eden-prog/games/testdrive/dev/libs/xenon/middleware/havok3.1.1/include/physics/hkcollide/shape/storagemesh/hkstoragemeshshape.h).
#ifndef HK_SDK_PHYSICS_HKCOLLIDE_SHAPE_COMPOUND_COLLECTION_STORAGEMESH_HKSTORAGEMESHSHAPE_H
#define HK_SDK_PHYSICS_HKCOLLIDE_SHAPE_COMPOUND_COLLECTION_STORAGEMESH_HKSTORAGEMESHSHAPE_H
#include <hkbase/hkBase.h>
#include <hkmath/hkMath.h>
#include <hkcollide/shape/mesh/hkMeshShape.h>
class hkFinishLoadedObjectFlag;
struct hkInternalClassMember;

// Type location src: TDU PDB.
// CLASS hkStorageMeshShape. Name src: TDU PDB
class hkStorageMeshShape : public hkMeshShape
{
public:
    // Name src: OR PDB
    HK_DECLARE_REFLECTION();
    // Type location src: inferred.
    struct SubpartStorage
    {
    public:
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(HK_MEMORY_CLASS_SHAPE, SubpartStorage)
        SubpartStorage(const hkStorageMeshShape::SubpartStorage&);
        // Name src: TDU PDB.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        SubpartStorage();
        // FUNCTION PC1.2.1 0x0090C940 XB1.2.1 0x8282E8D0 PC1.2 0x00764BF0 PC1.1 0x007FE8E0 PC1.0 0x007FE760 XB1.0 ?.
        ~SubpartStorage();
        hkStorageMeshShape::SubpartStorage& operator=(const hkStorageMeshShape::SubpartStorage&);
        hkArray<float> m_vertices;  // +0x0. Name src: TDU PDB
        hkArray<unsigned short> m_indices16;  // +0xC. Name src: TDU PDB
        hkArray<unsigned int> m_indices32;  // +0x18. Name src: TDU PDB
        hkArray<unsigned char> m_materialIndices;  // +0x24. Name src: TDU PDB
        hkArray<unsigned int> m_materials;  // +0x30. Name src: TDU PDB
        hkArray<unsigned short> m_materialIndices16;  // +0x3C. Name src: TDU PDB
    };
    hkStorageMeshShape(hkFinishLoadedObjectFlag);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0090D0E0 XB1.2.1 0x8282F2E0 PC1.2 0x00765390 PC1.1 0x007FF080 PC1.0 0x007FEF00 XB1.0 ?.
    hkStorageMeshShape(const hkMeshShape*);
    hkStorageMeshShape(float, int);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0090D020 XB1.2.1 0x8282F230 PC1.2 0x007652D0 PC1.1 0x007FEFC0 PC1.0 0x007FEE40 XB1.0 ?.
    virtual ~hkStorageMeshShape();
    virtual void addSubpart(const hkMeshShape::Subpart&);
    void __dflt_ctor_closure();
    hkArray<hkStorageMeshShape::SubpartStorage*> m_storage;  // +0x40. Name src: TDU PDB
};


#endif
