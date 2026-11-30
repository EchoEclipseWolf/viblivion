// File src: OR PDB (W:/Altar/Oblivion/Sources/Havok/sdk/include/physics/hkdynamics/phantom/hkPhantom.inl).

/* owner of a root collidable when it is a hkPhantom (broad-phase type 2), else HK_NULL */
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0047DDE0 XB1.2.1 ? PC1.2 0x0047DC10 PC1.1 0x004764A0 PC1.0 0x00476580 XB1.0 ?.
inline hkPhantom* HK_CALL hkGetPhantom(const hkCollidable* collidable)
{
    if (collidable->getType() == 2)
    {
        return static_cast<hkPhantom*>(collidable->getOwner());
    }
    return HK_NULL;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0088D780 XB1.2.1 0x82795D18 PC1.2 0x006E5BB0 PC1.1 0x00704D90 PC1.0 0x00704FE0 XB1.0 ?.
inline hkCollidableAccept hkPhantom::fireCollidableAdded(const hkCollidable* collidable)
{
    hkCollidableAddedEvent event;
    event.m_collidable = collidable;
    event.m_phantom = this;
    event.m_collidableAccept = HK_COLLIDABLE_ACCEPT;
    for (int i = m_overlapListeners.m_size - 1; i >= 0; --i)
    {
        if (m_overlapListeners[i] != HK_NULL)
        {
            m_overlapListeners[i]->collidableAddedCallback(event);
        }
    }
    return event.m_collidableAccept;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0088D7D0 XB1.2.1 0x82795D90 PC1.2 0x006E5C00 PC1.1 0x00704DE0 PC1.0 0x00705030 XB1.0 ?.
inline void hkPhantom::fireCollidableRemoved(const hkCollidable* collidable, hkBool collidableWasAdded)
{
    hkCollidableRemovedEvent event;
    event.m_collidable = collidable;
    event.m_phantom = this;
    event.m_collidableWasAdded = collidableWasAdded;
    for (int i = m_overlapListeners.m_size - 1; i >= 0; --i)
    {
        if (m_overlapListeners[i] != HK_NULL)
        {
            m_overlapListeners[i]->collidableRemovedCallback(event);
        }
    }
}
