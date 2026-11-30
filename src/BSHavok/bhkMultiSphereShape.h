// File src: OR PDB (W:/Altar/Oblivion/Sources/BSHavok/bhkMultiSphereShape.h).
#ifndef BSHAVOK_BHKMULTISPHERESHAPE_H
#define BSHAVOK_BHKMULTISPHERESHAPE_H

#include "BSHavok/bhkSphereRepShape.h"
#include "BSHavok/bhkConvert.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Types.h"

// Havok cinfo of a multi sphere shape: the sphere centers with their radii in w.
// Type location src: inferred.
// CLASS hkMultiSphereShapeCinfo. Name src: OR PDB
struct hkMultiSphereShapeCinfo : public hkSphereRepShapeCinfo
{
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    hkMultiSphereShapeCinfo() {}

    hkArray<hkVector4> m_spheres;       // 04. Name src: OR PDB
};

// CLASS bhkMultiSphereShape. Name src: EXE
class hkMultiSphereShape;

// Type location src: OR PDB.
class bhkMultiSphereShape : public bhkSphereRepShape
{
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    hkMultiSphereShape* operator*() { return (hkMultiSphereShape*)phkObject; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    inline const hkVector4* GethkSpheres();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    inline SInt32 GetNumSpheres();
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x00563AC0 XB1.2.1 0x822BBC70 PC1.2 0x00563A40 PC1.1 0x005574D0 PC1.0 0x00557B20 XB1.0 ?.
    NiDeclareRTTI;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x008B7470 XB1.2.1 0x827C5BC8 PC1.2 0x0070F850 PC1.1 0x00765FD0 PC1.0 0x007662D0 XB1.0 ?.
    static NiObject* CreateObject();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x008C4830 XB1.2.1 0x8285A2A0 PC1.2 0x00418E80 PC1.1 0x00417FD0 PC1.0 0x00807960 XB1.0 ?.
    virtual UInt32 QCinfoSize();
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bhkMultiSphereShape() { ++iCount; }
    // FUNCTION PC1.2.1 0x00563A30 XB1.2.1 0x82286B48 PC1.2 0x005639B0 PC1.1 0x00557450 PC1.0 0x00557AA0 XB1.0 ?.
    explicit bhkMultiSphereShape(hkMultiSphereShapeCinfo* arInfo);
    // Name src: Gamebryo 1.2.2.6. Args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x008B7520 XB1.2.1 0x827C5C40 PC1.2 0x0070F900 PC1.1 0x00766060 PC1.0 0x00766360 XB1.0 ?.
    virtual NiObject* CreateClone(NiCloningProcess& arCloneData);
    // Name src: Gamebryo 1.2.2.6. Args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x008B7610 XB1.2.1 0x827C5E70 PC1.2 0x0070F9F0 PC1.1 0x00766140 PC1.0 0x00766440 XB1.0 ?.
    virtual void LoadBinary(NiStream& arStream);
    // Name src: Gamebryo 1.2.2.6. Args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x008B7830 XB1.2.1 0x827C5FA0 PC1.2 0x0070FC10 PC1.1 0x00766320 PC1.0 0x00766620 XB1.0 ?.
    virtual void SaveBinary(NiStream& arStream);
    // Name src: Gamebryo 1.2.2.6. Args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x008B7930 XB1.2.1 0x827C6098 PC1.2 0x0070FD10 PC1.1 0x00766410 PC1.0 0x00766710 XB1.0 ?.
    virtual bool IsEqual(NiObject* apObject);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x008B7650 XB1.2.1 0x827C5D00 PC1.2 0x0070FA30 PC1.1 0x00766170 PC1.0 0x00766470 XB1.0 ?.
    virtual void CopyMembers(bhkSerializable* apDest, NiCloningProcess& arCloneData);
    // Name src: EXE. Args src: OR PDB.
    // FUNCTION PC1.2.1 0x008B7A60 XB1.2.1 0x827C62D0 PC1.2 0x0070FE40 PC1.1 0x00766540 PC1.0 0x00766840 XB1.0 ?.
    virtual void GetViewerStrings(NiViewerStringsArray* apStrings);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x008B7C70 XB1.2.1 0x827C61A8 PC1.2 0x00710050 PC1.1 0x007667C0 PC1.0 0x00766AC0 XB1.0 ?.
    virtual hkSerializableCinfo* CreateCinfo(bool& arCreated);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    hkMultiSphereShapeCinfo* QCinfoPtr() { bool bCreated; return (hkMultiSphereShapeCinfo*)CreateCinfo(bCreated); }
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x008B7CE0 XB1.2.1 0x827C65C8 PC1.2 0x007100C0 PC1.1 0x00766830 PC1.0 0x00766B30 XB1.0 ?.
    virtual void KillCinfo(bool abCreated);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x008B76E0 XB1.2.1 0x827C5DA8 PC1.2 0x0070FAC0 PC1.1 0x00766200 PC1.0 0x00766500 XB1.0 ?.
    virtual void Init(hkSerializableCinfo* arInfo);
    // FUNCTION PC1.2.1 0x008B7400 XB1.2.1 0x827C5B78 PC1.2 0x0070F7E0 PC1.1 0x00765F70 PC1.0 0x00766270 XB1.0 ?.
    virtual ~bhkMultiSphereShape();

    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x008B77A0 XB1.2.1 0x827C5ED8 PC1.2 0x0070FB80 PC1.1 0x007662A0 PC1.0 0x007665A0 XB1.0 ?.
    void GetCinfo(hkMultiSphereShapeCinfo& arInfo);

    // GLOBAL PC1.2.1 0x00BA7FE8 XB1.2.1 ? PC1.2 0x00B9C9E8 PC1.1 0x00B6393C PC1.0 0x00B49CC4 XB1.0 ?. Name src: OR PDB
    static UInt32 iCount;
};

// FUNCTION PC1.2.1 0x00563A30 XB1.2.1 0x82286B48 PC1.2 0x005639B0 PC1.1 0x00557450 PC1.0 0x00557AA0 XB1.0 ?.
inline bhkMultiSphereShape::bhkMultiSphereShape(hkMultiSphereShapeCinfo* arInfo)
{
    Init(arInfo);
    ++iCount;
}

#endif
