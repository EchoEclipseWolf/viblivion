// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkcollide/hkConvexPieceMeshShape.obj).
#ifndef HK_COLLIDE_CONVEX_PIECE_MESH_SHAPE_H
#define HK_COLLIDE_CONVEX_PIECE_MESH_SHAPE_H
#include <hkcollide/shape/collection/hkShapeCollection.h>
#include <hkinternal/collide/convexpiecemesh/hkConvexPieceStreamData.h>
class hkStatisticsCollector;

// Type location src: TDU PDB.
class hkConvexPieceMeshShape : public hkShapeCollection
{
public:
    // Name src: OR PDB
    HK_DECLARE_REFLECTION();
    // Name src: TDU PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    hkConvexPieceMeshShape(hkFinishLoadedObjectFlag);  // Reflection finish ctor.
    // Releases the display mesh, then the piece stream.
    // Name src: TDU PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    virtual HK_FORCE_INLINE ~hkConvexPieceMeshShape() { m_displayMesh->removeReference(); m_convexPieceStream->removeReference(); }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x0092AA60 XB1.2.1 ? PC1.2 F0x007414F0 PC1.1 F0x00759B60 PC1.0 F0x00800FA0 XB1.0 ?.
    virtual hkShapeType getType() const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x0092A380 XB1.2.1 ? PC1.2 F0x00725C70 PC1.1 F0x008868F0 PC1.0 F0x00818730 XB1.0 ?.
    virtual hkShapeKey getFirstKey() const;
    // Name src: TDU PDB.
    // FUNCTION PC1.2.1 0x0092AB00 XB1.2.1 0x8285BE70 PC1.2 0x00782E30 PC1.1 0x00817630 PC1.0 0x008175E0 XB1.0 ?.
    virtual const hkShape* getChildShape(hkShapeKey key, hkShapeCollection::ShapeBuffer& buffer) const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0092AAE0 XB1.2.1 ? PC1.2 0x00782E10 PC1.1 0x00817610 PC1.0 0x008175C0 XB1.0 ?.
    virtual hkShapeKey getNextKey(hkShapeKey oldKey) const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0092AD10 XB1.2.1 ? PC1.2 0x00783040 PC1.1 0x00817840 PC1.0 0x008177F0 XB1.0 ?.
    virtual unsigned int getCollisionFilterInfo(unsigned int key) const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0092ADC0 XB1.2.1 0x8285C0C0 PC1.2 0x007830F0 PC1.1 0x008178F0 PC1.0 0x008178A0 XB1.0 ?.
    virtual void getAabb(const hkTransform& localToWorld, hkReal tolerance, hkAabb& out) const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0092AE80 XB1.2.1 0x8285C240 PC1.2 0x007831B0 PC1.1 0x008179B0 PC1.0 0x00817960 XB1.0 ?.
    virtual void calcStatistics(hkStatisticsCollector* collector) const;
    const hkConvexPieceStreamData* m_convexPieceStream;  // +0x10. Name src: inferred
    const hkShapeCollection* m_displayMesh;              // +0x14. Name src: inferred
    float m_radius;  // +0x18. Name src: inferred
};

// FUNCTION PC1.2.1 0x0092AD50 XB1.2.1 ? PC1.2 0x00783080 PC1.1 0x00817880 PC1.0 0x00817830 XB1.0 ?.

#endif
