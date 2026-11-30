// File src: OR PDB (W:/Altar/Oblivion/Sources/Oblivion/Pathfinding/PathLowTarget.h).
#ifndef OBLIVION_PATHFINDING_PATHLOWTARGET_H
#define OBLIVION_PATHFINDING_PATHLOWTARGET_H

#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint3.h"
#include "TESShared/BSSimpleList.h"
#include "Types.h"
#include "TESShared/PathFindingDef.h"

// Type location src: OR PDB.
// CLASS PathLowTarget. Name src: OR PDB
class PathLowTarget
{
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0068B110 XB1.2.1 0x82442EC0 PC1.2 0x0068AAE0 PC1.1 0x00674810 PC1.0 0x00674B40 XB1.0 ?.
    const NiPoint3& GetTargetCoord();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0068B100 XB1.2.1 ? PC1.2 0x0068AAD0 PC1.1 0x006747C0 PC1.0 0x00674AF0 XB1.0 ?.
    void SetReference(TESObjectREFR* apRef);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0068B1D0 XB1.2.1 0x82442DB0 PC1.2 0x0068ABA0 PC1.1 0x006748D0 PC1.0 0x00674C00 XB1.0 ?.
    void SetTargetType(PATH_LOW_TARGET_TYPE aeType);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0068B200 XB1.2.1 0x82442E30 PC1.2 0x0068ABD0 PC1.1 0x006747D0 PC1.0 0x00674B00 XB1.0 ?.
    void SetCoord(const NiPoint3& aCoord);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0068B0D0 XB1.2.1 ? PC1.2 0x0068AAA0 PC1.1 0x00674790 PC1.0 0x00674AC0 XB1.0 ?.
    PATH_LOW_TARGET_TYPE GetTargetType();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0068B0E0 XB1.2.1 ? PC1.2 0x0068AAB0 PC1.1 0x006747A0 PC1.0 0x00674AD0 XB1.0 ?.
    bool IsReference();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0068B0F0 XB1.2.1 ? PC1.2 0x0068AAC0 PC1.1 0x006747B0 PC1.0 0x00674AE0 XB1.0 ?.
    TESObjectREFR* GetReference();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0068B180 XB1.2.1 ? PC1.2 0x0068AB50 PC1.1 0x00674880 PC1.0 0x00674BB0 XB1.0 ?.
    TESObjectCELL* GetTargetCell();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0068B1A0 XB1.2.1 ? PC1.2 0x0068AB70 PC1.1 0x006748A0 PC1.0 0x00674BD0 XB1.0 ?.
    TESWorldSpace* GetTargetWorld();
    // FUNCTION PC1.2.1 0x0068B1C0 XB1.2.1 0x82441090 PC1.2 0x0068AB90 PC1.1 0x006748C0 PC1.0 0x00674BF0 XB1.0 ?.
    ~PathLowTarget();
    // FUNCTION PC1.2.1 0x0068B0C0 XB1.2.1 ? PC1.2 0x0068AA90 PC1.1 0x00674780 PC1.0 0x00674AB0 XB1.0 ?.
    PathLowTarget();
    // Copies another target.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0068B240 XB1.2.1 0x82442D10 PC1.2 0x0068AC10 PC1.1 0x00674900 PC1.0 0x00674C30 XB1.0 ?.
    void Copy(PathLowTarget* apCopy);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool IsCoord();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    const NiPoint3& GetCoord();

protected:
    union
    {
        TESObjectREFR* pTargetRef;          // 00. Name src: OR PDB
        NiPoint3* pCoord;                   // 00. Name src: OR PDB
        void* pUnionValue;                  // 00. Name src: OR PDB
    };
    char cType;                     // 04. Name src: OR PDB
public:
    UInt8 pad05[3];                 // 05. Name src: inferred
};

#endif // OBLIVION_PATHFINDING_PATHLOWTARGET_H
