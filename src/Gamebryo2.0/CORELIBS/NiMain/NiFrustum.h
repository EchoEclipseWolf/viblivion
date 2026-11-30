// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiMain/NiFrustum.h).
#ifndef GAMEBRYO_NIFRUSTUM_H
#define GAMEBRYO_NIFRUSTUM_H

#include "Gamebryo2.0/CORELIBS/NiMain/NiRect.h"
#include "Types.h"

// GameBryo view frustum and viewport state.
// Type location src: OR PDB.
// CLASS NiFrustum. Name src: Gamebryo 1.2.2.6
class NiFrustum
{
public:
    // Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0070DE60 XB1.2.1 ? PC1.2 0x008D9570 PC1.1 0x007085A0 PC1.0 0x00708780 XB1.0 ?.
    NiFrustum(bool bOrtho = false);
    // Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0070DE70 XB1.2.1 ? PC1.2 0x008D9580 PC1.1 0x007085B0 PC1.0 0x00708790 XB1.0 ?.
    NiFrustum(float fLeft, float fRight, float fTop, float fBottom,
        float fNear, float fFar, bool bOrtho = false);
    // Name src: Gamebryo 1.2.2.6. Args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x0070DEB0 XB1.2.1 0x82600A40 PC1.2 0x008D95C0 PC1.1 0x007085F0 PC1.0 0x007087D0 XB1.0 ?.
    char* GetViewerString(const char* pcPrefix) const;

    float m_fLeft;  // Name src: Gamebryo 1.2.2.6
    float m_fRight;  // Name src: Gamebryo 1.2.2.6
    float m_fTop;  // Name src: Gamebryo 1.2.2.6
    float m_fBottom;  // Name src: Gamebryo 1.2.2.6
    float m_fNear;  // Name src: Gamebryo 1.2.2.6
    float m_fFar;  // Name src: Gamebryo 1.2.2.6
    bool m_bOrtho;  // Name src: Gamebryo 1.2.2.6
};

#endif
