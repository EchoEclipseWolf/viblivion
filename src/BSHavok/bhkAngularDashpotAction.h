// File src: OR PDB (W:/Altar/Oblivion/Sources/BSHavok/bhkAngularDashpotAction.h).
#ifndef BSHAVOK_BHKANGULARDASHPOTACTION_H
#define BSHAVOK_BHKANGULARDASHPOTACTION_H

#include "BSHavok/bhkBinaryAction.h"
#include "BSHavok/bhkConvert.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStream.h"
#include "SDK/BSMemory/MemoryHeap.h"
#include "Types.h"

class hkSerializableCinfo;
template <class T> class NiTArray;
typedef NiTArray<char*> NiViewerStringsArray;

// Havok cinfo of an angular dashpot action.
// Type location src: FNV PDB.
// CLASS hkAngularDashpotActionCinfo. Name src: OR PDB
struct hkAngularDashpotActionCinfo : public hkBinaryActionCinfo
{
    // FUNCTION PC1.2.1 0x008BDE80 XB1.2.1 ? PC1.2 0x00716190 PC1.1 0x0078F1F0 PC1.0 0x0078F490 XB1.0 ?.
    hkAngularDashpotActionCinfo();

    bhkVector4 m_rotation;               // 10. Name src: OR PDB
    float m_strength;                   // 20. Name src: OR PDB
    float m_damping;                    // 24. Name src: OR PDB
};

// CLASS bhkAngularDashpotAction. Name src: EXE
class hkAngularDashpotAction;

// Type location src: OR PDB.
class bhkAngularDashpotAction : public bhkBinaryAction
{
public:
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x008B6950 XB1.2.1 ? PC1.2 F0x00707970 PC1.1 F0x00757FB0 PC1.0 F0x0079AC60 XB1.0 ?.
    virtual void KillCinfo(bool abCreated);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    hkAngularDashpotAction* operator*() { return (hkAngularDashpotAction*)phkObject; }
    // Size of the construction info read by LoadCInfo.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x008BDBE0 XB1.2.1 ? PC1.2 F0x00716B10 PC1.1 F0x00557650 PC1.0 F0x00557CA0 XB1.0 ?.
    virtual UInt32 QCinfoSize() { return 0x30; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x008BDBD0 XB1.2.1 0x827CF3F8 PC1.2 0x00715F00 PC1.1 0x0078EF80 PC1.0 0x0078F230 XB1.0 ?.
    NiDeclareRTTI;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x008BDCE0 XB1.2.1 0x827CF550 PC1.2 0x00716000 PC1.1 0x0078F070 PC1.0 0x0078F320 XB1.0 ?.
    static NiObject* CreateObject();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x008BDF00 XB1.2.1 0x827CF830 PC1.2 0x00716210 PC1.1 0x0078F260 PC1.0 0x0078F500 XB1.0 ?.
    virtual hkSerializableCinfo* CreateCinfo(bool& arCreated);
    // Name src: EXE. Args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x008BE060 XB1.2.1 0x827CF920 PC1.2 0x00716370 PC1.1 0x0078F3A0 PC1.0 0x0078F640 XB1.0 ?.
    virtual void GetViewerStrings(NiViewerStringsArray* apStrings);
    // Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
    // FUNCTION PC1.2.1 0x008BDE70 XB1.2.1 0x827CF688 PC1.2 0x00716780 PC1.1 0x0078F1E0 PC1.0 F0x0078EFC0 XB1.0 ?.
    virtual void LoadBinary(NiStream& stream);
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bhkAngularDashpotAction() { ++iCount; }
    // Name src: Gamebryo 1.2.2.6. Args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x008BDD80 XB1.2.1 0x827CF5C8 PC1.2 0x007160A0 PC1.1 0x0078F100 PC1.0 0x0078F3B0 XB1.0 ?.
    virtual NiObject* CreateClone(NiCloningProcess& arCloneData);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x008BDF50 XB1.2.1 0x827CF720 PC1.2 0x00716260 PC1.1 0x0078F2C0 PC1.0 0x0078F560 XB1.0 ?.
    virtual void Init(hkSerializableCinfo* arInfo);
    // FUNCTION PC1.2.1 0x008BDBF0 XB1.2.1 0x82833048 PC1.2 0x00715F10 PC1.1 0x0078EF90 PC1.0 0x0078F240 XB1.0 ?.
    virtual ~bhkAngularDashpotAction();

    // Fills a cinfo from the wrapped angular dashpot action.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x008BDC60 XB1.2.1 0x827CF480 PC1.2 0x00715F80 PC1.1 0x0078EFF0 PC1.0 0x0078F2A0 XB1.0 ?.
    void GetCinfo(hkAngularDashpotActionCinfo& arInfo);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    inline const hkQuaternion& GethkRotation();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    inline float GetStrength();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    inline float GetDamping();

    // GLOBAL PC1.2.1 0x00BA8064 XB1.2.1 ? PC1.2 0x00B9CA64 PC1.1 0x00B65690 PC1.0 0x00B4BA18 XB1.0 ?. Name src: OR PDB
    static UInt32 iCount;
};

#endif
