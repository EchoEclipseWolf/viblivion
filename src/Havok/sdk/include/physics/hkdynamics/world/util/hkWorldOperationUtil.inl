// File src: OR PDB (W:/Altar/Oblivion/Sources/Havok/sdk/include/physics/hkdynamics/world/util/hkWorldOperationUtil.inl).
// Name src: TDU PDB; body: 5.1 hkpWorldOperationUtil.inl. Forced inline: exe inlines it in hkWorldOperationQueue::executeAllPending (0x8D8BF0).
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
HK_FORCE_INLINE void HK_CALL hkWorldOperationUtil::mergeIslandsIfNeeded(hkEntity* entityA, hkEntity* entityB)
{
    if (!entityA->m_fixed && !entityB->m_fixed && entityA->getSimulationIsland() != entityB->getSimulationIsland())
    {
        hkWorldOperationUtil::mergeIslands(entityA->m_world, entityA, entityB);
    }
}
