// File src: OR PDB (W:/Altar/Oblivion/Sources/BSHavok/bhkBinaryAction.h).
#ifndef BSHAVOK_BHKBINARYACTION_H
#define BSHAVOK_BHKBINARYACTION_H

#include "BSHavok/bhkAction.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStream.h"
#include "Types.h"

class hkWorldObject;

// Cinfo shared by the binary actions: the two acted-on entities follow an unknown dword.
// CLASS hkBinaryActionCinfo. Name src: OR PDB
class hkRigidBody;
// Type location src: FNV PDB.
struct hkBinaryActionCinfo : public hkActionCinfo  // Name src: OR PDB
{
    // FUNCTION PC1.2.1 0x0072D180 XB1.2.1 ? PC1.2 0x008F8BA0 PC1.1 0x00768AC0 PC1.0 0x00768DB0 XB1.0 ?.
    hkBinaryActionCinfo() : m_bodyA(0), m_bodyB(0) {}
    hkRigidBody* m_bodyA;               // 04. Name src: OR PDB
    hkRigidBody* m_bodyB;               // 08. Name src: OR PDB
};

template <class T> class NiTArray;
typedef NiTArray<char*> NiViewerStringsArray;

// CLASS bhkBinaryAction. Name src: EXE
class hkBinaryAction;

class hkRigidBody;
class bhkRigidBody;

// Type location src: OR PDB.
class bhkBinaryAction : public bhkAction
{
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    hkBinaryActionCinfo* QCinfoPtr() { bool bCreated; return (hkBinaryActionCinfo*)CreateCinfo(bCreated); }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    inline hkRigidBody* GethkRigidBodyA();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    inline hkRigidBody* GethkRigidBodyB();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    inline bhkRigidBody* GetRigidBodyA();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    inline bhkRigidBody* GetRigidBodyB();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    hkBinaryAction* operator*() { return this ? (hkBinaryAction*)phkObject : 0; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x0089FD00 XB1.2.1 0x827CEBA0 PC1.2 0x006F8150 PC1.1 0x00731FA0 PC1.0 0x00732190 XB1.0 ?.
    NiDeclareRTTI;
    // Name src: EXE. Args src: OR PDB.
    // FUNCTION PC1.2.1 0x008A0180 XB1.2.1 0x82833748 PC1.2 0x006F85D0 PC1.1 0x00732410 PC1.0 0x00732600 XB1.0 ?.
    virtual void GetViewerStrings(NiViewerStringsArray* apStrings);
    // Name src: Gamebryo 1.2.2.6. Args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0089FD60 XB1.2.1 0x82833238 PC1.2 0x006F81B0 PC1.1 0x00732000 PC1.0 0x007321F0 XB1.0 ?.
    virtual void LoadBinary(NiStream& arStream);
    // Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
    // FUNCTION PC1.2.1 0x0089FE10 XB1.2.1 0x82833340 PC1.2 0x006F8260 PC1.1 0x007320B0 PC1.0 0x007322A0 XB1.0 ?.
    virtual bool IsEqual(NiObject* apObject);
    // Name src: Gamebryo 1.2.2.6. Args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x008A0060 XB1.2.1 0x82833530 PC1.2 0x006F84B0 PC1.1 0x00732300 PC1.0 0x007324F0 XB1.0 ?.
    virtual bool RegisterStreamables(NiStream& arStream);
    // Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
    // FUNCTION PC1.2.1 0x008A00A0 XB1.2.1 0x828335C0 PC1.2 0x006F84F0 PC1.1 0x00732340 PC1.0 0x00732530 XB1.0 ?.
    virtual void SaveBinary(NiStream& arStream);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x008A0110 XB1.2.1 0x82833690 PC1.2 0x006F8560 PC1.1 0x007323A0 PC1.0 0x00732590 XB1.0 ?.
    virtual bool Add(class bhkWorld* apWorld);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 - XB1.2.1 0x827CEB30 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    bhkBinaryAction() { ++iCount; }
    // Wrapper of the acted-on entity named by letter ('A' or 'B', either case).
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0089FE90 XB1.2.1 ? PC1.2 0x006F82E0 PC1.1 0x00732130 PC1.0 0x00732320 XB1.0 ?.
    bhkRigidBody* GetRigidBody(char acBody);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0089FED0 XB1.2.1 0x82833430 PC1.2 0x006F8320 PC1.1 0x00732170 PC1.0 0x00732360 XB1.0 ?.
    virtual void SetRigidBodyA(class bhkRigidBody* apBody);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0089FEF0 XB1.2.1 0x82833450 PC1.2 0x006F8340 PC1.1 0x00732190 PC1.0 0x00732380 XB1.0 ?.
    virtual void SetRigidBodyB(class bhkRigidBody* apBody);
    // Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
    // FUNCTION PC1.2.1 0x0089FDA0 XB1.2.1 0x828332B8 PC1.2 0x006F81F0 PC1.1 0x00732040 PC1.0 0x00732230 XB1.0 ?.
    virtual void LinkObject(NiStream& arStream);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0089FF10 XB1.2.1 0x82833470 PC1.2 0x006F8360 PC1.1 0x007321B0 PC1.0 0x007323A0 XB1.0 ?.
    virtual bool Remove();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0089FFA0 XB1.2.1 0x82833118 PC1.2 0x006F83F0 PC1.1 0x00732240 PC1.0 0x00732430 XB1.0 ?.
    virtual void CopyMembers(bhkSerializable* pDest, NiCloningProcess& arCloneData);
    // FUNCTION PC1.2.1 0x0089FC90 XB1.2.1 ? PC1.2 0x006F80E0 PC1.1 0x00731F40 PC1.0 0x00732130 XB1.0 ?.
    virtual ~bhkBinaryAction();

    // Fills a cinfo from the wrapped binary action.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0089FD10 XB1.2.1 0x82833098 PC1.2 0x006F8160 PC1.1 0x00731FB0 PC1.0 0x007321A0 XB1.0 ?.
    void GetCinfo(hkBinaryActionCinfo& arInfo);

    // GLOBAL PC1.2.1 0x00BA7D40 XB1.2.1 ? PC1.2 0x00B9C740 PC1.1 0x00B62F38 PC1.0 0x00B492B8 XB1.0 ?. Name src: OR PDB
    static UInt32 iCount;
};

#endif
