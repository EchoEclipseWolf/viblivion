// File src: OR PDB (W:/Altar/Oblivion/Sources/Havok/sdk/include/physics/hkcollide/collector/pointcollector/hkClosestCdPointCollector.h).
#ifndef HK_SDK_PHYSICS_HKCOLLIDE_COLLECTOR_POINTCOLLECTOR_HKCLOSESTCDPOINTCOLLECTOR_H
#define HK_SDK_PHYSICS_HKCOLLIDE_COLLECTOR_POINTCOLLECTOR_HKCLOSESTCDPOINTCOLLECTOR_H
#include <hkbase/hkBase.h>
#include <hkmath/hkMath.h>
#include <hkcollide/agent/hkCdPointCollector.h>
#include <hkcollide/collector/pointcollector/hkRootCdPoint.h>
struct hkCdPoint;
class hkContactPoint;

// Type location src: OR PDB.
// CLASS hkClosestCdPointCollector. Name src: TDU PDB
class hkClosestCdPointCollector : public hkCdPointCollector
{
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    hkClosestCdPointCollector();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void reset();
    // Name src: inferred.
    // FUNCTION PC1.2.1 - XB1.2.1 ? PC1.2 - PC1.1 0x00719800 PC1.0 0x0071AA20 XB1.0 ?.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    virtual ~hkClosestCdPointCollector();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    hkBool hasHit() const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    const hkContactPoint& getHitContact() const;
protected:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008CF120 XB1.2.1 0x827E4FB0 PC1.2 0x007273F0 PC1.1 0x007A3050 PC1.0 0x007A31B0 XB1.0 ?.
    virtual void addCdPoint(const hkCdPoint&);
    hkRootCdPoint m_hitPoint;  // +0x10. Name src: OR PDB
};


#include <hkcollide/collector/pointcollector/hkClosestCdPointCollector.inl>

#endif
