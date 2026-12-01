// File src: OR PDB (W:/Altar/Oblivion/Sources/Havok/sdk/include/physics/hkCollide/collector/raycollector/hkClosestRayHitCollector.h).
#ifndef HK_SDK_PHYSICS_HKCOLLIDE_COLLECTOR_RAYCOLLECTOR_HKCLOSESTRAYHITCOLLECTOR_H
#define HK_SDK_PHYSICS_HKCOLLIDE_COLLECTOR_RAYCOLLECTOR_HKCLOSESTRAYHITCOLLECTOR_H
#include <hkbase/hkBase.h>
#include <hkmath/hkMath.h>
#include <hkcollide/shape/hkRayHitCollector.h>
#include <hkcollide/castutil/hkWorldRayCastOutput.h>
class hkCdBody;
struct hkShapeRayCastOutput;

// Type location src: OR PDB.
// CLASS hkClosestRayHitCollector. Name src: TDU PDB
class hkClosestRayHitCollector : public hkRayHitCollector
{
	friend class bhkCharacterController;
	friend class bhkWorld;
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE hkClosestRayHitCollector();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE void reset();
    // FUNCTION PC1.2.1 F0x005359E0 XB1.2.1 ? PC1.2 F0x00535990 PC1.1 F0x007F22D0 PC1.0 F0x007F21E0 XB1.0 ?.
    virtual ~hkClosestRayHitCollector();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    hkBool hasHit() const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    const hkWorldRayCastOutput& getHit() const;
protected:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008B1AB0 XB1.2.1 0x827B6C68 PC1.2 0x00709EF0 PC1.1 0x007592A0 PC1.0 0x007592A0 XB1.0 ?.
    virtual void addRayHit(const hkCdBody&, const hkShapeRayCastOutput&);
    hkWorldRayCastOutput m_rayHit;  // +0x10. Name src: OR PDB
};


#include <hkcollide/collector/raycollector/hkClosestRayHitCollector.inl>

#endif
