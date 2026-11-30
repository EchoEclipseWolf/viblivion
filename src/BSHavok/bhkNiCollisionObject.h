// File src: OR PDB (W:/Altar/Oblivion/Sources/BSHavok/bhkNiCollisionObject.h).
#ifndef BSHAVOK_BHKNICOLLISIONOBJECT_H
#define BSHAVOK_BHKNICOLLISIONOBJECT_H

#include "Gamebryo2.0/CORELIBS/NiMain/NiAVObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCollisionObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSmartPointer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStream.h"
#include "Gamebryo2.0/CORELIBS/NiSystem/NiCriticalSection.h"
#include <hkdynamics/motion/hkMotion.h>
#include <hkdynamics/world/hkWorldObject.h>
#include "Types.h"

class NiAVObject;
class NiPoint3;
class NiTransform;
class bhkWorldObject;
template <class T> class NiTArray;
typedef NiTArray<char*> NiViewerStringsArray;

// Type location src: OR PDB.
// CLASS bhkNiCollisionObject. Name src: EXE
class bhkNiCollisionObject : public NiCollisionObject
{
	friend bhkWorldObject* FindHeaviestRigidBody(NiAVObject* ap3D);
	friend class Actor;
	friend class ArrowProjectile;
	friend class BSBipNode;
	friend class MagicBallProjectile;
	friend class MagicBoltProjectile;
	friend class MagicFogProjectile;
	friend class NiTreeCtrl;
	friend class PlayerCharacter;
	friend class RagDollData;
	friend class TESHavokUtilities;
	friend class TESObjectREFR;
	friend class TelekinesisEffect;
	friend class WeaponObject;
	friend class bhkBlendController;
	friend class bhkForceController;
	friend class bhkRigidBody;
	friend class bhkWorld;
public:
    // Enum src: OR PDB.
    // Type location src: OR PDB.
    enum TRANSCHANGEFLAGS
    {
        TC_NONE = 0,
        TC_POS = 1,
        TC_ROT = 2,
    };
    // Enum src: OR PDB.
    // Type location src: OR PDB.
    enum SYNCMODE
    {
        SYNC_BOTH = 0,
        SYNC_TOHAVOK = 1,
        SYNC_FROMHAVOK = 2,
        SYNC_NONE = 3,
    };
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x0060D0A0 XB1.2.1 ? PC1.2 F0x009569D0 PC1.1 F0x005287E0 PC1.0 F0x00463110 XB1.0 ?.
    virtual void RecreateWorldData();
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00897A20 XB1.2.1 0x827A09B0 PC1.2 0x006EFE70 PC1.1 0x00720590 PC1.0 0x007194E0 XB1.0 ?.
    static void ResetSim(NiAVObject* apObject, bool abRecurse);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x008975C0 XB1.2.1 0x827A0490 PC1.2 0x006EFA10 PC1.1 0x007200F0 PC1.0 0x00719040 XB1.0 ?.
    static bool GetLeftUp(NiAVObject* apBone, const char* auiArg);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00897580 XB1.2.1 0x827A0410 PC1.2 0x006EF9D0 PC1.1 0x007200B0 PC1.0 0x00719000 XB1.0 ?.
    static bool GetFaceUp(NiAVObject* apBone, const char* auiArg);
protected:
    // GLOBAL PC1.2.1 0x00BA7A84 XB1.2.1 ? PC1.2 0x00B9C484 PC1.1 0x00B62404 PC1.0 0x00B48784 XB1.0 ?. Name src: OR PDB
    static void (*pDebugDispFunc)(NiAVObject*);
public:
protected:
    // GLOBAL PC1.2.1 0x00BA7A88 XB1.2.1 ? PC1.2 0x00B9C488 PC1.1 0x00B62408 PC1.0 0x00B48788 XB1.0 ?. Name src: OR PDB
    static void (*pTransChangeFunc)(bhkNiCollisionObject* apObject, UInt32 auiChanges);
public:
protected:
    // GLOBAL PC1.2.1 0x00BA7A90 XB1.2.1 ? PC1.2 0x00B9C490 PC1.1 0x00B62410 PC1.0 0x00B48790 XB1.0 ?. Name src: OR PDB
    static bool bAlwaysReportTransform;
    // GLOBAL PC1.2.1 0x00BA7A8C XB1.2.1 0x82AEBF8C PC1.2 0x00B9C48C PC1.1 0x00B6240C PC1.0 0x00B4878C XB1.0 ?. Name src: OR PDB
    static SYNCMODE eSyncMode;
public:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x00897630 XB1.2.1 0x827A0640 PC1.2 0x006EFA80 PC1.1 0x00720160 PC1.0 0x007190B0 XB1.0 ?.
    NiDeclareRTTI;
    // FUNCTION PC1.2.1 0x00897600 XB1.2.1 0x827A05E0 PC1.2 0x006EFA50 PC1.1 0x00720130 PC1.0 0x00719080 XB1.0 ?.
    bhkNiCollisionObject();
    // Args src: OR PDB.
    // FUNCTION PC1.2.1 0x00897640 XB1.2.1 0x827A0650 PC1.2 0x006EFA90 PC1.1 0x00720170 PC1.0 0x007190C0 XB1.0 ?.
    explicit bhkNiCollisionObject(NiAVObject* apObject);
    // Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
    // FUNCTION PC1.2.1 0x00897B90 XB1.2.1 0x827A0C20 PC1.2 0x006EFFE0 PC1.1 0x00720700 PC1.0 0x00719650 XB1.0 ?.
    virtual void LoadBinary(NiStream& stream);
    // Name src: Gamebryo 1.2.2.6. Args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00897810 XB1.2.1 0x827A08A8 PC1.2 0x006EFC60 PC1.1 0x00720360 PC1.0 0x007192B0 XB1.0 ?.
    virtual void LinkObject(NiStream& arStream);
    // Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
    // FUNCTION PC1.2.1 0x00897850 XB1.2.1 0x827A03B0 PC1.2 0x006EFCA0 PC1.1 0x007203B0 PC1.0 0x00719300 XB1.0 ?.
    virtual bool RegisterStreamables(NiStream& arStream);
    // Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
    // FUNCTION PC1.2.1 0x00897BD0 XB1.2.1 0x827A0C88 PC1.2 0x006F0020 PC1.1 0x00720740 PC1.0 0x00719690 XB1.0 ?.
    virtual void SaveBinary(NiStream& arStream);
    // Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
    // FUNCTION PC1.2.1 0x00897880 XB1.2.1 0x827A0918 PC1.2 0x006EFCD0 PC1.1 0x007203E0 PC1.0 0x00719330 XB1.0 ?.
    virtual bool IsEqual(NiObject* apObject);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x00897510 XB1.2.1 0x827A02C0 PC1.2 0x006EF960 PC1.1 0x00720040 PC1.0 0x00718F90 XB1.0 ?.
    virtual void UpdateWorldData();
    // Name src: Gamebryo 1.2.2.6. Args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00898210 XB1.2.1 0x827A0D00 PC1.2 0x006F0660 PC1.1 0x00720D60 PC1.0 0x00719CB0 XB1.0 ?.
    virtual void AddViewerStrings(NiViewerStringsArray* apStrings);
    // Returns the zero vector here; derived classes would supply a velocity.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00563A00 XB1.2.1 0x8239E7F8 PC1.2 0x006CEA60 PC1.1 0x006B43A0 PC1.0 0x006B4210 XB1.0 ?.
    virtual NiPoint3 GetVelocity();
    // Pure in this class.
    virtual void hktoNiTransform() = 0;
    virtual void NitohkTransform() = 0;
    virtual void ClearVelocities() = 0;
    virtual void SetMotionType(hkMotion::MotionType aeMotionType, bhkWorldObject* apObject) = 0;
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00897AC0 XB1.2.1 0x827A0AE8 PC1.2 0x006EFF10 PC1.1 0x00720630 PC1.0 0x00719580 XB1.0 ?.
    virtual bool QKeyframe();
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool IsFaceDown();
    // Sets the scene graph object transform.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x008978D0 XB1.2.1 0x827A0FB8 PC1.2 0x006EFD20 PC1.1 0x00720430 PC1.0 0x00719380 XB1.0 ?.
    virtual void SetTransform(NiTransform& arTrans);
    // Shows (true) or hides (false) the wireframe collision display ("bhkColDisp") under the target node.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00897C20 XB1.2.1 0x827A1150 PC1.2 0x006F0070 PC1.1 0x00720780 PC1.0 0x007196D0 XB1.0 ?.
    virtual void SetDebugDisplay(bool abTF);
    // FUNCTION PC1.2.1 0x00897B00 XB1.2.1 0x827A0B78 PC1.2 0x006EFF50 PC1.1 0x00720670 PC1.0 0x007195C0 XB1.0 ?.
    virtual ~bhkNiCollisionObject();

    // Name src: inferred.
    // FUNCTION PC1.2.1 F0x00452A60 XB1.2.1 ? PC1.2 F0x0053AEB0 PC1.1 F0x0077DFD0 PC1.0 F0x007FF190 XB1.0 ?.
    NiAVObject* GetTargetObject() const;

protected:
    // Copies the common collision object state to a clone.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x008976D0 XB1.2.1 0x827A0740 PC1.2 0x006EFB20 PC1.1 0x00720230 PC1.0 0x00719180 XB1.0 ?.
    void CopyMembers(bhkNiCollisionObject* apDest, NiCloningProcess& arCloneData);

public:
    // Associates the Havok object and maintains its back-reference property.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00897670 XB1.2.1 0x827A06B0 PC1.2 0x006EFAC0 PC1.1 0x007201A0 PC1.0 0x007190F0 XB1.0 ?.
    void SetWorldObject(bhkWorldObject* apWorldObject);

    // Returns the collision object of the object when it is a bhkNiCollisionObject.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004A05E0 XB1.2.1 0x821CF490 PC1.2 0x004A0460 PC1.1 0x00498A10 PC1.0 0x00498B10 XB1.0 ?.
    static bhkNiCollisionObject* GetbhkNiCollisionObject(NiAVObject* apObject);
    // Property key under which a Havok world object stores its collision object.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static hkUint32 GetRTTIPtrID() { return (hkUint32)(uintptr_t)&ms_RTTI; }
    // Collision object stored on a Havok world object.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static bhkNiCollisionObject* Getbhk(const hkWorldObject* apBody)
    {
        return apBody ? (bhkNiCollisionObject*)apBody->getProperty(GetRTTIPtrID()).getPtr() : 0;
    }

    // Enables or disables collision of the Havok object of an object.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00897A90 XB1.2.1 0x827A0A78 PC1.2 0x006EFEE0 PC1.1 0x00720600 PC1.0 0x00719550 XB1.0 ?.
    static void EnableCollision(NiAVObject* apObject, bool abEnable);

    // GLOBAL PC1.2.1 0x00BA7A80 XB1.2.1 ? PC1.2 0x00B9C480 PC1.1 0x00B62400 PC1.0 0x00B48780 XB1.0 ?. Name src: OR PDB
    static SInt32 iCount;
    // Guards transform synchronization between Havok and the scene graph.
    // GLOBAL PC1.2.1 0x00BA7B00 XB1.2.1 0x82AEC000 PC1.2 0x00B9C500 PC1.1 0x00B62480 PC1.0 0x00B48800 XB1.0 ?. Name src: OR PDB
    static NiCriticalSection KeyframeCrit;

    // Enum src: OR PDB.
    // Type location src: OR PDB.
    enum bhkNiCollisionObjectFLAGS
    {
        ACTIVE_POS = 0x1,
        RESETTRANS_POS = 0x2,
        NOTIFY_POS = 0x4,
        SETLOCAL_POS = 0x8,
        DEBUGDISPLAY_POS = 0x10,
        USEVEL_POS = 0x20,
        RESET_POS = 0x40,
    };

protected:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetBit(bool abVal, UInt16 auMask) { if (abVal) m_uFlags |= auMask; else m_uFlags &= ~auMask; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool GetBit(UInt16 auMask) const { return (m_uFlags & auMask) != 0; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void Init();
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool QActive() { return GetBit(ACTIVE_POS); }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetActive(bool abActive) { SetBit(abActive, ACTIVE_POS); }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool QReset();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetReset(bool abReset);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool QNotify() { return GetBit(NOTIFY_POS); }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetNotify(bool abNotify);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool QSetLocal() { return GetBit(SETLOCAL_POS); }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetSetLocal(bool abSetLocal) { SetBit(abSetLocal, SETLOCAL_POS); }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool QDebugDisplay() { return GetBit(DEBUGDISPLAY_POS); }

protected:
    UInt16 m_uFlags;                       // 0C. Name src: OR PDB
    NiPointer<bhkWorldObject> spWorldObject;     // 10. Name src: OR PDB
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bhkWorldObject* GetWorldObject() { return spWorldObject; }
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static void SetTransChangeCallback(void (*apFunc)(bhkNiCollisionObject*, UInt32));
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static void SetDebugDisplayCallback(void (*apFunc)(NiAVObject*));
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static void (*GetDebugDisplayCallback())(NiAVObject*) { return pDebugDispFunc; }
};

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void bhkNiCollisionObject::Init()
{
    m_uFlags = 0x41;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004A05E0 XB1.2.1 0x821CF490 PC1.2 0x004A0460 PC1.1 0x00498A10 PC1.0 0x00498B10 XB1.0 ?.
inline bhkNiCollisionObject* bhkNiCollisionObject::GetbhkNiCollisionObject(NiAVObject* apObject)
{
    NiCollisionObject* pc = apObject->GetCollisionObject();
    if (!pc)
        return 0;
    return NiIsKindOf(bhkNiCollisionObject, pc) ? (bhkNiCollisionObject*)pc : 0;
}

#endif
