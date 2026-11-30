// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiAnimation/NiStringPalette.cpp).
#include <assert.h>
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiAnimationPCH.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiStringPalette.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStream.h"
#include <string.h>

// INIT PC1.2.1 0x00A04620 XB1.2.1 ? PC1.2 0x00A116A0 PC1.1 0x009E02A0 PC1.0 0x009CEC70 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3DA40 XB1.2.1 ? PC1.2 0x00BA8828 PC1.1 0x00B645B0 PC1.0 0x00B4A938 XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(NiStringPalette, NiObject);

// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
NiStringPalette::NiStringPalette()
    : m_pcBuffer(0), m_uiAllocatedSize(0), m_uiEndOfBuffer(0)
{
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006C5E20 XB1.2.1 ? PC1.2 0x00960BC0 PC1.1 0x00711590 PC1.0 0x007117E0 XB1.0 ?.
bool NiStringPalette::FindString(const char* pcString, UInt32& uiOffset)
{
    assert(pcString != NULL);

    uiOffset = 0;
    char* pcBufString = m_pcBuffer;
    while (uiOffset < m_uiEndOfBuffer)
    {
        if (strcmp(pcBufString, pcString) == 0)
        {
            return true;
        }
        unsigned int uiIncrement = strlen(pcBufString) + 1;
        pcBufString += uiIncrement;
        uiOffset += uiIncrement;
    }

    return false;
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006D7C50 XB1.2.1 0x8267F450 PC1.2 0x009742D0 PC1.1 0x00777CB0 PC1.0 0x00777F40 XB1.0 ?.
void NiStringPalette::SaveBinary(NiStream& kStream)
{
    NiObject::SaveBinary(kStream);

    // Since string palettes are rarely changed after being loaded, stream
    // out the end of buffer as the entire allocated size.
    unsigned int uiStreamedSize = m_uiEndOfBuffer;
    NiStreamSaveBinary(kStream, uiStreamedSize);
    if (uiStreamedSize > 0)
    {
        assert(m_pcBuffer);
        NiStreamSaveBinary(kStream, m_pcBuffer, uiStreamedSize);
    }
    NiStreamSaveBinary(kStream, m_uiEndOfBuffer);
}

// Name src: Gamebryo 1.2.2.6. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x006D7CF0 XB1.2.1 0x8267F4F8 PC1.2 0x00974370 PC1.1 0x00777D40 PC1.0 0x00777FD0 XB1.0 ?.
void NiStringPalette::LoadBinary(NiStream& kStream)
{
    NiObject::LoadBinary(kStream);

    NiStreamLoadBinary(kStream, m_uiAllocatedSize);
    if (m_uiAllocatedSize > 0)
    {
        m_pcBuffer = NiAlloc(char, m_uiAllocatedSize);
        NiStreamLoadBinary(kStream, m_pcBuffer, m_uiAllocatedSize);
    }
    NiStreamLoadBinary(kStream, m_uiEndOfBuffer);
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006D7B50 XB1.2.1 0x8267F328 PC1.2 0x00974200 PC1.1 0x00777C60 PC1.0 0x00777EF0 XB1.0 ?.
bool NiStringPalette::IsEqual(NiObject* pkObject)
{
    if (!NiObject::IsEqual(pkObject))
    {
        return false;
    }

    NiStringPalette* pkDest = (NiStringPalette*) pkObject;

    if (pkDest->m_uiAllocatedSize != m_uiAllocatedSize ||
        pkDest->m_uiEndOfBuffer != m_uiEndOfBuffer)
    {
        return false;
    }

    if (m_uiAllocatedSize > 0)
    {
        if (memcmp(pkDest->m_pcBuffer, m_pcBuffer, m_uiAllocatedSize *
            sizeof(char)) != 0)
        {
            return false;
        }
    }

    return true;
}

// FUNCTION PC1.2.1 0x006C6230 XB1.2.1 0x82625538 PC1.2 0x00960F80 PC1.1 0x0075F220 PC1.0 0x0075E9C0 XB1.0 ?.

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006D7AD0 XB1.2.1 0x8267F3D8 PC1.2 0x00974170 PC1.1 0x00777BF0 PC1.0 0x00777E80 XB1.0 ?.
NiObject* NiStringPalette::CreateObject()
{
    return new NiStringPalette;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x006E7270 XB1.2.1 ? PC1.2 0x009741F0 PC1.1 F0x00774AF0 PC1.0 F0x0072AB40 XB1.0 ?.
bool NiStringPalette::RegisterStreamables(NiStream& kStream)
{
    return NiObject::RegisterStreamables(kStream);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x006E7260 XB1.2.1 ? PC1.2 F0x008FF610 PC1.1 F0x0079E6B0 PC1.0 F0x0068F0D0 XB1.0 ?.
void NiStringPalette::LinkObject(NiStream& kStream)
{
    NiObject::LinkObject(kStream);
}
