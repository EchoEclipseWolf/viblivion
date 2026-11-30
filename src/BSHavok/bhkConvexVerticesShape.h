// File src: OR PDB (W:/Altar/Oblivion/Sources/BSHavok/bhkConvexVerticesShape.h).
#ifndef BSHAVOK_BHKCONVEXVERTICESSHAPE_H
#define BSHAVOK_BHKCONVEXVERTICESSHAPE_H

#include "BSHavok/bhkConvexShape.h"
#include "BSHavok/bhkSphereRepShape.h"
#include "BSHavok/bhkConvert.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Types.h"

// Havok cinfo of a convex vertices shape: the hull points and the plane equations.
// Type location src: OR PDB.
// CLASS hkConvexVerticesShapeCinfo. Name src: OR PDB
struct hkConvexVerticesShapeCinfo : public hkConvexShapeCinfo
{
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    hkConvexVerticesShapeCinfo() {}
    // FUNCTION PC1.2.1 0x008C8DB0 XB1.2.1 0x827DCA80 PC1.2 0x00721090 PC1.1 0x00799B50 PC1.0 0x00799D40 XB1.0 ?.
    ~hkConvexVerticesShapeCinfo();
    hkArray<hkVector4> m_vertices;      // 08. Name src: OR PDB
    hkArray<hkVector4> m_planeEquations; // 14. Name src: OR PDB
};

template <class T> class NiTArray;
typedef NiTArray<char*> NiViewerStringsArray;

// CLASS bhkConvexVerticesShape. Name src: EXE
class hkConvexVerticesShape;

// Type location src: OR PDB.
class bhkConvexVerticesShape : public bhkConvexShape
{
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    hkConvexVerticesShape* operator*() { return (hkConvexVerticesShape*)phkObject; }
    // Size of the construction info read by LoadCInfo.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x00564C90 XB1.2.1 ? PC1.2 F0x00564BF0 PC1.1 F0x00557F20 PC1.0 F0x00558570 XB1.0 ?.
    virtual UInt32 QCinfoSize() { return 0x20; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x008C8880 XB1.2.1 ? PC1.2 0x00720B60 PC1.1 0x00799690 PC1.0 0x00799880 XB1.0 ?.
    NiDeclareRTTI;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x008C8900 XB1.2.1 0x827DC748 PC1.2 0x00720BE0 PC1.1 0x00799700 PC1.0 0x007998F0 XB1.0 ?.
    static NiObject* CreateObject();
    // Name src: EXE. Args src: OR PDB.
    // FUNCTION PC1.2.1 0x008C8FF0 XB1.2.1 0x827DCE70 PC1.2 0x007212D0 PC1.1 0x00799D70 PC1.0 0x00799FA0 XB1.0 ?.
    virtual void GetViewerStrings(NiViewerStringsArray* apStrings);
    // FUNCTION PC1.2.1 0x008C8830 XB1.2.1 0x827DC668 PC1.2 0x00720B10 PC1.1 0x00799640 PC1.0 0x00799830 XB1.0 ?.
    bhkConvexVerticesShape();
    // Name src: Gamebryo 1.2.2.6. Args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x008C8970 XB1.2.1 0x827DC790 PC1.2 0x00720C50 PC1.1 0x00799760 PC1.0 0x00799950 XB1.0 ?.
    virtual NiObject* CreateClone(NiCloningProcess& arCloneData);
    // Name src: Gamebryo 1.2.2.6. Args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x008C8A30 XB1.2.1 0x827DCA00 PC1.2 0x00720D10 PC1.1 0x00799810 PC1.0 0x00799A00 XB1.0 ?.
    virtual void LoadBinary(NiStream& arStream);
    // Name src: Gamebryo 1.2.2.6. Args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x008C8E70 XB1.2.1 0x827DCB28 PC1.2 0x00721150 PC1.1 0x00799C00 PC1.0 0x00799DF0 XB1.0 ?.
    virtual void SaveBinary(NiStream& arStream);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x008C8AA0 XB1.2.1 0x827DC830 PC1.2 0x00720D80 PC1.1 0x00799880 PC1.0 0x00799A70 XB1.0 ?.
    virtual void CopyMembers(bhkSerializable* apDest, NiCloningProcess& arCloneData);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x008C8D40 XB1.2.1 0x827DCDB0 PC1.2 0x00721020 PC1.1 0x00799AE0 PC1.0 0x00799CD0 XB1.0 ?.
    virtual hkSerializableCinfo* CreateCinfo(bool& arCreated);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    hkConvexVerticesShapeCinfo* QCinfoPtr() { bool bCreated; return (hkConvexVerticesShapeCinfo*)CreateCinfo(bCreated); }
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x008C9040 XB1.2.1 0x827DCEE8 PC1.2 0x00721320 PC1.1 0x00799DC0 PC1.0 0x00799FF0 XB1.0 ?.
    virtual void KillCinfo(bool abCreated);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x008C8B60 XB1.2.1 0x827DC908 PC1.2 0x00720E40 PC1.1 0x00799930 PC1.0 0x00799B20 XB1.0 ?.
    virtual void Init(hkSerializableCinfo* arInfo);
    // FUNCTION PC1.2.1 0x008C8890 XB1.2.1 0x827DC6D0 PC1.2 0x00720B70 PC1.1 0x007996A0 PC1.0 0x00799890 XB1.0 ?.
    virtual ~bhkConvexVerticesShape();

    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x008C8C50 XB1.2.1 0x827DCCA0 PC1.2 0x00720F30 PC1.1 0x00799A00 PC1.0 0x00799BF0 XB1.0 ?.
    void GetCinfo(hkConvexVerticesShapeCinfo& arInfo);

    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x008C9070 XB1.2.1 0x827DCF48 PC1.2 0x00721350 PC1.1 0x00799DF0 PC1.0 0x0079A020 XB1.0 ?.
    virtual void BuildDisplayGeometry(NiNode* apNode);

    // GLOBAL PC1.2.1 0x00BA814C XB1.2.1 ? PC1.2 0x00B9CB4C PC1.1 0x00B65778 PC1.0 0x00B4BB00 XB1.0 ?. Name src: OR PDB
    static UInt32 iCount;
};

// FUNCTION PC1.2.1 0x008C8830 XB1.2.1 0x827DC668 PC1.2 0x00720B10 PC1.1 0x00799640 PC1.0 0x00799830 XB1.0 ?.
inline bhkConvexVerticesShape::bhkConvexVerticesShape()
{
    ++iCount;
}

#endif
