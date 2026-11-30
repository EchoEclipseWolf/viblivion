// File src: OR PDB (W:/Altar/Oblivion/Sources/BSHavok/bhkCapsuleShape.h).
#ifndef BSHAVOK_BHKCAPSULESHAPE_H
#define BSHAVOK_BHKCAPSULESHAPE_H

#include "BSHavok/bhkConvexShape.h"
#include "BSHavok/bhkSphereRepShape.h"
#include "BSHavok/bhkConvert.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Types.h"

class hkSphere;

// Havok cinfo of a capsule: two end points on top of the sphere-rep part.
// Type location src: FNV PDB.
// CLASS hkCapsuleShapeCinfo. Name src: OR PDB
struct hkCapsuleShapeCinfo : public hkConvexShapeCinfo
{
    // FUNCTION PC1.2.1 0x00564030 XB1.2.1 ? PC1.2 0x00563FB0 PC1.1 0x00557990 PC1.0 0x00558020 XB1.0 ?.
    hkCapsuleShapeCinfo();

    bhkVector4 m_vertexA;                // 10. Name src: OR PDB
    bhkVector4 m_vertexB;                // 20. Name src: OR PDB
};

template <class T> class NiTArray;
typedef NiTArray<char*> NiViewerStringsArray;
class NiNode;
class hkTransform;
class hkContactPoint;

// CLASS bhkCapsuleShape. Name src: EXE
class hkCapsuleShape;

// Type location src: OR PDB.
class bhkCapsuleShape : public bhkConvexShape
{
public:
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x008B6950 XB1.2.1 ? PC1.2 F0x00707970 PC1.1 F0x00757FB0 PC1.0 F0x0079AC60 XB1.0 ?.
    virtual void KillCinfo(bool abCreated);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    hkCapsuleShape* operator*() { return (hkCapsuleShape*)phkObject; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    inline const hkVector4& GethkVertex(SInt32 aiInd);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    inline void SetVertex(SInt32 aiInd, const hkVector4& arExt);
    // Name src: OR PDB
    void SetVertex(SInt32, const NiPoint3&);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x00563C50 XB1.2.1 0x822BBE68 PC1.2 0x00563BD0 PC1.1 0x00557640 PC1.0 0x00557C90 XB1.0 ?.
    NiDeclareRTTI;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x008B6780 XB1.2.1 0x827C1E10 PC1.2 0x0070EBA0 PC1.1 0x0075DFC0 PC1.0 0x0075E000 XB1.0 ?.
    static NiObject* CreateObject();
    // Name src: EXE. Args src: OR PDB.
    // FUNCTION PC1.2.1 0x008B7110 XB1.2.1 0x827C26B0 PC1.2 0x0070F4F0 PC1.1 0x0075E820 PC1.0 0x0075E870 XB1.0 ?.
    virtual void GetViewerStrings(NiViewerStringsArray* apStrings);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x008B6C20 XB1.2.1 0x827C2308 PC1.2 0x0070F000 PC1.1 0x0075E3D0 PC1.0 0x0075E420 XB1.0 ?.
    virtual void BuildDisplayGeometry(NiNode* apNode);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008BDBE0 XB1.2.1 0x822BBEE0 PC1.2 0x00716B10 PC1.1 0x00557650 PC1.0 0x00557CA0 XB1.0 ?.
    virtual UInt32 QCinfoSize();
    // FUNCTION PC1.2.1 0x008B6650 XB1.2.1 0x827C1C68 PC1.2 0x0070EA70 PC1.1 0x0075DEA0 PC1.0 0x0075DEE0 XB1.0 ?.
    bhkCapsuleShape();
    // FUNCTION PC1.2.1 0x00563BB0 XB1.2.1 0x822BBE78 PC1.2 0x00563B30 PC1.1 0x005575B0 PC1.0 0x00557C00 XB1.0 ?.
    explicit bhkCapsuleShape(hkCapsuleShapeCinfo* arInfo);
    // Args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x008B6A40 XB1.2.1 0x827C2090 PC1.2 0x0070EE20 PC1.1 0x0075E200 PC1.0 0x0075E250 XB1.0 ?.
    bhkCapsuleShape(const NiPoint3& arPointA, const NiPoint3& arPointB, float afRadius);
    // Name src: Gamebryo 1.2.2.6. Args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x008B67F0 XB1.2.1 0x827C1E58 PC1.2 0x0070EC10 PC1.1 0x0075E020 PC1.0 0x0075E060 XB1.0 ?.
    virtual NiObject* CreateClone(NiCloningProcess& arCloneData);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x008B68B0 XB1.2.1 0x827C1EF8 PC1.2 0x0070ECD0 PC1.1 0x0075E0D0 PC1.0 0x0075E110 XB1.0 ?.
    virtual void CopyMembers(bhkSerializable* apDest, NiCloningProcess& arCloneData);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x008B6B40 XB1.2.1 0x827C2150 PC1.2 0x0070EF20 PC1.1 0x0075E2F0 PC1.0 0x0075E340 XB1.0 ?.
    virtual hkSerializableCinfo* CreateCinfo(bool& arCreated);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x008B6B90 XB1.2.1 0x827C2240 PC1.2 0x0070EF70 PC1.1 0x0075E350 PC1.0 0x0075E3A0 XB1.0 ?.
    virtual void Init(hkSerializableCinfo* arInfo);
    // FUNCTION PC1.2.1 0x008B66C0 XB1.2.1 0x827C1BD0 PC1.2 0x0070EAE0 PC1.1 0x0075DF10 PC1.0 0x0075DF50 XB1.0 ?.
    virtual ~bhkCapsuleShape();

    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x008B6730 XB1.2.1 0x827C1CD0 PC1.2 0x0070EB50 PC1.1 0x0075DF70 PC1.0 0x0075DFB0 XB1.0 ?.
    void GetCinfo(hkCapsuleShapeCinfo& arInfo);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x008B6980 XB1.2.1 0x827C1FD0 PC1.2 0x0070ED70 PC1.1 0x0075E170 PC1.0 0x0075E1B0 XB1.0 ?.
    void Init(const hkVector4& arTop, const hkVector4& arBottom, float afRad);
    // Closest point of the capsule (placed by arTransform) to the sphere apPoint (w = radius); false when out of reach.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x008B6DC0 XB1.2.1 0x827C2450 PC1.2 0x0070F1A0 PC1.1 0x0075E550 PC1.0 0x0075E5A0 XB1.0 ?.
    bool GetClosestPoints(const hkSphere& arSphere, const hkTransform& arTrans, hkContactPoint& arCPoint);

    // GLOBAL PC1.2.1 0x00BA7FD4 XB1.2.1 ? PC1.2 0x00B9C9D4 PC1.1 0x00B634C4 PC1.0 0x00B49844 XB1.0 ?. Name src: OR PDB
    static UInt32 iCount;
    // Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
    // FUNCTION PC1.2.1 0x008B6A30 XB1.2.1 ? PC1.2 F0x0071C1F0 PC1.1 F0x00766A70 PC1.0 0x0075E240 XB1.0 ?.
    virtual void LoadBinary(NiStream& stream);
};

#endif
