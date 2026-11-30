// File src: OR PDB (W:/Altar/Oblivion/Sources/BSHavok/bhkDashpotAction.h).
#ifndef BSHAVOK_BHKDASHPOTACTION_H
#define BSHAVOK_BHKDASHPOTACTION_H

#include "BSHavok/bhkBinaryAction.h"
#include "BSHavok/bhkConvert.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "SDK/BSMemory/MemoryHeap.h"
#include "Types.h"

class NiCloningProcess;
template <class T> class NiTArray;
typedef NiTArray<char*> NiViewerStringsArray;
class hkSerializableCinfo;

// Havok cinfo of a dashpot action.
// Type location src: FNV PDB.
// CLASS hkDashpotActionCinfo. Name src: OR PDB
struct hkDashpotActionCinfo : public hkBinaryActionCinfo
{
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

    // FUNCTION PC1.2.1 0x008BE470 XB1.2.1 ? PC1.2 0x00716790 PC1.1 0x0078F7A0 PC1.0 0x0078FA10 XB1.0 ?.
    hkDashpotActionCinfo();

    bhkVector4 m_pivotA;                 // 10. Name src: OR PDB
    bhkVector4 m_pivotB;                 // 20. Name src: OR PDB
    float m_strength;                   // 30. Name src: OR PDB
    float m_damping;                    // 34. Name src: OR PDB
public:
	void setInWorldSpace(hkRigidBody*, hkRigidBody*, const hkVector4&, const hkVector4&);
public:
	void setInBodySpace(hkRigidBody*, hkRigidBody*, const hkVector4&, const hkVector4&);
};

// CLASS bhkDashpotAction. Name src: EXE
class hkDashpotAction;

// Type location src: OR PDB.
class bhkDashpotAction : public bhkBinaryAction
{
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    hkDashpotAction* operator*() { return (hkDashpotAction*)phkObject; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    inline float GetStrength();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    inline float GetDamping();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    inline void GetPoints(hkVector4& arA, hkVector4& arB);
    // Size of the construction info read by LoadCInfo.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x00532D70 XB1.2.1 ? PC1.2 F0x005329D0 PC1.1 F0x006821A0 PC1.0 F0x00799030 XB1.0 ?.
    virtual UInt32 QCinfoSize() { return 0x40; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x008BE110 XB1.2.1 0x827CF9E0 PC1.2 0x00716420 PC1.1 0x0078F450 PC1.0 0x0078F6F0 XB1.0 ?.
    NiDeclareRTTI;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x008BE240 XB1.2.1 0x827CFBD0 PC1.2 0x00716550 PC1.1 0x0078F560 PC1.0 0x0078F800 XB1.0 ?.
    static NiObject* CreateObject();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x008BE4F0 XB1.2.1 0x827CFF18 PC1.2 0x00716810 PC1.1 0x0078F810 PC1.0 0x0078FA80 XB1.0 ?.
    virtual hkSerializableCinfo* CreateCinfo(bool& arCreated);
    // Name src: EXE. Args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x008BE680 XB1.2.1 0x827D0020 PC1.2 0x007169A0 PC1.1 0x0078F970 PC1.0 0x0078FBE0 XB1.0 ?.
    virtual void GetViewerStrings(NiViewerStringsArray* apStrings);
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bhkDashpotAction() { ++iCount; }
    // Name src: Gamebryo 1.2.2.6. Args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x008BE2E0 XB1.2.1 0x827CFC48 PC1.2 0x007165F0 PC1.1 0x0078F5F0 PC1.0 0x0078F890 XB1.0 ?.
    virtual NiObject* CreateClone(NiCloningProcess& arCloneData);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x008BE550 XB1.2.1 0x827CFDD8 PC1.2 0x00716870 PC1.1 0x0078F870 PC1.0 0x0078FAE0 XB1.0 ?.
    virtual void Init(hkSerializableCinfo* arInfo);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x008BE3D0 XB1.2.1 ? PC1.2 F0x007166E0 PC1.1 F0x0078F6D0 PC1.0 0x0078F970 XB1.0 ?.
    virtual void CopyMembers(bhkSerializable* apDest, NiCloningProcess& arCloneData);
    // FUNCTION PC1.2.1 0x008BE120 XB1.2.1 0x827CF9F0 PC1.2 0x00716430 PC1.1 0x0078F460 PC1.0 0x0078F700 XB1.0 ?.
    virtual ~bhkDashpotAction();

    // Fills a cinfo from the wrapped dashpot action.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x008BE190 XB1.2.1 0x827CFA68 PC1.2 0x007164A0 PC1.1 0x0078F4C0 PC1.0 0x0078F760 XB1.0 ?.
    void GetCinfo(hkDashpotActionCinfo& arInfo);

    // GLOBAL PC1.2.1 0x00BA8070 XB1.2.1 ? PC1.2 0x00B9CA70 PC1.1 0x00B6569C PC1.0 0x00B4BA24 XB1.0 ?. Name src: OR PDB
    static UInt32 iCount;
    // Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
    // FUNCTION PC1.2.1 F0x008BDE70 XB1.2.1 ? PC1.2 F0x00716780 PC1.1 F0x0078F1E0 PC1.0 F0x0078EFC0 XB1.0 ?.
    virtual void LoadBinary(NiStream& stream);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x008BD910 XB1.2.1 ? PC1.2 F0x00716DA0 PC1.1 F0x0078F770 PC1.0 F0x0078FF90 XB1.0 ?.
    virtual void KillCinfo(bool abCreated);
};

#endif
