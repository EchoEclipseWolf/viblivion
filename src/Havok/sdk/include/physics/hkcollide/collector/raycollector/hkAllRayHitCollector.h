// File src: OR PDB (W:/Altar/Oblivion/Sources/Havok/sdk/include/physics/hkCollide/collector/raycollector/hkAllRayHitCollector.h).
#ifndef HK_SDK_PHYSICS_HKCOLLIDE_COLLECTOR_RAYCOLLECTOR_HKALLRAYHITCOLLECTOR_H
#define HK_SDK_PHYSICS_HKCOLLIDE_COLLECTOR_RAYCOLLECTOR_HKALLRAYHITCOLLECTOR_H
#include <hkbase/hkBase.h>
#include <hkmath/hkMath.h>
#include <hkcollide/shape/hkRayHitCollector.h>
#include <hkcollide/castutil/hkWorldRayCastOutput.h>
class hkCdBody;
struct hkShapeRayCastOutput;

// Type location src: OR PDB.
// CLASS hkAllRayHitCollector. Name src: TDU PDB
class hkAllRayHitCollector : public hkRayHitCollector
{
	friend class ArrowProjectile;
	friend class MagicProjectile;
	friend class PlayerCharacter;
	friend class bhkWorld;
public:
    // FUNCTION PC1.2.1 0x00538C00 XB1.2.1 ? PC1.2 0x00538C50 PC1.1 0x0052D560 PC1.0 0x0052DAF0 XB1.0 ?.
    hkAllRayHitCollector();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE void reset();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    virtual ~hkAllRayHitCollector();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE const hkArray<hkWorldRayCastOutput>& getHits() const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008B22F0 XB1.2.1 0x827BF498 PC1.2 0x0070A730 PC1.1 0x00759AE0 PC1.0 0x00759AF0 XB1.0 ?.
    void sortHits();
protected:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008B2190 XB1.2.1 0x827BF2B0 PC1.2 0x0070A5D0 PC1.1 0x00759980 PC1.0 0x00759990 XB1.0 ?.
    virtual void addRayHit(const hkCdBody&, const hkShapeRayCastOutput&);
    hkInplaceArray<hkWorldRayCastOutput,8> m_hits;  // +0x10. Name src: OR PDB
};


#include <hkcollide/collector/raycollector/hkAllRayHitCollector.inl>

#endif
