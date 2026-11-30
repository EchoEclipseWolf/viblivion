// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiAnimation/NiTextKey.cpp).
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiAnimationPCH.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiTextKey.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStream.h"
#include "SDK/BSMemory/MemoryHeap.h"
#include <string.h>

// Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006EC6B0 XB1.2.1 ? PC1.2 0x00986EC0 PC1.1 0x007DDC60 PC1.0 0x007DDC30 XB1.0 ?.
NiTextKey::~NiTextKey()
{
    if (m_pText)
        delete[] m_pText;
}

// Name & args src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x006EC6C0 XB1.2.1 0x82695358 PC1.2 0x00986ED0 PC1.1 0x007DDC70 PC1.0 0x007DDC40 XB1.0 ?.
void NiTextKey::SetText(char* pText)
{
    if (m_pText)
    {
        delete[] m_pText;
        m_pText = 0;
    }
    if (pText)
    {
        size_t length = strlen(pText) + 1;
        m_pText = new char[length];
        NiStrcpy(m_pText, length, pText);
    }
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006EC720 XB1.2.1 0x826953D8 PC1.2 0x00986F30 PC1.1 0x007DDCE0 PC1.0 0x007DDCB0 XB1.0 ?.
void NiTextKey::LoadBinary(NiStream& stream)
{
    NiStreamLoadBinary(stream, m_fTime);
    stream.LoadCString(m_pText);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006EC760 XB1.2.1 0x82695440 PC1.2 0x00986F70 PC1.1 0x007DDD20 PC1.0 0x007DDCF0 XB1.0 ?.
void NiTextKey::SaveBinary(NiStream& stream)
{
    NiStreamSaveBinary(stream, m_fTime);
    stream.SaveCString(m_pText);
}
