// File src: OR PDB (W:/Altar/Oblivion/Sources/BSHavok/bhkPCollisionObject.h).
#ifndef BSHAVOK_BHKPCOLLISIONOBJECT_H
#define BSHAVOK_BHKPCOLLISIONOBJECT_H

#include "BSHavok/bhkNiCollisionObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStream.h"
#include <hkdynamics/motion/hkMotion.h>
#include <hkdynamics/phantom/hkPhantom.h>
#include "Types.h"

template <class T> class NiTArray;
typedef NiTArray<char*> NiViewerStringsArray;

// Type location src: OR PDB.
// CLASS bhkPCollisionObject. Name src: EXE
class bhkPCollisionObject : public bhkNiCollisionObject
{
public:
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bhkPCollisionObject() {}
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    explicit bhkPCollisionObject(NiAVObject* apTarget) : bhkNiCollisionObject(apTarget) {}
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x0060D0A0 XB1.2.1 ? PC1.2 F0x009569D0 PC1.1 F0x005287E0 PC1.0 F0x00463110 XB1.0 ?.
    virtual void ClearVelocities();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x0060CF60 XB1.2.1 ? PC1.2 F0x005A4610 PC1.1 F0x005A7320 PC1.0 F0x00597010 XB1.0 ?.
    virtual void SetMotionType(hkMotion::MotionType aeMotionType, bhkWorldObject* apObject);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x00563980 XB1.2.1 0x822BBC50 PC1.2 0x00563910 PC1.1 0x00557430 PC1.0 0x00557A70 XB1.0 ?.
    NiDeclareRTTI;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x0089EFC0 XB1.2.1 0x827A8940 PC1.2 0x006F73F0 PC1.1 0x0072D760 PC1.0 0x0072DA30 XB1.0 ?.
    static NiObject* CreateObject();
    // Name src: Gamebryo 1.2.2.6. Args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0089F020 XB1.2.1 0x827A88E0 PC1.2 0x006F7450 PC1.1 0x0072D7B0 PC1.0 0x0072DA80 XB1.0 ?.
    virtual NiObject* CreateClone(NiCloningProcess& arCloneData);
    // Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
    // FUNCTION PC1.2.1 0x0089F290 XB1.2.1 0x827A8C60 PC1.2 0x006F76C0 PC1.1 0x0072DA10 PC1.0 0x0072DCE0 XB1.0 ?.
    virtual void AddViewerStrings(NiViewerStringsArray* apStrings);
    // Name src: Gamebryo 2.0. Args src: OR PDB.
    // FUNCTION PC1.2.1 F0x0089E940 XB1.2.1 ? PC1.2 F0x006F73C0 PC1.1 F0x0072D120 PC1.0 F0x0072D3F0 XB1.0 ?.
    virtual void LoadBinary(NiStream& arStream);
    // Name src: Gamebryo 2.0. Args src: OR PDB.
    // FUNCTION PC1.2.1 F0x0089EF90 XB1.2.1 ? PC1.2 F0x006F6D70 PC1.1 F0x0072D130 PC1.0 F0x0072D400 XB1.0 ?.
    virtual void LinkObject(NiStream& arStream);
    // Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
    // FUNCTION PC1.2.1 0x0089EFA0 XB1.2.1 0x827A88D0 PC1.2 0x006F73D0 PC1.1 0x0072D140 PC1.0 0x0072D410 XB1.0 ?.
    virtual bool RegisterStreamables(NiStream& stream);
    // Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
    // FUNCTION PC1.2.1 0x0089EFB0 XB1.2.1 0x827A88D8 PC1.2 0x006F73E0 PC1.1 0x0072D150 PC1.0 0x0072D420 XB1.0 ?.
    virtual void SaveBinary(NiStream& stream);
    // Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
    // FUNCTION PC1.2.1 F0x0089E950 XB1.2.1 ? PC1.2 F0x006F6D80 PC1.1 F0x0072D160 PC1.0 F0x0072D430 XB1.0 ?.
    virtual bool IsEqual(NiObject* apObject);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0089F0A0 XB1.2.1 0x827A89A8 PC1.2 0x006F74D0 PC1.1 0x0072D830 PC1.0 0x0072DB00 XB1.0 ?.
    virtual void hktoNiTransform();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0089F150 XB1.2.1 0x827A8AE8 PC1.2 0x006F7580 PC1.1 0x0072D8D0 PC1.0 0x0072DBA0 XB1.0 ?.
    virtual void NitohkTransform();
    // FUNCTION PC1.2.1 F0x00897B00 XB1.2.1 ? PC1.2 F0x006EFF50 PC1.1 F0x00720670 PC1.0 F0x007195C0 XB1.0 ?.
    virtual ~bhkPCollisionObject();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x00977C50 XB1.2.1 ? PC1.2 F0x004B20C0 PC1.1 F0x004A0610 PC1.0 F0x00775F20 XB1.0 ?.
    virtual bool QKeyframe();
protected:
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void CopyMembers(bhkPCollisionObject* apDest, NiCloningProcess& arCloneData);
public:
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x0047FB10 XB1.2.1 ? PC1.2 0x0047F930 PC1.1 0x00478660 PC1.0 0x00478700 XB1.0 ?.
    static bhkPCollisionObject* Getbhk(const hkPhantom* apPhantom);
};

// Phantom counterpart of bhkCollisionObject::Getbhk.
// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x0047FB10 XB1.2.1 ? PC1.2 0x0047F930 PC1.1 0x00478660 PC1.0 0x00478700 XB1.0 ?.
inline bhkPCollisionObject* bhkPCollisionObject::Getbhk(const hkPhantom* apPhantom)
{
    bhkNiCollisionObject* pc = bhkNiCollisionObject::Getbhk(apPhantom);
    if (!pc)
        return 0;
    return (bhkPCollisionObject*)(NiIsKindOf(bhkPCollisionObject, pc) ? pc : 0);
}

#endif
