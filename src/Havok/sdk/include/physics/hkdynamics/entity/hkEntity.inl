// File src: OR PDB (W:/Altar/Oblivion/Sources/Havok/sdk/include/physics/hkdynamics/entity/hkEntity.inl).
#include <hkdynamics/constraint/hkConstraintInstance.h>

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
HK_FORCE_INLINE int hkEntity::getNumConstraints() const
{
    return m_constraintsMaster.getSize() + m_constraintsSlave.getSize();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
HK_FORCE_INLINE const hkConstraintInstance* hkEntity::getConstraint(int i) const
{
    if (i < m_constraintsMaster.getSize())
    {
        return m_constraintsMaster[i].m_constraint;
    }
    return m_constraintsSlave[i - m_constraintsMaster.getSize()];
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline hkBool hkEntity::isFixed() const
{
    return m_fixed;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline hkLinkedCollidable* hkEntity::getLinkedCollidable()
{
    return const_cast<hkLinkedCollidable*>(&m_collidable);
}
