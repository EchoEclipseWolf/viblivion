// File src: OR PDB (W:/Altar/Oblivion/Sources/Havok/sdk/include/physics/hkdynamics/Phantom/hkCachingShapePhantom.h).
#ifndef HK_SDK_PHYSICS_HKDYNAMICS_PHANTOM_HKCACHINGSHAPEPHANTOM_H
#define HK_SDK_PHYSICS_HKDYNAMICS_PHANTOM_HKCACHINGSHAPEPHANTOM_H
#include <hkbase/hkBase.h>
#include <hkmath/hkMath.h>
#include <hkdynamics/Phantom/hkShapePhantom.h>
class hkCdBodyPairCollector;
class hkCdPointCollector;
class hkCollidable;
class hkCollisionAgent;
class hkFinishLoadedObjectFlag;
struct hkInternalClassMember;
struct hkLinearCastInput;
class hkPhantom;
#include <hkdynamics/Phantom/hkPhantomType.h>
class hkShape;
class hkStatisticsCollector;

// Type location src: TDU PDB.
// CLASS hkCachingShapePhantom. Name src: TDU PDB
class hkCachingShapePhantom : public hkShapePhantom
{
public:
	HK_DECLARE_REFLECTION();
private:
public:
    // Type location src: inferred.
    struct hkCollisionDetail
    {
    public:
        hkCollisionAgent* m_agent;  // +0x0. Name src: OR PDB
        hkCollidable* m_collidable;  // +0x4. Name src: OR PDB
    };
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    hkCachingShapePhantom(hkFinishLoadedObjectFlag);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0090F580 XB1.2.1 0x828329B8 PC1.2 0x00767800 PC1.1 0x008014B0 PC1.0 0x00801330 XB1.0 ?.
    hkCachingShapePhantom(const hkShape*, const hkTransform&, unsigned int);
    // FUNCTION PC1.2.1 0x0090F5C0 XB1.2.1 0x82832A18 PC1.2 0x00767840 PC1.1 0x008014F0 PC1.0 0x00801370 XB1.0 ?.
    virtual ~hkCachingShapePhantom();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x0092AA60 XB1.2.1 ? PC1.2 F0x007414F0 PC1.1 F0x00759B60 PC1.0 F0x00800FA0 XB1.0 ?.
    virtual hkPhantomType getType() const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0090F200 XB1.2.1 0x828324F0 PC1.2 0x00767480 PC1.1 0x00801130 PC1.0 0x00800FB0 XB1.0 ?.
    virtual void setPositionAndLinearCast(const hkVector4&, const hkLinearCastInput&, hkCdPointCollector&, hkCdPointCollector*);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0090F640 XB1.2.1 0x82832AC0 PC1.2 0x007678C0 PC1.1 0x00801570 PC1.0 0x008013F0 XB1.0 ?.
    virtual hkPhantom* clone();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0090F320 XB1.2.1 0x828326A0 PC1.2 0x007675A0 PC1.1 0x00801250 PC1.0 0x008010D0 XB1.0 ?.
    virtual void getClosestPoints(hkCdPointCollector&);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0090F390 XB1.2.1 0x82832738 PC1.2 0x00767610 PC1.1 0x008012C0 PC1.0 0x00801140 XB1.0 ?.
    virtual void getPenetrations(hkCdBodyPairCollector&);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0090F8C0 XB1.2.1 0x82832DE8 PC1.2 0x00767B40 PC1.1 0x008017F0 PC1.0 0x00801670 XB1.0 ?.
    virtual void calcStatistics(hkStatisticsCollector*) const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE hkArray<hkCachingShapePhantom::hkCollisionDetail>& getCollisionDetails();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0090F7E0 XB1.2.1 0x82832CA0 PC1.2 0x00767A60 PC1.1 0x00801710 PC1.0 0x00801590 XB1.0 ?.
    virtual void addOverlappingCollidable(hkCollidable*);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0090F460 XB1.2.1 0x82832830 PC1.2 0x007676E0 PC1.1 0x00801390 PC1.0 0x00801210 XB1.0 ?.
    virtual void removeOverlappingCollidable(hkCollidable*);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0090F410 XB1.2.1 0x828327E8 PC1.2 0x00767690 PC1.1 0x00801340 PC1.0 0x008011C0 XB1.0 ?.
    virtual hkBool isOverlappingCollidableAdded(hkCollidable*);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0090F510 XB1.2.1 0x82832920 PC1.2 0x00767790 PC1.1 0x00801440 PC1.0 0x008012C0 XB1.0 ?.
    virtual void updateShapeCollectionFilter();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0090F950 XB1.2.1 0x82832ED8 PC1.2 0x00767BD0 PC1.1 0x00801880 PC1.0 0x00801700 XB1.0 ?.
    virtual void deallocateInternalArrays();
protected:
    hkArray<hkCachingShapePhantom::hkCollisionDetail> m_collisionDetails;  // +0x120. Name src: OR PDB
};


#include <hkdynamics/Phantom/hkCachingShapePhantom.inl>

#endif
