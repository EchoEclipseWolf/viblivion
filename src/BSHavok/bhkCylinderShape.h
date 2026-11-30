// File src: OR PDB (W:/Altar/Oblivion/Sources/BSHavok/bhkCylinderShape.h).
#ifndef BSHAVOK_BHKCYLINDERSHAPE_H
#define BSHAVOK_BHKCYLINDERSHAPE_H

#include "BSHavok/bhkConvexShape.h"
#include "BSHavok/bhkSphereRepShape.h"
#include "BSHavok/bhkConvert.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "SDK/BSMemory/AlignedNew16.h"
#include "Types.h"

// Havok cinfo of a cylinder: two end points and the cylinder radius.
// Type location src: FNV PDB.
// CLASS hkCylinderShapeCinfo. Name src: OR PDB
struct hkCylinderShapeCinfo : public hkConvexShapeCinfo
{
    NEW_DELETE_ALIGNED16
    // FUNCTION PC1.2.1 0x008C8390 XB1.2.1 0x827DC098 PC1.2 0x00720670 PC1.1 0x00799170 PC1.0 0x00799360 XB1.0 ?.
    hkCylinderShapeCinfo();

    bhkVector4 m_vertexA;                // 10. Name src: OR PDB
    bhkVector4 m_vertexB;                // 20. Name src: OR PDB
    float fCylinderRadius;                  // 30. Name src: OR PDB
};

// CLASS bhkCylinderShape. Name src: EXE
class hkCylinderShape;

// Type location src: OR PDB.
class bhkCylinderShape : public bhkConvexShape
{
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    hkCylinderShape* operator*() { return (hkCylinderShape*)phkObject; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    inline float GetCylinderRadius();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    inline const hkVector4& GethkVertex(SInt32 aiInd);
    // Size of the construction info read by LoadCInfo.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x00532D70 XB1.2.1 ? PC1.2 F0x005329D0 PC1.1 F0x006821A0 PC1.0 F0x00799030 XB1.0 ?.
    virtual UInt32 QCinfoSize() { return 0x40; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x008C8000 XB1.2.1 ? PC1.2 0x007202E0 PC1.1 0x00798E40 PC1.0 0x00799020 XB1.0 ?.
    NiDeclareRTTI;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x008C8100 XB1.2.1 0x827DBD60 PC1.2 0x007203E0 PC1.1 0x00798F20 PC1.0 0x00799110 XB1.0 ?.
    static NiObject* CreateObject();
    // FUNCTION PC1.2.1 0x008C7FB0 XB1.2.1 0x827DBB10 PC1.2 0x00720290 PC1.1 0x00798DF0 PC1.0 0x00798FD0 XB1.0 ?.
    bhkCylinderShape();
    // Name src: Gamebryo 1.2.2.6. Args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x008C8170 XB1.2.1 0x827DBDA8 PC1.2 0x00720450 PC1.1 0x00798F80 PC1.0 0x00799170 XB1.0 ?.
    virtual NiObject* CreateClone(NiCloningProcess& arCloneData);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x008C8230 XB1.2.1 0x827DBE48 PC1.2 0x00720510 PC1.1 0x00799030 PC1.0 0x00799220 XB1.0 ?.
    virtual void CopyMembers(bhkSerializable* apDest, NiCloningProcess& arCloneData);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x008C8400 XB1.2.1 ? PC1.2 0x007206E0 PC1.1 0x007991E0 PC1.0 0x007993D0 XB1.0 ?.
    virtual hkSerializableCinfo* CreateCinfo(bool& arCreated);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x008C8460 XB1.2.1 0x827DC198 PC1.2 0x00720740 PC1.1 0x00799240 PC1.0 0x00799430 XB1.0 ?.
    virtual void Init(hkSerializableCinfo* arInfo);
    // Name src: EXE. Args src: OR PDB.
    // FUNCTION PC1.2.1 0x008C8660 XB1.2.1 0x827DC3B0 PC1.2 0x00720940 PC1.1 0x00799410 PC1.0 0x00799600 XB1.0 ?.
    virtual void GetViewerStrings(NiViewerStringsArray* apStrings);
    // FUNCTION PC1.2.1 0x008C8010 XB1.2.1 0x827DBB80 PC1.2 0x007202F0 PC1.1 0x00798E50 PC1.0 0x00799040 XB1.0 ?.
    virtual ~bhkCylinderShape();

    // Creates the Havok cylinder from two end points and a radius.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x008C82D0 XB1.2.1 0x827DBF20 PC1.2 0x007205B0 PC1.1 0x007990D0 PC1.0 0x007992C0 XB1.0 ?.
    void Init(const hkVector4& arTop, const hkVector4& arBottom, float afRad);

    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x008C8080 XB1.2.1 0x827DBBF8 PC1.2 0x00720360 PC1.1 0x00798EB0 PC1.0 0x007990A0 XB1.0 ?.
    void GetCinfo(hkCylinderShapeCinfo& arInfo);

    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x008C84F0 XB1.2.1 0x827DC260 PC1.2 0x007207D0 PC1.1 0x007992C0 PC1.0 0x007994B0 XB1.0 ?.
    virtual void BuildDisplayGeometry(NiNode* apNode);

    // GLOBAL PC1.2.1 0x00BA8140 XB1.2.1 ? PC1.2 0x00B9CB40 PC1.1 0x00B6576C PC1.0 0x00B4BAF4 XB1.0 ?. Name src: OR PDB
    static UInt32 iCount;
    // Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
    // FUNCTION PC1.2.1 F0x008B6A30 XB1.2.1 ? PC1.2 F0x0071C1F0 PC1.1 F0x00766A70 PC1.0 F0x0075E240 XB1.0 ?.
    virtual void LoadBinary(NiStream& stream);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x008BD910 XB1.2.1 ? PC1.2 F0x00716DA0 PC1.1 F0x0078F770 PC1.0 F0x0078FF90 XB1.0 ?.
    virtual void KillCinfo(bool abCreated);
};

#endif
