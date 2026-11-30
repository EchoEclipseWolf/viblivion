// File src: TDU PDB (d:/eden-prog/games/testdrive/dev/libs/xenon/middleware/havok3.1.1/include/physics/hkdynamics/constraint/hkconstraintinstance.h).

#include <hkdynamics/constraint/hkConstraintData.h>
#include <hkdynamics/constraint/hkConstraintInstance.h>
#include <hkdynamics/entity/hkEntity.h>
#include <hkdynamics/entity/hkRigidBody.h>
#include <hkdynamics/world/hkWorld.h>
#include <hkdynamics/world/util/hkWorldOperationUtil.h>

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008D99A0 XB1.2.1 0x827F09A0 PC1.2 0x00731BE0 PC1.1 0x007B5430 PC1.0 0x007B5380 XB1.0 ?.
hkConstraintInstance::hkConstraintInstance(hkEntity* entityA, hkEntity* entityB, hkConstraintData* data, ConstraintPriority priority, AddReferences addReferences)
    : m_owner(HK_NULL), m_data(data), m_priority(priority), m_wantRuntime(false), m_name(HK_NULL), m_userData(0), m_internal(HK_NULL)
{
    m_entities[0] = entityA;
    m_entities[1] = entityB;
    if (addReferences == DO_ADD_REFERENCES)
    {
        entityA->addReference();
        if (m_entities[1])
        {
            m_entities[1]->addReference();
        }
        m_data->addReference();
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008D98E0 XB1.2.1 0x827F0898 PC1.2 0x00731B20 PC1.1 0x007B5370 PC1.0 0x007B52C0 XB1.0 ?.
hkConstraintInstance::~hkConstraintInstance()
{
    if (m_entities[0] != 0) m_entities[0]->removeReference();
    if (m_entities[1] != 0) m_entities[1]->removeReference();
    if (m_data != 0) m_data->removeReference();
}

// FUNCTION PC1.2.1 0x008D9930 XB1.2.1 0x827F0938 PC1.2 0x00731B70 PC1.1 0x007B53C0 PC1.0 0x007B5310 XB1.0 ?.

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008D9A10 XB1.2.1 ? PC1.2 0x00731C50 PC1.1 0x007B54A0 PC1.0 0x007B53F0 XB1.0 ?.
void hkConstraintInstance::setPriority(hkConstraintInstance::ConstraintPriority priority)
{
    m_priority = priority;
    if (m_internal)
    {
        m_internal->m_priority = priority;
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008D9A30 XB1.2.1 0x827F0A68 PC1.2 0x00731C70 PC1.1 0x007B54C0 PC1.0 0x007B5410 XB1.0 ?.
void hkConstraintInstance::entityRemovedCallback(hkEntity* entity)
{
    if (m_owner != HK_NULL)
    {
        hkWorldOperationUtil::removeConstraintImmediately(entity->getWorld(), this, hkWorldOperationUtil::DO_FIRE_CALLBACKS);
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008D9A50 XB1.2.1 ? PC1.2 0x00731C90 PC1.1 0x007B54E0 PC1.0 0x007B5430 XB1.0 ?.
void hkConstraintInstance::pointNullsToFixedRigidBody()
{
    for (int i = 0; i < 2; ++i)
    {
        if (m_entities[i] == HK_NULL)
        {
            hkEntity* other = getOtherEntity(m_entities[i]);
            if (other && other->getWorld())
            {
                hkEntity* fixed = (hkEntity*)other->getWorld()->getFixedRigidBody();
                m_entities[i] = fixed;
                fixed->addReference();
            }
        }
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x009266A0 XB1.2.1 ? PC1.2 F0x00742380 PC1.1 F0x004C06E0 PC1.0 F0x00465800 XB1.0 ?.
void hkConstraintInstance::entityAddedCallback(class hkEntity *)
{
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x009266A0 XB1.2.1 ? PC1.2 F0x00742380 PC1.1 F0x004C06E0 PC1.0 F0x00465800 XB1.0 ?.
void hkConstraintInstance::entityDeletedCallback(class hkEntity *)
{
}
