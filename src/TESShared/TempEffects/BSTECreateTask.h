// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/TempEffects/BSTECreateTask.h).
#ifndef GAMEBRYO_BSTECREATETASK_H
#define GAMEBRYO_BSTECREATETASK_H

#include "Gamebryo2.0/CORELIBS/NiMain/NiSmartPointer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTask.h"
#include "TESShared/TempEffects/BSTempEffect.h"

// Type location src: FNV PDB.
// CLASS BSTECreateTask. Name src: EXE
class BSTECreateTask : public NiTask
{
    template <class T, class TAlloc> friend class NiTPoolContainer;
    template <class T, class TAlloc> friend class NiTPool;
    template <class T> friend class NiTNewInterface;
public:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x0056B810 XB1.2.1 0x822C5750 PC1.2 0x0056B730 PC1.1 0x0055EDE0 PC1.0 0x0055F430 XB1.0 ?.
    NiDeclareRTTI;
    // Name src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 0x0056B8D0 XB1.2.1 0x822C50B0 PC1.2 0x0056B7F0 PC1.1 0x0055EEE0 PC1.0 0x0055F4E0 XB1.0 ?.
    virtual void DoTask();
    // Name src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 0x0056BB50 XB1.2.1 0x822C5140 PC1.2 0x0056BA70 PC1.1 0x0055F280 PC1.0 0x0055F880 XB1.0 ?.
    virtual bool Clear();
protected:
    // FUNCTION PC1.2.1 0x0056B6F0 XB1.2.1 ? PC1.2 0x0056B610 PC1.1 0x0055ED10 PC1.0 0x0055F360 XB1.0 ?.
    virtual ~BSTECreateTask();

public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x00478300 XB1.2.1 ? PC1.2 F0x008CB730 PC1.1 0x0055EE90 PC1.0 F0x00470FB0 XB1.0 ?.
    void Init(BSTempEffect* pkEffect);

protected:
    NiPointer<BSTempEffect> m_pEffect; // 0C. Name src: OR PDB
protected:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    BSTECreateTask() {}
};

class BSTempEffect;
// Name src: inferred.
// FUNCTION PC1.2.1 0x0056CD60 XB1.2.1 0x822C68B0 PC1.2 0x0056CC80 PC1.1 0x005601E0 PC1.0 0x005607D0 XB1.0 ?.
void __fastcall InitTempEffect(BSTempEffect* apEffect);

#endif
