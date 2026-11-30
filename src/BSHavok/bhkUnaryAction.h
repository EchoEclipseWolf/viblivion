// File src: OR PDB (W:/Altar/Oblivion/Sources/BSHavok/bhkUnaryAction.h).
#ifndef BSHAVOK_BHKUNARYACTION_H
#define BSHAVOK_BHKUNARYACTION_H

#include "BSHavok/bhkAction.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStream.h"
#include <hkdynamics/action/hkUnaryAction.h>
#include <hkdynamics/entity/hkRigidBody.h>
#include "Types.h"

class hkWorldObject;

// Cinfo shared by the unary actions: the acted-on entity follows an unknown dword.
// CLASS hkUnaryActionCinfo. Name src: OR PDB
class hkRigidBody;
// Type location src: FNV PDB.
struct hkUnaryActionCinfo : public hkActionCinfo
{
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    hkUnaryActionCinfo() : m_body(0) {}
    hkRigidBody* m_body;                // 04. Name src: OR PDB
};

// CLASS bhkUnaryAction. Name src: EXE
class hkUnaryAction;

class hkRigidBody;
class bhkRigidBody;

// Type location src: OR PDB.
class bhkUnaryAction : public bhkAction
{
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    hkUnaryActionCinfo* QCinfoPtr() { bool bCreated; return (hkUnaryActionCinfo*)CreateCinfo(bCreated); }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    hkUnaryAction* operator*() { return this ? (hkUnaryAction*)phkObject : 0; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    inline hkRigidBody* GethkRigidBody();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    inline bhkRigidBody* GetRigidBody();
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x0047DE60 XB1.2.1 0x821AD5B0 PC1.2 0x0047DC80 PC1.1 0x00476500 PC1.0 0x00476620 XB1.0 ?.
    NiDeclareRTTI;
    // Name src: EXE. Args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0089E210 XB1.2.1 0x827A9DC0 PC1.2 0x006F6630 PC1.1 0x0072B5B0 PC1.0 0x0072B860 XB1.0 ?.
    virtual void GetViewerStrings(NiViewerStringsArray* apStrings);
    // Name src: Gamebryo 1.2.2.6. Args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0089E090 XB1.2.1 0x827A9BD0 PC1.2 0x006F64B0 PC1.1 0x0072B430 PC1.0 0x0072B6E0 XB1.0 ?.
    virtual void LoadBinary(NiStream& arStream);
    // Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
    // FUNCTION PC1.2.1 0x0089E150 XB1.2.1 0x827A9D28 PC1.2 0x006F6570 PC1.1 0x0072B4F0 PC1.0 0x0072B7A0 XB1.0 ?.
    virtual bool IsEqual(NiObject* apObject);
    // Name src: Gamebryo 1.2.2.6. Args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0089E0D0 XB1.2.1 0x827A9C40 PC1.2 0x006F64F0 PC1.1 0x0072B470 PC1.0 0x0072B720 XB1.0 ?.
    virtual void LinkObject(NiStream& arStream);
    // Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
    // FUNCTION PC1.2.1 0x0089E110 XB1.2.1 0x827A9CA0 PC1.2 0x006F6530 PC1.1 0x0072B4B0 PC1.0 0x0072B760 XB1.0 ?.
    virtual void SaveBinary(NiStream& arStream);
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 0x821AD408 PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bhkUnaryAction() { ++iCount; }
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0089E060 XB1.2.1 0x827A9AC8 PC1.2 0x006F6480 PC1.1 0x0072B400 PC1.0 0x0072B6B0 XB1.0 ?.
    void GetCinfo(hkUnaryActionCinfo& arInfo);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0089E1A0 XB1.2.1 0x827A9B28 PC1.2 0x006F65C0 PC1.1 0x0072B540 PC1.0 0x0072B7F0 XB1.0 ?.
    void CopyMembers(bhkSerializable* pDest, NiCloningProcess& arCloneData);
    // FUNCTION PC1.2.1 0x0089DFF0 XB1.2.1 0x827A9A78 PC1.2 0x006F6410 PC1.1 0x0072B3A0 PC1.0 0x0072B650 XB1.0 ?.
    virtual ~bhkUnaryAction();

    // GLOBAL PC1.2.1 0x00BA7D0C XB1.2.1 ? PC1.2 0x00B9C70C PC1.1 0x00B62A14 PC1.0 0x00B48D94 XB1.0 ?. Name src: OR PDB
    static UInt32 iCount;
    // Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
    // FUNCTION PC1.2.1 F0x006EC2C0 XB1.2.1 ? PC1.2 F0x0091C400 PC1.1 F0x00770820 PC1.0 F0x007AF4B0 XB1.0 ?.
    virtual bool RegisterStreamables(NiStream& arStream);
};

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline hkRigidBody* bhkUnaryAction::GethkRigidBody()
{
    hkUnaryAction* pa = **this;
    return pa ? (hkRigidBody*)pa->getEntity() : 0;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline bhkRigidBody* bhkUnaryAction::GetRigidBody()
{
    hkRigidBody* pBody = GethkRigidBody();
    return pBody ? (bhkRigidBody*)pBody->getUserData() : 0;
}

#endif
