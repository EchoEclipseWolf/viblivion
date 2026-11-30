// File src: OR PDB (W:/Altar/Oblivion/Sources/BSHavok/bhkBlendCollisionObject.h).
#ifndef BSHAVOK_BHKBLENDCOLLISIONOBJECT_H
#define BSHAVOK_BHKBLENDCOLLISIONOBJECT_H

#include "BSHavok/bhkCollisionFilter.h"
#include "BSHavok/bhkCollisionObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStream.h"
#include <hkdynamics/motion/hkMotion.h>
#include "Types.h"


class NiCloningProcess;
class bhkWorld;
template <class T> class NiTArray;
typedef NiTArray<char*> NiViewerStringsArray;

// Type location src: OR PDB.
// CLASS bhkBlendCollisionObject. Name src: EXE
class bhkBlendCollisionObject : public bhkCollisionObject
{
	friend class WeaponObject;
	friend class bhkBlendCollisionObjectAddRotation;
	friend class bhkBlendController;
public:
    // Enum src: OR PDB.
    // Type location src: OR PDB.
    enum TRANSTYPE
    {
        TT_BLEND = 0,
        TT_HAVOK = 1,
        TT_KEYFRAME = 2,
        TT_UNDEFINED = 3,
    };
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0088F700 XB1.2.1 0x82797E28 PC1.2 0x006E7B00 PC1.1 0x00710FE0 PC1.0 0x00711230 XB1.0 ?.
    static void SetBipTransform(NiAVObject* apRoot, NiPoint3& apVelocity, bool abAlive);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0088FA30 XB1.2.1 0x82798220 PC1.2 0x006E7E30 PC1.1 0x00711320 PC1.0 0x00711570 XB1.0 ?.
    static float GetBipBlendValue(NiNode* object);
    // GLOBAL PC1.2.1 0x00B2E660 XB1.2.1 ? PC1.2 0x00B24478 PC1.1 0x00AE6018 PC1.0 0x00AD0A08 XB1.0 ?. Name src: OR PDB
    static float pDefaultBlendA[32][2];
    // Enum src: OR PDB.
    // Type location src: OR PDB.
    enum BHKBLENDCOLLISIONOBJECTFLAGS
    {
        BLENDPOS_POS = 0x100,
        ALWAYSBLEND_POS = 0x200,
    };
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool QBlendPos() { return GetBit(BLENDPOS_POS); }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetBlendPos(bool abSet) { SetBit(abSet, BLENDPOS_POS); }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool QAlwaysBlend() { return GetBit(ALWAYSBLEND_POS); }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetAlwaysBlend(bool abSet) { SetBit(abSet, ALWAYSBLEND_POS); }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x0088EA80 XB1.2.1 ? PC1.2 0x006E6E80 PC1.1 0x007103C0 PC1.0 0x00710620 XB1.0 ?.
    NiDeclareRTTI;
    // FUNCTION PC1.2.1 0x0088EB60 XB1.2.1 0x82796E80 PC1.2 0x006E6F60 PC1.1 0x007104B0 PC1.0 0x00710700 XB1.0 ?.
    bhkBlendCollisionObject();
    // Args src: OR PDB.
    // FUNCTION PC1.2.1 0x0088EBD0 XB1.2.1 0x82796F78 PC1.2 0x006E6FD0 PC1.1 0x00710510 PC1.0 0x00710760 XB1.0 ?.
    explicit bhkBlendCollisionObject(NiAVObject* apObject);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x0088ED20 XB1.2.1 ? PC1.2 0x006E7120 PC1.1 0x00710660 PC1.0 0x007108B0 XB1.0 ?.
    static NiObject* CreateObject();
    // GLOBAL PC1.2.1 0x00BA7A1C XB1.2.1 ? PC1.2 0x00B9C41C PC1.1 0x00B6230C PC1.0 0x00B4868C XB1.0 ?. Name src: OR PDB
    static SInt32 iCount;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x0088EDC0 XB1.2.1 0x82797270 PC1.2 0x006E71C0 PC1.1 0x007106F0 PC1.0 0x00710940 XB1.0 ?.
    virtual void UpdateWorldData();
    // Name src: Gamebryo 1.2.2.6. Args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0088EC10 XB1.2.1 0x82797000 PC1.2 0x006E7010 PC1.1 0x00710560 PC1.0 0x007107B0 XB1.0 ?.
    virtual NiObject* CreateClone(NiCloningProcess& arCloneData);
    // Name src: Gamebryo 1.2.2.6. Args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0088F2D0 XB1.2.1 0x82797068 PC1.2 0x006E76D0 PC1.1 0x00710BD0 PC1.0 0x00710E20 XB1.0 ?.
    virtual void LoadBinary(NiStream& arStream);
    // Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
    // FUNCTION PC1.2.1 0x0088ECD0 XB1.2.1 0x82797128 PC1.2 0x006E70D0 PC1.1 0x00710610 PC1.0 0x00710860 XB1.0 ?.
    virtual void LinkObject(NiStream& arStream);
    // Name src: Gamebryo 2.0. Args src: OR PDB.
    // FUNCTION PC1.2.1 F0x008B7180 XB1.2.1 ? PC1.2 F0x0070F560 PC1.1 0x00710400 PC1.0 F0x00766010 XB1.0 ?.
    virtual bool RegisterStreamables(NiStream& arStream);
    // Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
    // FUNCTION PC1.2.1 0x0088F370 XB1.2.1 0x827971B8 PC1.2 0x006E7770 PC1.1 0x00710C70 PC1.0 0x00710EC0 XB1.0 ?.
    virtual void SaveBinary(NiStream& stream);
    // Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
    // FUNCTION PC1.2.1 0x0088EAC0 XB1.2.1 0x82796D60 PC1.2 0x006E6EC0 PC1.1 0x00710410 PC1.0 0x00710660 XB1.0 ?.
    virtual bool IsEqual(NiObject* apObject);
protected:
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0088EA90 XB1.2.1 0x82796D10 PC1.2 0x006E6E90 PC1.1 0x007103D0 PC1.0 0x00710630 XB1.0 ?.
    void CopyMembers(bhkBlendCollisionObject* apDest, NiCloningProcess& arCloneData);
public:
    // Blend value of the object, or of the named child; 1.0 without a blend collision object.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0088F1B0 XB1.2.1 0x82797718 PC1.2 0x006E75B0 PC1.1 0x00710AB0 PC1.0 0x00710D00 XB1.0 ?.
    static float GetBlendValue(NiAVObject* apRoot, const char* apName);
    // Finds a blend collision object on the node or on its nearest children.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0088F200 XB1.2.1 0x82797798 PC1.2 0x006E7600 PC1.1 0x00710B00 PC1.0 0x00710D50 XB1.0 ?.
    static bhkBlendCollisionObject* GetFirstCollisionObject(NiNode* apBip);
    // Name src: Gamebryo 1.2.2.6. Args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0088FA60 XB1.2.1 0x827978B8 PC1.2 0x006E7E60 PC1.1 0x00711340 PC1.0 0x00711590 XB1.0 ?.
    virtual void AddViewerStrings(NiViewerStringsArray* apStrings);
    // Applies a motion type and derives the heir and velocity gains from the body layer.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0088F880 XB1.2.1 0x82798008 PC1.2 0x006E7C80 PC1.1 0x00711180 PC1.0 0x007113D0 XB1.0 ?.
    virtual void SetMotionType(hkMotion::MotionType aeType, bhkWorldObject* apObject);
    // Blends the body pose with the scene graph pose according to the blend value and motion mode.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0088F3D0 XB1.2.1 0x82797A90 PC1.2 0x006E77D0 PC1.1 0x00710CD0 PC1.0 0x00710F20 XB1.0 ?.
    virtual void hktoNiTransform();
    // Makes the body motion type follow the blend state of the object.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0088F040 XB1.2.1 0x82797588 PC1.2 0x006E7440 PC1.1 0x00710960 PC1.0 0x00710BB0 XB1.0 ?.
    void SynchronizeMotionType();
    // Pushes pending Havok state to the scene transform when the update mode allows it.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0088EB20 XB1.2.1 0x82796DE8 PC1.2 0x006E6F20 PC1.1 0x00710470 PC1.0 0x007106C0 XB1.0 ?.
    void ForceUpdateWorldData();
    // FUNCTION PC1.2.1 0x0088EA60 XB1.2.1 0x82796CE0 PC1.2 0x006E6E60 PC1.1 0x007103A0 PC1.0 0x00710600 XB1.0 ?.
    virtual ~bhkBlendCollisionObject();
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00497420 XB1.2.1 0x821C5ED8 PC1.2 0x004972E0 PC1.1 0x0048FB80 PC1.0 0x0048FEE0 XB1.0 ?.
    static bhkBlendCollisionObject* GetbhkBlendCollisionObject(NiAVObject* apObject);

    // Moves the collision of an old "Bip01" skeleton onto its NonAccum child, recursing through the children.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0088EE20 XB1.2.1 0x82797348 PC1.2 0x006E7220 PC1.1 0x00710750 PC1.0 0x007109A0 XB1.0 ?.
    static bool MoveBipToNonAccum(NiAVObject* apObject);
    // Hands the stored target to the body when it is on the character layer.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0088F0A0 XB1.2.1 ? PC1.2 0x006E74A0 PC1.1 0x007109B0 PC1.0 0x00710C00 XB1.0 ?.
    void UpdateAddedToWorld();
    // Takes a blend reference.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0088F0E0 XB1.2.1 ? PC1.2 0x006E74E0 PC1.1 0x007109E0 PC1.0 0x00710C30 XB1.0 ?.
    void IncForceAdd();
    // Drops a blend reference; the last one restores the character layer handling.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0088F160 XB1.2.1 ? PC1.2 0x006E7560 PC1.1 0x00710A60 PC1.0 0x00710CB0 XB1.0 ?.
    void DecForceAdd();

protected:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void Init();
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool GetForceAdd();

protected:
    float fHeirGain;                        // 14. Name src: OR PDB
    float fVelGain;                        // 18. Name src: OR PDB
    hkMotion::MotionType ePrevType;     // 1C. Name src: OR PDB
    bhkWorld* pStoredWorld;  // 20. Name src: OR PDB
    SInt32 iForceAddCount;                       // 24. Name src: OR PDB
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    float QHeirGain() { return fHeirGain; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    float QVelGain() { return fVelGain; }
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    SInt32 QForceAddCount() const { return iForceAddCount; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetHeirGain(float afGain) { fHeirGain = afGain; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetVelGain(float afGain) { fVelGain = afGain; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetStoredWorld(bhkWorld* apWorld) { pStoredWorld = apWorld; }
};

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00497420 XB1.2.1 0x821C5ED8 PC1.2 0x004972E0 PC1.1 0x0048FB80 PC1.0 0x0048FEE0 XB1.0 ?.
inline bhkBlendCollisionObject* bhkBlendCollisionObject::GetbhkBlendCollisionObject(NiAVObject* apObject)
{
    bhkCollisionObject* po = bhkCollisionObject::GetbhkCollisionObject(apObject);
    if (!po)
        return 0;
    return NiIsKindOf(bhkBlendCollisionObject, po) ? (bhkBlendCollisionObject*)po : 0;
}

#endif
