// File src: OR PDB (W:/Altar/Oblivion/Sources/Havok/sdk/include/physics/hkcollide/dispatch/hkCollisionDispatcher.inl).

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
HK_FORCE_INLINE hkCollisionDispatcher::GetClosestPointsFunc hkCollisionDispatcher::getGetClosestPointsFunc(hkShapeType typeA, hkShapeType typeB) const
{
    int idx = m_agent2Types[typeA][typeB];
    return m_agent2Func[idx].m_getClosestPointFunc;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
HK_FORCE_INLINE hkCollisionDispatcher::GetPenetrationsFunc hkCollisionDispatcher::getGetPenetrationsFunc(hkShapeType typeA, hkShapeType typeB) const
{
    int idx = m_agent2Types[typeA][typeB];
    return m_agent2Func[idx].m_getPenetrationsFunc;
}
