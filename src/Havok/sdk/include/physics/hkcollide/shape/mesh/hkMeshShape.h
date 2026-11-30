// File src: OR PDB (W:/Altar/Oblivion/Sources/Havok/sdk/include/physics/hkcollide/shape/mesh/hkMeshShape.h).
#ifndef HK_SDK_PHYSICS_HKCOLLIDE_SHAPE_MESH_HKMESHSHAPE_H
#define HK_SDK_PHYSICS_HKCOLLIDE_SHAPE_MESH_HKMESHSHAPE_H
#include <hkbase/hkBase.h>
#include <hkmath/hkMath.h>
#include <hkcollide/shape/collection/hkShapeCollection.h>
class hkFinishLoadedObjectFlag;
struct hkInternalClassMember;
class hkMeshMaterial;
class hkShape;
#include <hkcollide/shape/hkShapeType.h>
class hkStatisticsCollector;


// FUNCTION PC1.2.1 0x0090C880 XB1.2.1 0x8282E748 PC1.2 0x00764B30 PC1.1 0x007FE820 PC1.0 0x007FE6A0 XB1.0 ?.
// Type location src: FNV PDB.
// CLASS hkMeshShape. Name src: TDU PDB
class hkMeshShape : public hkShapeCollection
{
public:
    // Name src: OR PDB
    HK_DECLARE_REFLECTION();
    // Type location src: inferred.
    enum IndexStridingType 
    {
        INDICES_INVALID = 0, INDICES_INT16 = 1, INDICES_INT32 = 2, INDICES_MAX_ID = 3
    };
    // Type location src: inferred.
    enum MaterialIndexStridingType 
    {
        MATERIAL_INDICES_INVALID = 0, MATERIAL_INDICES_INT8 = 1, MATERIAL_INDICES_INT16 = 2, MATERIAL_INDICES_MAX_ID = 3
    };
    // Type location src: inferred.
    struct Subpart
    {
    public:
        Subpart();
        float* m_vertexBase;  // +0x0. Name src: TDU PDB
        int m_vertexStriding;  // +0x4. Name src: TDU PDB
        int m_numVertices;  // +0x8. Name src: TDU PDB
        void* m_indexBase;  // +0xC. Name src: TDU PDB
        hkEnum<hkMeshShape::IndexStridingType,signed char> m_stridingType;  // +0x10. Name src: TDU PDB
        hkEnum<hkMeshShape::MaterialIndexStridingType,signed char> m_materialIndexStridingType;  // +0x11. Name src: TDU PDB
        int m_indexStriding;  // +0x14. Name src: TDU PDB
        int m_numTriangles;  // +0x18. Name src: TDU PDB
        void* m_materialIndexBase;  // +0x1C. Name src: TDU PDB
        int m_materialIndexStriding;  // +0x20. Name src: TDU PDB
        const hkMeshMaterial* m_materialBase;  // +0x24. Name src: TDU PDB
        int m_materialStriding;  // +0x28. Name src: TDU PDB
        int m_numMaterials;  // +0x2C. Name src: TDU PDB
    };
    HK_DECLARE_CLASS_ALLOCATOR(HK_MEMORY_CLASS_CDINFO)
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00929DD0 XB1.2.1 ? PC1.2 0x00782140 PC1.1 0x00816910 PC1.0 0x008168D0 XB1.0 ?.
    hkMeshShape(hkFinishLoadedObjectFlag);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00929D70 XB1.2.1 ? PC1.2 0x007820E0 PC1.1 0x008168B0 PC1.0 0x00816870 XB1.0 ?.
    hkMeshShape(float, int);
    virtual void addSubpart(const hkMeshShape::Subpart&);
    int getNumSubparts() const;
    const hkMeshShape::Subpart& getSubpartAt(int) const;
    hkMeshShape::Subpart& getSubpartAt(int);
    const hkMeshShape::Subpart& getSubPart(unsigned int) const;
    // Name src: TDU PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE int getNumBitsForSubpartIndex();
    // Name src: TDU PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE void setScaling(const hkVector4& v) { m_scaling = v; }
    // Name src: TDU PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE const hkVector4& getScaling();
    // Name src: TDU PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE float getRadius();
    // Name src: TDU PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE void setRadius(float v);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00929B90 XB1.2.1 0x8285AA78 PC1.2 0x00781F00 PC1.1 0x008166D0 PC1.0 0x00816690 XB1.0 ?.
    virtual unsigned int getFirstKey() const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00929C10 XB1.2.1 0x8285AB20 PC1.2 0x00781F80 PC1.1 0x00816750 PC1.0 0x00816710 XB1.0 ?.
    virtual unsigned int getNextKey(unsigned int) const;
    // Name src: TDU PDB.
    // FUNCTION PC1.2.1 0x00929E20 XB1.2.1 ? PC1.2 0x00782190 PC1.1 0x00816960 PC1.0 0x00816920 XB1.0 ?.
    virtual const hkShape* getChildShape(hkShapeKey key, hkShapeCollection::ShapeBuffer& buffer) const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00929D00 XB1.2.1 ? PC1.2 0x00782070 PC1.1 0x00816840 PC1.0 0x00816800 XB1.0 ?.
    virtual unsigned int getCollisionFilterInfo(unsigned int) const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00929F50 XB1.2.1 ? PC1.2 0x007822C0 PC1.1 0x00816A90 PC1.0 0x00816A50 XB1.0 ?.
    virtual void getAabb(const hkTransform&, float, hkAabb&) const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00929B80 XB1.2.1 ? PC1.2 0x00781EF0 PC1.1 F0x00417FD0 PC1.0 F0x00807960 XB1.0 ?.
    virtual hkShapeType getType() const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0092A1E0 XB1.2.1 0x8285B238 PC1.2 0x00782550 PC1.1 0x00816D20 PC1.0 0x00816CE0 XB1.0 ?.
    virtual void calcStatistics(hkStatisticsCollector*) const;
    void assertSubpartValidity(const hkMeshShape::Subpart&);
    void __dflt_ctor_closure();
    hkVector4 m_scaling;  // +0x10. Name src: TDU PDB
    int m_numBitsForSubpartIndex;  // +0x20. Name src: TDU PDB
    hkArray<hkMeshShape::Subpart> m_subparts;  // +0x24. Name src: TDU PDB
    float m_radius;  // +0x30. Name src: TDU PDB
};


#include <hkcollide/shape/mesh/hkMeshShape.inl>

#endif
