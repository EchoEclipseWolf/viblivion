// File src: OR PDB (W:/Altar/Oblivion/Sources/BSHavok/bhkMotorAction.h).
#ifndef BSHAVOK_BHKMOTORACTION_H
#define BSHAVOK_BHKMOTORACTION_H

#include "BSHavok/bhkUnaryAction.h"
#include "BSHavok/bhkConvert.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStream.h"
#include "SDK/BSMemory/MemoryHeap.h"
#include "Types.h"

// Havok cinfo of a motor action.
// Type location src: FNV PDB.
// CLASS hkMotorActionCinfo. Name src: OR PDB
struct hkMotorActionCinfo : public hkUnaryActionCinfo
{
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    hkMotorActionCinfo()
    {
        m_axis.set(0.0f, 0.0f, 0.0f, 0.0f);
        m_spinRate = 0.0f;
        m_gain = 2.0f;
        m_active = true;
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

    bhkVector4 m_axis;                   // 10. Name src: OR PDB
    float m_spinRate;                   // 20. Name src: OR PDB
    float m_gain;                       // 24. Name src: OR PDB
    hkBool m_active;                    // 28. Name src: OR PDB
};

// CLASS bhkMotorAction. Name src: EXE
class hkMotorAction;

// Type location src: OR PDB.
class bhkMotorAction : public bhkUnaryAction
{
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    hkMotorAction* operator*() { return (hkMotorAction*)phkObject; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    inline float GetSpinRate();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    inline float GetGain();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    inline const hkVector4& GethkAxis();
    // Size of the construction info read by LoadCInfo.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x008BDBE0 XB1.2.1 ? PC1.2 F0x00716B10 PC1.1 F0x00557650 PC1.0 F0x00557CA0 XB1.0 ?.
    virtual UInt32 QCinfoSize() { return 0x30; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x008BE7E0 XB1.2.1 0x827D01A0 PC1.2 0x00716B00 PC1.1 0x0078FAD0 PC1.0 0x0078FD40 XB1.0 ?.
    NiDeclareRTTI;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x008BE8E0 XB1.2.1 0x827D0340 PC1.2 0x00716C10 PC1.1 0x0078FBB0 PC1.0 0x0078FE20 XB1.0 ?.
    static NiObject* CreateObject();
    // Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
    // FUNCTION PC1.2.1 0x008BEA70 XB1.2.1 0x827D0468 PC1.2 F0x006F69E0 PC1.1 0x0078FD20 PC1.0 F0x0072BBD0 XB1.0 ?.
    virtual void LoadBinary(NiStream& stream);
    // Name src: EXE. Args src: OR PDB.
    // FUNCTION PC1.2.1 0x008BEC80 XB1.2.1 0x827D0740 PC1.2 0x00716FD0 PC1.1 0x0078FEF0 PC1.0 0x00790180 XB1.0 ?.
    virtual void GetViewerStrings(NiViewerStringsArray* apStrings);
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bhkMotorAction() { ++iCount; }
    // Name src: Gamebryo 1.2.2.6. Args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x008BE980 XB1.2.1 0x827D03B8 PC1.2 0x00716CB0 PC1.1 0x0078FC40 PC1.0 0x0078FEB0 XB1.0 ?.
    virtual NiObject* CreateClone(NiCloningProcess& arCloneData);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x008BEAD0 XB1.2.1 0x827D0670 PC1.2 0x00716E20 PC1.1 0x0078FD90 PC1.0 0x00790020 XB1.0 ?.
    virtual hkSerializableCinfo* CreateCinfo(bool& arCreated);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x008BEB60 XB1.2.1 0x827D0500 PC1.2 0x00716EB0 PC1.1 0x0078FE20 PC1.0 0x007900B0 XB1.0 ?.
    virtual void Init(hkSerializableCinfo* arInfo);
    // FUNCTION PC1.2.1 0x008BE7F0 XB1.2.1 0x827D01B0 PC1.2 0x00716B20 PC1.1 0x0078FAE0 PC1.0 0x0078FD50 XB1.0 ?.
    virtual ~bhkMotorAction();

    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x008BE860 XB1.2.1 0x827D0228 PC1.2 0x00716B90 PC1.1 0x0078FB40 PC1.0 0x0078FDB0 XB1.0 ?.
    void GetCinfo(hkMotorActionCinfo& arInfo);

    // GLOBAL PC1.2.1 0x00BA807C XB1.2.1 ? PC1.2 0x00B9CA7C PC1.1 0x00B656A8 PC1.0 0x00B4BA30 XB1.0 ?. Name src: OR PDB
    static UInt32 iCount;
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x008BD910 XB1.2.1 ? PC1.2 0x00716DA0 PC1.1 F0x0078F770 PC1.0 0x0078FF90 XB1.0 ?.
    virtual void KillCinfo(bool abCreated);
};

#endif
