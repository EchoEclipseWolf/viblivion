// File src: OR PDB (W:/Altar/Oblivion/Sources/BSHavok/bhkRigidBody.h).
#ifndef BSHAVOK_BHKRIGIDBODY_H
#define BSHAVOK_BHKRIGIDBODY_H

#include "BSHavok/bhkEntity.h"
#include "BSHavok/bhkConvert.h"
#include "BSHavok/bhkWorldObject.h"
#include "BSShared/NiTSimpleList.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint3.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiQuaternion.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSmartPointer.h"
#include <hkdynamics/common/hkMaterial.h>
#include <hkdynamics/entity/hkRigidBody.h>
#include <hkdynamics/entity/hkRigidBodyCinfo.h>
#include <intrin.h>
#include "SDK/BSMemory/MemoryHeap.h"
#include "Types.h"

class NiPoint3;
class bhkSerializable;
class bhkWorld;
class hkRigidBody;

// The list of actions and constraints attached to a rigid body.
// FUNCTION PC1.2.1 0x00532DF0 XB1.2.1 0x8228A750 PC1.2 0x00677730 PC1.1 0x0052AA30 PC1.0 0x0052AF80 XB1.0 ?.
template <> NiTSimpleList<NiPointer<bhkSerializable> >::NiTSimpleList(NiPointer<bhkSerializable> aspItem);
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008A4070 XB1.2.1 0x827B3CE0 PC1.2 0x00701770 PC1.1 0x00735F70 PC1.0 0x00736120 XB1.0 ?.
template <> void NiTSimpleList<NiPointer<bhkSerializable> >::AddHead(NiPointer<bhkSerializable> aspItem);
template <> void NiTSimpleList<NiPointer<bhkSerializable> >::RemoveAll();
template <> bool NiTSimpleList<NiPointer<bhkSerializable> >::IsEmpty() const;
// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x0067A760 XB1.2.1 ? PC1.2 F0x005387B0 PC1.1 F0x00664310 PC1.0 F0x00664480 XB1.0 ?.
template <> void NiTSimpleList<NiPointer<bhkSerializable> >::Remove(NiPointer<bhkSerializable> aspItem);

// The world object head of a rigid body cinfo: filter, shape and an entry array.
// Type location src: inferred.
// CLASS hkEntityCinfo. Name src: OR PDB
struct hkEntityCinfo : public hkWorldObjectCinfo  // Name src: OR PDB
{
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    hkEntityCinfo()
    {
        m_collisionResponse = hkMaterial::RESPONSE_SIMPLE_CONTACT;
        m_processContactCallbackDelay = 0xFFFF;
    }

    hkEnum<hkMaterial::ResponseType, signed char> m_collisionResponse; // 18. Name src: OR PDB
    hkUint16 m_processContactCallbackDelay;  // 1A. Name src: OR PDB
};

// Creation info of a rigid body: a world object head followed by the Havok cinfo.
// CLASS bhkRigidBodyCinfo. Name src: OR PDB
struct __declspec(align(16)) bhkRigidBodyCinfo : public hkEntityCinfo
{
    bhkRigidBodyCinfo();
    // Scales the cinfo by a factor.
    void Scale(float afScale);
    // Fills this cinfo from an old (pre version 6) cinfo block.
    // Name src: OR PDB
    bhkRigidBodyCinfo& operator=(const struct oldhkRigidBodyCinfo& arOld);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    hkRigidBodyCinfo& GetHK() { return hk; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetMotionType(hkMotion::MotionType aeType) { hk.m_motionType = aeType; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    hkMotion::MotionType GetMotionType() { return hk.m_motionType; }
    // Copies the filter and shape of the head into the Havok cinfo.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void ToHK() { hk.m_collisionFilterInfo = m_collisionFilterInfo; hk.m_shape = m_shape; }
    // Fixes up a loaded cinfo: caps the linear velocity.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void Endian() { if (hk.m_maxLinearVelocity > 250.0f) hk.m_maxLinearVelocity = 250.0f; }
    // Copies the filter and shape of the Havok cinfo into the head.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void FromHK() { m_collisionFilterInfo = hk.m_collisionFilterInfo; m_shape = hk.m_shape; m_broadPhaseType = BROAD_PHASE_ENTITY; }
    const char* GetQualityTypeString();

    // Name src: EXE.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static void* operator new(size_t uiSize)
    {
        char* pRaw = (char*)g_formHeap.AllocateMemory(uiSize + 0x10, 1);
        UInt8 ucPad = 0x10 - ((UInt8)(uintptr_t)pRaw & 0xF);
        pRaw += ucPad;
        pRaw[-1] = ucPad;
        return pRaw;
    }
    // Name src: EXE.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static void operator delete(void*) {}

    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetCollisionFilter(UInt32 auiFilter) { m_collisionFilterInfo = auiFilter; hk.m_collisionFilterInfo = auiFilter; }
    // Name src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetShape(hkShape* apShape) { m_shape = apShape; hk.m_shape = apShape; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetInertiaTensor(const hkMatrix3& arTensor) { hk.m_inertiaTensor = arTensor; }

protected:
    hkRigidBodyCinfo hk;  // 20
public:
};

// Type location src: OR PDB.
// CLASS bhkRigidBody. Name src: EXE
class bhkRigidBody : public bhkEntity
{
	friend class NiTreeCtrl;
	friend class bhkEntityListener;
public:
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x008A3EB0 XB1.2.1 0x827AD800 PC1.2 0x006FC300 PC1.1 0x00735DD0 PC1.0 0x00735F80 XB1.0 ?.
    static void CalculateCOMAndMassRecursive(NiAVObject* apObject, hkVector4& aCenter, float& afMass);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x008A5720 XB1.2.1 0x827AF0D8 PC1.2 0x006FDAB0 PC1.1 0x00737620 PC1.0 0x00737730 XB1.0 ?.
    static void RemoveAllActionConstraints(NiAVObject* node);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x008A5580 XB1.2.1 0x827AED60 PC1.2 0x006FD910 PC1.1 0x007373F0 PC1.0 0x00737500 XB1.0 ?.
    static void SetFixed(NiAVObject* apObject, bool abFix);
protected:
    // GLOBAL PC1.2.1 0x00B2EB00 XB1.2.1 0x82A50F6C PC1.2 0x00B24918 PC1.1 0x00AE644C PC1.0 0x00AD0E3C XB1.0 ?. Name src: OR PDB
    static bool bStartInactive;
public:
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x008BD670 XB1.2.1 ? PC1.2 F0x007159D0 PC1.1 F0x00770770 PC1.0 F0x0078ED40 XB1.0 ?.
    virtual void KillCinfo(bool abCreated);
    // GLOBAL PC1.2.1 0x00BA7D80 XB1.2.1 ? PC1.2 0x00B9C780 PC1.1 0x00B62F78 PC1.0 0x00B492F8 XB1.0 ?. Name src: OR PDB
    static UInt32 iCount;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x00533340 XB1.2.1 0x82287C68 PC1.2 0x00533200 PC1.1 0x00527E30 PC1.0 0x00528320 XB1.0 ?.
    NiDeclareRTTI;
    // FUNCTION PC1.2.1 0x008A4150 XB1.2.1 0x827ADAC8 PC1.2 0x006FC4C0 PC1.1 0x00736040 PC1.0 0x007361F0 XB1.0 ?.
    bhkRigidBody();
    // FUNCTION PC1.2.1 0x00533290 XB1.2.1 0x82287AC0 PC1.2 0x00533150 PC1.1 0x00527D90 PC1.0 0x00528280 XB1.0 ?.
    bhkRigidBody(bhkRigidBodyCinfo* arInfo);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x008A41F0 XB1.2.1 0x827ADB38 PC1.2 0x006FC560 PC1.1 0x007360D0 PC1.0 0x00736280 XB1.0 ?.
    static NiObject* CreateObject();
    // Name src: Gamebryo 1.2.2.6. Args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x008A58C0 XB1.2.1 0x827B0238 PC1.2 0x006FDC50 PC1.1 0x007377A0 PC1.0 0x007378B0 XB1.0 ?.
    virtual NiObject* CreateClone(NiCloningProcess& arCloneData);
    // Name src: EXE. Args src: OR PDB.
    // FUNCTION PC1.2.1 0x008A5C10 XB1.2.1 0x827AF9D0 PC1.2 0x006FDFA0 PC1.1 0x00737AD0 PC1.0 0x00737AB0 XB1.0 ?.
    virtual void GetViewerStrings(NiViewerStringsArray* apStrings);
protected:
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x008A5280 XB1.2.1 0x827ADE88 PC1.2 0x006FD610 PC1.1 0x00737110 PC1.0 0x00737220 XB1.0 ?.
    static void AddMotionType(NiViewerStringsArray* apStrings, hkMotion::MotionType aeType);
public:
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x008A5980 XB1.2.1 0x827AF548 PC1.2 0x006FDD10 PC1.1 0x00737850 PC1.0 0x00737960 XB1.0 ?.
    virtual hkSerializableCinfo* CreateCinfo(bool& arCreated);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bhkRigidBodyCinfo* QCinfoPtr() { bool bCreated; return (bhkRigidBodyCinfo*)CreateCinfo(bCreated); }
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x008A4260 XB1.2.1 0x827ACAC8 PC1.2 0x006FC5D0 PC1.1 0x00736130 PC1.0 0x007362E0 XB1.0 ?.
    virtual void Init(hkSerializableCinfo* arInfo);
    // Name src: Gamebryo 1.2.2.6. Args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x008A44F0 XB1.2.1 0x827ADC40 PC1.2 0x006FC860 PC1.1 0x00736390 PC1.0 0x00736540 XB1.0 ?.
    virtual void LoadBinary(NiStream& arStream);
    // Name src: Gamebryo 1.2.2.6. Args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x008A45A0 XB1.2.1 0x827ADD00 PC1.2 0x006FC910 PC1.1 0x00736440 PC1.0 0x007365F0 XB1.0 ?.
    virtual bool RegisterStreamables(NiStream& arStream);
    // Name src: Gamebryo 1.2.2.6. Args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x008A5120 XB1.2.1 0x827AF800 PC1.2 0x006FD4B0 PC1.1 0x00736FB0 PC1.0 0x007370C0 XB1.0 ?.
    virtual void SaveBinary(NiStream& arStream);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x008A48C0 XB1.2.1 0x827AE358 PC1.2 0x006FCC30 PC1.1 0x00736730 PC1.0 0x007368E0 XB1.0 ?.
    virtual bool Add(bhkWorld* apWorld);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x008A4A60 XB1.2.1 0x827AE648 PC1.2 0x006FCDD0 PC1.1 0x00736900 PC1.0 0x00736AB0 XB1.0 ?.
    virtual bool ForceAdd(bhkWorld* apWorld);
    // Adds a marker at the centre of mass to the debug display.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x008A30E0 XB1.2.1 0x827AC620 PC1.2 0x006FB530 PC1.1 0x007350A0 PC1.0 0x007351E0 XB1.0 ?.
    virtual NiAVObject* CreateDisplayGeometry(NiNode* apNode);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x008A2ED0 XB1.2.1 0x827AC378 PC1.2 0x006FB320 PC1.1 0x00734E90 PC1.0 0x00735040 XB1.0 ?.
    virtual hkVector4& GetPosition(hkVector4& arPos);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x008A2F10 XB1.2.1 0x827AC3C0 PC1.2 0x006FB360 PC1.1 0x00734ED0 PC1.0 0x00735080 XB1.0 ?.
    virtual hkQuaternion& GetRotation(hkQuaternion& arRot);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x008A2F50 XB1.2.1 0x827AC408 PC1.2 0x006FB3A0 PC1.1 0x00734F10 PC1.0 0x007350C0 XB1.0 ?.
    virtual void SetPosition(const hkVector4& arPos);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x008A2F80 XB1.2.1 0x827AC450 PC1.2 0x006FB3D0 PC1.1 0x00734F40 PC1.0 0x007350F0 XB1.0 ?.
    virtual void SetRotation(const hkQuaternion& arRot);
    // Gamebryo-typed position/rotation accessors (Havok units scaled to game units).
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004D6900 XB1.2.1 0x822250D8 PC1.2 0x004D6910 PC1.1 0x004CD0B0 PC1.0 0x004CD270 XB1.0 ?.
    void GetPosition(NiPoint3& arPos);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004D6950 XB1.2.1 0x82225078 PC1.2 0x004D6960 PC1.1 0x004CD0E0 PC1.0 0x004CD2A0 XB1.0 ?.
    void GetRotation(NiQuaternion& arRot);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004D69A0 XB1.2.1 0x82224F28 PC1.2 0x004D69B0 PC1.1 0x004CD120 PC1.0 0x004CD2E0 XB1.0 ?.
    void SetPosition(const NiPoint3& arPos)
    {
        hkVector4 hkv;
        hkv(0) = NI2HK(arPos.x);
        hkv(1) = NI2HK(arPos.y);
        hkv(2) = NI2HK(arPos.z);
        SetPosition(hkv);
    }
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004D6A00 XB1.2.1 0x82224E78 PC1.2 0x004D6A10 PC1.1 0x004CD170 PC1.0 0x004CD330 XB1.0 ?.
    void SetRotation(const NiQuaternion& arRot)
    {
        hkQuaternion kRotation;
        kRotation.m_vec(0) = arRot.m_fX;
        kRotation.m_vec(1) = arRot.m_fY;
        kRotation.m_vec(2) = arRot.m_fZ;
        kRotation.m_vec(3) = arRot.m_fW;
        kRotation.m_vec.normalize4();
        SetRotation(kRotation);
    }
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x008A3420 XB1.2.1 0x827ACD50 PC1.2 0x006FB870 PC1.1 0x007353E0 PC1.0 0x00735520 XB1.0 ?.
    virtual bool SetMotionType(hkMotion::MotionType aeMotion);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x008A2FB0 XB1.2.1 0x827AC498 PC1.2 0x006FB400 PC1.1 0x00734F70 PC1.0 0x00735120 XB1.0 ?.
    virtual void SetPosRot(const hkVector4& arPos, const hkQuaternion& arRot);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x008A2FF0 XB1.2.1 0x827AC4E8 PC1.2 0x006FB440 PC1.1 0x00734FB0 PC1.0 0x00735160 XB1.0 ?.
    virtual hkVector4& GetCenterOfMassLocal(hkVector4& arCOM);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x008A3030 XB1.2.1 0x827AC530 PC1.2 0x006FB480 PC1.1 0x00734FF0 PC1.0 0x007351A0 XB1.0 ?.
    virtual hkVector4& GetCenterOfMassInWorld(hkVector4& arCOM);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x008A3070 XB1.2.1 0x827AC578 PC1.2 0x006FB4C0 PC1.1 0x00735030 PC1.0 0x007355C0 XB1.0 ?.
    virtual hkTransform& GetTransform(hkTransform& arTrans);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x008A3D30 XB1.2.1 0x827AD6F0 PC1.2 0x006FC180 PC1.1 0x00735C70 PC1.0 0x00735E20 XB1.0 ?.
    virtual void GetAabb(hkAabb& arOut);
    // Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
    // FUNCTION PC1.2.1 0x008A50E0 XB1.2.1 0x827AF7A0 PC1.2 0x006FD470 PC1.1 0x00736F70 PC1.0 0x00737080 XB1.0 ?.
    virtual void LinkObject(NiStream& arStream);
    // Name src: Gamebryo 1.2.2.6. Args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x008A2EB0 XB1.2.1 0x827ABE08 PC1.2 0x006FB300 PC1.1 0x00734E70 PC1.0 0x00735020 XB1.0 ?.
    virtual bool IsEqual(NiObject* apObject);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00533350 XB1.2.1 0x82287C78 PC1.2 0x00533210 PC1.1 0x00527E40 PC1.0 0x00528330 XB1.0 ?.
    virtual UInt32 QCinfoSize();
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x008A5A20 XB1.2.1 0x827AF5E8 PC1.2 0x006FDDB0 PC1.1 0x00737900 PC1.0 0x00738130 XB1.0 ?.
    virtual SInt32 LoadCInfo(NiStream& arStream);
protected:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008A53C0 XB1.2.1 0x827AE1B8 PC1.2 0x006FD750 PC1.1 0x00737240 PC1.0 0x00737350 XB1.0 ?.
    virtual void Kill();
public:
    // FUNCTION PC1.2.1 0x008A5820 XB1.2.1 0x827AF220 PC1.2 0x006FDBB0 PC1.1 0x00737710 PC1.0 0x00737820 XB1.0 ?.
    virtual ~bhkRigidBody();

    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004D9960 XB1.2.1 0x82224D58 PC1.2 0x004D9960 PC1.1 0x004CF510 PC1.0 0x004CF710 XB1.0 ?.
    void SetLinearVelocity(const NiPoint3& arVel);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004D99E0 XB1.2.1 0x82224C48 PC1.2 0x004D99E0 PC1.1 0x004CF580 PC1.0 0x004CF780 XB1.0 ?.
    void SetAngularVelocity(const NiPoint3& arVel);
    // Velocities in Gamebryo units; zero without a Havok body. Names unknown.
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x004D98E0 XB1.2.1 ? PC1.2 0x004D98E0 PC1.1 0x004CF460 PC1.0 0x004CF660 XB1.0 ?.
    void GetLinearVelocity(NiPoint3& arPos);
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x004D9920 XB1.2.1 ? PC1.2 0x004D9920 PC1.1 0x004CF4A0 PC1.0 0x004CF6A0 XB1.0 ?.
    void GetAngularVelocity(NiPoint3& arPos);

    // Fills a cinfo from the Havok body.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x008A2DE0 XB1.2.1 0x827AC298 PC1.2 0x006FB230 PC1.1 0x00734D60 PC1.0 0x00734F10 XB1.0 ?.
    void GetCinfo(bhkRigidBodyCinfo& arInfo);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004D6A70 XB1.2.1 0x82224B60 PC1.2 0x004D6A80 PC1.1 0x004CD1C0 PC1.0 0x004CD380 XB1.0 ?.
    float GethkMaxLinearVelocity();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008A2D20 XB1.2.1 0x827AC008 PC1.2 0x006FB170 PC1.1 - PC1.0 - XB1.0 ?.
    const float GetMaxAngularVelocity();
    // Attaches an action or constraint.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x008A46C0 XB1.2.1 0x827AE008 PC1.2 0x006FCA30 PC1.1 0x00736550 PC1.0 0x00736700 XB1.0 ?.
    void AddActCon(bhkSerializable* apActCon);
    // Replaces the constraints of the body with fixed ones.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008A4BA0 XB1.2.1 0x827AE898 PC1.2 0x006FCF10 PC1.1 0x00736A50 PC1.0 0x00736C00 XB1.0 ?.
    void Fix();
    // Reverses Fix: puts the stored constraints back into the world.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008A53E0 XB1.2.1 0x827AEB50 PC1.2 0x006FD770 PC1.1 0x00737260 PC1.0 0x00737370 XB1.0 ?.
    void UnFix();
    // Adds the attached actions and constraints to a world.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x008A47C0 XB1.2.1 0x827AE1F0 PC1.2 0x006FCB30 PC1.1 0x00736640 PC1.0 0x007367F0 XB1.0 ?.
    void AddActConToWorld(bhkWorld* apWorld);
    // Drives the body to a Gamebryo-space pose within one physics frame (zero velocities when already there).
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x008A3900 XB1.2.1 0x827AD308 PC1.2 0x006FBD50 PC1.1 0x007358C0 PC1.0 0x00735A70 XB1.0 ?.
    void ApplyHardKeyframe(NiPoint3& arPosition, NiQuaternion& arRotation);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x008A34C0 XB1.2.1 0x827ACE48 PC1.2 0x006FB910 PC1.1 0x00735480 PC1.0 0x00735630 XB1.0 ?.
    void ApplyKeyframe(const hkVector4& arPosition, const class hkQuaternion& arRotation, float afInvDeltaTime, float afBlend);
    // Number of attached actions and constraints.
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x008A4740 XB1.2.1 0x827AE0D0 PC1.2 0x006FCAB0 PC1.1 0x007365C0 PC1.0 0x00736770 XB1.0 ?.
    UInt32 GetActConCount();
    // Removes every attached constraint and action from its world and empties the list.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008A5600 XB1.2.1 ? PC1.2 0x006FD990 PC1.1 0x00737470 PC1.0 0x00737580 XB1.0 ?.
    void RemoveActionConstraints();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x008A4E30 XB1.2.1 0x827AF2D8 PC1.2 0x006FD210 PC1.1 0x00736D20 PC1.0 0x00736ED0 XB1.0 ?.
    void CopyMembers(bhkSerializable* apDest, NiCloningProcess& arCloneData);
    // Mass of the body, or 0.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00535AC0 XB1.2.1 0x8228A6D8 PC1.2 0x005359D0 PC1.1 0x0052A4B0 PC1.0 0x0052AA00 XB1.0 ?.
    float GetDynamicMass();
    // Maximum linear velocity of the body in Gamebryo units.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008A31B0 XB1.2.1 ? PC1.2 0x006FB600 PC1.1 0x00735150 PC1.0 0x00735290 XB1.0 ?.
    float GetMaxLinearVelocity();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x008A3E00 XB1.2.1 0x827AC720 PC1.2 0x006FC250 PC1.1 0x00735D30 PC1.0 0x00735EE0 XB1.0 ?.
    void GetAabbLocal(hkAabb& arOut);

protected:
    NiTSimpleList<NiPointer<bhkSerializable> > ActionConstraint;       // 10. Name src: OR PDB
    UInt32 iFlags;                   // 18. Name src: OR PDB

public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static bhkRigidBody* Getbhk(const hkWorldObject* apObject) { return (bhkRigidBody*)const_cast<hkWorldObject*>(apObject)->getUserData(); }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 0x821CF3D0 PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool IsActive() { if (Gethk()) return Gethk()->isActive(); return false; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    hkRigidBody* Gethk() const { return static_cast<hkRigidBody*>(phkObject); }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool QOkToMove();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    hkRigidMotion* GetStoredDynamicMotion();
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetMass(float afMass);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    hkRigidBody* operator*() { return this ? (hkRigidBody*)phkObject : 0; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0047DE30 XB1.2.1 ? PC1.2 0x0047DC50 PC1.1 0x004764E0 PC1.0 0x004765C0 XB1.0 ?.
    float GetMass()
    {
        hkRigidBody* pBody = operator*();
        return pBody ? pBody->getMass() : 0.0f;
    }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004B6D90 XB1.2.1 0x827AA840 PC1.2 0x004B6B20 PC1.1 0x004AE1F0 PC1.0 0x004AE380 XB1.0 ?.
    hkMotion::MotionType GetMotionType() { hkRigidBody* pBody = this ? (hkRigidBody*)phkObject : 0; return pBody ? pBody->getMotionType() : hkMotion::MOTION_FIXED; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    const hkVector4& GetLinearVelocity() { hkRigidBody* pBody = this ? (hkRigidBody*)phkObject : 0; return pBody ? pBody->getLinearVelocity() : hkVector4Zero; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    const hkVector4& GetAngularVelocity() { hkRigidBody* pBody = this ? (hkRigidBody*)phkObject : 0; return pBody ? pBody->getAngularVelocity() : hkVector4Zero; }
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x004D6AB0 XB1.2.1 0x82224F88 PC1.2 0x004D6AC0 PC1.1 0x004CD1F0 PC1.0 0x004CD3B0 XB1.0 ?.
    void SetActive(bool abTF)
    {
        hkRigidBody* pBody = this ? (hkRigidBody*)phkObject : 0;
        if (pBody)
        {
            MarkWrite();
            if (abTF)
                pBody->activate();
            else
                pBody->deactivate();
            MarkWrite();
        }
    }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004D6AF0 XB1.2.1 0x82224DE0 PC1.2 0x004D6B00 PC1.1 0x004CD230 PC1.0 0x004CD3F0 XB1.0 ?.
    void SetLinearVelocity(const hkVector4& arVelocity)
    {
        hkRigidBody* pBody = this ? (hkRigidBody*)phkObject : 0;
        if (pBody)
        {
            MarkWrite();
            pBody->setLinearVelocity(arVelocity);
            MarkWrite();
        }
    }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004D6B30 XB1.2.1 0x82224CC0 PC1.2 0x004D6B40 PC1.1 0x004CD270 PC1.0 0x004CD430 XB1.0 ?.
    void SetAngularVelocity(const hkVector4& arVelocity)
    {
        hkRigidBody* pBody = this ? (hkRigidBody*)phkObject : 0;
        if (pBody)
        {
            MarkWrite();
            pBody->setAngularVelocity(arVelocity);
            MarkWrite();
        }
    }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004D6B70 XB1.2.1 ? PC1.2 0x004D6B80 PC1.1 0x004CD2B0 PC1.0 0x004CD470 XB1.0 ?.
    void SethkMaxLinearVelocity(float afMax)
    {
        hkRigidBody* pBody = this ? (hkRigidBody*)phkObject : 0;
        if (pBody)
            pBody->getRigidMotion()->getMotionState()->m_maxLinearVelocity = afMax;
    }
    // Bits of iFlags.
    // Enum src: OR PDB
    // Type location src: OR PDB.
    enum FLAGS
    {
        WIND = 1,
        DYNAMIC = 2,
        FIXEDCONSTRAINTS = 4,
        UNDERWATER = 8,
        BATCH_ADD_BODY = 16,
        BATCH_REMOVE_BODY = 32,
    };
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    UInt32 GetFlags(UInt32 auiMask) { return iFlags & auiMask; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetFlags(UInt32 auiFlags, bool abSet) { if (abSet) iFlags |= auiFlags; else iFlags &= ~auiFlags; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void ClearFlags(UInt32 auiFlags) { iFlags &= ~auiFlags; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool QFlags(UInt32 auiFlags) { return (iFlags & auiFlags) != 0; }

    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x008A3180 XB1.2.1 ? PC1.2 0x006FB5D0 PC1.1 0x00735120 PC1.0 0x00735260 XB1.0 ?.
    static void SetDeactivatorValues(float afHighTrans, float afHighRot, float afLowTrans, float afLowRot);
public:
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x008A4000 XB1.2.1 0x827AD938 PC1.2 0x006FC450 PC1.1 0x00735F10 PC1.0 0x007360C0 XB1.0 ?.
    static void CalculateTotalCenterOfMass(NiAVObject* apObject, hkVector4* apPosition, float* apMass);
};

// Centre of mass and total mass of the rigid bodies under a scene graph object.

#if DECOMP_LTCG
#include "Gamebryo2.0/CORELIBS/NiMain/NiTArray.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSmartPointer.h"
template <> void NiTArray<NiPointer<bhkRigidBody> >::SetAt(unsigned int index, const NiPointer<bhkRigidBody>& element);
#endif

// FUNCTION PC1.2.1 0x008A4150 XB1.2.1 0x827ADAC8 PC1.2 0x006FC4C0 PC1.1 0x00736040 PC1.0 0x007361F0 XB1.0 ?.
inline bhkRigidBody::bhkRigidBody()
    : ActionConstraint(NiPointer<bhkSerializable>(0))
{
    iFlags = 0;
    ++iCount;
}

// FUNCTION PC1.2.1 0x00533290 XB1.2.1 0x82287AC0 PC1.2 0x00533150 PC1.1 0x00527D90 PC1.0 0x00528280 XB1.0 ?.
inline bhkRigidBody::bhkRigidBody(bhkRigidBodyCinfo* arInfo)
    : ActionConstraint(NiPointer<bhkSerializable>(0))
{
    iFlags = 0;
    Init((hkSerializableCinfo*)arInfo);
    ++iCount;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004D9960 XB1.2.1 0x82224D58 PC1.2 0x004D9960 PC1.1 0x004CF510 PC1.0 0x004CF710 XB1.0 ?.
inline void bhkRigidBody::SetLinearVelocity(const NiPoint3& arVel)
{
    hkVector4 hkv;
    hkv(0) = NI2HK(arVel.x);
    hkv(1) = NI2HK(arVel.y);
    hkv(2) = NI2HK(arVel.z);
    if (this)
    {
        hkRigidBody* pb = static_cast<hkRigidBody*>(phkObject);
        if (pb)
        {
            MarkWrite();
            pb->activate();
            pb->getRigidMotion()->setLinearVelocity(hkv);
            MarkWrite();
        }
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004D99E0 XB1.2.1 0x82224C48 PC1.2 0x004D99E0 PC1.1 0x004CF580 PC1.0 0x004CF780 XB1.0 ?.
inline void bhkRigidBody::SetAngularVelocity(const NiPoint3& arVel)
{
    hkVector4 hkv;
    hkv(0) = arVel.x;
    hkv(1) = arVel.y;
    hkv(2) = arVel.z;
    if (this)
    {
        hkRigidBody* pb = static_cast<hkRigidBody*>(phkObject);
        if (pb)
        {
            MarkWrite();
            pb->activate();
            pb->getRigidMotion()->setAngularVelocity(hkv);
            MarkWrite();
        }
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline hkRigidMotion* bhkRigidBody::GetStoredDynamicMotion()
{
    hkRigidBody* pBody = operator*();
    return pBody ? pBody->getStoredDynamicMotion() : 0;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00535AC0 XB1.2.1 0x8228A6D8 PC1.2 0x005359D0 PC1.1 0x0052A4B0 PC1.0 0x0052AA00 XB1.0 ?.
inline float bhkRigidBody::GetDynamicMass()
{
    hkRigidMotion* pMotion = GetStoredDynamicMotion();
    float fMass;
    if (pMotion)
        fMass = pMotion->getMass();
    else
        fMass = GetMass();
    return fMass;
}

#if OBLIVION_VERSION < OBLIVION_1_2_0214
// Header inline before 1.2: 1.0/1.1 inline it into callers, 1.2 calls the .cpp copy.
// Name src: OR PDB.
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void bhkRigidBody::GetPosition(NiPoint3& arPos)
{
    hkVector4 kPosition;
    HK2NI(&arPos, &GetPosition(kPosition));
}
#endif

#endif
