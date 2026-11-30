// File src: OR PDB (W:/Altar/Oblivion/Sources/Havok/sdk/include/physics/hkcollide/collector/pointcollector/hkSimpleClosestContactCollector.h).
#ifndef HK_SDK_HKCOLLIDE_COLLECTOR_POINTCOLLECTOR_HKSIMPLECLOSESTCONTACTCOLLECTOR_H
#define HK_SDK_HKCOLLIDE_COLLECTOR_POINTCOLLECTOR_HKSIMPLECLOSESTCONTACTCOLLECTOR_H
#include <hkbase/hkBase.h>
#include <hkcollide/agent/hkCdPointCollector.h>
#include <hkmath/basetypes/hkContactPoint.h>
#include <hkmath/hkMath.h>
struct hkCdPoint;

// Type location src: TDU PDB.
class hkSimpleClosestContactCollector : public hkCdPointCollector
{
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE hkSimpleClosestContactCollector();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE void reset();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE hkBool hasHit() const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE const hkContactPoint& getHitContact() const;
    // FUNCTION PC1.2.1 F0x008F6600 XB1.2.1 ? PC1.2 F0x0074E800 PC1.1 F0x007F3E30 PC1.0 F0x00526D50 XB1.0 ?.
    virtual ~hkSimpleClosestContactCollector() {}
protected:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0093FB00 XB1.2.1 ? PC1.2 0x00797E30 PC1.1 0x00832A30 PC1.0 0x008329B0 XB1.0 ?.
    virtual void addCdPoint(const hkCdPoint&);
    hkBool m_hasHit;  // x64 +0x10. Name src: OR PDB
    hkContactPoint m_hitPoint;  // x64 +0x20. Name src: OR PDB
};

#include <hkcollide/collector/pointcollector/hkSimpleClosestContactCollector.inl>

#endif
