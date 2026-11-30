// File src: OR PDB (W:/Altar/Oblivion/Sources/BSHavok/bhkListShape.h).
#ifndef BSHAVOK_BHKLISTSHAPE_H
#define BSHAVOK_BHKLISTSHAPE_H

#include "BSHavok/bhkShapeCollection.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include <hkcollide/shape/hkShape.h>
#include "Types.h"
#include "BSHavok/bhkCharacterListener.h"

class hkShape;
template <class T> class NiTArray;
typedef NiTArray<char*> NiViewerStringsArray;
class NiNode;

// Havok cinfo of a list shape: the child shapes and their collision filter infos.
// Type location src: FNV PDB.
// CLASS hkListShapeCinfo. Name src: OR PDB
class hkListShapeCinfo : public hkShapeCollectionCinfo
{
public:
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    hkListShapeCinfo() {}
    // FUNCTION PC1.2.1 0x00893510 XB1.2.1 0x8279A070 PC1.2 0x006EB920 PC1.1 0x0071C160 PC1.0 0x0071D440 XB1.0 ?.
    ~hkListShapeCinfo();

    hkArray<hkShape*> m_childShapes;         // 04. Name src: OR PDB
    hkArray<UInt32> m_childShapeFilterInfo;      // 10. Name src: OR PDB
};

// CLASS bhkListShape. Name src: EXE
class hkListShape;

class hkVector4;

// Type location src: OR PDB.
class bhkListShape : public bhkShapeCollection
{
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    hkShapeKey GetFirstKey();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    hkShapeKey GetNextKey(hkShapeKey aiOldKey);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    UInt32 GetCollisionFilterInfo(hkShapeKey aiKey);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    hkListShape* operator*() { return this ? (hkListShape*)phkObject : 0; }
    // Size of the construction info read by LoadCInfo.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x008904B0 XB1.2.1 ? PC1.2 F0x007FDAF0 PC1.1 F0x00719210 PC1.0 F0x0071A4C0 XB1.0 ?.
    virtual UInt32 QCinfoSize() { return 0x1c; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x008904A0 XB1.2.1 0x82798ED8 PC1.2 0x006E88A0 PC1.1 0x00719200 PC1.0 0x0071A4B0 XB1.0 ?.
    NiDeclareRTTI;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x008A0EF0 XB1.2.1 0x827D59C0 PC1.2 0x006F9340 PC1.1 0x007330B0 PC1.0 0x00733280 XB1.0 ?.
    static NiObject* CreateObject();
    // Name src: EXE. Args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x008A1A00 XB1.2.1 0x827D68C0 PC1.2 0x006F9E60 PC1.1 0x00733B10 PC1.0 0x00733CE0 XB1.0 ?.
    virtual void GetViewerStrings(NiViewerStringsArray* apStrings);
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bhkListShape() { ++iCount; }
    // FUNCTION PC1.2.1 0x00890410 XB1.2.1 0x82798E70 PC1.2 0x006E8810 PC1.1 0x00719180 PC1.0 0x0071A430 XB1.0 ?.
    bhkListShape(hkListShapeCinfo* arInfo);
    // Name src: Gamebryo 1.2.2.6. Args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x008A0FA0 XB1.2.1 0x827D5A38 PC1.2 0x006F93F0 PC1.1 0x00733140 PC1.0 0x00733310 XB1.0 ?.
    virtual NiObject* CreateClone(NiCloningProcess& arCloneData);
    // Name src: Gamebryo 1.2.2.6. Args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x008A1320 XB1.2.1 0x827D6020 PC1.2 0x006F9780 PC1.1 0x00733480 PC1.0 0x00733650 XB1.0 ?.
    virtual bool RegisterStreamables(NiStream& arStream);
    // Name src: Gamebryo 1.2.2.6. Args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x008A1090 XB1.2.1 0x827D5BF0 PC1.2 0x006F94E0 PC1.1 0x00733220 PC1.0 0x007333F0 XB1.0 ?.
    virtual void LoadBinary(NiStream& arStream);
    // Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
    // FUNCTION PC1.2.1 0x008A15C0 XB1.2.1 0x827D6778 PC1.2 0x006F9A20 PC1.1 0x00733700 PC1.0 0x007338D0 XB1.0 ?.
    virtual void LinkObject(NiStream& arStream);
    // Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
    // FUNCTION PC1.2.1 0x008A1850 XB1.2.1 0x827D60E0 PC1.2 0x006F9CB0 PC1.1 0x00733970 PC1.0 0x00733B40 XB1.0 ?.
    virtual void SaveBinary(NiStream& arStream);
protected:
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x008A1440 XB1.2.1 0x827D6420 PC1.2 0x006F98A0 PC1.1 0x00733590 PC1.0 0x00733760 XB1.0 ?.
    virtual void Link(bool abAttach);
public:
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x008A1AE0 XB1.2.1 0x827D69C8 PC1.2 0x006F9F40 PC1.1 0x00733C20 PC1.0 0x00733DC0 XB1.0 ?.
    virtual void KillCinfo(bool abCreated);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x008A1170 XB1.2.1 0x827D5E20 PC1.2 0x006F95D0 PC1.1 0x007332F0 PC1.0 0x007334C0 XB1.0 ?.
    virtual void Init(hkSerializableCinfo* arInfo);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x008A17E0 XB1.2.1 0x827D66C8 PC1.2 0x006F9C40 PC1.1 0x00733900 PC1.0 0x00733AD0 XB1.0 ?.
    virtual hkSerializableCinfo* CreateCinfo(bool& arCreated);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    hkListShapeCinfo* QCinfoPtr() { bool bCreated; return (hkListShapeCinfo*)CreateCinfo(bCreated); }
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x008A10D0 XB1.2.1 0x827D5AF8 PC1.2 0x006F9530 PC1.1 0x00733260 PC1.0 0x00733430 XB1.0 ?.
    virtual void CopyMembers(bhkSerializable* apDest, NiCloningProcess& arCloneData);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x008A1470 XB1.2.1 0x827D6478 PC1.2 0x006F98D0 PC1.1 0x007335C0 PC1.0 0x00733790 XB1.0 ?.
    virtual bool CanShare(NiCloningProcess& arCloneData);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x008A14F0 XB1.2.1 0x827D6558 PC1.2 0x006F9950 PC1.1 0x00733640 PC1.0 0x00733810 XB1.0 ?.
    virtual void BuildDisplayGeometry(NiNode* apNode);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x008A1560 XB1.2.1 0x827D6610 PC1.2 0x006F99C0 PC1.1 0x007336A0 PC1.0 0x00733870 XB1.0 ?.
    virtual MATERIAL_TYPE QSubMaterial(UInt32 aiKey);
    // FUNCTION PC1.2.1 0x008A0E80 XB1.2.1 0x827D5970 PC1.2 0x006F92D0 PC1.1 0x00733050 PC1.0 0x00733220 XB1.0 ?.
    virtual ~bhkListShape();

    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x008A16D0 XB1.2.1 0x827D5C68 PC1.2 0x006F9B30 PC1.1 0x00733800 PC1.0 0x007339D0 XB1.0 ?.
    void GetCinfo(hkListShapeCinfo& arInfo);
protected:
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x008A1390 XB1.2.1 0x827D6298 PC1.2 0x006F97F0 PC1.1 0x007334E0 PC1.0 0x007336B0 XB1.0 ?.
    void AddbhkShapeRef();
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x008A13E0 XB1.2.1 0x827D6350 PC1.2 0x006F9840 PC1.1 0x00733530 PC1.0 0x00733700 XB1.0 ?.
    void RembhkShapeRef();
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    SInt32 GetNumChildShapes();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    hkShape* GetChildhkShape(SInt32 aiAt);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bhkShape* GetChildShape(SInt32 aiAt);

    // GLOBAL PC1.2.1 0x00BA7D58 XB1.2.1 ? PC1.2 0x00B9C758 PC1.1 0x00B62F50 PC1.0 0x00B492D0 XB1.0 ?. Name src: OR PDB
    static UInt32 iCount;
    // Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
    // FUNCTION PC1.2.1 F0x008A1ED0 XB1.2.1 ? PC1.2 0x006F9520 PC1.1 F0x0079A4A0 PC1.0 F0x00757C80 XB1.0 ?.
    virtual bool IsEqual(NiObject* object);
};

// FUNCTION PC1.2.1 0x00890410 XB1.2.1 0x82798E70 PC1.2 0x006E8810 PC1.1 0x00719180 PC1.0 0x0071A430 XB1.0 ?.
inline bhkListShape::bhkListShape(hkListShapeCinfo* arInfo)
{
    Init((hkSerializableCinfo*)arInfo);
    ++iCount;
}

#endif
