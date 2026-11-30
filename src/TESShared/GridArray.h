// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/GridArray.h).
#ifndef TESSHARED_GRIDARRAY_H
#define TESSHARED_GRIDARRAY_H

#include "Types.h"

// Type location src: OR PDB.
// CLASS GridArray. Name src: EXE
class GridArray
{
public:
    // FUNCTION PC1.2.1 0x00481DF0 XB1.2.1 ? PC1.2 0x00481C10 PC1.1 0x0047AA20 PC1.0 0x0047AB70 XB1.0 ?.
    virtual ~GridArray();
    // FUNCTION PC1.2.1 0x00481DE0 XB1.2.1 ? PC1.2 0x00481C00 PC1.1 0x0047AA10 PC1.0 0x0047AB60 XB1.0 ?.
    GridArray();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00481E00 XB1.2.1 0x821AD860 PC1.2 0x00481C20 PC1.1 0x0047AA30 PC1.0 0x0047AB80 XB1.0 ?.
    virtual void Init();                                // 01
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00481E20 XB1.2.1 0x821AD870 PC1.2 0x00481C40 PC1.1 0x0047AA50 PC1.0 0x0047AB90 XB1.0 ?.
    virtual void DetachAll();                           // 02
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00481E10 XB1.2.1 ? PC1.2 0x00481C30 PC1.1 0x0047AA40 PC1.0 F0x004015F0 XB1.0 ?.
    virtual void KillAll();                             // 03
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00482050 XB1.2.1 0x821AD8E0 PC1.2 0x00481E70 PC1.1 0x0047AA90 PC1.0 0x0047ABD0 XB1.0 ?.
    virtual bool SetCenter(SInt32 aiX, SInt32 aiY);     // 04
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00481E60 XB1.2.1 0x821AD950 PC1.2 0x00481C80 PC1.1 0x0047AAD0 PC1.0 0x0047AC10 XB1.0 ?.
    virtual void Shift(SInt32 aiCols, SInt32 aiRows);         // 05
    // Empty bodies keep the base instantiable.
    virtual void Detach(UInt32 aiX, UInt32 aiY) = 0;      // 06
    virtual void ClearItem(UInt32 aiX, UInt32 aiY) = 0;   // 07
    virtual void MoveItem(UInt32 aiX1, UInt32 aiY1, UInt32 aiX2, UInt32 aiY2) = 0; // 08
    virtual void SwapItem(UInt32 aiX1, UInt32 aiY1, UInt32 aiX2, UInt32 aiY2) = 0; // 09

protected:
    SInt32 iCenterX;                // 04. Name src: OR PDB
    SInt32 iCenterY;                // 08. Name src: OR PDB
    UInt32 iDimension;             // 0C. Name src: OR PDB
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    UInt32 GetDimension() { return this->iDimension; }
};

#endif
