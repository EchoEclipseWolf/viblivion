// File src: OR PDB (W:/Altar/Oblivion/Sources/BSHavok/bhkSpringAction.h).
#ifndef BSHAVOK_BHKSPRINGACTION_H
#define BSHAVOK_BHKSPRINGACTION_H

#include "BSHavok/bhkBinaryAction.h"
#include "BSHavok/bhkConvert.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "SDK/BSMemory/MemoryHeap.h"
#include "Types.h"

class NiCloningProcess;
class hkSerializableCinfo;

// Havok cinfo of a spring action.
// Type location src: FNV PDB.
// CLASS hkSpringActionCinfo. Name src: OR PDB
struct hkSpringActionCinfo : public hkBinaryActionCinfo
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

    // FUNCTION PC1.2.1 0x008BD940 XB1.2.1 ? PC1.2 0x00715C70 PC1.1 0x0078ED20 PC1.0 0x0078EFD0 XB1.0 ?.
    hkSpringActionCinfo();
    bhkVector4 m_pivotA;                 // 10. Name src: OR PDB
    bhkVector4 m_pivotB;                 // 20. Name src: OR PDB
    float m_restLength;                 // 30. Name src: OR PDB
    float m_strength;                   // 34. Name src: OR PDB
    float m_damping;                    // 38. Name src: OR PDB
    hkBool m_onCompression;               // 3C. Name src: OR PDB
    hkBool m_onExtension;                 // 3D. Name src: OR PDB
public:
	void setInWorldSpace(hkRigidBody*, hkRigidBody*, const hkVector4&, const hkVector4&);
public:
	void setInBodySpace(hkRigidBody*, hkRigidBody*, const hkVector4&, const hkVector4&);
};

// CLASS bhkSpringAction. Name src: EXE
class hkSpringAction;

// Type location src: OR PDB.
class bhkSpringAction : public bhkBinaryAction
{
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    hkSpringAction* operator*() { return this ? (hkSpringAction*)phkObject : 0; }
    // Size of the construction info read by LoadCInfo.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x00532D70 XB1.2.1 ? PC1.2 F0x005329D0 PC1.1 F0x006821A0 PC1.0 F0x00799030 XB1.0 ?.
    virtual UInt32 QCinfoSize() { return 0x40; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x008BD6A0 XB1.2.1 ? PC1.2 0x00715A00 PC1.1 0x0078EAE0 PC1.0 0x0078ED80 XB1.0 ?.
    NiDeclareRTTI;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x008BD780 XB1.2.1 0x827CEDD0 PC1.2 0x00715AE0 PC1.1 0x0078EBB0 PC1.0 0x0078EE50 XB1.0 ?.
    static NiObject* CreateObject();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x008BD9C0 XB1.2.1 0x827CF280 PC1.2 0x00715CF0 PC1.1 0x0078EDA0 PC1.0 0x0078F050 XB1.0 ?.
    virtual hkSerializableCinfo* CreateCinfo(bool& arCreated);
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bhkSpringAction() { ++iCount; }
    // Name src: Gamebryo 1.2.2.6. Args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x008BD820 XB1.2.1 0x827CEE48 PC1.2 0x00715B80 PC1.1 0x0078EC40 PC1.0 0x0078EEE0 XB1.0 ?.
    virtual NiObject* CreateClone(NiCloningProcess& arCloneData);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x008BD910 XB1.2.1 0x827D7798 PC1.2 F0x00716DA0 PC1.1 0x0078F770 PC1.0 F0x0078FF90 XB1.0 ?.
    virtual void KillCinfo(bool abCreated);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x008BDA20 XB1.2.1 0x827CF090 PC1.2 0x00715D50 PC1.1 0x0078EE00 PC1.0 0x0078F0B0 XB1.0 ?.
    virtual void Init(hkSerializableCinfo* arInfo);
    // Name src: EXE. Args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x008BDB60 XB1.2.1 0x827CF320 PC1.2 0x00715E90 PC1.1 0x0078EF10 PC1.0 0x0078F1C0 XB1.0 ?.
    virtual void GetViewerStrings(NiViewerStringsArray* apStrings);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 F0x008BE3D0 XB1.2.1 0x827CEF08 PC1.2 0x007166E0 PC1.1 0x0078F6D0 PC1.0 F0x0078F970 XB1.0 ?.
    virtual void CopyMembers(bhkSerializable* apDest, NiCloningProcess& arCloneData);
    // FUNCTION PC1.2.1 0x008BD6B0 XB1.2.1 ? PC1.2 0x00715A10 PC1.1 0x0078EAF0 PC1.0 0x0078ED90 XB1.0 ?.
    virtual ~bhkSpringAction();

    // Fills a cinfo from the wrapped spring action.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x008BD720 XB1.2.1 0x827CEC88 PC1.2 0x00715A80 PC1.1 0x0078EB50 PC1.0 0x0078EDF0 XB1.0 ?.
    void GetCinfo(hkSpringActionCinfo& arInfo);

    // GLOBAL PC1.2.1 0x00BA8058 XB1.2.1 ? PC1.2 0x00B9CA58 PC1.1 0x00B65684 PC1.0 0x00B4BA0C XB1.0 ?. Name src: OR PDB
    static UInt32 iCount;
    // Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
    // FUNCTION PC1.2.1 F0x008BDE70 XB1.2.1 ? PC1.2 F0x00716780 PC1.1 F0x0078F1E0 PC1.0 0x0078EFC0 XB1.0 ?.
    virtual void LoadBinary(NiStream& stream);
};

#endif
