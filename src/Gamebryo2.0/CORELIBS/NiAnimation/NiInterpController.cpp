// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiAnimation/NiInterpController.cpp).
#include <float.h>
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiAnimationPCH.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiInterpController.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStream.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiViewerStrings.h"

// GLOBAL PC1.2.1 0x00A7A160 XB1.2.1 0x8204D914 PC1.2 0x00AA2730 PC1.1 0x00A4E96C PC1.0 0x00A3DDDC XB1.0 ? NiInterpController::INVALID_INDEX. Name src: Gamebryo 1.2.2.6
const unsigned short NiInterpController::INVALID_INDEX = 0xFFFF;

// GLOBAL PC1.2.1 0x00A7A164 XB1.2.1 0x8204D918 PC1.2 0x00AA2734 PC1.1 0x00A4E970 PC1.0 0x00A3DDE0 XB1.0 ? NiInterpController::INVALID_TIME. Name src: Gamebryo 1.2.2.6
const float NiInterpController::INVALID_TIME = -FLT_MAX;

// Name src: EXE. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x006D05C0 XB1.2.1 0x82676678 PC1.2 0x0096B2F0 PC1.1 0x0072A0A0 PC1.0 0x0072A2F0 XB1.0 ?.
void NiInterpController::GetViewerStrings(NiViewerStringsArray* pkStrings)
{
    NiTimeController::GetViewerStrings(pkStrings);

    pkStrings->Add(NiGetViewerString(NiInterpController::ms_RTTI.GetName()));

    pkStrings->Add(NiGetViewerString("IsManagerControlled",
        GetManagerControlled()));
}

// INIT PC1.2.1 0x00A03000 XB1.2.1 ? PC1.2 0x00A0F900 PC1.1 0x009DCDF0 PC1.0 0x009CB7A0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3CDF8 XB1.2.1 0x82A864F4 PC1.2 0x00BA7A00 PC1.1 0x00B62864 PC1.0 0x00B48BFC XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(NiInterpController, NiTimeController);

// Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006D04E0 XB1.2.1 0x82676548 PC1.2 0x0096B220 PC1.1 0x00729FB0 PC1.0 0x0072A1F0 XB1.0 ?.
NiInterpController::NiInterpController()
{
    SetManagerControlled(false);
}

// Name src: Gamebryo 1.2.2.6. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x006D0510 XB1.2.1 0x826765A0 PC1.2 0x0096B250 PC1.1 0x00729FE0 PC1.0 0x0072A220 XB1.0 ?.
void NiInterpController::ResetTimeExtrema()
{
    if (GetManagerControlled())
    {
        // Do nothing if this controller is being controlled by a manager.
        return;
    }

    m_fLoKeyTime = 0.0f;
    m_fHiKeyTime = 0.0f;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006D0530 XB1.2.1 0x82676540 PC1.2 0x0096B270 PC1.1 0x0072A000 PC1.0 0x0072A240 XB1.0 ?.
void NiInterpController::CopyMembers(NiInterpController* pkDest, NiCloningProcess& kCloning)
{
    NiTimeController::CopyMembers(pkDest, kCloning);
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 F0x006F7070 XB1.2.1 ? PC1.2 F0x009567E0 PC1.1 F0x008868F0 PC1.0 F0x00818730 XB1.0 ?.
char const * NiInterpController::GetCtlrID(void)
{
    return 0;
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006D0550 XB1.2.1 0x826765D0 PC1.2 0x0096B280 PC1.1 0x0072A030 PC1.0 0x0072A280 XB1.0 ?.
void NiInterpController::LoadBinary(NiStream& kStream)
{
    NiTimeController::LoadBinary(kStream);

    if (kStream.GetFileVersion() < NiStream::GetVersion(10, 1, 0, 104))
    {
        return;
    }

    if (kStream.GetFileVersion() < NiStream::GetVersion(10, 1, 0, 109))
    {
        NiBool bManagerControlled;
        NiStreamLoadBinary(kStream, bManagerControlled);
        SetManagerControlled(bManagerControlled != 0);
    }
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00754E90 XB1.2.1 0x826765C8 PC1.2 0x0091A450 PC1.1 0x0072A010 PC1.0 0x0072A250 XB1.0 ?.
void NiInterpController::LinkObject(NiStream& kStream)
{
    NiTimeController::LinkObject(kStream);

    if (kStream.GetFileVersion() < NiStream::GetVersion(10, 1, 0, 104))
    {
        return;
    }
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00754EA0 XB1.2.1 0x82650798 PC1.2 0x0097D400 PC1.1 0x0072A020 PC1.0 0x00780D70 XB1.0 ?.
bool NiInterpController::RegisterStreamables(NiStream& kStream)
{
    return NiTimeController::RegisterStreamables(kStream);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00754EB0 XB1.2.1 0x8264F2D8 PC1.2 0x0091A460 PC1.1 0x007A8910 PC1.0 0x0072A260 XB1.0 ?.
void NiInterpController::SaveBinary(NiStream& kStream)
{
    NiTimeController::SaveBinary(kStream);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006D0540 XB1.2.1 0x82689890 PC1.2 0x00919150 PC1.1 0x007A8920 PC1.0 0x0072A270 XB1.0 ?.
bool NiInterpController::IsEqual(NiObject* pkObject)
{
    return NiTimeController::IsEqual(pkObject);
}
