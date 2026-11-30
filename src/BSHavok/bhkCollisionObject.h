// File src: OR PDB (W:/Altar/Oblivion/Sources/BSHavok/bhkCollisionObject.h).
#ifndef BSHAVOK_BHKCOLLISIONOBJECT_H
#define BSHAVOK_BHKCOLLISIONOBJECT_H

#include "BSHavok/bhkNiCollisionObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStream.h"
#include <hkdynamics/entity/hkRigidBody.h>
#include <hkdynamics/motion/hkMotion.h>
#include "Types.h"

class hkWorldObject;

template <class T> class NiTArray;
typedef NiTArray<char*> NiViewerStringsArray;

// Type location src: OR PDB.
// CLASS bhkCollisionObject. Name src: EXE
class bhkCollisionObject : public bhkNiCollisionObject
{
    friend class bhkSPCollisionObject;
public:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x00532DA0 XB1.2.1 0x822879F0 PC1.2 0x00532A00 PC1.1 0x00527700 PC1.0 0x00527C10 XB1.0 ?.
    NiDeclareRTTI;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x0089E960 XB1.2.1 0x827AA910 PC1.2 0x006F6D90 PC1.1 0x0072D170 PC1.0 0x0072D440 XB1.0 ?.
    static NiObject* CreateObject();
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bhkCollisionObject() {}
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    explicit bhkCollisionObject(NiAVObject* apTarget) : bhkNiCollisionObject(apTarget) {}
    // Name src: Gamebryo 1.2.2.6. Args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0089E9F0 XB1.2.1 0x827AA8B0 PC1.2 0x006F6E20 PC1.1 0x0072D1F0 PC1.0 0x0072D4C0 XB1.0 ?.
    virtual NiObject* CreateClone(NiCloningProcess& arCloneData);
    // Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
    // FUNCTION PC1.2.1 0x0089EEF0 XB1.2.1 0x827AB070 PC1.2 0x006F7320 PC1.1 0x0072D6C0 PC1.0 0x0072D990 XB1.0 ?.
    virtual void AddViewerStrings(NiViewerStringsArray* apStrings);
    // Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
    // FUNCTION PC1.2.1 0x0089E940 XB1.2.1 0x827A88C8 PC1.2 0x006F73C0 PC1.1 0x0072D120 PC1.0 0x0072D3F0 XB1.0 ?.
    virtual void LoadBinary(NiStream& stream);
    // Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
    // FUNCTION PC1.2.1 0x0089EF90 XB1.2.1 0x827AA830 PC1.2 0x006F6D70 PC1.1 0x0072D130 PC1.0 0x0072D400 XB1.0 ?.
    virtual void LinkObject(NiStream& stream);
    // Name src: Gamebryo 2.0. Args src: OR PDB.
    // FUNCTION PC1.2.1 F0x0089EFA0 XB1.2.1 ? PC1.2 F0x006F73D0 PC1.1 F0x0072D140 PC1.0 F0x0072D410 XB1.0 ?.
    virtual bool RegisterStreamables(NiStream& arStream);
    // Name src: Gamebryo 2.0. Args src: OR PDB.
    // FUNCTION PC1.2.1 F0x0089EFB0 XB1.2.1 ? PC1.2 F0x006F73E0 PC1.1 F0x0072D150 PC1.0 F0x0072D420 XB1.0 ?.
    virtual void SaveBinary(NiStream& arStream);
    // Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
    // FUNCTION PC1.2.1 0x0089E950 XB1.2.1 0x827AA838 PC1.2 0x006F6D80 PC1.1 0x0072D160 PC1.0 0x0072D430 XB1.0 ?.
    virtual bool IsEqual(NiObject* object);
protected:
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0089E930 XB1.2.1 0x827AA828 PC1.2 0x006F6D60 PC1.1 0x0072D110 PC1.0 0x0072D3E0 XB1.0 ?.
    void CopyMembers(bhkCollisionObject* apDest, NiCloningProcess& arCloneData);
public:
    // Linear velocity of the body, or zero without one.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0089ECC0 XB1.2.1 0x827AAD18 PC1.2 0x006F70F0 PC1.1 0x0072D4A0 PC1.0 0x0072D770 XB1.0 ?.
    virtual NiPoint3 GetVelocity();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0089EA70 XB1.2.1 0x827AA9F0 PC1.2 0x006F6EA0 PC1.1 0x0072D270 PC1.0 0x0072D540 XB1.0 ?.
    virtual void hktoNiTransform();
    // Pushes the scene graph pose of the target into the Havok body.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0089EAE0 XB1.2.1 0x827AAAA0 PC1.2 0x006F6F10 PC1.1 0x0072D2F0 PC1.0 0x0072D5C0 XB1.0 ?.
    virtual void NitohkTransform();
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0089EE00 XB1.2.1 0x827AAEB0 PC1.2 0x006F7230 PC1.1 0x0072D5D0 PC1.0 0x0072D8A0 XB1.0 ?.
    virtual void ClearVelocities();
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0089ED20 XB1.2.1 0x827AAD80 PC1.2 0x006F7150 PC1.1 0x0072D510 PC1.0 0x0072D7E0 XB1.0 ?.
    virtual void SetMotionType(hkMotion::MotionType aeType, bhkWorldObject* apObject);
    // True when flag 0x20 is set and flag 0x40 is clear.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0089E910 XB1.2.1 ? PC1.2 0x006F6D40 PC1.1 0x0072D0F0 PC1.0 0x0072D3C0 XB1.0 ?.
    bool QUseVel();
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0089E9C0 XB1.2.1 0x827AA978 PC1.2 0x006F6DF0 PC1.1 0x0072D1C0 PC1.0 0x0072D490 XB1.0 ?.
    virtual bool QKeyframe();

    // Returns the collision object of the object when it is a bhkCollisionObject.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0047FAC0 XB1.2.1 0x821AD348 PC1.2 0x0047F8E0 PC1.1 0x00478610 PC1.0 0x004786B0 XB1.0 ?.
    static bhkCollisionObject* GetbhkCollisionObject(NiAVObject* apObject);
    // Returns the collision object stored on a Havok world object when it is a bhkCollisionObject.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0047FA60 XB1.2.1 0x821AD248 PC1.2 0x0047F880 PC1.1 0x004785A0 PC1.0 0x00478640 XB1.0 ?.
    static bhkCollisionObject* Getbhk(const hkRigidBody* apBody);
};

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0047FA60 XB1.2.1 0x821AD248 PC1.2 0x0047F880 PC1.1 0x004785A0 PC1.0 0x00478640 XB1.0 ?.
inline bhkCollisionObject* bhkCollisionObject::Getbhk(const hkRigidBody* apBody)
{
    bhkNiCollisionObject* pc = bhkNiCollisionObject::Getbhk(apBody);
    if (!pc)
        return 0;
    return (bhkCollisionObject*)(NiIsKindOf(bhkCollisionObject, pc) ? pc : 0);
}


#endif
