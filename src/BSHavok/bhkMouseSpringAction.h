// File src: OR PDB (W:/Altar/Oblivion/Sources/BSHavok/bhkMouseSpringAction.h).
#ifndef BSHAVOK_BHKMOUSESPRINGACTION_H
#define BSHAVOK_BHKMOUSESPRINGACTION_H

#include "BSHavok/bhkUnaryAction.h"
#include "BSHavok/bhkConvert.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "SDK/BSMemory/MemoryHeap.h"
#include "Types.h"
#include <hkutilities/mousespring/hkMouseSpringAction.h>

// Havok cinfo of a mouse spring action.
// Type location src: FNV PDB.
// CLASS hkMouseSpringActionCinfo. Name src: OR PDB
struct hkMouseSpringActionCinfo : public hkUnaryActionCinfo
{
    // FUNCTION PC1.2.1 0x0047F9F0 XB1.2.1 ? PC1.2 0x0047F810 PC1.1 0x00478540 PC1.0 0x00478770 XB1.0 ?.
    hkMouseSpringActionCinfo() throw()
    {
        m_positionInRbLocal.set(0.0f, 0.0f, 0.0f, 0.0f);
        m_mousePositionInWorld.set(0.0f, 0.0f, 0.0f, 0.0f);
        m_springDamping = 0.5f;
        m_springElasticity = 0.3f;
        m_maxRelativeForce = 250.0f;
        m_objectDamping = 0.95f;
    }

    // Name src: inferred.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static void* operator new(size_t uiSize)
    {
        char* pRaw = (char*)g_formHeap.AllocateMemory(uiSize + 0x10, 1);
        UInt8 ucPad = 0x10 - ((UInt8)(uintptr_t)pRaw & 0xF);
        pRaw += ucPad;
        pRaw[-1] = ucPad;
        return pRaw;
    }
    // Name src: inferred.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static void operator delete(void*) {}

    bhkVector4 m_positionInRbLocal;      // 10. Name src: OR PDB
    bhkVector4 m_mousePositionInWorld;   // 20. Name src: OR PDB
    float m_springDamping;              // 30. Name src: OR PDB
    float m_springElasticity;           // 34. Name src: OR PDB
    float m_maxRelativeForce;           // 38. Name src: OR PDB
    float m_objectDamping;              // 3C. Name src: OR PDB
};

// CLASS bhkMouseSpringAction. Name src: EXE
class hkMouseSpringAction;

class hkVector4;

// Type location src: OR PDB.
class bhkMouseSpringAction : public bhkUnaryAction
{
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    float GetDamping();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    float GetElasticity();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    float GetObjectDamping();
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    inline void GetMousePositionInWorld(hkVector4& arPos);
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x006A7290 XB1.2.1 ? PC1.2 0x006A6E40 PC1.1 0x0068ED50 PC1.0 0x0068EFB0 XB1.0 ?.
    void GetMousePositionInWorld(class NiPoint3& arPos);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    inline void GetMousePositionInRBLocal(hkVector4& arPos);
    // Name src: OR PDB
    void GetMousePositionInRBLocal(NiPoint3&);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetMousePosition(const hkVector4& arPos);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    hkMouseSpringAction* operator*() { return this ? (hkMouseSpringAction*)phkObject : 0; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x0047DF10 XB1.2.1 0x821AD620 PC1.2 0x0047DD30 PC1.1 0x004765B0 PC1.0 0x004766D0 XB1.0 ?.
    NiDeclareRTTI;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x0089E430 XB1.2.1 0x827A94C0 PC1.2 0x006F6850 PC1.1 0x0072B7B0 PC1.0 0x0072BA60 XB1.0 ?.
    static NiObject* CreateObject();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00532D70 XB1.2.1 0x827DBB78 PC1.2 0x005329D0 PC1.1 0x006821A0 PC1.0 0x00799030 XB1.0 ?.
    virtual UInt32 QCinfoSize();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0089E5C0 XB1.2.1 0x827A97F8 PC1.2 0x006F69F0 PC1.1 0x0072B920 PC1.0 0x0072BBE0 XB1.0 ?.
    virtual hkSerializableCinfo* CreateCinfo(bool& arCreated);
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bhkMouseSpringAction() { ++iCount; }
    // Name src: Gamebryo 1.2.2.6. Args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0089E4D0 XB1.2.1 0x827A9538 PC1.2 0x006F68F0 PC1.1 0x0072B840 PC1.0 0x0072BAF0 XB1.0 ?.
    virtual NiObject* CreateClone(NiCloningProcess& arCloneData);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0089E620 XB1.2.1 0x827A96B8 PC1.2 0x006F6A50 PC1.1 0x0072B980 PC1.0 0x0072BC40 XB1.0 ?.
    virtual void Init(hkSerializableCinfo* arInfo);
    // Name src: EXE. Args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0089E7A0 XB1.2.1 0x827A9898 PC1.2 0x006F6BD0 PC1.1 0x0072BA80 PC1.0 0x0072BD40 XB1.0 ?.
    virtual void GetViewerStrings(NiViewerStringsArray* apStrings);
    // FUNCTION PC1.2.1 0x0089E300 XB1.2.1 0x827A92C0 PC1.2 0x006F6720 PC1.1 0x0072B6A0 PC1.0 0x0072B950 XB1.0 ?.
    virtual ~bhkMouseSpringAction();

    // FUNCTION PC1.2.1 0x0047DE90 XB1.2.1 0x821AD3A0 PC1.2 0x0047DCB0 PC1.1 0x00476530 PC1.0 0x00476650 XB1.0 ?.
    bhkMouseSpringAction(hkMouseSpringActionCinfo* arInfo);

    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0089E370 XB1.2.1 0x827A9310 PC1.2 0x006F6790 PC1.1 0x0072B700 PC1.0 0x0072B9B0 XB1.0 ?.
    void GetCinfo(hkMouseSpringActionCinfo& arInfo);

    // Moves the spring's mouse point to a game-unit position. Name + args src: OR PDB
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00605DC0 XB1.2.1 0x823957C8 PC1.2 0x00605C00 PC1.1 0x005F6280 PC1.0 0x005F6370 XB1.0 ?.
    void SetMousePosition(const NiPoint3& arPos);

    // GLOBAL PC1.2.1 0x00BA7D18 XB1.2.1 ? PC1.2 0x00B9C718 PC1.1 0x00B62A20 PC1.0 0x00B48DA0 XB1.0 ?. Name src: OR PDB
    static UInt32 iCount;
    // Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
    // FUNCTION PC1.2.1 F0x008BEA70 XB1.2.1 ? PC1.2 0x006F69E0 PC1.1 F0x0078FD20 PC1.0 0x0072BBD0 XB1.0 ?.
    virtual void LoadBinary(NiStream& stream);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x008BD910 XB1.2.1 ? PC1.2 F0x00716DA0 PC1.1 F0x0078F770 PC1.0 F0x0078FF90 XB1.0 ?.
    virtual void KillCinfo(bool abCreated);
};

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void bhkMouseSpringAction::GetMousePositionInWorld(hkVector4& arPos)
{
    hkMouseSpringAction* pAction = this ? (hkMouseSpringAction*)phkObject : 0;
    if (pAction)
        arPos = pAction->m_mousePositionInWorld;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void bhkMouseSpringAction::GetMousePositionInRBLocal(hkVector4& arPos)
{
    hkMouseSpringAction* pAction = this ? (hkMouseSpringAction*)phkObject : 0;
    if (pAction)
        arPos = pAction->m_positionInRbLocal;
}

// FUNCTION PC1.2.1 0x0047DE90 XB1.2.1 0x821AD3A0 PC1.2 0x0047DCB0 PC1.1 0x00476530 PC1.0 0x00476650 XB1.0 ?.
inline bhkMouseSpringAction::bhkMouseSpringAction(hkMouseSpringActionCinfo* arInfo)
{
    Init((hkSerializableCinfo*)arInfo);
    ++iCount;
}

// Name src: inferred.
// FUNCTION PC1.2.1 0x0047DF40 XB1.2.1 ? PC1.2 0x0047DD60 PC1.1 0x004765E0 PC1.0 0x00476420 XB1.0 ?.
bool IsNearlyEqual(float afA, float afB, float afEpsilon);

#endif
