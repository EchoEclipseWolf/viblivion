// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiMain/NiAlphaAccumulator.h).
#ifndef GAMEBRYO_NIALPHAACCUMULATOR_H
#define GAMEBRYO_NIALPHAACCUMULATOR_H

#include "Gamebryo2.0/CORELIBS/NiMain/NiBackToFrontAccumulator.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiVisibleArray.h"

// Type location src: OR PDB.
// CLASS NiAlphaAccumulator. Name src: EXE
class NiAlphaAccumulator : public NiBackToFrontAccumulator
{
public:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool GetObserveNoSortHint() const { return m_bObserveNoSortHint; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool GetSortByClosestPoint() const { return m_bSortByClosestPoint; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetObserveNoSortHint(bool v) { m_bObserveNoSortHint = v; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetSortByClosestPoint(bool v) { m_bSortByClosestPoint = v; }
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0071A920 XB1.2.1 0x8260EEE0 PC1.2 0x008E62F0 PC1.1 0x007385D0 PC1.0 0x00738780 XB1.0 ?.
    static NiObject* CreateObject();
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x0071A900 XB1.2.1 0x8260EF90 PC1.2 0x008E62D0 PC1.1 0x007385B0 PC1.0 0x00738760 XB1.0 ?.
    NiDeclareRTTI;
    // Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0071A8E0 XB1.2.1 0x8260EE80 PC1.2 0x008E62B0 PC1.1 0x00738590 PC1.0 0x00738740 XB1.0 ?.
    NiAlphaAccumulator();
    // Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0071A910 XB1.2.1 ? PC1.2 0x008E62E0 PC1.1 0x007385C0 PC1.0 0x00738770 XB1.0 ?.
    virtual ~NiAlphaAccumulator();
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0071AB70 XB1.2.1 0x8260F000 PC1.2 0x008E6560 PC1.1 0x00738810 PC1.0 0x007389C0 XB1.0 ?.
    virtual NiObject* CreateClone(NiCloningProcess& kCloning);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0071A9B0 XB1.2.1 0x8260EF60 PC1.2 0x008E63A0 PC1.1 0x00738650 PC1.0 0x00738800 XB1.0 ?.
    virtual bool IsEqual(NiObject* pkObject);
    // Name & args & locals src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 0x0071AC10 XB1.2.1 0x8260F080 PC1.2 0x008E6600 PC1.1 0x007388A0 PC1.0 0x00738A50 XB1.0 ?.
    virtual void RegisterObjectArray(NiVisibleArray& kArray);
    // Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
    // FUNCTION PC1.2.1 0x0071ACE0 XB1.2.1 0x8260F148 PC1.2 0x008E66D0 PC1.1 0x007389A0 PC1.0 0x00738B50 XB1.0 ?.
    virtual bool RegisterObject(NiGeometry* apGeometry);
protected:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x0071AA00 XB1.2.1 0x8260F1F8 PC1.2 0x008E63F0 PC1.1 0x00738690 PC1.0 0x00738840 XB1.0 ?.
    virtual void Sort();
public:
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x006EB530 XB1.2.1 ? PC1.2 F0x008E6390 PC1.1 F0x00786710 PC1.0 F0x0075E970 XB1.0 ?.
    virtual void LinkObject(NiStream& stream);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x00753050 XB1.2.1 ? PC1.2 F0x008E6380 PC1.1 F0x007A8AB0 PC1.0 F0x0075F5C0 XB1.0 ?.
    virtual bool RegisterStreamables(NiStream& stream);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x006EB530 XB1.2.1 ? PC1.2 F0x008E6390 PC1.1 F0x00786710 PC1.0 F0x0075E970 XB1.0 ?.
    virtual void SaveBinary(NiStream& stream);

protected:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void CopyMembers(NiAlphaAccumulator* dest, NiCloningProcess& cloning);

    bool m_bObserveNoSortHint;          // 34. Name src: Gamebryo 1.2.2.6
    bool m_bSortByClosestPoint;         // 35. Name src: Gamebryo 1.2.2.6
public:
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0071A9A0 XB1.2.1 ? PC1.2 F0x008E6370 PC1.1 0x00738640 PC1.0 0x007387F0 XB1.0 ?.
    virtual void LoadBinary(NiStream& stream);
};

#endif
