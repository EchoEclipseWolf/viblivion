// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkcollide/hkFastMeshShape.obj).
/* Havok 3.1 hkFastMeshShape (hkcollide/shape/compound/collection/fastmesh/hkFastMeshShape.h): hkMeshShape whose getChildShape only
   handles single-subpart, 16-bit indexed triangle lists. No members. */
#ifndef HK_SDK_PHYSICS_HKCOLLIDE_SHAPE_COMPOUND_COLLECTION_FASTMESH_HKFASTMESHSHAPE_H
#define HK_SDK_PHYSICS_HKCOLLIDE_SHAPE_COMPOUND_COLLECTION_FASTMESH_HKFASTMESHSHAPE_H
#include <hkbase/hkBase.h>
#include <hkmath/hkMath.h>
#include <hkcollide/shape/mesh/hkMeshShape.h>

// Type location src: TDU PDB.
class hkFastMeshShape : public hkMeshShape
{
public:
    // Name src: TDU PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE hkFastMeshShape(hkFinishLoadedObjectFlag f) : hkMeshShape(f) {}
    // Name src: TDU PDB.
    // FUNCTION PC1.2.1 F0x0092A2B0 XB1.2.1 ? PC1.2 F0x00782960 PC1.1 F0x00816DF0 PC1.0 F0x00816DB0 XB1.0 ?.
    virtual const hkShape* getChildShape(hkShapeKey key, hkShapeCollection::ShapeBuffer& buffer) const;
};


#endif
