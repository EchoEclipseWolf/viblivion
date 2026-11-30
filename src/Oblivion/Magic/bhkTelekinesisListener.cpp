// File src: FNV PDB (d:/_fallout3/platforms/common/code/fallout/magic/bhktelekinesislistener.cpp).
#include "BSHavok/bhkRigidBody.h"
#include "BSHavok/bhkWorldObject.h"
#include <hkdynamics/entity/hkEntity.h>
#include <intrin.h>
#include "Oblivion/Magic/bhkTelekinesisListener.h"
#include "TESShared/BSFadeNode.h"
#include "TESShared/TESObjectREFR.h"

// FUNCTION PC1.2.1 0x0068FBF0 XB1.2.1 0x82448278 PC1.2 0x0068F790 PC1.1 0x00679050 PC1.0 0x00679290 XB1.0 ?.
// FUNCTION PC1.2.1 0x0068FBD0 XB1.2.1 0x824484D8 PC1.2 0x0068F770 PC1.1 0x00679030 PC1.0 0x00679270 XB1.0 ?.
// FUNCTION PC1.2.1 0x0068FBE0 XB1.2.1 0x824484E0 PC1.2 0x0068F780 PC1.1 0x00679040 PC1.0 0x00679280 XB1.0 ?.

// Args src: FNV PDB.
// FUNCTION PC1.2.1 0x0068FAF0 XB1.2.1 0x824481A0 PC1.2 0x0068F690 PC1.1 0x00678F60 PC1.0 0x006791A0 XB1.0 ?.
bhkTelekinesisListener::bhkTelekinesisListener(TESObjectREFR* apRef, bhkRigidBody* apBody, CFilter aDefaultFilter)
    : DefaultFilter(0)
{
    pRef = apRef;
    pBody = apBody;
    DefaultFilter.iFilter = aDefaultFilter.iFilter;
    bCanFinish = false;
    if (this->pBody && this->pBody->phkObject)
        ((hkEntity*)pBody->phkObject)->addCollisionListener(this);
    if (pBody && pBody->phkObject)
        ((hkEntity*)pBody->phkObject)->addEntityListener(this);
    if (pBody && pBody->phkObject)
        ((hkEntity*)pBody->phkObject)->addEntityActivationListener(this);
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 F0x0068F970 XB1.2.1 ? PC1.2 F0x0060CEB0 PC1.1 F0x004C06E0 PC1.0 F0x00465800 XB1.0 ?.
void bhkTelekinesisListener::contactPointAddedCallback(hkContactPointAddedEvent& event)
{
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x0068F970 XB1.2.1 ? PC1.2 F0x0060CEB0 PC1.1 F0x004C06E0 PC1.0 F0x00465800 XB1.0 ?.
void bhkTelekinesisListener::contactPointConfirmedCallback(hkContactPointConfirmedEvent& event)
{
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 F0x0068F970 XB1.2.1 ? PC1.2 F0x0060CEB0 PC1.1 F0x004C06E0 PC1.0 F0x00465800 XB1.0 ?.
void bhkTelekinesisListener::contactPointRemovedCallback(hkContactPointRemovedEvent& event)
{
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 F0x0068F970 XB1.2.1 ? PC1.2 F0x0060CEB0 PC1.1 F0x004C06E0 PC1.0 F0x00465800 XB1.0 ?.
void bhkTelekinesisListener::contactProcessCallback(hkContactProcessEvent& event)
{
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x0068F970 XB1.2.1 ? PC1.2 F0x0060CEB0 PC1.1 F0x004C06E0 PC1.0 F0x00465800 XB1.0 ?.
void bhkTelekinesisListener::entityAddedCallback(hkEntity* apEntity)
{
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 F0x0068F970 XB1.2.1 ? PC1.2 F0x0060CEB0 PC1.1 F0x004C06E0 PC1.0 F0x00465800 XB1.0 ?.
void bhkTelekinesisListener::entityRemovedCallback(hkEntity* apEntity)
{
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x004CA2A0 XB1.2.1 ? PC1.2 F0x004CA2B0 PC1.1 F0x0052B350 PC1.0 F0x004C05C0 XB1.0 ?.
void bhkTelekinesisListener::entityShapeSetCallback(hkEntity* apEntity)
{
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 F0x0068F970 XB1.2.1 ? PC1.2 F0x0060CEB0 PC1.1 F0x004C06E0 PC1.0 F0x00465800 XB1.0 ?.
void bhkTelekinesisListener::entityActivatedCallback(hkEntity* apEntity)
{
}

// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void bhkTelekinesisListener::RemoveFromEntity(hkEntity* apEntity)
{
    apEntity->removeCollisionListener(this);
    apEntity->removeEntityListener(this);
    apEntity->removeEntityActivationListener(this);
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x0068F9B0 XB1.2.1 0x82448308 PC1.2 0x0068F550 PC1.1 0x006790B0 PC1.0 0x006792F0 XB1.0 ?.
void bhkTelekinesisListener::entityDeletedCallback(hkEntity* apEntity)
{
    RemoveFromEntity(apEntity);
    delete this;
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x0068FC40 XB1.2.1 0x82448358 PC1.2 0x0068F7E0 PC1.1 0x006791F0 PC1.0 0x00679430 XB1.0 ?.
void bhkTelekinesisListener::entityDeactivatedCallback(hkEntity* apEntity)
{
    if (bCanFinish)
        Finish(apEntity);
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x0068FA00 XB1.2.1 0x82448370 PC1.2 0x0068F5A0 PC1.1 0x00679100 PC1.0 0x00679340 XB1.0 ?.
void bhkTelekinesisListener::Finish(hkEntity* apEntity)
{
    if (pRef)
    {
        NiNode* pNode = (NiNode*)this->pRef->Get3D();
        BSFadeNode* pFade = dynamic_cast<BSFadeNode*>((NiAVObject*)pNode);
        if (pFade)
            pFade->SetLODMultType(NiBSLODNode::LOD_MULT_ITEMS);
    }
    bhkRigidBody* pBody = this->pBody;
    UInt32 uiFilterInfo = DefaultFilter.iFilter;
    if (pBody)
    {
        hkCollidable* pCollidable = bhkGetCollidable((hkEntity*)pBody->GethkObject());
        if (pCollidable)
            pCollidable->getBroadPhaseHandle()->m_collisionFilterInfo = uiFilterInfo;
    }
    pBody->UpdateCFilter();
    RemoveFromEntity(apEntity);
    delete this;
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x0068FA90 XB1.2.1 ? PC1.2 0x0068F630 PC1.1 0x00679190 PC1.0 0x006793D0 XB1.0 ?.
void bhkTelekinesisListener::RemoveTelekinesisListeners(bhkRigidBody* apBody)
{
    hkEntity* pEntity = apBody ? (hkEntity*)apBody->GethkObject() : 0;
    for (SInt32 i = 0; i < pEntity->m_activationListeners.getSize(); ++i)
    {
        hkEntityActivationListener* pRaw = pEntity->m_activationListeners.m_data[i];
        bhkTelekinesisListener* pListener = dynamic_cast<bhkTelekinesisListener*>(pRaw);
        if (pListener)
        {
            pListener->Finish(pEntity);
            i = 0;
        }
    }
}

