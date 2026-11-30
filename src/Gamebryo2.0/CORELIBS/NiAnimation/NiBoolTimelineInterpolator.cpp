// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiAnimation/NiBoolTimelineInterpolator.cpp).
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiAnimationPCH.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiBoolInterpolator.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiBoolKey.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiBoolTimelineInterpolator.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCloningProcess.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStream.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiViewerStrings.h"

// INIT PC1.2.1 0x00A07AA0 XB1.2.1 ? PC1.2 0x00A10AC0 PC1.1 0x009E3720 PC1.0 0x009D20F0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3E7A0 XB1.2.1 0x82A86C28 PC1.2 0x00BA8554 PC1.1 0x00B65330 PC1.0 0x00B4B6B8 XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(NiBoolTimelineInterpolator, NiBoolInterpolator);

// Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006E7DB0 XB1.2.1 0x8267A768 PC1.2 0x0096FD90 PC1.1 0x00787B20 PC1.0 0x00787DA0 XB1.0 ?.
NiBoolTimelineInterpolator::NiBoolTimelineInterpolator(NiBoolData* pkBoolData) : NiBoolInterpolator(pkBoolData), m_uiPreviousIdx(0),
    m_bPreviousValue(false)
{
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void NiBoolTimelineInterpolator::CopyMembers(NiBoolTimelineInterpolator* pkDest, NiCloningProcess& kCloning)
{
    NiBoolInterpolator::CopyMembers(pkDest, kCloning);
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006E7C20 XB1.2.1 0x8267A540 PC1.2 0x0096FC00 PC1.1 0x007879A0 PC1.0 0x00787C20 XB1.0 ?.
bool NiBoolTimelineInterpolator::Update(float fTime, NiObjectNET* pkInterpTarget, bool& bValue)
{
    if (!TimeHasChanged(fTime))
    {
        if (m_bBoolValue == INVALID_BOOL)
        {
            bValue = false;
            return false;
        }
        bValue = (m_bBoolValue != 0);
        return true;
    }

    unsigned int uiNumKeys;
    unsigned char ucSize;
    NiAnimationKey::KeyType eType;
    NiBoolKey* pkKeys = GetKeys(uiNumKeys, eType, ucSize);
    if (uiNumKeys > 0)
    {
        m_uiPreviousIdx = m_uiLastIdx;
        bool bInterpValue = NiBoolKey::GenInterp(fTime, pkKeys, eType, 
            uiNumKeys, m_uiLastIdx, ucSize);
        unsigned int uiCurrentIdx = m_uiLastIdx;
        bool bBoolValue = bInterpValue;

        if (bBoolValue == m_bPreviousValue)
        {
            bool bValueToFind = !bBoolValue;

            // Check to see if there was an opposite key between these two
            // keys. This is to prevent missing events in the timeline.
            if (m_uiPreviousIdx != uiCurrentIdx &&
                m_uiPreviousIdx + 1 > uiCurrentIdx)
            {
                // We have looped. Iterate from the previous index to the end
                // index.
                for (unsigned int ui = m_uiPreviousIdx + 1; ui < uiNumKeys;
                    ui++)
                {
                    if (pkKeys->GetKeyAt(ui, ucSize)->GetBool() == 
                        bValueToFind)
                    {
                        bBoolValue = bValueToFind;
                        break;
                    }
                }

                // If true key not found, iterate from the start index to the
                // current index.
                if (bBoolValue != bValueToFind)
                {
                    for (unsigned int ui = 0; ui < uiCurrentIdx; ui++)
                    {
                        if (pkKeys->GetKeyAt(ui, ucSize)->GetBool() == 
                            bValueToFind)
                        {
                            bBoolValue = bValueToFind;
                            break;
                        }
                    }
                }
            }
            else
            {
                // We have not looped. Iterate from previous index to current
                // index looking.
                for (unsigned int ui = m_uiPreviousIdx + 1;
                    ui < uiCurrentIdx && ui < uiNumKeys; ui++)
                {
                    if (pkKeys->GetKeyAt(ui, ucSize)->GetBool() == 
                        bValueToFind)
                    {
                        bBoolValue = bValueToFind;
                        break;
                    }
                }
            }
        }

        m_bBoolValue = (bBoolValue != 0);
        m_bPreviousValue = bInterpValue;
    }
    
    if (m_bBoolValue == INVALID_BOOL)
    {
        bValue = false;
        return false;
    }

    bValue = (m_bBoolValue != 0);
    m_fLastTime = fTime;
    return true;

}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006E7DE0 XB1.2.1 0x8267A800 PC1.2 0x0096FDC0 PC1.1 0x00787B80 PC1.0 0x00787E00 XB1.0 ?.
NiObject* NiBoolTimelineInterpolator::CreateClone(NiCloningProcess& kCloning)
{
    NiBoolTimelineInterpolator* pkClone = new NiBoolTimelineInterpolator;
    CopyMembers(pkClone, kCloning);
    return pkClone;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006E7E70 XB1.2.1 0x8267A870 PC1.2 0x0096FE50 PC1.1 0x00787C00 PC1.0 0x00787E80 XB1.0 ?.
NiObject* NiBoolTimelineInterpolator::CreateObject()
{
    return new NiBoolTimelineInterpolator;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006E7B50 XB1.2.1 ? PC1.2 0x0096FBB0 PC1.1 0x007878E0 PC1.0 0x00787B60 XB1.0 ?.
void NiBoolTimelineInterpolator::LoadBinary(NiStream& kStream)
{
    NiBoolInterpolator::LoadBinary(kStream);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x006E6380 XB1.2.1 ? PC1.2 F0x00982040 PC1.1 F0x00786250 PC1.0 F0x00785AA0 XB1.0 ?.
void NiBoolTimelineInterpolator::LinkObject(NiStream& kStream)
{
    NiBoolInterpolator::LinkObject(kStream);
}

// FUNCTION PC1.2.1 F0x006E7B90 XB1.2.1 ? PC1.2 F0x0096D690 PC1.1 0x00787B70 PC1.0 0x00787DF0 XB1.0 ?.
NiBoolTimelineInterpolator::~NiBoolTimelineInterpolator()
{
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006E7B60 XB1.2.1 ? PC1.2 0x0096FBC0 PC1.1 0x007878F0 PC1.0 0x00787B70 XB1.0 ?.
bool NiBoolTimelineInterpolator::RegisterStreamables(NiStream& kStream)
{
    return NiBoolInterpolator::RegisterStreamables(kStream);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006E7B70 XB1.2.1 ? PC1.2 0x0096FBD0 PC1.1 0x00787900 PC1.0 0x00787B80 XB1.0 ?.
void NiBoolTimelineInterpolator::SaveBinary(NiStream& kStream)
{
    NiBoolInterpolator::SaveBinary(kStream);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006E7B80 XB1.2.1 ? PC1.2 0x0096FBE0 PC1.1 0x00787910 PC1.0 0x00787B90 XB1.0 ?.
bool NiBoolTimelineInterpolator::IsEqual(NiObject* pkObject)
{
    return NiBoolInterpolator::IsEqual(pkObject);
}

// Name src: EXE. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x006E7EF0 XB1.2.1 0x8267A8E8 PC1.2 0x0096FED0 PC1.1 0x00787C80 PC1.0 0x00787F00 XB1.0 ?.
void NiBoolTimelineInterpolator::GetViewerStrings(NiViewerStringsArray* pkStrings)
{
    NiBoolInterpolator::GetViewerStrings(pkStrings);

    pkStrings->Add(NiGetViewerString(NiBoolTimelineInterpolator::ms_RTTI
        .GetName()));
}
