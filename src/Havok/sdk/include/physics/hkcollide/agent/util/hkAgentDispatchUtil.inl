// File src: inferred.

// Name & args src: Godfather PDB. Body shape src: FNV PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
template<typename KEY, typename ENTRY, typename HELPER>
void HK_CALL hkAgentDispatchUtil<KEY, ENTRY, HELPER>::fastUpdate(hkArray<ENTRY>& entries, hkArray<KEY>& keys, const hkCdBody& cA, const hkCdBody& cB, const hkCollisionInput& input, hkContactMgr* mgr, HELPER& helper)
{
	{
		ENTRY* itr = entries.begin();
		ENTRY* end = entries.end();
		const KEY* lastHit = keys.begin();
		const KEY* endHitList = keys.end();
		for (; itr != end; itr++)
		{
			if (lastHit != endHitList && itr->m_key == *lastHit)
			{
				lastHit++;
				continue;
			}
			for (lastHit = keys.begin(); lastHit != endHitList; lastHit++)
			{
				if (itr->m_key == *lastHit)
				{
					lastHit++;
					goto hitFound;
				}
			}
			itr->m_collisionAgent->cleanup();
			entries.removeAtAndCopy(int(itr - entries.begin()));
			itr--;
			end--;
hitFound:
			;
		}
	}
	if (keys.getSize() != entries.getSize())
	{
		ENTRY* lastHit = entries.begin();
		ENTRY* end = entries.end();
		const KEY* hitItr = keys.begin();
		const KEY* endHitList = keys.end();
		for (; hitItr != endHitList; hitItr++)
		{
			if (lastHit != end && lastHit->m_key == *hitItr)
			{
				lastHit++;
				continue;
			}
			int index = int(hitItr - keys.begin());
			lastHit = entries.expandAt(index, 1);
			const hkCdBody* bodyB = helper.getBodyB(cA, input, *hitItr);
			if (input.m_filter->isCollisionEnabled(input, *helper.getBodyA(cA, input, *hitItr), *bodyB, *helper.getShapeCollectionB(), *hitItr))
				lastHit->m_collisionAgent = input.m_dispatcher->getNewCollisionAgent(*helper.getBodyA(cA, input, *hitItr), *bodyB, input, mgr);
			else
				lastHit->m_collisionAgent = hkNullAgent::getNullAgent();
			lastHit->m_key = *hitItr;
			end = entries.end();
			lastHit++;
		}
	}
}

// Name & args src: Godfather PDB. Loop shape src: FNV PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
template<typename KEY, typename ENTRY, typename HELPER>
void HK_CALL hkAgentDispatchUtil<KEY, ENTRY, HELPER>::update(hkArray<ENTRY>& entries, hkArray<KEY>& keys, const hkCdBody& cA, const hkCdBody& cB, const hkCollisionInput& input, hkContactMgr* mgr, HELPER& helper)
{
	ENTRY* p = entries.begin();
	ENTRY* pEnd = entries.end();
	const KEY* k = keys.begin();
	const KEY* keysEnd = keys.end();
	hkLocalArray<ENTRY> merged(keys.getSize());
	merged.setSize(keys.getSize());
	ENTRY* out = merged.begin();
	while (p != pEnd && k != keysEnd)
	{
		if (*k == p->m_key)
		{
			*out = *p;
			++out;
			++p;
			++k;
			continue;
		}
		if (*k < p->m_key)
		{
			const hkCdBody* bodyB = helper.getBodyB(cA, input, *k);
			if (input.m_filter->isCollisionEnabled(input, *helper.getBodyA(cA, input, *k), *bodyB, *helper.getShapeCollectionB(), *k))
				out->m_collisionAgent = input.m_dispatcher->getNewCollisionAgent(*helper.getBodyA(cA, input, *k), *bodyB, input, mgr);
			else
				out->m_collisionAgent = hkNullAgent::getNullAgent();
			out->m_key = *k;
			++out;
			++k;
			continue;
		}
		if (p->m_collisionAgent)
			p->m_collisionAgent->cleanup();
		++p;
	}
	for (; p != pEnd; ++p)
	{
		if (p->m_collisionAgent)
			p->m_collisionAgent->cleanup();
	}
	for (; k != keysEnd; ++k)
	{
		const hkCdBody* bodyB = helper.getBodyB(cA, input, *k);
		if (input.m_filter->isCollisionEnabled(input, *helper.getBodyA(cA, input, *k), *bodyB, *helper.getShapeCollectionB(), *k))
			out->m_collisionAgent = input.m_dispatcher->getNewCollisionAgent(*helper.getBodyA(cA, input, *k), *bodyB, input, mgr);
		else
			out->m_collisionAgent = hkNullAgent::getNullAgent();
		out->m_key = *k;
		++out;
	}
	entries = merged;
}
