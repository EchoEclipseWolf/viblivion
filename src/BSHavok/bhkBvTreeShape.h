// File src: OR PDB (W:/Altar/Oblivion/Sources/BSHavok/bhkBvTreeShape.h).
#ifndef BSHAVOK_BHKBVTREESHAPE_H
#define BSHAVOK_BHKBVTREESHAPE_H

#include "BSHavok/bhkShape.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStream.h"
#include "Types.h"
#include <hkcollide/shape/bvTree/hkBvTreeShape.h>

class bhkShapeCollection;

class hkShape;
template <class T> class NiTArray;
typedef NiTArray<char*> NiViewerStringsArray;

// Common head of the bounding volume tree cinfos.
// CLASS hkBvTreeShapeCinfo. Name src: OR PDB
class hkShapeCollection;
// Type location src: FNV PDB.
struct hkBvTreeShapeCinfo : public hkShapeCinfo
{
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    hkBvTreeShapeCinfo() : m_shapeCollection(0) {}

    const hkShapeCollection* m_shapeCollection; // 04. Name src: OR PDB
};

// CLASS bhkBvTreeShape. Name src: EXE
class hkBvTreeShape;

class hkShapeCollection;

// Type location src: OR PDB.
class bhkBvTreeShape : public bhkShape
{
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    hkBvTreeShapeCinfo* QCinfoPtr() { bool bCreated; return (hkBvTreeShapeCinfo*)CreateCinfo(bCreated); }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    const hkShapeCollection* GethkShapeCollection()
    {
        hkBvTreeShape* ps = **this;
        return ps ? ps->getShapeCollection() : 0;
    }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    hkBvTreeShape* operator*() { return this ? (hkBvTreeShape*)phkObject : 0; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x00532CA0 XB1.2.1 0x82287D30 PC1.2 0x00532900 PC1.1 0x00527620 PC1.0 0x00527B10 XB1.0 ?.
    NiDeclareRTTI;
    // Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
    // FUNCTION PC1.2.1 F0x008A1DB0 XB1.2.1 0x827BD358 PC1.2 F0x006FA210 PC1.1 F0x00733EA0 PC1.0 F0x00734050 XB1.0 ?.
    virtual void LoadBinary(NiStream& arStream);
    // Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
    // FUNCTION PC1.2.1 0x008B0320 XB1.2.1 0x827BD3C8 PC1.2 0x00708770 PC1.1 0x00757BA0 PC1.0 0x00757BC0 XB1.0 ?.
    virtual void LinkObject(NiStream& arStream);
    // Name src: Gamebryo 1.2.2.6. Args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x008B0360 XB1.2.1 0x827BD420 PC1.2 0x007087B0 PC1.1 0x00757BE0 PC1.0 0x00757C00 XB1.0 ?.
    virtual bool RegisterStreamables(NiStream& arStream);
    // Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
    // FUNCTION PC1.2.1 F0x008A1ED0 XB1.2.1 0x827DD158 PC1.2 F0x006F9520 PC1.1 F0x0079A4A0 PC1.0 0x00757C80 XB1.0 ?.
    virtual bool IsEqual(NiObject* object);
    // Name src: Gamebryo 1.2.2.6. Args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x008B03A0 XB1.2.1 0x827BD4A8 PC1.2 0x007087F0 PC1.1 0x00757C20 PC1.0 0x00757C40 XB1.0 ?.
    virtual void SaveBinary(NiStream& arStream);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x008B04A0 XB1.2.1 0x827BD6A0 PC1.2 0x007088F0 PC1.1 0x00757D20 PC1.0 0x00757D50 XB1.0 ?.
    virtual bool CanShare(NiCloningProcess& arCloneData);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x008B02B0 XB1.2.1 0x827BD290 PC1.2 0x00708700 PC1.1 0x00757B30 PC1.0 0x00757B50 XB1.0 ?.
    virtual void CopyMembers(bhkSerializable* apDest, NiCloningProcess& arCloneData);
protected:
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x008B03E0 XB1.2.1 0x827BD5A8 PC1.2 0x00708830 PC1.1 0x00757C60 PC1.0 0x00757C90 XB1.0 ?.
    virtual void Link(bool abAttach);
public:
    // Name src: EXE. Args src: OR PDB.
    // FUNCTION PC1.2.1 0x008B04D0 XB1.2.1 0x827BD6F0 PC1.2 0x00708920 PC1.1 0x00757D50 PC1.0 0x00757D80 XB1.0 ?.
    virtual void GetViewerStrings(NiViewerStringsArray* apStrings);
    // Wrapper of the shape collection under the tree.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00532DB0 XB1.2.1 0x82287D40 PC1.2 0x00532C70 PC1.1 0x00527720 PC1.0 0x00527C30 XB1.0 ?.
    virtual bhkShapeCollection* FindShapeCollection();
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x008B0470 XB1.2.1 0x827BD658 PC1.2 0x007088C0 PC1.1 0x00757CF0 PC1.0 0x00757D20 XB1.0 ?.
    virtual void BuildDisplayGeometry(NiNode* apNode);
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 0x82287C80 PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bhkBvTreeShape() { ++iCount; }
    // FUNCTION PC1.2.1 0x008B0210 XB1.2.1 0x827BD1E0 PC1.2 0x00708660 PC1.1 0x00757AA0 PC1.0 0x00757AC0 XB1.0 ?.
    virtual ~bhkBvTreeShape();

    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x008B0280 XB1.2.1 0x827BD230 PC1.2 0x007086D0 PC1.1 0x00757B00 PC1.0 0x00757B20 XB1.0 ?.
    void GetCinfo(hkBvTreeShapeCinfo& arInfo);

    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bhkShapeCollection* GetShapeCollection();
protected:
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void AddbhkShapeRef();
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void RembhkShapeRef();

public:
    // GLOBAL PC1.2.1 0x00BA7F98 XB1.2.1 ? PC1.2 0x00B9C998 PC1.1 0x00B63488 PC1.0 0x00B49808 XB1.0 ?. Name src: OR PDB
    static UInt32 iCount;
};

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00532DB0 XB1.2.1 0x82287D40 PC1.2 0x00532C70 PC1.1 0x00527720 PC1.0 0x00527C30 XB1.0 ?.
inline bhkShapeCollection* bhkBvTreeShape::FindShapeCollection()
{
    hkShape* pChild = (this && phkObject) ? (hkShape*)static_cast<hkBvTreeShape*>(phkObject)->getShapeCollection() : 0;
    if (pChild)
        return (bhkShapeCollection*)pChild->m_userData;
    return 0;
}

#endif
