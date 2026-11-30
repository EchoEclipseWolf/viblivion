// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiAnimation/NiKeyBasedInterpolator.cpp).
#include <float.h>
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiAnimationKey.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiAnimationPCH.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiInterpolator.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiKeyBasedInterpolator.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiColor.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMath.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStream.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiViewerStrings.h"

// INIT PC1.2.1 0x00A08D00 XB1.2.1 ? PC1.2 0x00A15600 PC1.1 0x009E9990 PC1.0 0x009D8340 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3ED80 XB1.2.1 0x82A87020 PC1.2 0x00BA9980 PC1.1 0x00B66DC8 PC1.0 0x00B4D140 XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(NiKeyBasedInterpolator, NiInterpolator);

// Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006EC220 XB1.2.1 0x82694E10 PC1.2 0x00986A60 PC1.1 0x007DBC60 PC1.0 0x007DBC10 XB1.0 ?.
NiKeyBasedInterpolator::NiKeyBasedInterpolator()
{
}

// Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006EC250 XB1.2.1 0x82694E50 PC1.2 0x00986A90 PC1.1 0x007DBC90 PC1.0 0x007DBC40 XB1.0 ?.
NiKeyBasedInterpolator::~NiKeyBasedInterpolator()
{
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006EC320 XB1.2.1 0x82694F38 PC1.2 0x00986B30 PC1.1 0x007DBCF0 PC1.0 0x007DBCA0 XB1.0 ?.
void NiKeyBasedInterpolator::GetActiveTimeRange(float& fBeginKeyTime, float& fEndKeyTime) const
{
    fBeginKeyTime = NI_INFINITY;
    fEndKeyTime = -NI_INFINITY;

    for (unsigned int ui = 0; ui < GetKeyChannelCount(); ui++)
    {
        NiAnimationKey* pkBeginKey = GetKeyAt(0, ui);
        NiAnimationKey* pkEndKey = GetKeyAt(GetKeyCount(ui) - 1, ui);
        if(pkBeginKey && pkEndKey)
        {
            if (pkBeginKey->GetTime() < fBeginKeyTime)
                fBeginKeyTime = pkBeginKey->GetTime();
            if (pkEndKey->GetTime() > fEndKeyTime)
                fEndKeyTime = pkEndKey->GetTime();
        }
    }

    if (fBeginKeyTime == NI_INFINITY && fEndKeyTime == -NI_INFINITY)
    {
        fBeginKeyTime = 0.0f;
        fEndKeyTime = 0.0f;
    }
}

// Name & args src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x006EC260 XB1.2.1 0x82694ED8 PC1.2 0x00986AA0 PC1.1 0x007DBCA0 PC1.0 0x007DBC50 XB1.0 ?.
NiAnimationKey* NiKeyBasedInterpolator::GetKeyAt(UInt32 uiWhichKey, UInt16 usChannel) const
{
    return static_cast<NiAnimationKey*>(GetKeyArray(usChannel))->GetKeyAt(uiWhichKey,
        GetKeyStride(usChannel));
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006EC2A0 XB1.2.1 0x82694E60 PC1.2 0x00986AE0 PC1.1 0x007B6BD0 PC1.0 0x007B6B20 XB1.0 ?.
void NiKeyBasedInterpolator::CopyMembers(NiKeyBasedInterpolator* pkDest, NiCloningProcess& kCloning)
{
    NiInterpolator::CopyMembers(pkDest, kCloning);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006EC2B0 XB1.2.1 0x8262C8C0 PC1.2 0x008FE1B0 PC1.1 0x007B6BE0 PC1.0 0x007B6B30 XB1.0 ?.
void NiKeyBasedInterpolator::LoadBinary(NiStream& kStream)
{
    NiInterpolator::LoadBinary(kStream);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006EC2E0 XB1.2.1 0x827C9580 PC1.2 F0x00711F60 PC1.1 F0x0076EF50 PC1.0 F0x0076F290 XB1.0 ?.
bool NiKeyBasedInterpolator::IsEqual(NiObject* pkOther)
{
    return NiInterpolator::IsEqual(pkOther);
}

// Name src: EXE. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x006EC460 XB1.2.1 0x826950B0 PC1.2 0x00986C70 PC1.1 0x007DBE00 PC1.0 0x007DBDB0 XB1.0 ?.
void NiKeyBasedInterpolator::GetViewerStrings(NiViewerStringsArray* pkStrings)
{
    NiInterpolator::GetViewerStrings(pkStrings);

    pkStrings->Add(NiGetViewerString(
        NiKeyBasedInterpolator::ms_RTTI.GetName()));
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006EC2C0 XB1.2.1 0x827B6D18 PC1.2 F0x0091C400 PC1.1 0x00770820 PC1.0 F0x007AF4B0 XB1.0 ?.
bool NiKeyBasedInterpolator::RegisterStreamables(NiStream& kStream)
{
    return NiInterpolator::RegisterStreamables(kStream);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006EC2D0 XB1.2.1 0x82609DE8 PC1.2 0x00986AF0 PC1.1 F0x007DEE90 PC1.0 F0x007E51D0 XB1.0 ?.
void NiKeyBasedInterpolator::LinkObject(NiStream& kStream)
{
    NiInterpolator::LinkObject(kStream);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x006EC2D0 XB1.2.1 ? PC1.2 F0x00986AF0 PC1.1 F0x007DEE90 PC1.0 F0x007E51D0 XB1.0 ?.
void NiKeyBasedInterpolator::SaveBinary(NiStream& kStream)
{
    NiInterpolator::SaveBinary(kStream);
}

// FUNCTION PC1.2.1 0x006EC2F0 XB1.2.1 0x82694E78 PC1.2 0x00986B00 PC1.1 0x007DE620 PC1.0 0x007DE5D0 XB1.0 ?.

// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x007DBCD0 PC1.0 0x007DBC80 XB1.0 ?.
