// File src: OR PDB (W:/Altar/Oblivion/Sources/Havok/sdk/include/physics/hkinternal/collide/broadphase/hkBroadPhase.h).
#ifndef HK_SDK_PHYSICS_HKINTERNAL_COLLIDE_BROADPHASE_HKBROADPHASE_H
#define HK_SDK_PHYSICS_HKINTERNAL_COLLIDE_BROADPHASE_HKBROADPHASE_H
#include <hkbase/hkBase.h>
#include <hkmath/hkMath.h>
#include <hkmath/linear/hkVector4Util.h>
class hkBroadPhaseCastCollector;
class hkBroadPhaseHandle;
class hkBroadPhaseHandlePair;

// Type location src: TDU PDB.
// CLASS hkBroadPhase. Name src: TDU PDB
class hkBroadPhase : public hkReferencedObject
{
public:
	// 32 bytes, x/y/z sweep values widened to dwords. Name src: TH1 PDB.
	// Type location src: inferred.
	struct hkBpAabb
	{
		hkUint32 m_min[4];  // Name src: inferred
		hkUint32 m_max[4];  // Name src: inferred
	};
	// Name src: TH1 PDB.
	typedef hkBroadPhase* (HK_CALL *createBroadPhaseFunc)(const hkVector4& worldMin, const hkVector4& worldMax, int numMarkers);
	static createBroadPhaseFunc m_defaultCreationFunction;
    // Type location src: inferred.
    struct hkCastRayInput
    {
    public:
        hkCastRayInput(const hkBroadPhase::hkCastRayInput&);
        // Name src: TDU PDB.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        hkCastRayInput() {}
        hkBroadPhase::hkCastRayInput& operator=(const hkBroadPhase::hkCastRayInput&);
        hkVector4 m_from;  // +0x0. Name src: OR PDB
        int m_numCasts;  // +0x10. Name src: OR PDB
        const hkVector4* m_toBase;  // +0x14. Name src: OR PDB
        int m_toStriding;  // +0x18. Name src: OR PDB
        const char* m_aabbCacheInfo;  // +0x1C. Name src: OR PDB
    };
    // Type location src: inferred.
    struct hkCastAabbInput
    {
    public:
        hkCastAabbInput(const hkBroadPhase::hkCastAabbInput&);
        hkCastAabbInput();
        hkBroadPhase::hkCastAabbInput& operator=(const hkBroadPhase::hkCastAabbInput&);
        hkVector4 m_from;  // +0x0. Name src: OR PDB
        hkVector4 m_to;  // +0x10. Name src: OR PDB
        hkVector4 m_halfExtents;  // +0x20. Name src: OR PDB
        const char* m_aabbCacheInfo;  // +0x30. Name src: OR PDB
    };
    HK_DECLARE_CLASS_ALLOCATOR(HK_MEMORY_CLASS_BROAD_PHASE)
    virtual void addObject(hkBroadPhaseHandle*, const hkAabb&, hkArray<hkBroadPhaseHandlePair>&) = 0;
    virtual void addObjectBatch(hkArray<hkBroadPhaseHandle*>&, hkArray<hkAabb>&, hkArray<hkBroadPhaseHandlePair>&) = 0;
    virtual void removeObject(hkBroadPhaseHandle*, hkArray<hkBroadPhaseHandlePair>&) = 0;
    virtual void removeObjectBatch(hkArray<hkBroadPhaseHandle*>&, hkArray<hkBroadPhaseHandlePair>&) = 0;
    virtual void updateAabbs(hkBroadPhaseHandle**, const hkAabb*, int, hkArray<hkBroadPhaseHandlePair>&, hkArray<hkBroadPhaseHandlePair>&) = 0;
    virtual void defragment() = 0;
    virtual void getAllAabbs(hkArray<hkAabb>&) = 0;
    virtual void getAabb(hkBroadPhaseHandle*, hkAabb&) const = 0;
    virtual void querySingleAabb(const hkAabb&, hkArray<hkBroadPhaseHandlePair>&) const = 0;
    virtual void reQuerySingleObject(hkBroadPhaseHandle*, hkArray<hkBroadPhaseHandlePair>&) const = 0;
    virtual void shiftAllObjects(const hkVector4&, hkVector4&, hkArray<hkBroadPhaseHandle*>&) = 0;
    virtual void shiftBroadPhase(const hkVector4&, hkVector4&, hkArray<hkBroadPhaseHandle*>&) = 0;
    virtual void castRay(const hkBroadPhase::hkCastRayInput&, hkBroadPhaseCastCollector*, int) const = 0;
    virtual int getAabbCacheSize() = 0;
    virtual void calcAabbCache(const hkAabb&, char*) = 0;
    virtual void castAabb(const hkBroadPhase::hkCastAabbInput&, hkBroadPhaseCastCollector&) const = 0;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    hkBroadPhase() {}
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    virtual ~hkBroadPhase() {}
};


#endif
