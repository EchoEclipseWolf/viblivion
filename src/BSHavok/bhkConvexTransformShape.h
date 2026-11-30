// File src: OR PDB (W:/Altar/Oblivion/Sources/BSHavok/bhkConvexTransformShape.h).
#ifndef BSHAVOK_BHKCONVEXTRANSFORMSHAPE_H
#define BSHAVOK_BHKCONVEXTRANSFORMSHAPE_H

#include "BSHavok/bhkConvexShape.h"
#include "BSHavok/bhkSphereRepShape.h"
#include "BSHavok/bhkConvert.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "SDK/BSMemory/AlignedNew16.h"
#include "Types.h"

class hkShape;
class hkConvexShape;

// Havok cinfo of a convex transform shape: the wrapped shape and its transform.
// Type location src: FNV PDB.
// CLASS hkConvexTransformShapeCinfo. Name src: OR PDB
struct hkConvexTransformShapeCinfo : public hkConvexShapeCinfo
{
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NEW_DELETE_ALIGNED16
    inline hkConvexTransformShapeCinfo()
        : m_childShape(0)
    {
        m_transform.setIdentity();
    }

    const hkConvexShape* m_childShape;  // 08. Name src: OR PDB
    hkTransform m_transform;            // 10. Name src: OR PDB
};

// CLASS bhkConvexTransformShape. Name src: EXE
class hkConvexTransformShape;

class hkConvexShape;
class hkTransform;

// Type location src: OR PDB.
class bhkConvexTransformShape : public bhkConvexShape
{
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    inline const hkConvexShape* GetChildhkShape();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    inline const hkTransform& GethkTransform();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    hkConvexTransformShape* operator*() { return this ? (hkConvexTransformShape*)phkObject : 0; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    inline void GetTransform(hkTransform& arTransform);
    // Size of the construction info read by LoadCInfo.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x00563B80 XB1.2.1 ? PC1.2 F0x00563B00 PC1.1 F0x00557580 PC1.0 F0x00557BD0 XB1.0 ?.
    virtual UInt32 QCinfoSize() { return 0x50; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x008C9300 XB1.2.1 ? PC1.2 0x007215E0 PC1.1 0x0079A040 PC1.0 0x0079A290 XB1.0 ?.
    NiDeclareRTTI;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x008C93F0 XB1.2.1 0x827DD318 PC1.2 0x007216D0 PC1.1 0x0079A110 PC1.0 0x0079A300 XB1.0 ?.
    static NiObject* CreateObject();
    // FUNCTION PC1.2.1 0x008C92B0 XB1.2.1 0x827DD170 PC1.2 0x00721590 PC1.1 0x00799FF0 PC1.0 0x0079A240 XB1.0 ?.
    bhkConvexTransformShape();
    // Name src: EXE. Args src: OR PDB.
    // FUNCTION PC1.2.1 0x008C9AF0 XB1.2.1 0x827DDC18 PC1.2 0x00721DD0 PC1.1 0x0079A790 PC1.0 0x0079A9D0 XB1.0 ?.
    virtual void GetViewerStrings(NiViewerStringsArray* apStrings);
    // Name src: Gamebryo 1.2.2.6. Args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x008C9460 XB1.2.1 0x827DD360 PC1.2 0x00721740 PC1.1 0x0079A170 PC1.0 0x0079A360 XB1.0 ?.
    virtual NiObject* CreateClone(NiCloningProcess& arCloneData);
    // Name src: Gamebryo 1.2.2.6. Args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x008C96D0 XB1.2.1 0x827DD618 PC1.2 0x007219B0 PC1.1 0x0079A390 PC1.0 0x0079A580 XB1.0 ?.
    virtual void LoadBinary(NiStream& arStream);
    // Name src: Gamebryo 1.2.2.6. Args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x008C9710 XB1.2.1 0x827DD698 PC1.2 0x007219F0 PC1.1 0x0079A3D0 PC1.0 0x0079A5C0 XB1.0 ?.
    virtual void LinkObject(NiStream& arStream);
    // Name src: Gamebryo 1.2.2.6. Args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x008C9770 XB1.2.1 0x827DD700 PC1.2 0x00721A50 PC1.1 0x0079A420 PC1.0 0x0079A610 XB1.0 ?.
    virtual bool RegisterStreamables(NiStream& arStream);
    // Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
    // FUNCTION PC1.2.1 0x008C97B0 XB1.2.1 0x827DD788 PC1.2 0x00721A90 PC1.1 0x0079A460 PC1.0 0x0079A650 XB1.0 ?.
    virtual void SaveBinary(NiStream& arStream);
protected:
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x008C97F0 XB1.2.1 0x827DD880 PC1.2 0x00721AD0 PC1.1 0x0079A4B0 PC1.0 0x0079A690 XB1.0 ?.
    virtual void Link(bool abAttach);
public:
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x008C98E0 XB1.2.1 0x827DD9C0 PC1.2 0x00721BC0 PC1.1 0x0079A5A0 PC1.0 0x0079A7E0 XB1.0 ?.
    virtual hkSerializableCinfo* CreateCinfo(bool& arCreated);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    hkConvexTransformShapeCinfo* QCinfoPtr() { bool bCreated; return (hkConvexTransformShapeCinfo*)CreateCinfo(bCreated); }
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x008C95F0 XB1.2.1 0x827DD518 PC1.2 0x007218D0 PC1.1 0x0079A2D0 PC1.0 0x0079A4C0 XB1.0 ?.
    virtual void Init(hkSerializableCinfo* arInfo);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x008C9520 XB1.2.1 0x827DD400 PC1.2 0x00721800 PC1.1 0x0079A220 PC1.0 0x0079A410 XB1.0 ?.
    virtual void CopyMembers(bhkSerializable* apDest, NiCloningProcess& arCloneData);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x008C9880 XB1.2.1 0x827DD930 PC1.2 0x00721B60 PC1.1 0x0079A540 PC1.0 0x0079A720 XB1.0 ?.
    virtual bool CanShare(NiCloningProcess& arCloneData);
    // FUNCTION PC1.2.1 0x008C9310 XB1.2.1 0x827DD1E0 PC1.2 0x007215F0 PC1.1 0x0079A050 PC1.0 0x0079A2A0 XB1.0 ?.
    virtual ~bhkConvexTransformShape();

    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x008C9380 XB1.2.1 0x827DD258 PC1.2 0x00721660 PC1.1 0x0079A0B0 PC1.0 0x0079A780 XB1.0 ?.
    void GetCinfo(hkConvexTransformShapeCinfo& arInfo);

    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x008C9980 XB1.2.1 0x827DDAB8 PC1.2 0x00721C60 PC1.1 0x0079A640 PC1.0 0x0079A880 XB1.0 ?.
    virtual void BuildDisplayGeometry(NiNode* apNode);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bhkShape* GetChildShape();

    // GLOBAL PC1.2.1 0x00BA8158 XB1.2.1 ? PC1.2 0x00B9CB58 PC1.1 0x00B65784 PC1.0 0x00B4BB0C XB1.0 ?. Name src: OR PDB
    static UInt32 iCount;
    // Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
    // FUNCTION PC1.2.1 F0x008A1ED0 XB1.2.1 ? PC1.2 F0x006F9520 PC1.1 0x0079A4A0 PC1.0 F0x00757C80 XB1.0 ?.
    virtual bool IsEqual(NiObject* object);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x008BD910 XB1.2.1 ? PC1.2 F0x00716DA0 PC1.1 F0x0078F770 PC1.0 F0x0078FF90 XB1.0 ?.
    virtual void KillCinfo(bool abCreated);
protected:
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void AddbhkShapeRef();
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void RembhkShapeRef();
};

#endif
