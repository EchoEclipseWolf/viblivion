// File src: OR PDB (W:/Altar/Oblivion/Sources/BSHavok/bhkEntityListener.h).
#ifndef BSHAVOK_BHKENTITYLISTENER_H
#define BSHAVOK_BHKENTITYLISTENER_H

#include "BSHavok/bhkRigidBody.h"
#include <hkdynamics/entity/hkEntityListener.h>
#include "Types.h"

// Type location src: OR PDB.
// CLASS bhkEntityListener. Name src: EXE
class bhkEntityListener : public hkEntityListener
{
public:
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x0068F970 XB1.2.1 ? PC1.2 F0x0060CEB0 PC1.1 F0x004C06E0 PC1.0 F0x00465800 XB1.0 ?.
    virtual void entityDeletedCallback(hkEntity* apEntity);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x008A93E0 XB1.2.1 0x827B3E30 PC1.2 0x00701850 PC1.1 0x00750CF0 PC1.0 0x00750CD0 XB1.0 ?.
    virtual void entityAddedCallback(hkEntity* apEntity);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x008A9420 XB1.2.1 0x827B3EA0 PC1.2 0x00701890 PC1.1 0x00750D30 PC1.0 0x00750D10 XB1.0 ?.
    virtual void entityRemovedCallback(hkEntity* apEntity);
    virtual void Update(float delta) = 0;
protected:
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x008A9390 XB1.2.1 0x827B3C50 PC1.2 0x00701720 PC1.1 0x00750BD0 PC1.0 0x00750BB0 XB1.0 ?.
    virtual bhkRigidBody* GetRB(hkEntity* apEntity);

public:
    // FUNCTION PC1.2.1 0x00536060 XB1.2.1 ? PC1.2 0x00535F70 PC1.1 0x0052AAB0 PC1.0 0x0052B000 XB1.0 ?.
    bhkEntityListener(UInt32 aiFlag = 0);

protected:
    UInt32 iFlag;                       // 04. Name src: OR PDB
    bool bEnabled;                        // 08. Name src: OR PDB
    UInt8 pad09[3];                     // 09. Name src: inferred
    NiTSimpleList<NiPointer<bhkEntity> > Entities;         // 0C. Name src: OR PDB
};

#endif
