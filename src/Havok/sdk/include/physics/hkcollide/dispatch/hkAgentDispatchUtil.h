// File src: inferred.
#ifndef HK_COLLIDE2_AGENT_DISPATCH_UTIL_H
#define HK_COLLIDE2_AGENT_DISPATCH_UTIL_H

#include <hkbase/htl/hkAlgorithm.h>
#include <hkbase/memory/hkLocalArray.h>
#include <hkcollide/agent/hkCdBody.h>
#include <hkcollide/agent/hkCollisionInput.h>
#include <hkcollide/agent/null/hkNullAgent.h>
#include <hkcollide/dispatch/hkCollisionDispatcher.h>

class hkContactMgr;

/* Updates a key-sorted list of agent entries against a new list of hit keys. */
// Type location src: TH1 PDB.
template<typename KEY, typename ENTRY, typename HELPER>
class hkAgentDispatchUtil
{
	public:
		static HK_FORCE_INLINE void HK_CALL update(hkArray<ENTRY>& entries, hkArray<KEY>& keys, const hkCdBody& cA, const hkCdBody& cB, const hkCollisionInput& input, hkContactMgr* mgr, HELPER& helper);
		static HK_FORCE_INLINE void HK_CALL fastUpdate(hkArray<ENTRY>& entries, hkArray<KEY>& keys, const hkCdBody& cA, const hkCdBody& cB, const hkCollisionInput& input, hkContactMgr* mgr, HELPER& helper);
};

#include <hkcollide/agent/hkShapeCollectionFilter.h>
#include <hkcollide/agent/util/hkAgentDispatchUtil.inl>

#endif
