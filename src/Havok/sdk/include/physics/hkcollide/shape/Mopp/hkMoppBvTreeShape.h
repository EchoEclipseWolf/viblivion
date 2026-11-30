// File src: OR PDB (W:/Altar/Oblivion/Sources/Havok/sdk/include/physics/hkcollide/shape/Mopp/hkMoppBvTreeShape.h).
#ifndef HK_SDK_PHYSICS_HKCOLLIDE_SHAPE_MOPP_HKMOPPBVTREESHAPE_H
#define HK_SDK_PHYSICS_HKCOLLIDE_SHAPE_MOPP_HKMOPPBVTREESHAPE_H
#include <hkbase/hkBase.h>
#include <hkmath/hkMath.h>
#include <hkcollide/shape/bvTree/hkBvTreeShape.h>
class hkCdBody;
class hkFinishLoadedObjectFlag;
struct hkInternalClassMember;
class hkMoppCode;
class hkRayHitCollector;
class hkShapeCollection;
struct hkShapeRayCastInput;
struct hkShapeRayCastOutput;
#include <hkcollide/shape/hkShapeType.h>
class hkSphere;
class hkStatisticsCollector;

// Type location src: TDU PDB.
// CLASS hkMoppBvTreeShape. Name src: TDU PDB
class hkMoppBvTreeShape : public hkBvTreeShape
{
public:
	HK_DECLARE_REFLECTION();
private:
	friend class hkMoppAabbCastVirtualMachine;
	friend class hkMoppAgent;
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    hkMoppBvTreeShape(hkFinishLoadedObjectFlag);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00914420 XB1.2.1 ? PC1.2 0x0076C730 PC1.1 0x00806200 PC1.0 0x008060E0 XB1.0 ?.
    hkMoppBvTreeShape(const hkShapeCollection*, const hkMoppCode*);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00914470 XB1.2.1 0x82832040 PC1.2 0x0076C780 PC1.1 0x00806250 PC1.0 0x00806130 XB1.0 ?.
    virtual ~hkMoppBvTreeShape();
    virtual void querySphere(const hkSphere&, hkArray<unsigned int>&) const;
    virtual void queryObb(const hkTransform&, const hkVector4&, float, hkArray<unsigned int>&) const;
    virtual void queryAabb(const hkAabb&, hkArray<unsigned int>&) const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x0092B1F0 XB1.2.1 ? PC1.2 F0x00783520 PC1.1 F0x00817D20 PC1.0 F0x00817CD0 XB1.0 ?.
    virtual void getAabb(const hkTransform&, float, hkAabb&) const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x009144C0 XB1.2.1 0x828321B0 PC1.2 0x0076C7D0 PC1.1 0x008062A0 PC1.0 0x00806180 XB1.0 ?.
    virtual hkBool castRay(const hkShapeRayCastInput&, hkShapeRayCastOutput&) const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x009145A0 XB1.2.1 0x828322C0 PC1.2 0x0076C8B0 PC1.1 0x00806380 PC1.0 0x00806260 XB1.0 ?.
    virtual void castRayWithCollector(const hkShapeRayCastInput&, const hkCdBody&, hkRayHitCollector&) const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00914390 XB1.2.1 ? PC1.2 0x0076C6A0 PC1.1 F0x00806170 PC1.0 F0x00806050 XB1.0 ?.
    virtual hkShapeType getType() const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    const hkMoppCode* getMoppCode() const;
    // Name src: OR PDB; exe hkMoppBvTreeShape vtable slot 1.
    // FUNCTION PC1.2.1 0x00914660 XB1.2.1 0x828323C8 PC1.2 0x0076C970 PC1.1 0x00806440 PC1.0 0x00806320 XB1.0 ?.
    virtual void calcStatistics(hkStatisticsCollector*) const;
protected:
    const hkMoppCode* m_code;  // +0x10. Name src: OR PDB
};

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline const hkMoppCode* hkMoppBvTreeShape::getMoppCode() const { return m_code; }


#endif
