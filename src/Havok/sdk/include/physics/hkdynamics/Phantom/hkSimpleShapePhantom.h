// File src: OR PDB (W:/Altar/Oblivion/Sources/Havok/sdk/include/physics/hkdynamics/Phantom/hkSimpleShapePhantom.h).
#ifndef HK_SDK_PHYSICS_HKDYNAMICS_PHANTOM_HKSIMPLESHAPEPHANTOM_H
#define HK_SDK_PHYSICS_HKDYNAMICS_PHANTOM_HKSIMPLESHAPEPHANTOM_H
#include <hkbase/hkBase.h>
#include <hkmath/hkMath.h>
#include <hkdynamics/Phantom/hkShapePhantom.h>
class hkCdBodyPairCollector;
class hkCdPointCollector;
class hkCollidable;
class hkFinishLoadedObjectFlag;
struct hkInternalClassMember;
struct hkLinearCastInput;
class hkPhantom;
#include <hkdynamics/phantom/hkPhantomType.h>
class hkShape;
class hkStatisticsCollector;

// Type location src: TDU PDB.
// CLASS hkSimpleShapePhantom. Name src: TDU PDB
class hkSimpleShapePhantom : public hkShapePhantom
{
public:
	HK_DECLARE_REFLECTION();
private:
public:
    // Type location src: inferred.
    struct hkCollisionDetail
    {
    public:
        hkCollidable* m_collidable;  // +0x0. Name src: OR PDB
    };
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    hkSimpleShapePhantom(hkFinishLoadedObjectFlag);
    hkSimpleShapePhantom(const hkShape*, const hkTransform&, unsigned int);
    // FUNCTION PC1.2.1 0x008ED000 XB1.2.1 0x82804FA8 PC1.2 0x00745200 PC1.1 0x007D38A0 PC1.0 0x007D3860 XB1.0 ?.
    virtual ~hkSimpleShapePhantom();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x008ECC50 XB1.2.1 ? PC1.2 F0x007455B0 PC1.1 F0x00818790 PC1.0 F0x0063A1D0 XB1.0 ?.
    virtual hkPhantomType getType() const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008ECC60 XB1.2.1 0x82804AA8 PC1.2 0x00744E60 PC1.1 0x007D3500 PC1.0 0x007D34C0 XB1.0 ?.
    virtual void setPositionAndLinearCast(const hkVector4&, const hkLinearCastInput&, hkCdPointCollector&, hkCdPointCollector*);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008ECDD0 XB1.2.1 0x82804CB8 PC1.2 0x00744FD0 PC1.1 0x007D3670 PC1.0 0x007D3630 XB1.0 ?.
    virtual void getClosestPoints(hkCdPointCollector&);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008ECE60 XB1.2.1 0x82804D70 PC1.2 0x00745060 PC1.1 0x007D3700 PC1.0 0x007D36C0 XB1.0 ?.
    virtual void getPenetrations(hkCdBodyPairCollector&);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008ED060 XB1.2.1 0x82805028 PC1.2 0x00745260 PC1.1 0x007D3900 PC1.0 0x007D38C0 XB1.0 ?.
    virtual hkPhantom* clone();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008ED200 XB1.2.1 0x82805208 PC1.2 0x00745400 PC1.1 0x007D3AA0 PC1.0 0x007D3A60 XB1.0 ?.
    virtual void addOverlappingCollidable(hkCollidable*);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008ECEF0 XB1.2.1 0x82804E48 PC1.2 0x007450F0 PC1.1 0x007D3790 PC1.0 0x007D3750 XB1.0 ?.
    virtual hkBool isOverlappingCollidableAdded(hkCollidable*);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008ECF30 XB1.2.1 0x82804E90 PC1.2 0x00745130 PC1.1 0x007D37D0 PC1.0 0x007D3790 XB1.0 ?.
    virtual void removeOverlappingCollidable(hkCollidable*);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008ED250 XB1.2.1 0x82805290 PC1.2 0x00745450 PC1.1 0x007D3AF0 PC1.0 0x007D3AB0 XB1.0 ?.
    virtual void calcStatistics(hkStatisticsCollector*) const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE hkArray<hkSimpleShapePhantom::hkCollisionDetail>& getCollisionDetails();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008ED2B0 XB1.2.1 0x82805348 PC1.2 0x007454B0 PC1.1 0x007D3B50 PC1.0 0x007D3B10 XB1.0 ?.
    virtual void deallocateInternalArrays();
protected:
    hkArray<hkSimpleShapePhantom::hkCollisionDetail> m_collisionDetails;  // +0x120. Name src: OR PDB
};


#include <hkdynamics/phantom/hkSimpleShapePhantom.inl>

#endif
