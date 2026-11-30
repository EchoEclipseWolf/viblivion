// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiMain/NiFrustum.cpp).
// Adapted from GameBryo NiFrustum.cpp.
#include "Gamebryo2.0/CORELIBS/NiMain/NiFrustum.h"
#include "Gamebryo2.0/CORELIBS/NiSystem/NiSystem.h"
#include "SDK/BSMemory/MemoryHeap.h"
#include <string.h>

// Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0070DE60 XB1.2.1 ? PC1.2 0x008D9570 PC1.1 0x007085A0 PC1.0 0x00708780 XB1.0 ?.
NiFrustum::NiFrustum(bool bOrtho) : m_bOrtho(bOrtho)
{
}

// Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0070DE70 XB1.2.1 ? PC1.2 0x008D9580 PC1.1 0x007085B0 PC1.0 0x00708790 XB1.0 ?.
NiFrustum::NiFrustum(float fLeft, float fRight, float fTop, float fBottom, float fNear, float fFar, bool bOrtho) :
    m_fLeft(fLeft),
    m_fRight(fRight),
    m_fTop(fTop),
    m_fBottom(fBottom),
    m_fNear(fNear),
    m_fFar(fFar),
    m_bOrtho(bOrtho)
{
}

// Name src: Gamebryo 1.2.2.6. Args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x0070DEB0 XB1.2.1 0x82600A40 PC1.2 0x008D95C0 PC1.1 0x007085F0 PC1.0 0x007087D0 XB1.0 ?.
char* NiFrustum::GetViewerString(const char* pcPrefix) const
{
    unsigned int uiLen = strlen(pcPrefix) + 80;
    char* pcString = NiAlloc(char, uiLen);

    NiSprintf(pcString, uiLen, "%s = (N=%g,F=%g,L=%g,R=%g,T=%g,B=%g,O=%u)",
        pcPrefix, m_fNear, m_fFar, m_fLeft, m_fRight, m_fTop, m_fBottom, 
        m_bOrtho);

    return pcString;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x0070D270 XB1.2.1 0x825FF3A8 PC1.2 0x008D8980 PC1.1 0x00707A20 PC1.0 0x00707C00 XB1.0 ?.
template <> char* NiRect<float>::GetViewerString(const char* prefix) const
{
    size_t length = strlen(prefix) + 64;
    char* result = new char[length];
    NiSprintf(result, length, "%s = (L=%g,R=%g,T=%g,B=%g)", prefix,
        m_left, m_right, m_top, m_bottom);
    return result;
}
