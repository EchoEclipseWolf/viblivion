// File src: OR PDB (W:/Altar/Oblivion/Sources/BSHavok/bhkWorldObject.h).
#ifndef BSHAVOK_BHKWORLDOBJECT_H
#define BSHAVOK_BHKWORLDOBJECT_H

#include "BSHavok/bhkCollisionFilter.h"
#include "BSHavok/bhkSerializable.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStream.h"
#include <hkdynamics/common/hkProperty.h>
#include <hkdynamics/phantom/hkShapePhantom.h>
#include <hkdynamics/world/hkWorldObject.h>
#include "Types.h"


#include <hkbase/htl/hkArray.h>
#include "Types.h"
class hkShape;

// World object part of a Havok cinfo as the game reads it back: filter, shape and an 8-byte property array.
// Type location src: FNV PDB.
// CLASS hkWorldObjectCinfo. Name src: OR PDB
class hkWorldObjectCinfo : public hkSerializableCinfo  // Name src: OR PDB
{
public:
    // Name src: OR PDB
    // Type location src: OR PDB.
    enum BroadPhaseType
    {
        BROAD_PHASE_INVALID = 0,
        BROAD_PHASE_ENTITY = 1,
        BROAD_PHASE_PHANTOM = 2,
        BROAD_PHASE_MAX_ID = 3
    };

    // Type location src: inferred.
    struct Property
    {
        // Name src: OR PDB.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        Property() {}
        UInt32 m_key;  // Name src: OR PDB
        UInt32 m_value;  // Name src: OR PDB
    };

    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    hkWorldObjectCinfo()
    {
        m_collisionFilterInfo = 0;
        m_shape = 0;
        m_broadPhaseType = BROAD_PHASE_ENTITY;
    }

    unsigned int m_collisionFilterInfo; // 00. Name src: OR PDB
    const hkShape* m_shape;             // 04. Name src: OR PDB
    hkEnum<BroadPhaseType, signed char> m_broadPhaseType; // 08. Name src: OR PDB
    hkArray<Property> m_properties;     // 0C. Name src: OR PDB
public:
	CFilter& GetCFilter();
};

class NiCloningProcess;
class hkWorldObjectCinfo;
class NiPoint3;
class NiNode;
class NiAVObject;
class NiQuaternion;
template <class T> class NiTArray;
typedef NiTArray<char*> NiViewerStringsArray;

// Type location src: OR PDB.
// CLASS bhkWorldObject. Name src: EXE
class bhkWorldObject : public bhkSerializable
{
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    hkWorldObjectCinfo* QCinfoPtr() { bool bCreated; return (hkWorldObjectCinfo*)CreateCinfo(bCreated); }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x0089D940 XB1.2.1 0x827A9F48 PC1.2 0x006F78A0 PC1.1 F0x0072AD00 PC1.0 F0x0072AFB0 XB1.0 ?.
    virtual hkWorld* GethkWorld();
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x00531DA0 XB1.2.1 0x82286C78 PC1.2 0x005319E0 PC1.1 0x00526740 PC1.0 0x00526C70 XB1.0 ?.
    NiDeclareRTTI;
    // Name src: EXE. Args src: OR PDB.
    // FUNCTION PC1.2.1 0x0089FB70 XB1.2.1 0x827ABCB8 PC1.2 0x006F7FC0 PC1.1 0x0072E2E0 PC1.0 0x0072E5A0 XB1.0 ?.
    virtual void GetViewerStrings(NiViewerStringsArray* apStrings);
    // Name src: Gamebryo 1.2.2.6. Args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0089F390 XB1.2.1 0x827AB338 PC1.2 0x006F77C0 PC1.1 0x0072DB00 PC1.0 0x0072DDD0 XB1.0 ?.
    virtual bool RegisterStreamables(NiStream& arStream);
    // Sets or clears the collision-disabled bit of the filter info.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0089F520 XB1.2.1 ? PC1.2 0x006F7970 PC1.1 0x0072DC90 PC1.0 0x0072DF60 XB1.0 ?.
    void EnableCollision(bool abTF);
    // True when the Havok object carries a property with this key (null-safe on this).
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x00890A10 XB1.2.1 0x82799350 PC1.2 0x006E8E00 PC1.1 0x007196B0 PC1.0 0x0071A950 XB1.0 ?.
    bool HasProperty(UInt32 auiKey);
    // Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
    // FUNCTION PC1.2.1 0x0089F350 XB1.2.1 0x827AB2D0 PC1.2 0x006F7780 PC1.1 0x0072DAC0 PC1.0 0x0072DD90 XB1.0 ?.
    virtual void LinkObject(NiStream& arStream);
    // Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
    // FUNCTION PC1.2.1 0x0089F8E0 XB1.2.1 0x827ABA08 PC1.2 0x006F7D30 PC1.1 0x0072E060 PC1.0 0x0072E320 XB1.0 ?.
    virtual void LoadBinary(NiStream& arStream);
    // Name src: Gamebryo 1.2.2.6. Args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0089F9A0 XB1.2.1 0x827ABB00 PC1.2 0x006F7DF0 PC1.1 0x0072E120 PC1.0 0x0072E3E0 XB1.0 ?.
    virtual void SaveBinary(NiStream& arStream);
    // Builds the world object part of both cinfos; the retail result is only the base comparison.
    // Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
    // FUNCTION PC1.2.1 0x0089FA50 XB1.2.1 0x827ABBE0 PC1.2 0x006F7EA0 PC1.1 0x0072E1D0 PC1.0 0x0072E490 XB1.0 ?.
    virtual bool IsEqual(NiObject* apObject);
protected:
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0089F3D0 XB1.2.1 0x827AB4C0 PC1.2 0x006F7800 PC1.1 0x0072DB40 PC1.0 0x0072DE10 XB1.0 ?.
    virtual void Link(bool abAttach);
public:
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0089F470 XB1.2.1 0x827AB550 PC1.2 0x006F78C0 PC1.1 0x0072DBE0 PC1.0 0x0072DEB0 XB1.0 ?.
    virtual bool Add(class bhkWorld* apWorld);
    // Refreshes the collision filter of the Havok object in its world. Name src: OR PDB
    virtual void UpdateCFilter() = 0;
    // Adds the object to a world even when it is already part of one.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00531DB0 XB1.2.1 0x82286C88 PC1.2 0x005319F0 PC1.1 0x00526750 PC1.0 0x00526C80 XB1.0 ?.
    virtual bool ForceAdd(class bhkWorld* apWorld);
    // Builds the debug display of the shape under a node (created when null), coloured by collision layer.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0089F730 XB1.2.1 0x827AB810 PC1.2 0x006F7B80 PC1.1 0x0072DE90 PC1.0 0x0072E150 XB1.0 ?.
    virtual NiAVObject* CreateDisplayGeometry(NiNode* apNode);
    // The motion slots 0x23-0x2C (GetPosition ...
    // FUNCTION PC1.2.1 0x0089F2E0 XB1.2.1 0x827AB140 PC1.2 0x006F7710 PC1.1 0x0072DA60 PC1.0 0x0072DD30 XB1.0 ?.
    virtual ~bhkWorldObject();

    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bhkWorldObject() { ++iCount; }

    // GLOBAL PC1.2.1 0x00BA7D34 XB1.2.1 ? PC1.2 0x00B9C734 PC1.1 0x00B62A58 PC1.0 0x00B48DD8 XB1.0 ?. Name src: OR PDB
    static UInt32 iCount;

    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    hkWorldObject* Gethk() const { return static_cast<hkWorldObject*>(phkObject); }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    hkWorldObject* operator*() { return this ? (hkWorldObject*)phkObject : 0; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static hkPropertyValue GetProperty(const hkWorldObject* apObject, UInt32 auiKey) { return apObject->getProperty(auiKey); }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    hkPropertyValue GetProperty(UInt32 auiKey) { return GetProperty(Gethk(), auiKey); }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void AddProperty(UInt32 auiKey, hkPropertyValue& arValue) { if (this && phkObject) Gethk()->addProperty(auiKey, arValue); }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void RemoveProperty(UInt32 auiKey) { if (this && phkObject) Gethk()->removeProperty(auiKey); }
    // Scene graph node stored as a Havok property; the key defaults to NiAVObject::ms_RTTI.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0089F6B0 XB1.2.1 0x827AB760 PC1.2 0x006F7B00 PC1.1 0x0072DE20 PC1.0 0x0072E0E0 XB1.0 ?.
    NiAVObject* GetAVObject(UInt32 auiKey);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0089F650 XB1.2.1 0x827AB6D0 PC1.2 0x006F7AA0 PC1.1 0x0072DDC0 PC1.0 0x0072E080 XB1.0 ?.
    void SetAVObject(NiAVObject* apNode, UInt32 auiKey);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00494EF0 XB1.2.1 ? PC1.2 0x00494E00 PC1.1 - PC1.0 - XB1.0 ?.
    hkCollidable* GetCollidable() { hkWorldObject* pObject = **this; return pObject ? pObject->getCollidable() : 0; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    hkShape* GethkShape() { hkCollidable* pCollidable = GetCollidable(); return pCollidable ? const_cast<hkShape*>(pCollidable->getShape()) : 0; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    class bhkShape* GetShape() { hkCollidable* pCollidable = GetCollidable(); return pCollidable && pCollidable->getShape() ? (class bhkShape*)pCollidable->getShape()->getUserData() : 0; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static bhkWorldObject* Getbhk(const hkWorldObject* apObject) { return (bhkWorldObject*)const_cast<hkWorldObject*>(apObject)->getUserData(); }

    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetCollisionFilter(CFilter aiFilter) { hkCollidable* pCollidable = GetCollidable(); if (pCollidable) pCollidable->setCollisionFilterInfo(aiFilter.iFilter); }
    // Collision filter info of the Havok object.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00497340 XB1.2.1 ? PC1.2 0x00497200 PC1.1 0x0048F9E0 PC1.0 0x0048FD40 XB1.0 ?.
    CFilter GetCollisionFilter()
    {
        CFilter kFilter;
        hkCollidable* pCollidable = GetCollidable();
        kFilter.iFilter = pCollidable ? pCollidable->getCollisionFilterInfo() : 0;
        return kFilter;
    }
    // Copies the Havok object state to apDest through the cinfo.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0089F5D0 XB1.2.1 0x827AB200 PC1.2 0x006F7A20 PC1.1 0x0072DD40 PC1.0 0x0072E000 XB1.0 ?.
    void CopyMembers(bhkSerializable* apDest, NiCloningProcess& arCloneData);
    // Fills the common world object part of a cinfo.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0089F580 XB1.2.1 0x827AB190 PC1.2 0x006F79D0 PC1.1 0x0072DCF0 PC1.0 0x0072DFB0 XB1.0 ?.
    void GetCinfo(hkWorldObjectCinfo& arInfo);
    // Writes the transform of the Havok object to apOut.
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x006848D0 XB1.2.1 0x82440DC8 PC1.2 0x006842B0 PC1.1 0x0066DDB0 PC1.0 0x0066E090 XB1.0 ?.
    void GetTransform(struct hkTransform* arTrans);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0089F4D0 XB1.2.1 0x827AB5F0 PC1.2 0x006F7920 PC1.1 0x0072DC40 PC1.0 0x0072DF10 XB1.0 ?.
    void SetCollisionGroup(UInt32 aiGroup);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0089F570 XB1.2.1 0x827C9D28 PC1.2 0x006F79C0 PC1.1 0x0072DCE0 PC1.0 0x0076F360 XB1.0 ?.
    void MarkWrite();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0047DE20 XB1.2.1 ? PC1.2 0x00531A40 PC1.1 F0x0072DCE0 PC1.0 F0x0076F360 XB1.0 ?.
    hkReferencedObject* MarkRead();
    // Writes the Gamebryo transform of the Havok object to apOut.
    // Applies a Gamebryo transform to the Havok object.
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x008B7210 XB1.2.1 0x827C58F0 PC1.2 0x0070F5F0 PC1.1 0x00765D90 PC1.0 0x00766090 XB1.0 ?.
    void SetTransform(const class NiTransform* apIn);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00607840 XB1.2.1 0x8239DB40 PC1.2 0x00607690 PC1.1 0x005F7650 PC1.0 0x005F7740 XB1.0 ?.
    bool IsAddedToWorld();

protected:
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void AddbhkShapeRef();
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void RembhkShapeRef();
};

// Collidable of a Havok world object, or null for a null object.
// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline hkCollidable* bhkGetCollidable(hkWorldObject* apObject)
{
    return apObject ? apObject->getCollidable() : 0;
}

// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x006848D0 XB1.2.1 0x82440DC8 PC1.2 0x006842B0 PC1.1 0x0066DDB0 PC1.0 0x0066E090 XB1.0 ?.
inline void bhkWorldObject::GetTransform(hkTransform* arTrans)
{
    if (!this)
        return;
    hkShapePhantom* pPhantom = (hkShapePhantom*)phkObject;
    if (!pPhantom)
        return;
    MarkWrite();
    *arTrans = pPhantom->getTransform();
    MarkWrite();
}

// Name src: inferred.
// FUNCTION PC1.2.1 0x00531D80 XB1.2.1 ? PC1.2 0x005319C0 PC1.1 0x00526720 PC1.0 0x00526C50 XB1.0 ?.
UInt32 GetNewCollisionSystemGroup();
// Name src: inferred.
// FUNCTION PC1.2.1 0x00531DE0 XB1.2.1 ? PC1.2 0x00531A20 PC1.1 0x00526780 PC1.0 0x00526CB0 XB1.0 ?.
void* GetbhkWorldFromhkWorld(void* apObject);

#endif
