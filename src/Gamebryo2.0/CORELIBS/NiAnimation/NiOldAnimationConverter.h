// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiAnimation/NiOldAnimationConverter.h).
#ifndef NIOLDANIMATIONCONVERTER_H
#define NIOLDANIMATIONCONVERTER_H

#include "Gamebryo2.0/CORELIBS/NiMain/NiTimeController.h"

class NiStream;
class NiObject;
class NiObjectNET;
class NiLookAtController;
class NiRollController;
class NiPathController;

// Type location src: OR PDB.
class NiOldAnimationConverter
{
public:
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (NiIsKindOf -> NiObjectNET::IsKindOf; +&; +::ms_RTTI).
    // FUNCTION PC1.2.1 0x006D43E0 XB1.2.1 0x8267B580 PC1.2 0x00970B00 PC1.1 0x00774620 PC1.0 0x007748C0 XB1.0 ?.
    static void Convert(NiStream& kStream, NiObject* pkObject);
protected:
    // Name & args src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x006D3B40 XB1.2.1 0x8267AB98 PC1.2 0x00970260 PC1.1 0x00773DD0 PC1.0 0x00774070 XB1.0 ?.
    static void SynchronizeTimeControllers(const NiTimeController* pkSrc, NiTimeController* pkDest);

    // Name & args & locals src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x006D42D0 XB1.2.1 0x8267B448 PC1.2 0x009709F0 PC1.1 0x00774510 PC1.0 0x007747B0 XB1.0 ?.
    static void RecurseScene(NiStream& kStream, NiObjectNET* pkObject);
    // Name & args src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x006D3BD0 XB1.2.1 0x8267AC58 PC1.2 0x009702F0 PC1.1 0x00773E60 PC1.0 0x00774100 XB1.0 ?.
    static void ConvertLookAtController(NiLookAtController* pkController);
    // Name & args & locals src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x006D3EB0 XB1.2.1 0x8267AFB8 PC1.2 0x009705D0 PC1.1 0x00774130 PC1.0 0x007743D0 XB1.0 ?.
    static void ConvertRollController(NiRollController* pkController);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (restructured).
    // FUNCTION PC1.2.1 0x006D4000 XB1.2.1 0x8267B128 PC1.2 0x00970720 PC1.1 0x00774260 PC1.0 0x00774500 XB1.0 ?.
    static void ConvertPathController(NiPathController* pkController);
};

#endif
