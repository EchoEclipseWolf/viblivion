// File src: OR PDB (W:/Altar/Oblivion/Sources/Havok/sdk/include/physics/hkcollide/collector/pointcollector/hkAllCdPointCollector.h).
#ifndef HK_SDK_PHYSICS_HKCOLLIDE_COLLECTOR_POINTCOLLECTOR_HKALLCDPOINTCOLLECTOR_H
#define HK_SDK_PHYSICS_HKCOLLIDE_COLLECTOR_POINTCOLLECTOR_HKALLCDPOINTCOLLECTOR_H
#include <hkbase/hkBase.h>
#include <hkmath/hkMath.h>
#include <hkcollide/agent/hkCdPointCollector.h>
#include <hkcollide/collector/pointcollector/hkRootCdPoint.h>
struct hkCdPoint;

// Type location src: TDU PDB.
// CLASS hkAllCdPointCollector. Name src: TDU PDB
class hkAllCdPointCollector : public hkCdPointCollector
{
	friend class DecalCaster;
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE hkAllCdPointCollector();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE void reset();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    virtual ~hkAllCdPointCollector() {}
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE hkArray<hkRootCdPoint>& getHits() { return m_hits; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE const hkArray<hkRootCdPoint>& getHits() const { return m_hits; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE hkBool hasHit() const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008AF890 XB1.2.1 0x827B8608 PC1.2 0x00707CE0 PC1.1 0x007571C0 PC1.0 0x007571E0 XB1.0 ?.
    void sortHits();
protected:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008AF6D0 XB1.2.1 0x827B8398 PC1.2 0x00707B20 PC1.1 0x00757000 PC1.0 0x00757020 XB1.0 ?.
    virtual void addCdPoint(const hkCdPoint&);
    hkInplaceArray<hkRootCdPoint,8> m_hits;  // +0x10. Name src: OR PDB
};


// FUNCTION PC1.2.1 0x00532B90 XB1.2.1 0x82286AD8 PC1.2 0x005327F0 PC1.1 0x00527510 PC1.0 0x00527A20 XB1.0 ?.

#include <hkcollide/collector/pointcollector/hkAllCdPointCollector.inl>

#endif
