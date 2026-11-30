// File src: OR PDB (W:/Altar/Oblivion/Sources/BSHavok/bhkCharacterPointCollector.cpp).
#include "BSHavok/bhkCharacterListener.h"
#include "BSHavok/bhkCharacterPointCollector.h"
#include <hkcollide/agent/hkCdBody.h>
#include <hkcollide/agent/hkCdPoint.h>
#include <hkcollide/agent/hkCollidable.h>
#include <hkcollide/shape/hkShape.h>
#include <hkcollide/shape/Triangle/hkTriangleShape.h>
#include <hkdynamics/entity/hkEntity.h>
#include <math.h>
// GLOBAL PC1.2.1 0x00A99DCC XB1.2.1 ? PC1.2 0x00A7DCAC PC1.1 - PC1.0 - XB1.0 ?. Name src: inferred
extern const float g_fCollectorEarlyOut = 3.402823466e+38f;

// FUNCTION PC1.2.1 0x008CF0F0 XB1.2.1 0x827E4F40 PC1.2 0x007273C0 PC1.1 0x007A3020 PC1.0 0x007A2F70 XB1.0 ?.

// Per-hit notification of the character controller (listener hook).
// GLOBAL PC1.2.1 0x00BA7A50 XB1.2.1 ? PC1.2 0x00B9C450 PC1.1 0x00B623D0 PC1.0 0x00B4889C XB1.0 ?. Name src: OR PDB
bool (*bhkCharacterListener::pTrapCallback)(const hkRootCdPoint& arPoint, HKTRAP_ACTION aeAction);

// Args src: OR PDB.
// FUNCTION PC1.2.1 0x008CEA50 XB1.2.1 0x827AA518 PC1.2 0x00726D20 PC1.1 0x007A2980 PC1.0 0x007A28D0 XB1.0 ?.
bhkCharacterPointCollector::bhkCharacterPointCollector(bhkCharacterPointCollector* startCollector) : m_startCollector(startCollector)
{
    m_collidingObjects.m_size = 0;
    m_collisionPoints.m_size = 0;
    m_collisionStates.m_size = 0;
}

// FUNCTION PC1.2.1 0x008CEAC0 XB1.2.1 0x827E4850 PC1.2 0x00726D90 PC1.1 0x007A2A00 PC1.0 0x007A2950 XB1.0 ?.
bhkCharacterPointCollector::~bhkCharacterPointCollector()
{
    for (int i = 0; i < m_collidingObjects.getSize(); ++i)
        m_collidingObjects[i]->removeReference();
    m_collidingObjects.clearAndDeallocate();
    m_collisionPoints.clearAndDeallocate();
    m_collisionStates.clearAndDeallocate();
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x008CE720 XB1.2.1 0x827E4318 PC1.2 0x007269F0 PC1.1 0x007A2630 PC1.0 0x007A25C0 XB1.0 ?.
void bhkCharacterPointCollector::reset()
{
    for (int i = 0; i < m_collidingObjects.getSize(); ++i)
        m_collidingObjects[i]->removeReference();
    m_collidingObjects.m_size = 0;
    m_collisionPoints.m_size = 0;
    m_collisionStates.m_size = 0;
}

// Records a contact point: keeps one entry and state per touched entity, and for keyframed or layer-0x14 owners adds
// a hit whose key marks triangle contacts (1 when the triangle faces the contact normal).
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x008CED20 XB1.2.1 0x827E4AC0 PC1.2 0x00726FF0 PC1.1 0x007A2C50 PC1.0 0x007A2BA0 XB1.0 ?.
void bhkCharacterPointCollector::addCdPoint(const hkCdPoint& event)
{
    const hkCollidable* pRootB = event.m_cdBodyB.getRootCollidable();
    hkWorldObject* theWorldObject = hkGetWorldObject(pRootB);

    int iIndex = m_collidingObjects.indexOf(theWorldObject);
    if (iIndex == -1)
    {
        theWorldObject->addReference();
        m_collidingObjects.pushBack(theWorldObject);
        hkRootCdPoint newCollision;
        newCollision.m_contact = event.m_contact;
        newCollision.m_rootCollidableA = event.m_cdBodyA.getRootCollidable();
        newCollision.m_shapeKeyA = event.m_cdBodyA.getShapeKey();
        newCollision.m_rootCollidableB = event.m_cdBodyB.getRootCollidable();
        newCollision.m_shapeKeyB = event.m_cdBodyB.getShapeKey();
        m_collisionPoints.pushBack(newCollision);
        m_collisionStates.pushBack(COLLISION_OBJECT_NEW);
    }
    else if (m_collisionStates[iIndex] == COLLISION_OBJECT_REMOVED)
    {
        m_collisionStates[iIndex] = COLLISION_OBJECT_UNTOUCHED;
    }

    bool bcollide = (theWorldObject->getCollidable()->getType() == 1) ? true : false;
    if (!bcollide)
        bcollide = ((theWorldObject->getCollidable()->getCollisionFilterInfo() & 0x3F) == 0x14) ? true : false;
    if (!bcollide)
        return;

    hkRootCdPoint& hit = m_hits.expandOne();
    hit.m_contact = event.m_contact;
    hit.m_rootCollidableA = event.m_cdBodyA.getRootCollidable();
    hit.m_rootCollidableB = event.m_cdBodyB.getRootCollidable();
    hit.m_shapeKeyA = 0;
    hit.m_shapeKeyB = event.m_cdBodyB.getShapeKey();

    hkReal cosAngleTolerance = hkMath::cos(0.0087266471f);
    bool btriangle = event.m_cdBodyB.getShape()->getType() == 6;
    if (btriangle)
    {
        hit.m_shapeKeyA = 2;
        const hkTriangleShape* triangleShape = static_cast<const hkTriangleShape*>(event.m_cdBodyB.getShape());
        hkVector4 kEdgeA;
        kEdgeA.setSub4(triangleShape->getVertices()[1], triangleShape->getVertices()[0]);
        hkVector4 kEdgeB;
        kEdgeB.setSub4(triangleShape->getVertices()[2], triangleShape->getVertices()[1]);
        hkVector4 triangleNormal;
        triangleNormal.setCross(kEdgeA, kEdgeB);
        triangleNormal.normalize3();
        triangleNormal.setRotatedDir(event.m_cdBodyB.getTransform().getRotation(), triangleNormal);
        const hkVector4& rContactNormal = hit.m_contact.getSeparatingNormal();
        if (triangleNormal.dot3(rContactNormal) < 0.0f)
            triangleNormal.setNeg4(triangleNormal);
        if (triangleNormal.dot3(rContactNormal) > cosAngleTolerance)
            hit.m_shapeKeyA = 1;
    }
    event.m_cdBodyA.getShape()->getType();
    if (btriangle)
        filterOutEdgeHits();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008CE770 XB1.2.1 0x827E4378 PC1.2 0x00726A40 PC1.1 0x007A26C0 PC1.0 0x007A2610 XB1.0 ?.
void bhkCharacterPointCollector::filterOutEdgeHits()
{
    int candidate;
    for (int i = m_hits.getSize() - 1; i > 0; --i)
    {
        for (candidate = i - 1; candidate != 0; )
        {
            --candidate;
            if (causesRejection(m_hits[candidate], m_hits[i]))
            {
                m_hits.popBack();
                m_hits[i] = m_hits[m_hits.getSize()];
                break;
            }
        }
    }
    bhkCharacterPointCollector* pOwner = m_startCollector;
    if (pOwner && pOwner->m_hits.getSize())
    {
        for (candidate = pOwner->m_hits.getSize(); candidate != 0; )
        {
            --candidate;
            for (int k = m_hits.getSize(); k != 0; )
            {
                --k;
                if (causesRejection(m_startCollector->m_hits[candidate], m_hits[k]))
                {
                    m_hits.popBack();
                    m_hits[k] = m_hits[m_hits.getSize()];
                }
            }
        }
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008CE8F0 XB1.2.1 0x827E4618 PC1.2 0x00726BC0 PC1.1 0x007A2820 PC1.0 0x007A2770 XB1.0 ?.
void bhkCharacterPointCollector::handleCollisions()
{
    m_hits.m_size = 0;
    m_earlyOutDistance = g_fCollectorEarlyOut;
    if (bhkCharacterListener::GetTrapCallbackFunction())
    {
        for (int i = 0; i < m_collisionStates.getSize(); ++i)
        {
            UInt32 elayer = m_collidingObjects[i]->getCollidable()->getCollisionFilterInfo() & 0x3F;
            if (elayer == 0xE || elayer == 0x10)
            {
                if (m_collisionStates[i] == COLLISION_OBJECT_NEW)
                    bhkCharacterListener::GetTrapCallbackFunction()(m_collisionPoints[i], HKTRAP_ADD);
                else if (m_collisionStates[i] == COLLISION_OBJECT_REMOVED)
                    bhkCharacterListener::GetTrapCallbackFunction()(m_collisionPoints[i], HKTRAP_REMOVE);
            }
        }
    }
    for (int i = m_collisionStates.getSize() - 1; i >= 0; --i)
    {
        if (m_collisionStates[i] == COLLISION_OBJECT_REMOVED)
        {
            m_collidingObjects[i]->removeReference();
            hkWorldObject** ppEntities = m_collidingObjects.begin();
            --m_collidingObjects.m_size;
            ppEntities[i] = ppEntities[m_collidingObjects.m_size];
            m_collisionPoints.removeAt(i);
            --m_collisionStates.m_size;
            int iStateSize = m_collisionStates.m_size;
            bhkCollisionObjectState* pStates = m_collisionStates.begin();
            pStates[i] = pStates[iStateSize];
        }
        else
        {
            m_collisionStates[i] = COLLISION_OBJECT_REMOVED;
        }
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x008CE690 XB1.2.1 ? PC1.2 0x00726960 PC1.1 0x007A2590 PC1.0 0x007A2520 XB1.0 ?.
hkBool bhkCharacterPointCollector::causesRejection(hkRootCdPoint& a, hkRootCdPoint& b)
{
    if (a.m_shapeKeyA == 1 && b.m_shapeKeyA != 1)
    {
        hkVector4 bToA = a.m_contact.getPosition();
        bToA.sub4(b.m_contact.getPosition());
        hkReal fA = a.m_contact.getSeparatingNormal().dot3(bToA);
        hkReal fB = b.m_contact.getSeparatingNormal().dot3(bToA);
        if (fA > 0.0f)
            return true;
    }
    return false;
}
