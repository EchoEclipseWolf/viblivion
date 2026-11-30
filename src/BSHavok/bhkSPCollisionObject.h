// File src: OR PDB (W:/Altar/Oblivion/Sources/BSHavok/bhkSPCollisionObject.h).
#ifndef BSHAVOK_BHKSPCOLLISIONOBJECT_H
#define BSHAVOK_BHKSPCOLLISIONOBJECT_H

#include "BSHavok/bhkPCollisionObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStream.h"
#include <hkdynamics/motion/hkMotion.h>
#include "Types.h"

template <class T> class NiTArray;
typedef NiTArray<char*> NiViewerStringsArray;

// Type location src: OR PDB.
// CLASS bhkSPCollisionObject. Name src: EXE
class bhkSPCollisionObject : public bhkPCollisionObject
{
public:
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bhkSPCollisionObject() {}
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    explicit bhkSPCollisionObject(NiAVObject* apTarget) : bhkPCollisionObject(apTarget) {}
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x0060D0A0 XB1.2.1 ? PC1.2 F0x009569D0 PC1.1 F0x005287E0 PC1.0 F0x00463110 XB1.0 ?.
    virtual void ClearVelocities();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x0060CF60 XB1.2.1 ? PC1.2 F0x005A4610 PC1.1 F0x005A7320 PC1.0 F0x00597010 XB1.0 ?.
    virtual void SetMotionType(hkMotion::MotionType aeMotionType, bhkWorldObject* apObject);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x00563990 XB1.2.1 0x822BBC60 PC1.2 0x00563920 PC1.1 0x00557440 PC1.0 0x00557A90 XB1.0 ?.
    NiDeclareRTTI;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x008B71B0 XB1.2.1 0x827C5888 PC1.2 0x0070F590 PC1.1 0x00765D40 PC1.0 0x00766040 XB1.0 ?.
    static NiObject* CreateObject();
    // Name src: Gamebryo 1.2.2.6. Args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x008B7280 XB1.2.1 0x827C5828 PC1.2 0x0070F660 PC1.1 0x00765DE0 PC1.0 0x007660E0 XB1.0 ?.
    virtual NiObject* CreateClone(NiCloningProcess& arCloneData);
    // Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
    // FUNCTION PC1.2.1 0x008B73B0 XB1.2.1 0x827C5B00 PC1.2 0x0070F790 PC1.1 0x00765F20 PC1.0 0x00766220 XB1.0 ?.
    virtual void AddViewerStrings(NiViewerStringsArray* apStrings);
    // Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
    // FUNCTION PC1.2.1 0x008B7160 XB1.2.1 0x827C5808 PC1.2 0x0070F540 PC1.1 0x00765D00 PC1.0 0x00765FF0 XB1.0 ?.
    virtual void LoadBinary(NiStream& stream);
    // Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
    // FUNCTION PC1.2.1 0x008B7170 XB1.2.1 0x827C5810 PC1.2 0x0070F550 PC1.1 0x00765D10 PC1.0 0x00766000 XB1.0 ?.
    virtual void LinkObject(NiStream& stream);
    // Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
    // FUNCTION PC1.2.1 0x008B7190 XB1.2.1 0x827C5818 PC1.2 0x0070F570 PC1.1 0x00765D20 PC1.0 0x00766020 XB1.0 ?.
    virtual void SaveBinary(NiStream& stream);
    // Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
    // FUNCTION PC1.2.1 0x008B71A0 XB1.2.1 0x827C5820 PC1.2 0x0070F580 PC1.1 0x00765D30 PC1.0 0x00766030 XB1.0 ?.
    virtual bool IsEqual(NiObject* object);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008B7300 XB1.2.1 0x827C59D0 PC1.2 0x0070F6E0 PC1.1 0x00765E60 PC1.0 0x00766160 XB1.0 ?.
    virtual void hktoNiTransform();
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x008B7330 XB1.2.1 0x827C5A50 PC1.2 0x0070F710 PC1.1 0x00765E90 PC1.0 0x00766190 XB1.0 ?.
    virtual void NitohkTransform();
    // FUNCTION PC1.2.1 F0x00897B00 XB1.2.1 ? PC1.2 F0x006EFF50 PC1.1 F0x00720670 PC1.0 F0x007195C0 XB1.0 ?.
    virtual ~bhkSPCollisionObject();
    // Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
    // FUNCTION PC1.2.1 0x008B7180 XB1.2.1 ? PC1.2 0x0070F560 PC1.1 F0x00710400 PC1.0 0x00766010 XB1.0 ?.
    virtual bool RegisterStreamables(NiStream& arStream);
protected:
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void CopyMembers(bhkSPCollisionObject* apDest, NiCloningProcess& arCloneData);
};

#endif
