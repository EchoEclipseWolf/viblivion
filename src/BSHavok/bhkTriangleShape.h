// File src: OR PDB (W:/Altar/Oblivion/Sources/BSHavok/bhkTriangleShape.h).
#ifndef BSHAVOK_BHKTRIANGLESHAPE_H
#define BSHAVOK_BHKTRIANGLESHAPE_H

#include "BSHavok/bhkConvexShape.h"
#include "BSHavok/bhkSphereRepShape.h"
#include "BSHavok/bhkConvert.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Types.h"

// Havok cinfo of a triangle: three corner points.
// Type location src: FNV PDB.
// CLASS hkTriangleShapeCinfo. Name src: OR PDB
struct hkTriangleShapeCinfo : public hkConvexShapeCinfo
{
    // FUNCTION PC1.2.1 0x008C3F40 XB1.2.1 ? PC1.2 0x0071C200 PC1.1 0x007950C0 PC1.0 0x007952B0 XB1.0 ?.
    hkTriangleShapeCinfo();

    bhkVector4 m_vertexA;                // 10. Name src: OR PDB
    bhkVector4 m_vertexB;                // 20. Name src: OR PDB
    bhkVector4 m_vertexC;                // 30. Name src: OR PDB
};

template <class T> class NiTArray;
typedef NiTArray<char*> NiViewerStringsArray;

// CLASS bhkTriangleShape. Name src: EXE
class hkTriangleShape;

// Type location src: OR PDB.
class bhkTriangleShape : public bhkConvexShape
{
public:
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x008B6950 XB1.2.1 ? PC1.2 F0x00707970 PC1.1 F0x00757FB0 PC1.0 F0x0079AC60 XB1.0 ?.
    virtual void KillCinfo(bool abCreated);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    hkTriangleShape* operator*() { return (hkTriangleShape*)phkObject; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    inline const hkVector4* GethkVertices();
    // Size of the construction info read by LoadCInfo.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x00532D70 XB1.2.1 ? PC1.2 F0x005329D0 PC1.1 F0x006821A0 PC1.0 F0x00799030 XB1.0 ?.
    virtual UInt32 QCinfoSize() { return 0x40; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x008C3C50 XB1.2.1 0x827D6A28 PC1.2 0x0071BF30 PC1.1 0x00794E00 PC1.0 0x00795020 XB1.0 ?.
    NiDeclareRTTI;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x008C3D20 XB1.2.1 0x827D6CA8 PC1.2 0x0071C000 PC1.1 0x00794EC0 PC1.0 0x007950E0 XB1.0 ?.
    static NiObject* CreateObject();
    // Name src: EXE. Args src: OR PDB.
    // FUNCTION PC1.2.1 0x008C4130 XB1.2.1 0x827D7258 PC1.2 0x0071C3F0 PC1.1 0x007952A0 PC1.0 0x00795490 XB1.0 ?.
    virtual void GetViewerStrings(NiViewerStringsArray* apStrings);
    // FUNCTION PC1.2.1 0x008C3C00 XB1.2.1 0x827D6A38 PC1.2 0x0071BEE0 PC1.1 0x00794DB0 PC1.0 0x00794FD0 XB1.0 ?.
    bhkTriangleShape();
    // Name src: Gamebryo 1.2.2.6. Args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x008C3D90 XB1.2.1 0x827D6CF0 PC1.2 0x0071C070 PC1.1 0x00794F20 PC1.0 0x00795140 XB1.0 ?.
    virtual NiObject* CreateClone(NiCloningProcess& arCloneData);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x008C3E50 XB1.2.1 0x827D6D90 PC1.2 0x0071C130 PC1.1 0x00794FD0 PC1.0 0x007951F0 XB1.0 ?.
    virtual void CopyMembers(bhkSerializable* apDest, NiCloningProcess& arCloneData);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x008C3FC0 XB1.2.1 0x827D71C8 PC1.2 0x0071C280 PC1.1 0x00795140 PC1.0 0x00795330 XB1.0 ?.
    virtual hkSerializableCinfo* CreateCinfo(bool& arCreated);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x008C4010 XB1.2.1 0x827D6F60 PC1.2 0x0071C2D0 PC1.1 0x007951A0 PC1.0 0x00795390 XB1.0 ?.
    virtual void Init(hkSerializableCinfo* arInfo);
    // FUNCTION PC1.2.1 0x008C3C60 XB1.2.1 0x827D6AA0 PC1.2 0x0071BF40 PC1.1 0x00794E10 PC1.0 0x00795030 XB1.0 ?.
    virtual ~bhkTriangleShape();

    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x008C3CD0 XB1.2.1 0x827C7368 PC1.2 0x0071BFB0 PC1.1 0x00794E70 PC1.0 0x00795090 XB1.0 ?.
    void GetCinfo(hkTriangleShapeCinfo& arInfo);

    // GLOBAL PC1.2.1 0x00BA8100 XB1.2.1 ? PC1.2 0x00B9CB00 PC1.1 0x00B6572C PC1.0 0x00B4BAB4 XB1.0 ?. Name src: OR PDB
    static UInt32 iCount;
    // Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
    // FUNCTION PC1.2.1 F0x008B6A30 XB1.2.1 ? PC1.2 0x0071C1F0 PC1.1 F0x00766A70 PC1.0 F0x0075E240 XB1.0 ?.
    virtual void LoadBinary(NiStream& stream);
};

#endif
