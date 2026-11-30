// File src: TDU PDB (/build/code/hkxbox360_physicsonly/obj/xenon-net_7-1/havok_2_client/release/hkinternal/hk3AxisSweep.obj).
#ifndef HK_SDK_PHYSICS_HKINTERNAL_COLLIDE_BROADPHASE_HK3AXISSWEEP_HK3AXISSWEEP_H
#define HK_SDK_PHYSICS_HKINTERNAL_COLLIDE_BROADPHASE_HK3AXISSWEEP_HK3AXISSWEEP_H
#include <hkbase/hkBase.h>
#include <hkmath/hkMath.h>
#include <hkbase/memory/hkLocalBuffer.h>
#include <hkinternal/collide/broadphase/hkBroadPhase.h>
#include <hkinternal/collide/broadphase/hkBroadPhaseHandlePair.h>

class hkAabb;
class hkStatisticsCollector;

// Type location src: TDU PDB.
// CLASS hk3AxisSweep. Name src: Godfather PDB
class hk3AxisSweep : public hkBroadPhase
{
public:
	class hkBpMarker;

	// Type location src: inferred.
	class hkBpEndPoint
	{
	public:
		// Name src: TDU PDB.
		// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
		HK_FORCE_INLINE int isMaxPoint() const { return m_value & 1; }
		// Name src: TDU PDB.
		// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
		HK_FORCE_INLINE hkBool operator<(const hkBpEndPoint& other) const { return m_value < other.m_value; }
		hkUint16 m_value;  // +0x0 (bit 0 set = max point). Name src: inferred
		hkUint16 m_nodeIndex;  // +0x2. Name src: inferred
	};

	// Name src: TH1 PDB.
	// Type location src: inferred.
	struct ValueIntPair
	{
		// Name src: TDU PDB.
		// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
		HK_FORCE_INLINE hkBool operator<(const ValueIntPair& other) const { return m_value < other.m_value; }
		hkUint16 m_value;  // +0x0. Name src: FNV PDB
		hkUint16 m_oldIndex;  // +0x2. Name src: FNV PDB
	};

	// Type location src: inferred.
	class hkBpNode
	{
	public:
		// Byte offsets of min_x, max_x, min_y, max_y, min_z, max_z.
		static const int s_memberOffsets[];
		// Name src: TDU PDB.
		// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
		HK_FORCE_INLINE hkUint16& getMin(int axis) { return *hkAddByteOffset(reinterpret_cast<hkUint16*>(this), s_memberOffsets[axis * 2]); }
		// Name src: TDU PDB.
		// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
		HK_FORCE_INLINE hkUint16& getMax(int axis) { return *hkAddByteOffset(reinterpret_cast<hkUint16*>(this), s_memberOffsets[axis * 2 + 1]); }
		// Name src: TDU PDB.
		// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
		HK_FORCE_INLINE int isMarker() const { return int(m_handle) & 1; }
		// Name src: TDU PDB.
		// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
		HK_FORCE_INLINE hkBpMarker& getMarker(hkBpMarker* markers) const { return *hkAddByteOffset(markers, hkUlong(m_handle) & ~1u); }
		// Name src: inferred.
		// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
		HK_FORCE_INLINE hkUint32 getYZOverlapBits(const hkBpNode& other) const
		{
			const hkUint32* a = reinterpret_cast<const hkUint32*>(this);
			const hkUint32* b = reinterpret_cast<const hkUint32*>(&other);
			return (b[1] - a[0]) | (a[1] - b[0]);
		}
		// Name src: inferred.
		// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
		HK_FORCE_INLINE hkUint16 getXZOverlapBits(const hkBpNode& other) const
		{
			return hkUint16(max_z - other.min_z) | hkUint16(max_x - other.min_x) |
			       hkUint16(other.max_x - min_x) | hkUint16(other.max_z - min_z);
		}
		// Name src: inferred.
		// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
		HK_FORCE_INLINE hkUint16 getXYOverlapBits(const hkBpNode& other) const
		{
			return hkUint16(other.max_y - min_y) | hkUint16(max_x - other.min_x) |
			       hkUint16(other.max_x - min_x) | hkUint16(max_y - other.min_y);
		}
		/* the y / z intervals are disjoint when one of the packed (y, z) differences is negative */
		// Name src: TDU PDB.
		// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
		HK_FORCE_INLINE hkUint32 yzDisjoint(const hkBpNode& other) const
		{
			return getYZOverlapBits(other) & 0x80008000;
		}
		/* the x / z (xzDisjoint) or x / y (xyDisjoint) intervals are disjoint when one of the differences is negative */
		// Name src: TDU PDB.
		// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
		HK_FORCE_INLINE int xzDisjoint(const hkBpNode& other) const { return getXZOverlapBits(other) & 0x8000; }
		// Name src: TDU PDB.
		// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
		HK_FORCE_INLINE int xyDisjoint(const hkBpNode& other) const { return getXYOverlapBits(other) & 0x8000; }
		hkUint16 min_y;  // +0x0. Name src: inferred
		hkUint16 min_z;  // +0x2. Name src: inferred
		hkUint16 max_y;  // +0x4. Name src: inferred
		hkUint16 max_z;  // +0x6. Name src: inferred
		hkUint16 min_x;  // +0x8. Name src: inferred
		hkUint16 max_x;  // +0xA. Name src: inferred
		hkBroadPhaseHandle* m_handle;  // +0xC (marker nodes store a tagged marker byte offset). Name src: inferred
	};

	// Type location src: inferred.
	class hkBpMarker
	{
	public:
		hkUint16 m_nodeIndex;  // +0x0. Name src: inferred
		hkUint16 m_value;  // +0x2. Name src: inferred
		hkArray<hkUint16> m_overlappingObjects;  // +0x4. Name src: inferred
	};

	// Type location src: inferred.
	class hkBpAxis
	{
	public:
		// Name src: OR PDB.
		// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
		HK_FORCE_INLINE hkBpAxis() {}
		// Name src: OR PDB.
		// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
		HK_FORCE_INLINE hkBpAxis(hkBpEndPoint* endPoints, int capacity) : m_endPoints(endPoints, 0, capacity) {}
		// Name src: OR PDB.
		// FUNCTION PC1.2.1 0x008E0E30 XB1.2.1 ? PC1.2 0x007390D0 PC1.1 0x007C9230 PC1.0 0x007C9220 XB1.0 ?.
		void remove(int minPosition, int maxPosition);
		// Name src: OR PDB.
		// FUNCTION PC1.2.1 0x008E0C30 XB1.2.1 ? PC1.2 0x00738ED0 PC1.1 0x007C9030 PC1.0 0x007C9020 XB1.0 ?.
		const hkBpEndPoint* find(const hkBpEndPoint* start, const hkBpEndPoint* end, hkUint16 value) const;
		// Name src: OR PDB.
		// FUNCTION PC1.2.1 0x008E1440 XB1.2.1 0x827FA110 PC1.2 0x007396E0 PC1.1 0x007C98C0 PC1.0 0x007C98B0 XB1.0 ?.
		void insert(hkBpNode* nodes, int nodeIndex, hkUint16 minPosition, hkUint16 maxPosition, hkUint16& minInsertPositionOut, hkUint16& maxInsertPositionOut);
		// Name src: TDU PDB.
		// FUNCTION PC1.2.1 0x008E13A0 XB1.2.1 0x827FA030 PC1.2 0x00739640 PC1.1 0x007C9820 PC1.0 0x007C9810 XB1.0 ?.
		void removeBatch(hkBpNode* nodes, int axisIndex, const hkFixedArray<int>& newIndices);
		// Name src: OR PDB.
		// FUNCTION PC1.2.1 0x008E0C90 XB1.2.1 0x827F96D8 PC1.2 0x00738F30 PC1.1 0x007C9090 PC1.0 0x007C9080 XB1.0 ?.
		void mergeBatch(hkBpNode* nodes, int numOld, int numNew, int axisIndex, hkBpEndPoint* temp);
		hkArray<hkBpEndPoint> m_endPoints;  // +0x0. Name src: inferred
	};

	hk3AxisSweep();
	// Name src: OR PDB.
	// FUNCTION PC1.2.1 0x008E4730 XB1.2.1 0x827FDC00 PC1.2 0x0073C9D0 PC1.1 0x007CCBB0 PC1.0 0x007CCBA0 XB1.0 ?.
	hk3AxisSweep(const hkVector4& worldMin, const hkVector4& worldMax, int numMarkers);
	// FUNCTION PC1.2.1 0x008E5050 XB1.2.1 0x827FE7B8 PC1.2 0x0073D2F0 PC1.1 0x007CD4D0 PC1.0 0x007CD4C0 XB1.0 ?.
	virtual ~hk3AxisSweep() throw();
	// Name src: OR PDB.
	// FUNCTION PC1.2.1 0x008E3960 XB1.2.1 0x827FCC20 PC1.2 0x0073BC00 PC1.1 0x007CBDE0 PC1.0 0x007CBDD0 XB1.0 ?.
	virtual void calcStatistics(hkStatisticsCollector* collector) const;
	// Name src: OR PDB.
	// FUNCTION PC1.2.1 0x008E1040 XB1.2.1 0x827F9B88 PC1.2 0x007392E0 PC1.1 0x007C9440 PC1.0 0x007C9430 XB1.0 ?.
	virtual int getAabbCacheSize();
	// Name src: OR PDB.
	// FUNCTION PC1.2.1 0x008E1660 XB1.2.1 0x827FA400 PC1.2 0x00739900 PC1.1 0x007C9AE0 PC1.0 0x007C9AD0 XB1.0 ?.
	virtual void addObject(hkBroadPhaseHandle* object, const hkAabb& aabb, hkArray<hkBroadPhaseHandlePair>& newPairsOut);
	// Name src: OR PDB.
	// FUNCTION PC1.2.1 0x008E19C0 XB1.2.1 0x827FA778 PC1.2 0x00739C60 PC1.1 0x007C9E40 PC1.0 0x007C9E30 XB1.0 ?.
	virtual void removeObject(hkBroadPhaseHandle* object, hkArray<hkBroadPhaseHandlePair>& delPairsOut);
	// Name src: OR PDB.
	// FUNCTION PC1.2.1 0x008E5630 XB1.2.1 0x827FEDF0 PC1.2 0x0073D8D0 PC1.1 0x007CDAB0 PC1.0 0x007CDAA0 XB1.0 ?.
	virtual void removeObjectBatch(hkArray<hkBroadPhaseHandle*>& removeObjectList, hkArray<hkBroadPhaseHandlePair>& delPairsOut);
	// Name src: OR PDB.
	// FUNCTION PC1.2.1 0x008E5130 XB1.2.1 0x827FE8A0 PC1.2 0x0073D3D0 PC1.1 0x007CD5B0 PC1.0 0x007CD5A0 XB1.0 ?.
	virtual void addObjectBatch(hkArray<hkBroadPhaseHandle*>& addObjectList, hkArray<hkAabb>& addAabbList, hkArray<hkBroadPhaseHandlePair>& newPairs);
	// Name src: TDU PDB.
	// FUNCTION PC1.2.1 0x008E4590 XB1.2.1 0x827FDA78 PC1.2 0x0073C830 PC1.1 0x007CCA10 PC1.0 0x007CCA00 XB1.0 ?.
	virtual void updateAabbs(hkBroadPhaseHandle** objects, const hkAabb* aabbs, int numObjects, hkArray<hkBroadPhaseHandlePair>& newPairs, hkArray<hkBroadPhaseHandlePair>& delPairs);
	// Name src: OR PDB.
	// FUNCTION PC1.2.1 0x008E1E20 XB1.2.1 0x827FACB0 PC1.2 0x0073A0C0 PC1.1 0x007CA2A0 PC1.0 0x007CA290 XB1.0 ?.
	virtual void querySingleAabb(const hkAabb& aabb, hkArray<hkBroadPhaseHandlePair>& pairsOut) const;
	// Name src: OR PDB.
	// FUNCTION PC1.2.1 0x008E14E0 XB1.2.1 0x827FA248 PC1.2 0x00739780 PC1.1 0x007C9960 PC1.0 0x007C9950 XB1.0 ?.
	virtual void reQuerySingleObject(hkBroadPhaseHandle* object, hkArray<hkBroadPhaseHandlePair>& pairsOut) const;
	// Name src: OR PDB.
	// FUNCTION PC1.2.1 0x008E5950 XB1.2.1 0x827FF1C8 PC1.2 0x0073DBF0 PC1.1 0x007CDDD0 PC1.0 0x007CDDC0 XB1.0 ?.
	virtual void calcAabbCache(const hkAabb& aabb, char* aabbCacheOut);
	// Name src: OR PDB.
	// FUNCTION PC1.2.1 0x008E24A0 XB1.2.1 0x827FB448 PC1.2 0x0073A740 PC1.1 0x007CA920 PC1.0 0x007CA910 XB1.0 ?.
	virtual void castRay(const hkCastRayInput& input, hkBroadPhaseCastCollector* collectorBase, int collectorStriding) const;
	// Name src: OR PDB.
	// FUNCTION PC1.2.1 0x008E2F20 XB1.2.1 0x827FC050 PC1.2 0x0073B1C0 PC1.1 0x007CB3A0 PC1.0 0x007CB390 XB1.0 ?.
	virtual void castAabb(const hkCastAabbInput& input, hkBroadPhaseCastCollector& collector) const;
	// Name src: OR PDB.
	// FUNCTION PC1.2.1 0x008E1E00 XB1.2.1 0x827FAC98 PC1.2 0x0073A0A0 PC1.1 0x007CA280 PC1.0 0x007CA270 XB1.0 ?.
	virtual void getAabb(hkBroadPhaseHandle* handle, hkAabb& aabbOut) const;
	virtual void defragment();
	// Name src: OR PDB.
	// FUNCTION PC1.2.1 0x008E1D90 XB1.2.1 0x827FAC08 PC1.2 0x0073A030 PC1.1 0x007CA210 PC1.0 0x007CA200 XB1.0 ?.
	virtual void getAllAabbs(hkArray<hkAabb>& allAabbs);

	// Name src: OR PDB.
	// FUNCTION PC1.2.1 0x008E3A90 XB1.2.1 0x827FCE08 PC1.2 0x0073BD30 PC1.1 0x007CBF10 PC1.0 0x007CBF00 XB1.0 ?.
	virtual void shiftAllObjects(const hkVector4& shift, hkVector4& effectiveShift, hkArray<hkBroadPhaseHandle*>& objects);
	// Name src: OR PDB.
	// FUNCTION PC1.2.1 0x008E1160 XB1.2.1 0x827F9610 PC1.2 0x00739400 PC1.1 0x007C9560 PC1.0 0x007C9550 XB1.0 ?.
	virtual void shiftBroadPhase(const hkVector4& shift, hkVector4& effectiveShift, hkArray<hkBroadPhaseHandle*>& objects);  /* slot 13 */

	// Name src: TDU PDB.
	// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
	static HK_FORCE_INLINE void HK_FAST_CALL beginOverlap(hkBpNode& a, hkBpNode& b, hkArray<hkBroadPhaseHandlePair>& newPairs)
	{
		hkBroadPhaseHandlePair& pair = newPairs.expandOne();
		pair.m_a = a.m_handle;
		pair.m_b = b.m_handle;
	}
	// Name src: TDU PDB.
	// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
	static HK_FORCE_INLINE void HK_FAST_CALL endOverlap(hkBpNode& a, hkBpNode& b, hkArray<hkBroadPhaseHandlePair>& deletedPairs)
	{
		hkBroadPhaseHandlePair& pair = deletedPairs.expandOne();
		pair.m_a = a.m_handle;
		pair.m_b = b.m_handle;
	}
	// Name src: OR PDB.
	// FUNCTION PC1.2.1 0x008E1280 XB1.2.1 ? PC1.2 0x00739520 PC1.1 0x007C9700 PC1.0 0x007C96F0 XB1.0 ?.
	static void HK_FAST_CALL beginOverlapCheckMarker(hkBpMarker* markers, hkBpNode& a, int nodeIndexA, hkBpNode& b, hkArray<hkBroadPhaseHandlePair>& newPairs);
	// Name src: OR PDB.
	// FUNCTION PC1.2.1 0x008E1310 XB1.2.1 ? PC1.2 0x007395B0 PC1.1 0x007C9790 PC1.0 0x007C9780 XB1.0 ?.
	static void HK_FAST_CALL endOverlapCheckMarker(hkBpMarker* markers, hkBpNode& a, int nodeIndexA, hkBpNode& b, hkArray<hkBroadPhaseHandlePair>& deletedPairs);

protected:
	// Name src: OR PDB.
	// FUNCTION PC1.2.1 0x008E0A30 XB1.2.1 0x827F9218 PC1.2 0x00738CD0 PC1.1 0x007C8E30 PC1.0 0x007C8E20 XB1.0 ?.
	void updateNodesAfterInsert(hkBpNode* nodes, int numNodes, hkBpNode& newNode);
	// Name src: OR PDB.
	// FUNCTION PC1.2.1 0x008E0B30 XB1.2.1 0x827F9418 PC1.2 0x00738DD0 PC1.1 0x007C8F30 PC1.0 0x007C8F20 XB1.0 ?.
	void updateNodesAfterDelete(hkBpNode* nodes, int numNodes, hkBpNode& oldNode);
	// Name src: OR PDB.
	// FUNCTION PC1.2.1 0x008E1060 XB1.2.1 0x827F9BA0 PC1.2 0x00739300 PC1.1 0x007C9460 PC1.0 0x007C9450 XB1.0 ?.
	void getAabbFromNode(const hkBpNode& node, hkAabb& aabbOut) const;
	// Name src: TDU PDB.
	// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
	HK_FORCE_INLINE void addNodePair(const hkBpNode* other, const hkBpNode* node, hkArray<hkBroadPhaseHandlePair>& pairsOut, hkBool addMode) const;
	// Name src: Havok.
	// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
	HK_FORCE_INLINE void calcAabbCacheInternal(const hkArray<const hkBpNode*>& overlaps, char* aabbCacheOut);
	// Type location src: inferred.
	enum hkBpQuerySingleType { HK_BP_REPORT_HANDLES, HK_BP_REPORT_NODES };
	// Name src: TDU PDB.
	// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
	HK_FORCE_INLINE void querySingleAabbSub(hkBroadPhaseHandle* object, const hkUint32* bits, hkBpNode& query, hkBpQuerySingleType type, hkArray<hkBroadPhaseHandlePair>* pairsOut, hkArray<const hkBpNode*>* nodesOut) const;
	// Name src: TDU PDB.
	// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
	HK_FORCE_INLINE void _querySingleAabb(const hkAabb& aabb, hkBpQuerySingleType type, hkArray<hkBroadPhaseHandlePair>* pairsOut, hkArray<const hkBpNode*>* nodesOut) const;
	// Name src: Stonewall PDB.
	// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
	HK_FORCE_INLINE void querySingleAabbAddObject(hkBroadPhaseHandle* object, int nodeIndex, const hkUint32* bits, hkBpNode& node, hkArray<hkBroadPhaseHandlePair>& newPairsOut) const;
	// Name src: TDU PDB.
	// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
	HK_FORCE_INLINE void querySingleAabbRemoveObject(hkBroadPhaseHandle* object, int nodeIndex, const hkUint32* bits, hkBpNode& node, hkArray<hkBroadPhaseHandlePair>& delPairsOut) const;
	// Name src: OR PDB.
	// FUNCTION PC1.2.1 0x008E4BC0 XB1.2.1 0x827FE208 PC1.2 0x0073CE60 PC1.1 0x007CD040 PC1.0 0x007CD030 XB1.0 ?.
	void queryBatchAabbSub(hkUint32* bitField, hkArray<hkBroadPhaseHandlePair>& pairsOut, hkBool addMode) const;
	// Name src: OR PDB.
	// FUNCTION PC1.2.1 0x008E0E90 XB1.2.1 0x827F99A8 PC1.2 0x00739130 PC1.1 0x007C9290 PC1.0 0x007C9280 XB1.0 ?.
	void setBitsBasedOnXInterval(int numNodes, int xValue, const hkBpNode& queryNode, hkUint16 queryNodeIndex, hkUint32* bitsOut) const;
	// Name src: TDU PDB.
	// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
	HK_FORCE_INLINE void convertAabbToInt(const hkAabb& aabb, hkBpAabb& aabbOut) const;
	// Name src: TDU PDB.
	// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
	HK_FORCE_INLINE void convertVectorToInt(const hkVector4& vec, hkUint32* intsOut) const;

public:
	// Name src: TH1 PDB.
	HK_ALIGN16(static hkReal MaxVal[4]);

public:
	hkVector4 m_offsetLow;	// +0x10 (Name src: Havok 5)
	hkVector4 m_offsetHigh;	// +0x20 (= m_offsetLow + 1 / m_scale). Name src: inferred
	hkVector4 m_scale;  // +0x30. Name src: inferred
	hkArray<hkBpNode> m_nodes;	// +0x40. Name src: inferred
	hkBpAxis m_axis[3];  // +0x4c. , +0x58, +0x64. Name src: inferred
	int m_numMarkers;	// +0x70. Name src: inferred
	int m_ld2NumMarkers;	// +0x74. Name src: inferred
	hkBpMarker* m_markers;	// +0x78. Name src: inferred
	hkReal m_intToFloatFloorCorrection;  // +0x7C
};


/* the default 16-bit sweep-and-prune factory (hkBroadPhase::m_defaultCreationFunction) */
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008E5020 XB1.2.1 0x827FE760 PC1.2 0x0073D2C0 PC1.1 0x007CD4A0 PC1.0 0x007CD490 XB1.0 ?.
hkBroadPhase* HK_CALL hk3AxisSweep16CreateBroadPhase(const hkVector4& worldMin, const hkVector4& worldMax, int numMarkers);

#endif
